#!/usr/bin/env python3
"""How much of the games' own finished code can a person read? The readable score, which goes beside the finished count.

    python3 -I tools/readable.py                  # the score, and what stops the rest
    python3 -I tools/readable.py --by-folder      # the same for each folder
    python3 -I tools/readable.py --file moth_f1.c    # the functions of one file that do not pass, and why
    python3 -I tools/readable.py --games          # for each game: its finished functions, and how many are readable
    python3 -I tools/readable.py --csv OUT.csv    # every function

A finished function counts as readable when it passes all the tests in TESTS below. Library code and drafts are left out,
and a function both games share counts once (with --games, once for each game). It needs no disc. What the score can and
cannot tell: docs/CHECKS.md.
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
import problems  # noqa: E402

TESTS = {                                                    # what stops a function: whether it does
    "no name, only an address": lambda f: csource.ADDRESS_NAME.fullmatch(f.name),
    "a name over 40 letters, or a _candidate": lambda f: problems.poor_name(f.name),
    "raw offsets": lambda f: problems.RAW_OFFSET.search(f.code),
    "unnamed fields (unk54)": lambda f: problems.UNNAMED_FIELD.search(f.code),
    "data known only by address (D_0071A030)": lambda f: problems.ADDRESS_DATA.search(f.code),
    "calls known only by address (func_005CB470)": lambda f: problems.ADDRESS_CALL.search(f.code),
    "assembly in the C": lambda f: needless_assembly(f),
    "no comment saying what it does": lambda f: not f.description,
}


# what the compiler cannot write: the VU0's and the other coprocessors' instructions, and the assembler's own directives
COPROCESSOR = re.compile(r"(?:v[a-z]\w*|q?mfc[02]|q?mtc[02]|[ls]qc2|cfc2|ctc2|sync\w*|ei|di|\.\w+)(?:\.\w+)?")
ASM_BLOCK = re.compile(r"\b(?:asm|__asm__)\b\s*(?:volatile\s*)?(?:\{|\()")


def needless_assembly(f):
    """Whether a function is assembly, or has assembly that is not only coprocessor instructions with a `match:` note
    saying why: whole-assembly functions never pass, since a person cannot read them as C."""
    if re.search(r"\b(?:asm|__asm__)\b", f.returns):
        return True
    blocks = list(ASM_BLOCK.finditer(f.code))
    if not blocks:
        return False
    before = max([g.end for g in f.file.functions if g.end < f.start], default=0)
    if "match:" not in f.file.text[before:f.body + len(f.code)]:
        return True
    for m in blocks:
        start = f.body + m.end()
        end = f.file.text.find("}" if m[0].endswith("{") else ")", start)
        inside = f.file.text[start:end]
        for line in re.split(r"[\n;]|\\n", inside):
            word = re.sub(r"^\s*\w+:\s*", "", line).replace('"', " ").split()
            if word and not COPROCESSOR.fullmatch(word[0]):
                return True
    return False


def own_files(files):
    """The games' own C files among csource.project_files()."""
    return [csource.parse(p, t) for p, t in files.items() if p.endswith(".c") and not csource.is_library(p)]


def results(files):
    """[(function, [what stops it])] of every finished function of the games' own code."""
    return [(f, [why for why, stops in TESTS.items() if stops(f)])
            for file in own_files(files) for f in file.functions if not f.draft]


def by_game(files):
    """{game: (readable functions, finished functions)} of each game's own code, as each game builds it."""
    out = {}
    for game in csource.GAMES:
        mine = [csource.parse(p, t, game) for p, t in files.items()
                if p.endswith(".c") and not csource.is_library(p) and folders.owner(p) in (game, folders.BOTH)]
        out[game] = share([(f, [why for why, stops in TESTS.items() if stops(f)]) for file in mine for f in file.functions
                           if not f.draft])
    return out


def share(found):
    """(readable functions, functions) of a list from results()."""
    return sum(not why for _, why in found), len(found)


def sentence(found):
    good, count = share(found)
    return f"{good:,} of the games' own {count:,} finished functions are readable ({good / count:.1%})"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--by-folder", action="store_true")
    ap.add_argument("--file", help="a file's path, or the end of it")
    ap.add_argument("--games", action="store_true")
    ap.add_argument("--csv", type=Path)
    args = ap.parse_args()
    if args.games:
        for game, (good, count) in by_game(csource.project_files()).items():
            print(f"{game}: {count:,} finished functions of the game's own code, {good:,} readable ({good / count:.1%})")
        return
    found = results(csource.project_files())
    if args.file:
        found = [(f, why) for f, why in found if ("/" + f.file.path).endswith("/" + args.file)]
        if not found:
            sys.exit(f"no finished function of the games' own code in a file called {args.file}")
        for f, why in found:
            if why:
                print(f"{f.file.path}:{f.line}: {f.name}: {'; '.join(why)}")
    print(sentence(found))
    if args.file:
        return
    stopped = collections.Counter(w for _, why in found for w in why)
    alone = collections.Counter(why[0] for _, why in found if len(why) == 1)
    print(f"\n{'What stops the rest':46}{'functions':>10}{'nothing else does':>19}")
    for why in TESTS:
        print(f"{why:46}{stopped[why]:10,}{alone[why]:19,}")
    if args.by_folder:
        by_folder = collections.defaultdict(list)
        for f, why in found:
            by_folder[f.file.path.rsplit("/", 1)[0].removeprefix("src/")].append((f, why))
        print(f"\n{'Folder':62}{'readable':>9}{'finished':>9}")
        for name, part in sorted(by_folder.items()):
            good, count = share(part)
            print(f"{name:62}{good:9,}{count:9,}{good / count:7.0%}")
    if args.csv:
        with args.csv.open("w", newline="") as out:
            csv.writer(out).writerows([["file", "line", "function", "readable", "what stops it"],
                                       *([f.file.path, f.line, f.name, "no" if why else "yes", "; ".join(why)]
                                         for f, why in found)])


if __name__ == "__main__":
    main()
