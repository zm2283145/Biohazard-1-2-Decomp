#!/usr/bin/env python3
"""How sure is a function's name? Proven, a good guess or a weak guess, for every named function.

    python3 -I tools/names.py                  # how many of each
    python3 -I tools/names.py Moth_LeaveWall   # one name (or part of one), and why
    python3 -I tools/names.py --write          # all of them, to build/name_evidence.tsv
    python3 -I tools/names.py --check          # refuse a new name that does not say how sure it is

The answer comes from the symbol lists, config/<ELF>/*symbol_addrs.txt: the `// src:` line above a name, or the word
`guess` beside it. File 2's lists carry File 1's names, so a name's evidence in one game counts for the other.
    proven       // src: STRING the game's own message prints it      (or a symbol table: MH1-SYM, CFE-SYM, ...)
    good guess   // src: BEHAVIOUR what the code and its callers show
    weak guess   Moth_Glide = 0x005CA3B0; // type:func guess
config/names_without_evidence.txt lists the older names that say nothing; they count as weak guesses. It can only shrink.
It needs no disc.
"""
import argparse
import collections
import csv
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402

ROOT = csource.ROOT
OLD = ROOT / "config" / "names_without_evidence.txt"
GAMES = dict(zip(folders.ONLY, ("File 1", "File 2")))
PROVEN, GOOD, WEAK = LEVELS = ("proven", "good guess", "weak guess")
NOTHING = "nothing recorded"
SOURCES = {                                                  # the first word of a `// src:` line: (how sure, what it means)
    "STRING": (PROVEN, "a message in the game names it"),
    "MESSAGE": (PROVEN, "a message in the game names it"),
    "MH1": (PROVEN, "Monster Hunter's decomp, which keeps the names of that disc's symbol table, has the same code"),
    "MHG": (PROVEN, "Monster Hunter G's decomp, which keeps the names of Monster Hunter's symbol table, has the same code"),
    "AUTOMODELLISTA": (PROVEN, "Auto Modellista's symbol table has it for the same code"),
    "OPENBN": (PROVEN, "the library's published source has the same code"),
    "SSLEAY": (PROVEN, "the library's published source has the same code"),
    "TWIN": (GOOD, "the same function in the other game"),
    "BEHAVIOUR": (GOOD, "what the code does"),
    "PORT-DOCS": (GOOD, "what the code does, as the PC port's notes describe it"),
    "COMMUNITY": (WEAK, "a fan's label that nobody has checked"),
}
CAPCOM_TABLES = ("MH1", "MHG", "AUTOMODELLISTA")            # read from a symbol table, as every `-SYM` source is
SYMBOL_TABLE = (PROVEN, "a Capcom game's symbol table has it for the same code")
OTHER_DECOMP = (GOOD, "another decomp's name for the same code")
ENTRY = re.compile(r"^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;\s*(?://(.*))?$")
PLACEHOLDER = re.compile(r"(?:f[12]_)?(?:func|D|jtbl|sub|lb|own|FUN)_(?:[A-Za-z]+_)?[0-9A-Fa-f]{6,8}(?:_\w+)?")

Name = collections.namedtuple("Name", "name game address level why")


def judge(said, beside):
    """(level, why) of one entry of a symbol list. said: the `// src:` lines above it; beside: the comment on its line."""
    guess = bool(re.search(r"\bguess\b", beside))
    if not said:
        return (WEAK, "a guess, with no reason recorded") if guess else (WEAK, NOTHING)
    line = said[-1]
    word = re.match(r"[\w-]+", line)[0]
    level, meaning = SOURCES.get(word) or (SYMBOL_TABLE if word.endswith("-SYM") else OTHER_DECOMP)
    if word == "PAL-SERVER":                                 # these carry their own confidence
        level, meaning = (WEAK if "low" in line else GOOD), "a guess from the European online server's code"
    elif guess and word == "COMMUNITY":
        meaning = "a guess, with no reason recorded; a fan's label came first"
    elif guess and level == PROVEN:
        level = GOOD
    return level, f"{meaning} ({line})"


def listed():
    """(name, game's executable, address, is a function, the `// src:` lines above it, the comment beside it) of every
    named entry of the symbol lists."""
    for path in sorted((ROOT / "config").glob("*/*symbol_addrs.txt")):
        said = []
        for line in path.read_text().splitlines():
            if m := ENTRY.match(line):
                if not PLACEHOLDER.fullmatch(m[1]):
                    yield m[1], path.parent.name, int(m[2], 16), "type:func" in (m[3] or ""), said, m[3] or ""
                said = []
            elif line.startswith("// src:"):
                said.append(line.removeprefix("// src:").strip())
            elif not line.startswith("//"):
                said = []


def entries():
    """(name, game's executable, address, is a function, level, why) of every named entry of the symbol lists."""
    for *where_and_what, said, beside in listed():
        yield *where_and_what, *judge(said, beside)


def from_symbol_table():
    """The names a Capcom game's symbol table proves. They are Capcom's own, so they may be longer than the limit."""
    out = set()
    for name, *_, said, beside in listed():
        word = re.match(r"[\w-]+", said[-1])[0] if said else ""
        if (word.endswith("-SYM") or word in CAPCOM_TABLES) and judge(said, beside)[0] == PROVEN:
            out.add(name)
    return out


def library_sources():
    """{function: the `// src:` line} of the library code that other decomps' C builds: the name is that library's."""
    out = {}
    for path, text in csource.project_files().items():
        if csource.is_library(path) and path.endswith(".c"):
            for f in csource.parse(path, text).functions:
                if above := re.search(r"// src: ([^\n]*)\n(?:[^\n]*\n){0,6}?$", text[:f.start]):
                    out[f.name] = above[1]
    return out


def evidence():
    """[Name] of every named function, with the best evidence any list has for it."""
    found = list(entries())
    functions = {name for name, _, _, is_function, _, _ in found if is_function}
    best = {}
    for name, _, _, _, level, why in found:
        if name in functions:
            old = best.get(name)
            if not old or (LEVELS.index(level), why == NOTHING) < (LEVELS.index(old[0]), old[1] == NOTHING):
                best[name] = level, why
    missing = {name for name, (_, why) in best.items() if why == NOTHING}
    for name, line in library_sources().items():
        if name in missing:
            best[name] = judge([line], "")
    out = {}
    for name, elf, address, _, _, _ in found:
        if name in functions:
            out.setdefault((name, elf, address), Name(name, GAMES[elf], f"0x{address:08X}", *best[name]))
    return sorted(out.values())


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", nargs="?")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args()
    names = evidence()
    if args.name:
        hits = [n for n in names if args.name.lower() in n.name.lower()]
        if not hits:
            sys.exit(f"names: no named function has {args.name} in its name")
        for n in [n for n in hits if n.name == args.name] or hits:
            print(f"{n.game} {n.address}  {n.name}: {n.level}: {n.why}")
        return
    silent = {n.name for n in names if n.why == NOTHING}
    old = {line for line in OLD.read_text().splitlines() if line and not line.startswith("#")} if OLD.exists() else silent
    new = sorted(silent - old)
    if new:
        print("\n".join(f"{n.game} {n.address}  {n.name}" for n in names if n.name in new))
        sys.exit("names: these names do not say how sure they are. In the symbol list, put a `// src:` line above the name, or\n"
                 "`guess` beside it; the top of tools/names.py shows how")
    if args.check:
        print(f"names: fine ({len(silent):,} older names still say nothing)")
        return
    if args.write:
        out = ROOT / "build" / "name_evidence.tsv"
        out.parent.mkdir(exist_ok=True)
        with out.open("w", newline="") as f:
            csv.writer(f, delimiter="\t", lineterminator="\n").writerows([Name._fields, *names])
        OLD.write_text("# Names of functions whose evidence nobody recorded. tools/names.py --write takes names off this list; "
                       "do not add any.\n" + "".join(f"{n}\n" for n in sorted(silent)))
        print(f"{out.relative_to(ROOT)}: {len(names):,} names")
    count = collections.Counter((n.game, n.level) for n in names)
    print(f"{'':12}" + "".join(f"{level:>12}" for level in LEVELS))
    for game in GAMES.values():
        print(f"{game:12}" + "".join(f"{count[game, level]:12,}" for level in LEVELS))
    print(f"{len(silent):,} of the weak guesses say nothing at all")


if __name__ == "__main__":
    main()
