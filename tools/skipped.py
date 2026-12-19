#!/usr/bin/env python3
"""Say, above each shared function that one of the games does not use, that it does not.

    python3 -I tools/skipped.py            # lists them, and where that game's own version is
    python3 -I tools/skipped.py --mark     # writes the line above each, and takes away the ones that are out of date
    python3 -I tools/skipped.py --check    # changes nothing; fails when a line is missing or out of date

A file without _f1 or _f2 at the end of its name is built for both games, less the functions in config/<ELF>/<program>.shared_skip.txt. Without the line,
somebody changes the shared copy, sees nothing change in the other game, and cannot know why. Run --mark after changing a
skip list or moving files. Only comments change; the build has to show that no byte does. Library code is left as it
was. It needs no disc.
"""
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402
import game_lines  # noqa: E402
import todo  # noqa: E402
import where  # noqa: E402

# A skip note can be the function's only comment. game_lines then ends it with the game that uses this copy.
MARK = re.compile(r"/\* NOT USED BY FILE [12]: [^\n]*?(?:\n   File [12] only\.)? \*/\n")

SHOWN = 10


def unused(files):
    """{path: [(function, the line to put above it)]} of the shared functions a game has its own version of."""
    out = {}
    for game, elf in where.GAMES.items():
        source = todo.Source(game, files)
        for program in folders.PROGRAMS:
            for name in todo.skips(elf, program):
                shared, own = source.drafts[program].get(name), source.finished[program].get(name)
                if not shared or folders.owner(shared.file.path) != folders.BOTH or csource.is_library(shared.file.path):
                    continue
                place = f"its own is in {own.file.path.removeprefix('src/')}" if own else "its own is not finished yet"
                line = f"/* NOT USED BY {todo.GAMES[game].upper()}: {place}. */\n"
                out.setdefault(shared.file.path, []).append((shared.name, line))
    return out


def above(text, start):
    """Where the line goes: before the comment that belongs to the function at `start`, so that the comment stays next to it."""
    seen_comment = False
    while True:
        line = text.rfind("\n", 0, max(start - 1, 0)) + 1
        before = text[line:start]
        if re.match(r"//(?! cc:)|\s*#\s*if", before):
            start = line
        elif before.rstrip().endswith("*/") and not seen_comment:
            start, seen_comment = text.rfind("/*", 0, start), True
        else:
            return start


def marked(path, text, lines):
    """The file's text with the lines above its functions, and no others."""
    text = MARK.sub("", text)
    places = []
    rows = text.split("\n")
    for f in csource.parse(path, text).functions:
        for name, line in lines:
            if name != f.name:
                continue
            at = above(text, f.start)
            # Keep the skip note above the description, including when a compiler note separates it from the code.
            block = game_lines.comment_above(rows, text.count("\n", 0, f.start), name)
            if block:
                start = sum(len(row) + 1 for row in rows[:block[0]])
                at = min(at, start)
            if not block or game_lines.TRICK_NOTE.match(rows[block[0]].strip()):
                other = "f1" if line.startswith("/* NOT USED BY FILE 2:") else "f2"
                line = "\n".join(game_lines.ended([line.rstrip()], game_lines.SAYS[other,])) + "\n"
            places.append((at, line))
    for at, line in sorted(set(places), reverse=True):
        text = text[:at] + line + text[at:]
    return text


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    what = ap.add_mutually_exclusive_group()
    what.add_argument("--mark", action="store_true")
    what.add_argument("--check", action="store_true")
    args = ap.parse_args()
    files = csource.project_files()
    lines = unused(files)
    count = sum(map(len, lines.values()))
    if not args.mark and not args.check:
        for path, found in sorted(lines.items()):
            for name, line in found:
                print(f"{path}: {name}: {line[3:-4]}")
        print(f"{count} shared functions are not used by one of the games")
        return
    old = []
    for path in files:
        if path not in lines and not MARK.search(files[path]):
            continue
        whole = (csource.ROOT / path).read_text(encoding="utf-8", errors="surrogateescape")
        new = marked(path, whole, lines.get(path, []))
        if new != whole:
            old.append(path)
            if args.mark:
                (csource.ROOT / path).write_text(new, encoding="utf-8", errors="surrogateescape")
    if args.check and old:
        sys.exit(f"skipped: {len(old)} files are out of date, run tools/skipped.py --mark:\n" + "\n".join(old[:SHOWN]))
    written = f"; {len(old)} files written" if args.mark else ""
    print(f"skipped: {count} shared functions say which game does not use them{written}")


if __name__ == "__main__":
    main()
