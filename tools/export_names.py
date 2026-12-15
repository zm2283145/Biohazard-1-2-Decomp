#!/usr/bin/env python3
"""Write our names for other tools, so that the running game and a disassembler show them.

    python3 -I tools/export_names.py            # writes build/names/<game>/<program>.sym and .ghidra.txt

For each program (the main program, or main with one of its overlays such as GAME.BIN loaded):
  <program>.sym          PCSX2's debugger: "ADDRESS NAME:SIZE" lines, in hex, where a size makes it a function. Add the
                         file under the debugger's symbol settings.
  <program>.ghidra.txt   Ghidra: run the ImportSymbolsScript.py script that comes with Ghidra and pick this file.
The names come from the symbol lists in config/ and the sizes from config/<ELF>/functions.tsv, so it needs no disc. Data
names are included. A name the lists mark as a guess is written all the same, since a guess beats an address when reading.
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import folders  # noqa: E402
import functions  # noqa: E402

ROOT = functions.ROOT
OUT = ROOT / "build" / "names"
ENTRY = re.compile(r"(?m)^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;([^\n]*)")


def symbols(elf, program):
    """{address: (name, is a function)} that the program's split reads, a later list winning; main's come first."""
    config = (ROOT / "config" / elf / f"{program}.yaml").read_text()
    lists = re.search(r"symbol_addrs_path:\n((?:\s+- \S+\n)+)", config)
    out = {}
    for path in re.findall(r"- (\S+)", lists[1]) if lists else ():
        if (ROOT / path).exists():
            out |= {int(a, 16): (n, "type:func" in rest) for n, a, rest in ENTRY.findall((ROOT / path).read_text())}
    return out


def main():
    written = 0
    for game, elf in functions.GAMES.items():
        main_names = symbols(elf, "main")
        rows = functions.rows(game)
        sizes = {(r.program, int(r.address, 16)): int(r.instructions) * 4 for r in rows}
        for program in folders.PROGRAMS:
            if not (ROOT / "config" / elf / f"{program}.yaml").exists():
                continue
            named = main_names | symbols(elf, program) if program != "main" else main_names
            place = OUT / game
            place.mkdir(parents=True, exist_ok=True)
            ordered = sorted(named.items())
            size = {a: sizes.get((program, a)) or sizes.get(("main", a)) for a, (_, f) in ordered if f}
            pcsx2 = (f"{a:08X} {n}" + (f":{size[a]:X}" if size.get(a) else "") for a, (n, _) in ordered)
            (place / f"{program}.sym").write_text("".join(line + "\n" for line in pcsx2))
            ghidra = (f"{n} {a:08X} {'f' if f else 'l'}" for a, (n, f) in ordered)
            (place / f"{program}.ghidra.txt").write_text("".join(line + "\n" for line in ghidra))
            written += 1
    print(f"export_names: {written} programs written to {OUT.relative_to(ROOT)}/")


if __name__ == "__main__":
    main()
