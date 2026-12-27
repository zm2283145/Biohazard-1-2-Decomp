#!/usr/bin/env python3
"""List the original games' own bugs that the source marks, so that the PC port and players can find them in one place.

    python3 -I tools/bugs.py            # lists them
    python3 -I tools/bugs.py --write    # makes docs/ORIGINAL_BUGS.md again
    python3 -I tools/bugs.py --check    # changes nothing; fails when docs/ORIGINAL_BUGS.md is out of date

A bug is marked in the C with a comment that has `@bug:` in it (`/* @bug: what goes wrong. */` or `//! @bug ...`), in the
function or just above it. A VU1 program (.vu) has it in the comment at its top. The source keeps the bug, since the
build has to give the original's bytes. It needs no disc.
"""
import argparse
import collections
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
PAGE = ROOT / "docs" / "ORIGINAL_BUGS.md"
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
BUG = re.compile(r"@bug\b:?\s*(.*)", re.S)
GAME = {folders.BOTH: "both", folders.ONLY["SLPM_654.28"]: "File 1", folders.ONLY["SLPM_656.92"]: "File 2"}

# An old-style (K&R) definition, `void f(kind) u8 kind; {`: csource.HEAD with parameter declarations between the ) and
# the {. Only this page looks for them; the other tools' counts stay as csource.HEAD gives them.
OLD_STYLE = re.compile(csource.HEAD.pattern.replace(r"\)\s*\{", r"\)(?:\s*[A-Za-z_][^;{}()]*;)+\s*\{"), re.M)
assert OLD_STYLE.pattern != csource.HEAD.pattern

PROGRAM = re.compile(r"^\.program (\w+)", re.M)

Bug = collections.namedtuple("Bug", "path line function games says")


def functions_of(cfile):
    """cfile's functions, the old-style definitions included, in file order."""
    out = list(cfile.functions)
    for m in OLD_STYLE.finditer(cfile.code):
        if m["name"] in csource.NOT_FUNCTIONS or all(csource.inside(s, m.start()) for s in cfile.with_drafts):
            continue
        end = cfile.code.find("\n}", m.end())
        if end >= 0:
            out.append(csource.Function(cfile, m, end))
    return sorted(out, key=lambda f: f.start)


def words(bug):
    """A marked comment's text from @bug on, on one line."""
    return re.sub(r"\s*\n[ \t]*\*?[ \t]*", " ", bug[1]).removesuffix("*/").strip(" *")


def in_programs():
    """[Bug] in the VU1 programs."""
    out = []
    for file in sorted((ROOT / "src").rglob("*.vu")):
        path, text = file.relative_to(ROOT).as_posix(), file.read_text()
        for m in COMMENT.finditer(text):
            if bug := BUG.search(m[0]):
                out.append(Bug(path, text.count("\n", 0, m.start() + bug.start()) + 1, PROGRAM.search(text)[1],
                               GAME.get(folders.owner(path), "both"), words(bug)))
    return out


def found():
    """[Bug] in the games' own source, in path and line order."""
    out = in_programs()
    for path, text in sorted(csource.project_files().items()):
        if not path.endswith(".c") or csource.is_library(path) or "@bug" not in text:
            continue
        functions = functions_of(csource.parse(path, text))
        for m in COMMENT.finditer(text):
            bug = BUG.search(m[0])
            if not bug:
                continue
            around = [f for f in functions if f.start <= m.start() < f.end] or \
                     [f for f in functions if f.start >= m.end()][:1]
            name = around[0].name if around else "(outside any function)"
            out.append(Bug(path, text.count("\n", 0, m.start() + bug.start()) + 1, name,
                           GAME.get(folders.owner(path), "both"), words(bug)))
    return sorted(out, key=lambda b: (b.path, b.line))


def page(bugs):
    lines = ["# Bugs in the original games", "",
             "The C keeps these bugs, because it has to rebuild the original games byte for byte. Each is marked in the code "
             "with an `@bug:` comment, and this page lists them all. `python3 -I tools/bugs.py --write` makes it again; "
             "please don't edit it by hand.", "",
             f"{len(bugs):,} bugs are marked so far.", "",
             "| Where | Function | Game | What goes wrong |", "|---|---|---|---|"]
    for b in bugs:
        lines.append(f"| [`{b.path.removeprefix('src/')}:{b.line}`](../{b.path}#L{b.line}) | `{b.function}` | {b.games} "
                     f"| {b.says.replace('|', chr(92) + '|')} |")
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    what = ap.add_mutually_exclusive_group()
    what.add_argument("--write", action="store_true")
    what.add_argument("--check", action="store_true")
    args = ap.parse_args()
    bugs = found()
    if args.write:
        PAGE.write_text(page(bugs))
        print(f"bugs: {len(bugs):,} in {PAGE.relative_to(ROOT)}")
    elif args.check:
        if not PAGE.exists() or PAGE.read_text() != page(bugs):
            sys.exit(f"bugs: {PAGE.relative_to(ROOT)} is out of date: run tools/bugs.py --write")
        print("bugs: fine")
    else:
        for b in bugs:
            print(f"{b.path}:{b.line}: {b.function}: {b.says}")
        print(f"{len(bugs):,} bugs marked")


if __name__ == "__main__":
    main()
