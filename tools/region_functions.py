#!/usr/bin/env python3
"""Find where functions start on a disc that has no function list, by following the code.

    python -I tools/region_functions.py      # compare the method with the Japanese lists (needs both discs in orig/)

region_progress.py uses this for the US and PAL discs. The starts give an estimated function total. They never earn
match credit.
"""
import bisect
import csv
import functools
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from functions import GAMES, never_c

RETURN = 0x03E00008          # jr $ra
ENTRY_POINT = 0x100008       # _start in every release
MAX_WORDS = 40000            # longer than any function; a branch or switch beyond this is data read as code
# DNAS is scrambled, so its functions cannot be followed. These programs take the Japanese list's own functions, as
# the Japanese totals do. Second copies of the HTTPS library inside DNAS are left out of both.
DNAS = {"netdnas": GAMES["f1"], "insdnas": GAMES["f2"]}


def signed(word):
    return ((word & 0xFFFF) ^ 0x8000) - 0x8000


def is_branch(word):
    op = word >> 26
    if op == 1:
        return (word >> 16 & 31) in (0, 1, 2, 3, 16, 17, 18, 19)
    if op in (16, 17, 18):
        return (word >> 21 & 31) == 8
    return op in (4, 5, 6, 7, 20, 21, 22, 23)


def after_an_end(words, i):
    """Whether the code before index i has ended: a return or jump, its delay slot and padding."""
    j = i - 1
    while j > 0 and words[j] == 0:
        j -= 1
    return any(k >= 0 and (words[k] == RETURN or words[k] >> 26 == 2 or words[k] & 0xFC1FFFFF == 8)
               for k in (j, j - 1))


def table_index(words, i, data_start, data_words):
    """Index in the data of the table that the jr at index i reads its target from."""
    register, low = words[i] >> 21 & 31, None
    for word in reversed(words[max(i - 14, 0):i]):
        op, source, target = word >> 26, word >> 21 & 31, word >> 16 & 31
        if low is None:
            if op == 35 and target == register:             # lw
                low = signed(word)
        elif op == 9 and source not in (0, 29) and low == 0:  # addiu
            low = signed(word)
        elif op == 15:                                      # lui
            offset = ((word & 0xFFFF) << 16) + low - data_start
            return offset // 4 if offset % 4 == 0 and 0 <= offset < 4 * data_words else None
    return None


def case_count(words, i):
    """Entries in the switch whose jr is at index i, from its range check (sltiu)."""
    for word in reversed(words[max(i - 24, 0):i]):
        if word >> 26 == 11:
            return word & 0xFFFF
    return MAX_WORDS


def function_starts(base, text, data=b""):
    """Sorted start addresses. Each function runs to the first return or tail call that no branch or switch passes."""
    words = struct.unpack(f"<{len(text) // 4}I", text)
    tables = struct.unpack(f"<{len(data) // 4}I", data[:len(data) & ~3])
    count, end = len(words), base + len(text)
    called = {((w & 0x3FFFFFF) * 4 - base) // 4 for w in words if w >> 26 == 3 and base <= (w & 0x3FFFFFF) * 4 < end}
    # The Japanese lists count the empty words at the start of a program as one function.
    starts, i = [base] if words and not words[0] else [], 0
    while i < count:
        if words[i] == 0 and i not in called:
            i += 1
            continue
        start = furthest = i
        starts.append(base + 4 * i)
        while i < count and not (i > start and i > furthest and i in called):
            word = words[i]
            ends = False
            if is_branch(word):
                target = i + 1 + signed(word)
                if furthest < target < min(count, start + MAX_WORDS):
                    furthest = target
                ends = word >> 16 == 0x1000                 # b
            elif word >> 26 == 2:                           # j
                ends = True
            elif word >> 26 == 0 and word & 63 == 8:        # jr
                ends = True
                k = None if word == RETURN else table_index(words, i, end, len(tables))
                if k is not None:
                    cases = []
                    for entry in tables[k:k + case_count(words, i)]:
                        if entry % 4 or not base + 4 * start < entry < min(end, base + 4 * (start + MAX_WORDS)):
                            break
                        cases.append((entry - base) // 4)
                    # Otherwise the table holds functions, and this is a tail call.
                    if cases and not called & set(cases) and not all(
                            c % 2 == 0 and after_an_end(words, c) for c in cases):
                        furthest = max(furthest, *cases)
                        ends = False
            if ends and i + 1 >= furthest:
                # A few library functions start in the delay slot of the return before them.
                i += 1 if word == RETURN and i + 1 in called else 2
                break
            i += 1
        if i < count and i % 2 and words[i] == 0:
            i += 1
    return starts


def handwritten(address, code):
    """functions.never_c for a function's bytes."""
    import rabbitizer
    if address == ENTRY_POINT:
        return True
    listing = []
    for word, in struct.iter_unpack("<I", code):
        instruction = rabbitizer.Instruction(word, vram=address, category=rabbitizer.InstrCategory.R5900)
        op, _, args = instruction.disassemble().partition(" ")
        listing.append((op, args))
    return never_c("", listing)


@functools.cache
def japanese_handwritten():
    """The code of the main executable's handwritten routines on the Japanese discs, less what the linker fills in."""
    from outbreak_regions import loaded_sections
    from region_recur import MIN_WORDS, shapes
    out = set()
    for elf in GAMES.values():
        base, text, _ = loaded_sections(elf)["main"]
        with (ROOT / "config/progress" / f"{elf}.csv").open(newline="") as f:
            for row in csv.DictReader(f):
                if row["module"] == "main" and row["status"] == "handwritten":
                    start = int(row["address"], 16) - base
                    code = trimmed(shapes(text[start:start + int(row["size"])]))
                    if len(code) >= MIN_WORDS:
                        out.add(code)
    return out


def trimmed(code):
    """The instructions without the zero padding after them."""
    end = len(code)
    while end and code[end - 1] == 0:
        end -= 1
    return tuple(code[:end])


def unmatched(module, base, text, data, matches):
    """[(address, size, status)] of the functions outside the verified matches. A verified range beats a found start.
    A function of the main executable is handwritten when its code shows it, or when it is a routine that is handwritten
    on the Japanese discs."""
    from region_recur import shapes
    taken = sorted((m["address"], m["address"] + m["size"]) for m in matches)
    begins = [a for a, _ in taken]

    def free(address):
        i = bisect.bisect_right(begins, address) - 1
        return i < 0 or address >= taken[i][1]

    found = [a for a in function_starts(base, text, data) if free(a)]
    edges = sorted({*found, *begins, base + len(text)})
    rows = []
    for a in found:
        size = edges[bisect.bisect_right(edges, a)] - a
        code = text[a - base:a - base + size]
        hand = module == "main" and (handwritten(a, code) or trimmed(shapes(code)) in japanese_handwritten())
        rows.append((a, size, "handwritten" if hand else "original"))
    return rows


def japanese_rows(elf):
    with (ROOT / "config" / elf / "functions.tsv").open(newline="") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def totals(groups):
    """{module: (functions, matching)} by the counting rules of PROGRESS.md, from each module's report rows."""
    out = {}
    for module, rows in groups.items():
        rows = [r for r in rows if r["status"] != "handwritten"]
        matching = [r for r in rows if r["status"] != "original"]
        if module in DNAS:
            own = {r["name"] for r in japanese_rows(DNAS[module]) if r["program"] == module}
            out[module] = len(own), sum(r["name"] in own for r in matching)
        else:
            out[module] = len(rows), len(matching)
    return out


def main():
    from outbreak_regions import loaded_sections
    for elf in GAMES.values():
        listed = [r for r in japanese_rows(elf) if r["program"] not in DNAS]
        found = total = 0
        for module, (base, text, data) in loaded_sections(elf).items():
            if module in DNAS:
                continue
            want = {int(r["address"], 16) for r in listed if r["program"] == module}
            got = set(function_starts(base, text, data))
            found, total = found + len(got), total + len(want)
            print(f"{elf} {module}: {len(want):,} listed, {len(got):,} found, "
                  f"{len(want - got)} missed, {len(got - want)} extra")
        print(f"{elf}: {total:,} listed, {found:,} found, without DNAS")


if __name__ == "__main__":
    main()
