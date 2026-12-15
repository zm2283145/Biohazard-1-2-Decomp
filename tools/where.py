#!/usr/bin/env python3
"""Find a function: its address, the file it is in, and what is next to it in the game.

    python tools/where.py Moth_LeaveWall        by name, or part of one
    python tools/where.py 0x5C99C0              by address (the function that covers it)
    python tools/where.py 0x5C99C0 --game f2    File 2 only

Functions without finished C show as "assembly". With your disc, the addresses come from configure.py's output; without
it, from config/<ELF>/functions.tsv. Either way it shows what calls the function and what it calls.
"""
import argparse
import bisect
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import folders  # noqa: E402
import functions as function_list  # noqa: E402

GAMES = {"f1": "SLPM_654.28", "f2": "SLPM_656.92"}
NEIGHBOURS = 4
FIRST_LINE = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/")
DEFINITION = re.compile(r"^(?![ \t#/*])[^;{}=\n]*?\b(\w+)\([^;{}]*\)\s*\{", re.M)


def functions(part):
    """[(address, name)] of a part, in the game's order, from splat's listing, or without one from the list of functions."""
    if not (part / "text.s").exists():
        return function_list.listing(part.parent.name, part.name)
    out, name = [], None
    for line in (part / "text.s").open():
        if line.startswith("glabel "):
            name = line.split()[1]
        elif name and (m := FIRST_LINE.search(line)):
            out.append((int(m[1], 16), name))
            name = None
    return sorted(out)


DRAFT = re.compile(r"^#ifdef NON_MATCHING.*?^#(?:else|endif)", re.M | re.S)


def definitions(elf, part):
    """{name: "file:line"} of the C functions a part is built from; drafts that don't match yet are left out."""
    out = {}
    for path in folders.sources(elf, part) + folders.sources(folders.BOTH, part):
        text = DRAFT.sub(lambda m: "\n" * m[0].count("\n"), path.read_text(errors="replace"))
        for m in DEFINITION.finditer(text):
            out.setdefault(m[1], f"{path.relative_to(ROOT)}:{text.count(chr(10), 0, m.start(1)) + 1}")
    return out


def show(game, elf, part, table, at):
    print(f"\n{game} {part}")
    places = definitions(elf, part)
    for i in range(max(0, at - NEIGHBOURS), min(len(table), at + NEIGHBOURS + 1)):
        addr, name = table[i]
        print(f"  {'>' if i == at else ' '} {addr:08X}  {name:<40}  {places.get(name, 'assembly')}")
    if function_list.table(elf).exists():
        rows = function_list.rows(game)
        up, down = function_list.neighbours(rows).get((part, f"{table[at][0]:08X}"), ((), ()))
        for words, names in (("called by", up), ("calls", down)):
            print(f"  {words}: {', '.join(names) if names else 'nothing directly (a table of functions may)'}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("what", help="a function name, part of one, or an address")
    ap.add_argument("--game", choices=GAMES)
    args = ap.parse_args()
    addr = int(args.what, 16) if re.fullmatch(r"0x[0-9A-Fa-f]+", args.what) else None
    hits = []
    for game, elf in GAMES.items():
        if args.game not in (None, game):
            continue
        for part in (ROOT / "asm" / elf / program for program in folders.PROGRAMS):
            table = functions(part)
            if not table:
                continue
            if addr is not None:
                at = bisect.bisect_right([a for a, _ in table], addr) - 1
                found = [at] if at >= 0 and addr <= table[-1][0] else []
            else:
                found = [i for i, (_, n) in enumerate(table) if args.what.lower() in n.lower()]
            hits += [(game, elf, part.name, table, i) for i in found]
    if not hits:
        sys.exit(f"nothing called or at {args.what}")
    exact = [h for h in hits if h[3][h[4]][1] == args.what]
    if len(exact or hits) <= 3:
        for hit in exact or hits:
            show(*hit)
        return
    for game, _, part, table, i in hits:
        print(f"{game} {part:<8} {table[i][0]:08X}  {table[i][1]}")


if __name__ == "__main__":
    main()
