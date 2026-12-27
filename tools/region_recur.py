#!/usr/bin/env python3
"""Count the unmatched functions of one disc's program that also occur on other discs.

Two functions are the same when their instructions are, ignoring what the linker fills in: call targets, lui values
and the immediates of loads, stores and addiu off a register other than the stack pointer. Functions under 8 words
are left out, because they recur by chance. Needs the discs' program files in orig/ and the function lists in
config/progress/.

usage: python -I tools/region_recur.py MODULE FROM_VERSION TO_VERSION [TO_VERSION...] [--list]
       --list also prints each recurring function as FROM_ADDRESS TO_VERSION TO_ADDRESS
"""
import collections
import csv
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from outbreak_regions import loaded_sections

MIN_WORDS = 8


def shape(word):
    op, rs = word >> 26, word >> 21 & 31
    if op in (2, 3):
        return op << 26
    if op == 0x0F or (op in (9, 0x0D) or 0x20 <= op <= 0x3F) and rs != 29:
        return word & 0xFFFF0000
    return word


def shapes(text):
    return [shape(w) for w, in struct.iter_unpack("<I", text[:len(text) & ~3])]


def unmatched(version, module, base, words):
    """[(address, shape)] of the disc's functions without a match, trailing padding removed."""
    out = []
    with (ROOT / "config/progress" / (version + ".functions.csv")).open(newline="") as f:
        for row in csv.DictReader(f):
            if row["module"] == module and row["status"] == "original":
                address, n = int(row["address"], 16), int(row["size"]) // 4
                code = words[(address - base) // 4:(address - base) // 4 + n]
                while code and code[-1] == 0:
                    code.pop()
                if len(code) >= MIN_WORDS:
                    out.append((address, tuple(code)))
    return out


def main(module, source, others, listing):
    base, text, _ = loaded_sections(source)[module]
    functions = unmatched(source, module, base, shapes(text))
    print(f"{source} {module}: {len(functions)} unmatched functions of {MIN_WORDS} words or more")
    for other in others:
        other_base, other_text, _ = loaded_sections(other)[module]
        words = shapes(other_text)
        index = collections.defaultdict(list)
        for i in range(len(words) - 3):
            index[tuple(words[i:i + 4])].append(i)
        found = []
        for address, code in functions:
            at = next((i for i in index.get(code[:4], ()) if tuple(words[i:i + len(code)]) == code), None)
            if at is not None:
                found.append((address, other_base + 4 * at))
        print(f"  also on {other}: {len(found)}")
        if listing:
            for address, there in found:
                print(f"    {address:#x} {other} {there:#x}")


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if a != "--list"]
    if len(args) < 3:
        sys.exit(__doc__)
    main(args[0], args[1], args[2:], "--list" in sys.argv)
