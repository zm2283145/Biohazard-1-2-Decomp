#!/usr/bin/env python3
"""Draw the map of both games: pick a game, a program, a category, a part, and see every function in it.

    python -I tools/map.py              # writes build/map.html; open it in a browser

The parts of the game code come from config/<ELF>/game.parts.tsv; everything else is grouped by the folder its C is in.
Run configure.py first: the functions come from its output.
"""
import argparse
import bisect
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402
import functions as function_list  # noqa: E402
import readable  # noqa: E402
import where  # noqa: E402

ROOT = where.ROOT
GAMES = {"f1": ("File 1", "Biohazard Outbreak"), "f2": ("File 2", "Biohazard Outbreak File 2")}
NOT_YET = "not_decompiled_yet"


def parts(elf):
    """[(first address, category, part, what it is)] of the game code, in the game's order."""
    table = ROOT / "config" / elf / "game.parts.tsv"
    out = []
    for n, line in enumerate(table.read_text().splitlines(), 1):
        if line.startswith("#"):
            continue
        first, folder, name, title = line.split("\t")
        if not folders.about(folders.part_folder(folder)):
            sys.exit(f"{table.relative_to(ROOT)}:{n}: tools/folders.py has no folder {folders.part_folder(folder)}")
        out.append((int(first, 16), folder, name, title))
    return out


def home(program, addr, place, table, starts):
    """(category, part, what the part is) of a function. place: its C file, or ""."""
    if program == "game":
        _, folder, name, title = table[bisect.bisect_right(starts, addr) - 1]
        return (folder, "other", "Everything else") if name == "-" else (folder, name, title)
    if not place:
        return NOT_YET, "all", "Functions that are still only machine code"
    if csource.is_library(place):
        library = place.split("/")[1:3 if place.count("/") > 2 else 2]
        return folders.LIBRARIES.name, "/".join(library), folders.about("/".join([folders.LIBRARIES.name, *library]))
    return folders.subject(place), folders.without_game(place.rsplit("/", 1)[1]).rsplit(".", 1)[0], ""


def survey(game, files):
    """The programs of a game. A function is [address, name, number of its file, line]; file -1 when it has no C."""
    elf, out = where.GAMES[game], []
    table = parts(elf)
    starts = [p[0] for p in table]
    for target, program in folders.PROGRAMS.items():
        listing = ROOT / "asm" / elf / target
        if not where.functions(listing):                     # File 1 has no installer program
            continue
        places, found = where.definitions(elf, target), {}
        for addr, name in where.functions(listing):
            path, _, line = places.get(name, "").partition(":")
            category, part, title = home(target, addr, path, table, starts)
            entry = found.setdefault(category, {}).setdefault(part, {"title": title, "funcs": []})
            entry["funcs"].append([f"{addr:08X}", name, files.setdefault(path, len(files)) if path else -1, int(line or 0)])
        order = [*folders.ABOUT, "libraries", NOT_YET]
        about = {NOT_YET: "Functions that are still only machine code",
                 "libraries": "Other companies' code the game was built with. You can ignore it to work on the game"}
        out.append({"id": program, "about": f"Built into {folders.ON_DISC[target]}", "categories": [
            {"id": c, "about": about.get(c) or folders.about(c if "/" in c or target != "game" else folders.part_folder(c)),
             "parts": [{"id": p, **entry} for p, entry in sorted(found[c].items(), key=lambda e: (e[0] == "other", e[0]))]}
            for c in sorted(found, key=lambda c: (order.index(c) if c in order else len(order), c))]})
    return out


def add_readers_view(data, files):
    """Give every function two more fields: 1 when a person can read it, 0 when not, -1 for library code (tools/readable.py);
    and the addresses of the functions it calls, from config/<ELF>/functions.tsv."""
    judged = {(f.file.path, f.name): int(not why) for f, why in readable.results(csource.project_files())}
    for game, entry in data.items():
        rows = function_list.rows(game) if function_list.table(where.GAMES[game]).exists() else []
        calls = {(r.program, r.address): r.calls.split() for r in rows}
        targets = {program: target for target, program in folders.PROGRAMS.items()}
        for program in entry["programs"]:
            for category in program["categories"]:
                for part in category["parts"]:
                    for f in part["funcs"]:
                        path = files[f[2]] if f[2] >= 0 else ""
                        f += [judged.get((path, f[1]), -1), calls.get((targets[program["id"]], f[0]), [])]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repo", default="https://github.com/HAB3X/Biohazard-1-2-Decomp/blob/main/")
    args = ap.parse_args()
    files = {}
    data = {game: {"name": name, "title": title, "programs": survey(game, files)} for game, (name, title) in GAMES.items()}
    add_readers_view(data, list(files))
    payload = json.dumps({"games": data, "files": list(files), "repo": args.repo}, separators=(",", ":"))
    page = (ROOT / "tools" / "map.template.html").read_text()
    out = ROOT / "build" / "map.html"
    out.parent.mkdir(exist_ok=True)
    out.write_text(page.replace("/*DATA*/null", payload.replace("</", "<\\/")))
    print(f"{out.relative_to(ROOT)}: {sum(len(p['funcs']) for g in data.values() for q in g['programs'] for c in q['categories'] for p in c['parts']):,} functions")


if __name__ == "__main__":
    main()
