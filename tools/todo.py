#!/usr/bin/env python3
"""What is left to do: every unfinished function, by game and subject.

    python3 -I tools/todo.py                          # how much is left, by subject
    python3 -I tools/todo.py enemies                  # the functions of one subject, shortest first
    python3 -I tools/todo.py moth --game f1 --drafts  # words in a name, a file or a hint; only the ones with C to start from
    python3 -I tools/todo.py --write                  # makes the pages again: docs/UNFINISHED.md and docs/unfinished/

It needs no disc: it reads config/<ELF>/functions.tsv (tools/functions.py) and the C in src/, so a function leaves the list
as soon as its C is finished.
"""
import argparse
import bisect
import collections
import csv
import functools
import re
import signal
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402
import functions  # noqa: E402
import map as gamemap  # noqa: E402
import readable  # noqa: E402
import where  # noqa: E402

ROOT = where.ROOT
PAGES = ROOT / "docs" / "unfinished"
INDEX = ROOT / "docs" / "UNFINISHED.md"
GAMES = {"f1": "File 1", "f2": "File 2"}
LIBRARY_END = 0x189000                                       # the main program is Sony's and CRI's code up to here
LIBRARY_PROGRAMS = ("nethttp", "netdnas", "insdnas")         # nearly all of these three is
LIBRARY = "libraries"
TOPICS = ("game", "engine", "menus", "online", "offline_mode")      # the order of the lists
NAMED = 3                                                    # callers and calls named in a hint
SHORT = 40                                                   # instructions: a good first function

# where a program's code is when no neighbour's file says: its folder of src/
PROGRAM_SUBJECT = {"main": "engine", "netwk": "online/lobby", "demo": "menus/title_screen", "single": "offline_mode",
                   "submain": "engine", "netaq": "online/game_session"}

Left = collections.namedtuple("Left", "game program address size name subject file draft hint library")


class Source:
    """The C of one game: its finished functions and its drafts."""

    def __init__(self, game, files):
        self.finished, self.drafts = collections.defaultdict(dict), collections.defaultdict(dict)     # program: {name: Function}
        elf = where.GAMES[game]
        owners = {folders.ONLY[elf], folders.BOTH}
        for path, text in files.items():
            if path.startswith("include/") or not path.endswith(".c"):
                continue
            whose = folders.owner(path)
            if whose not in owners:
                continue
            target = folders.program_of(path)
            skipped = skips(elf, target) if whose == folders.BOTH else {}
            f = csource.parse(path, text, game)
            # the name of the function in the game, where the C gives it another
            real = dict(re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+(\w+)[ \t]*$", f.code))
            for fn in f.functions:
                name = real.get(fn.name, fn.name)
                side = self.drafts if fn.draft or name in skipped else self.finished
                side[target].setdefault(name, fn)


@functools.cache
def skips(elf, target):
    """{function: why} of the shared functions a game has its own version of."""
    path = ROOT / "config" / elf / f"{target}.shared_skip.txt"
    lines = [line.partition("#") for line in path.read_text().splitlines()] if path.exists() else []
    return {name.strip(): why.strip() for name, _, why in lines if name.strip()}


def first_sentence(words):
    return re.split(r"(?<=[a-z0-9)\]])\.(?:\s|$)", words)[0].strip()


def hint(name, near, draft, twin):
    """What a function seems to do, from the best there is: its draft's comment, the other game's version, its name, the
    functions around it."""
    if draft and draft.description:
        return first_sentence(draft.description)
    if twin and twin.description:
        return f"As in the other game: {first_sentence(twin.description)}"
    if not csource.ADDRESS_NAME.fullmatch(name):
        return f"Its name says: {name.removesuffix('_candidate').replace('_', ' ')}"
    said = [f"{verb} {', '.join(names[:NAMED])}" for verb, names in zip(("Called by", "Calls"), near) if names]
    return ". ".join(said) or "Nothing known yet"


def left(files):
    """[Left] of both games."""
    source = {game: Source(game, files) for game in GAMES}
    out = []
    for game, elf in where.GAMES.items():
        other = source["f2" if game == "f1" else "f1"]
        parts = gamemap.parts(elf)
        starts = [p[0] for p in parts]
        after, rows = {}, functions.rows(game)
        near = functions.neighbours(rows)
        for row in rows:
            program, name, address = row.program, row.name, int(row.address, 16)
            if name in source[game].finished[program]:
                after[program] = name
                continue
            if row.kind != "left":                          # built from C, never C, or padding
                continue
            draft = source[game].drafts[program].get(name)
            before = source[game].finished[program].get(after.get(program))
            file = draft.file.path if draft else before.file.path if before else ""
            library = csource.is_library(file) if file else \
                program in LIBRARY_PROGRAMS or program == "main" and address < LIBRARY_END
            if library:
                subject = f"{LIBRARY}/{folders.PROGRAMS[program]}"
            elif file:
                subject = folders.subject(file)
            elif program == "game":
                subject = folders.part_folder(parts[bisect.bisect_right(starts, address) - 1][1])
            else:
                subject = PROGRAM_SUBJECT[program]
                if (folders.SRC / subject / "not_sorted_yet").is_dir():
                    subject += "/not_sorted_yet"
            out.append(Left(game, program, address, int(row.instructions), name, subject, file, draft,
                            hint(name, near[program, row.address], draft, other.finished[program].get(name)), library))
    return out


def link(path, line, words):
    return f"[{words}](../../{path}#L{line})"


def start(f):
    """What the C is that somebody can start from."""
    return "draft" if f.draft.draft else "the other game's C"


def cell(words, longest=200):
    if len(words) > longest:
        words = words[:words.rfind(" ", 0, longest)] + " ..."
    return words.replace("|", "\\|").replace("<", "&lt;").replace("*", "\\*").replace("_", "\\_")


def heading(subject):
    top, *rest = map(folders.spoken, subject.split("/"))
    return ": ".join([top.capitalize(), *([", ".join(rest)] if rest else [])])


def anchor(subject):
    return re.sub(r"[^\w -]", "", heading(subject).lower()).replace(" ", "-")


def by_subject(functions):
    out = collections.defaultdict(list)
    for f in functions:
        out[f.subject].append(f)
    order = {top: n for n, top in enumerate(TOPICS)}
    return sorted(out.items(), key=lambda e: (e[1][0].library, order.get(e[0].split("/")[0], len(order)), e[0]))


def game_page(game, functions):
    mine = [f for f in functions if f.game == game]
    out = [f"# {GAMES[game]}: functions that are left", "",
           f"{len(mine):,} functions, shortest first in each subject. [How to take one](../DECOMPILING.md). "
           f"[Both games' subjects](../UNFINISHED.md).", "",
           "**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the",
           "game's bytes yet.",
           "*The other game's C* is finished there, but differs here.", ""]
    for subject, part in by_subject(mine):
        about = folders.about(subject)
        out += [f"## {heading(subject)}", "", *([f"{about}.", ""] if about else []),
                "| Function | Address | Instructions | Goes in | What it seems to do |", "|---|---|---|---|---|"]
        for f in sorted(part, key=lambda f: (f.size, f.address)):
            own = f"[{f.file.rsplit('/', 1)[1]}](../../{f.file})" if f.file else "a new file"
            place = link(f.file, f.draft.line, start(f)) if f.draft else own
            out.append(f"| `{f.name}` | `{f.program}` {f.address:08X} | {f.size:,} | {place} | {cell(f.hint)} |")
        out.append("")
    out.append("Made by `tools/todo.py`.")
    return "\n".join(out) + "\n"


def index_page(functions, files):
    found = readable.results(files)
    good, finished = collections.Counter(), collections.Counter()
    for f, why in found:
        subject = folders.subject(f.file.path)
        finished[subject] += 1
        good[subject] += not why
    left_in = collections.Counter((f.subject, f.game) for f in functions)
    drafts = collections.Counter(f.subject for f in functions if f.draft)
    libraries = sum(f.library for f in functions)
    out = ["# What is left to do", "",
           f"**{len(functions):,} functions are unfinished: {sum(f.game == 'f1' for f in functions):,} in File 1 and "
           f"{sum(f.game == 'f2' for f in functions):,} in File 2.** {sum(drafts.values()):,} of them have C to start "
           "from: a draft, or the other game's version. A function both games use counts once for each.", "",
           "**The game's own code is open to everyone.** Pick anything below, open an issue that names it so that nobody does it",
           "twice, and follow [Decompiling a function](DECOMPILING.md).", "",
           f"- **New to this?** Take a function of {SHORT} instructions or fewer whose neighbours are done.",
           "- **Stuck for a start?** Take one with a draft. It is often only a few instructions off.",
           "- **Rather read than match?** Finished code needs people too: the *readable* column says how much of it a person",
           "  can follow ([what it measures](CHECKS.md#the-readable-score)).", "",
           "| Subject | Left in File 1 | Left in File 2 | With C to start from | Finished C | Readable |",
           "|---|---|---|---|---|---|"]
    for subject, part in by_subject(functions):
        if part[0].library:
            continue
        cells = [f"[{left_in[subject, g]:,}](unfinished/{page(g).name}#{anchor(subject)})" if left_in[subject, g] else "0"
                 for g in GAMES]
        share = f"{good[subject] / finished[subject]:.0%}" if finished[subject] else "n/a"
        out.append(f"| {heading(subject)} | {cells[0]} | {cells[1]} | {drafts[subject]:,} | {finished[subject]:,} | "
                   f"{share} |")
    out += ["", f"Another {libraries:,} are in library code by Sony, CRI and others, at the end of each game's page: "
            f"[File 1](unfinished/{page('f1').name}), [File 2](unfinished/{page('f2').name}). They matter less. Nobody needs them",
            "to understand the game.", "",
            "A shared function that both games build counts once under *Finished C*.", "",
            f"Over the whole game: {readable.sentence(found)}.", "",
            "To search this list on your own computer, without a disc: `python3 -I tools/todo.py enemies`.", "",
            "Made by `tools/todo.py`."]
    return "\n".join(out) + "\n"


def page(game):
    return PAGES / f"{GAMES[game].lower().replace(' ', '')}.md"


def write_pages():
    files = csource.project_files()
    functions = left(files)
    PAGES.mkdir(exist_ok=True)
    INDEX.write_text(index_page(functions, files))
    for game in GAMES:
        page(game).write_text(game_page(game, functions))
    print(f"todo: {len(functions):,} unfinished functions in {INDEX.relative_to(ROOT)} and {PAGES.relative_to(ROOT)}/")


def main():
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)               # quiet when the list is cut short by head or less
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("what", nargs="?", help="a subject, or words in a name, a file or a hint")
    ap.add_argument("--game", choices=GAMES)
    ap.add_argument("--drafts", action="store_true", help="only functions that have C to start from")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    if args.write:
        write_pages()
        return
    found = [f for f in left(csource.project_files()) if args.game in (None, f.game) and (f.draft or not args.drafts)]
    if not args.what:
        for subject, part in by_subject(found):
            count = collections.Counter(f.game for f in part)
            print(f"{heading(subject):44}" + "".join(f"{GAMES[g]}: {count[g]:5,}   " for g in GAMES) +
                  f"with a start: {sum(bool(f.draft) for f in part):4,}")
        print(f"{len(found):,} unfinished functions")
        return
    word = args.what.lower()
    hits = [f for f in found if f.subject.endswith("/" + word)] or \
        [f for f in found if word in f"{f.name} {f.file} {f.hint}".lower()]
    for f in sorted(hits, key=lambda f: (f.game, f.size, f.address)):
        place = f"{f.draft.file.path}:{f.draft.line} ({start(f)})" if f.draft else f.file or "no file yet"
        print(f"{f.game}.{f.program} {f.address:08X} {f.size:5} instructions  {f.name}\n    {place}\n    {f.hint}")
    print(f"{len(hits):,} functions")


if __name__ == "__main__":
    main()
