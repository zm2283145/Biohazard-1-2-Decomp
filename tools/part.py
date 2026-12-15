#!/usr/bin/env python3
"""What is left to do in one part of the game before nobody has to go over it again.

    python3 -I tools/part.py game/enemies/licker    # a folder of src/ or libraries/, with the ones inside it
    python3 -I tools/part.py moth_f1.c                 # or one file
    python3 -I tools/part.py game/enemies/licker -v # and each place

The numbers on the left are the lines of the list in docs/CHECKS.md. A script can judge some of them; it names the others,
which need a person who reads the code. It needs no disc.
"""
import argparse
import collections
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import names  # noqa: E402
import problems  # noqa: E402
import readable  # noqa: E402
import skipped  # noqa: E402
import todo  # noqa: E402

READER = {                                                   # what no script can judge
    1: "tools/build.py says 19 of 19, and no finished function is lost",
    2: "each name is true: the code and its callers show it",
    3: "each sentence is true, and says why",
    5: "each unknown is listed, with what was tried",
    6: "plain C that a person would write",
    7: "each compiler trick has had an honest try without it",
    8: "decimal for times, distances, health and indexes; named constants for states, flags, items, enemies and rooms",
    10: "original bugs are marked, and in the list of them",
    12: "the opening comment says how it works and where to start",
    13: "the same thing is done the same way as in other files",
    17: "File 1's and File 2's versions carry the same names and comments",
    18: "every review proposal is taken, or refused with a reason",
    19: "it has a guide page",
    21: "each old name is in the list of old and new names",
    22: "somebody who did not write it has read every function",
    23: "its writer and its reader have signed it off",
}
Item = collections.namedtuple("Item", "line what path at text")


def inside(path, part):
    """Whether a file is in the part: the end of a file's path, or a folder, with or without src/ in front."""
    if part.endswith((".c", ".h")):
        return ("/" + path).endswith("/" + part)
    return path.startswith((f"{part}/", f"src/{part}/"))


def left(files, part):
    """[Item] that a script can see is not right yet in the files of a part."""
    out = []
    for f in problems.find(files):
        if inside(f.path, part):
            problem = problems.PROBLEMS[f.problem]
            out.append(Item(problem.line, problem.what, f.path, f.line, f.text))
    weak = {n.name: n.why for n in names.evidence() if n.level == names.WEAK}
    for file in readable.own_files({p: t for p, t in files.items() if inside(p, part)}):
        out += [Item(2, "name that is only a weak guess", file.path, f.line, f"{f.name}: {weak[f.name]}")
                for f in file.functions if f.name in weak]
    for path, lines in skipped.unused(files).items():
        if inside(path, part) and skipped.marked(path, files[path], lines) != files[path]:
            what = "shared function that one game skips, without a line that says so (tools/skipped.py --mark)"
            out += [Item(15, what, path, 1, name) for name, _ in lines]
    return sorted(out, key=lambda i: (i.line, i.what, i.path, i.at))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("part")
    ap.add_argument("-v", "--verbose", action="store_true", help="list each place")
    args = ap.parse_args()
    files, part = csource.project_files(), args.part.strip("/")
    mine = [p for p in files if inside(p, part)]
    if not mine:
        sys.exit(f"part: there is no folder or file called {part}")
    found = [(f, why) for f, why in readable.results(files) if inside(f.file.path, part)]
    unfinished = [f for f in todo.left(files) if f.file and inside(f.file, part)]
    good, count = readable.share(found)
    print(f"{part}: {len(mine)} files, {count} finished functions, {good} of them readable; "
          f"{len(unfinished)} unfinished, {sum(bool(f.draft) for f in unfinished)} of them with C to start from")
    items = left(files, part)
    print("\nNot right yet, as far as a script can see")
    for (line, what), n in sorted(collections.Counter((i.line, i.what) for i in items).items()):
        print(f"{line:4}  {n:5}  {what}")
        if args.verbose:
            places = [i for i in items if (i.line, i.what) == (line, what)]
            print("".join(f"               {i.path}:{i.at}: {i.text}\n" for i in places), end="")
    if unfinished:
        print(f"  20  {len(unfinished):5}  unfinished function, on the list in docs/UNFINISHED.md")
    if not items and not unfinished:
        print("      nothing")
    print("\nFor a reader")
    print("\n".join(f"{line:4}  {what}" for line, what in READER.items()))


if __name__ == "__main__":
    main()
