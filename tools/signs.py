#!/usr/bin/env python3
"""Put a sign in every folder and file of src/ and libraries/: which game it is for, what it is, and what is in it.

    python -I tools/signs.py            # rewrites the README.md of every folder and the first line of every C file
    python -I tools/signs.py --check    # changes nothing; lists the signs that are out of date

Run it after moving, adding or renaming files. What the folders are comes from tools/folders.py and, for the parts of the
game, config/<ELF>/game.parts.tsv. Don't edit the README files by hand, except src/README.md and libraries/README.md.
"""
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402
import where  # noqa: E402

TOPS = (folders.SRC, folders.LIBRARIES)
CC = re.compile(r"\s*// cc:[^\n]*\n")                        # picks the compiler; has to stay the first line
SIGN = re.compile(r"/\* (?:FILE [12] ONLY|BOTH GAMES|US AND PAL ONLY) \| [^\n]* \*/\n")
SIGN_PROSE = {folders.REGIONAL: "US and PAL only"}
NAMED = 5                                                    # functions named in a library file's row


def part_titles():
    """{folder below src/: what it is} for the parts of the game code; File 1's words win."""
    out = {}
    for elf in folders.ONLY:
        for line in (where.ROOT / "config" / elf / "game.parts.tsv").read_text().splitlines():
            if not line.startswith("#"):
                _, folder, name, title = line.split("\t")
                if name != "-":
                    out.setdefault(folders.part_folder(folder, name), title)
    return out


def says(text, at, name=None):
    """The first sentence of the comment that ends right above the function at `at`.
    One-line `//` notes (such as `// src:` evidence) may sit between the comment and the function."""
    above = text[:at].rstrip()
    while above.rsplit("\n", 1)[-1].lstrip().startswith("//"):
        above = above[:above.rfind("\n") + 1].rstrip()
    # Some functions have their own prototype between the description and the definition.
    if name and above.endswith(");"):
        before, _, prototype = above.rpartition("\n")
        if re.fullmatch(rf"[\w \t*]+\b{re.escape(name)}\s*\([^;{{}}]*\);", prototype):
            above = before.rstrip()
    start = above.rfind("/*")
    if not above.endswith("*/") or start < 0 or SIGN.match(above[start:] + "\n"):
        return ""
    words = csource.without_labels(re.sub(r"\s*\n\s*\*?\s*", " ", above[start + 2:-2]).strip(" *"), name)
    words = re.split(r"(?<=[a-z0-9)\]])\.\s", words + " ")[0].strip().rstrip(".")
    if len(words) > 160:
        words = words[:words.rfind(" ", 0, 160)] + " ..."
    return words.replace("|", "\\|").replace("<", "&lt;").replace("*", "\\*")


def functions(path):
    """([(name, what it does)], [drafts that don't match the game yet]) of a C file, in its order."""
    text = path.read_text(errors="replace")
    seen, drafts = {}, {}
    for out, code in ((seen, where.DRAFT.sub("", text)), (drafts, "\n".join(m[0] for m in where.DRAFT.finditer(text)))):
        for m in where.DEFINITION.finditer(code):
            what = says(code, m.start(), m[1])
            if m[1] not in ("if", "while", "for", "switch") and not what.startswith("match:"):    # a helper for the compiler
                out.setdefault(m[1], what)
    return list(seen.items()), [n for n in drafts if n not in seen]


def link(here, there, words):
    """A link from the page of folder `here` to a file or folder of the project."""
    return f"[{words}]({os.path.relpath(there, here)})"


def below(path):
    """A path below src/, or with libraries/ in front: what folders.about() and the page titles use."""
    return path.relative_to(folders.SRC if path.is_relative_to(folders.SRC) else folders.ROOT).as_posix()


def natural(path):
    """Sorts zombie.c, zombie_f1.c, zombie_f2.c, zombie_2.c: by name, then by game."""
    name = folders.without_game(path.name).rsplit(".", 1)[0]
    return [int(x) if x.isdigit() else x for x in re.split(r"(\d+)", name)], folders.owner(path)


def readme(here, titles, counts):
    top = next(t for t in TOPS if here.is_relative_to(t))
    name = below(here) if here != folders.LIBRARIES else ""
    about = lambda p: titles.get(below(p)) or folders.about(below(p))
    steps = [p for p in [*reversed(here.parents), here] if p.is_relative_to(top)][:-1]
    crumbs = [link(here, p, folders.spoken(p.name)) for p in steps] + [f"**{folders.spoken(here.name)}**"]
    out = [f"# {folders.spoken(here.name).capitalize()}", "",
           "**You are in:** " + " > ".join([link(here, top / "README.md", "start"), *crumbs]), ""]
    if about(here):
        out += [f"**This folder:** {about(here)}.", ""]
    programs = sorted({folders.program_of(p) for p in here.rglob("*.c")}, key=list(folders.PROGRAMS).index)
    if programs:
        whose = {folders.built_for(p) for p in here.rglob("*.c")}
        ends = f"Only {folders.SIGNS[min(whose)].split(' ONLY')[0].capitalize()} has it, so these files are for that game " \
               "alone, with or without an ending." if all(len(folders.games_with(p)) == 1 for p in programs) else \
               "A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games."
        out += [f"Built into {', '.join(folders.ON_DISC[p] for p in programs)}. {ends}", ""]
    if also := folders.SEE_ALSO.get(name):
        out += ["See also:", "", *(f"- {link(here, folders.ROOT / path, path)}: {words}" for path, words in also), ""]
    inside = sorted(p for p in here.iterdir() if p.is_dir())
    if inside:
        out += ["## Folders here", "", "| Folder | What it is | Functions in C |", "|---|---|---|"]
        out += [f"| [{p.name}/]({p.name}) | {about(p)} | {counts[p]:,} |" for p in inside]
        out.append("")
    files = sorted(here.glob("*.c"), key=natural)
    if files and top == folders.LIBRARIES:
        out += ["## Files here", "", "| File | Game | Functions |", "|---|---|---|"]
        for p in files:
            names = [f"`{n}`" for n, _ in functions(p)[0]]
            more = f" and {len(names) - NAMED} more" if len(names) > NAMED else ""
            whose = folders.built_for(p)
            game = SIGN_PROSE.get(whose, folders.SIGNS[whose].capitalize())
            out.append(f"| [{p.name}]({p.name}) | {game} | {', '.join(names[:NAMED])}{more} |")
        out.append("")
    elif files:
        out += ["## Files here", ""]
        for p in files:
            whose = folders.built_for(p)
            what = titles.get(f"{name}/{folders.without_game(p.name).rsplit('.', 1)[0]}", "")
            said = ([] if whose == folders.BOTH else [f"**{folders.SIGNS[whose].capitalize()}.**"]) + \
                   ([f"{what}."] if what else [])
            out += [f"### [{p.name}]({p.name})", ""] + ([" ".join(said), ""] if said else [])
            found, drafts = functions(p)
            if found:
                out += ["| Function | What it does |", "|---|---|", *(f"| `{n}` | {d} |" for n, d in found), ""]
            if drafts:
                out += ["Drafts that do not match the game yet: " + ", ".join(f"`{n}`" for n in drafts) + ".", ""]
    out.append("Made by `tools/signs.py`.")
    return "\n".join(out) + "\n"


def signed(path):
    """A C file's text with its sign."""
    *above, name = below(path).split("/")
    trail = " > ".join([*map(folders.spoken, above), name])
    text = path.read_text(encoding="utf-8", errors="surrogateescape")
    cc = CC.match(text)
    head = cc[0] if cc else ""
    body = SIGN.sub("", text[len(head):], count=1) if SIGN.match(text[len(head):]) else text[len(head):]
    return f"{head}/* {folders.SIGNS[folders.built_for(path)]} | {trail} */\n{body}", text


def main():
    check = sys.argv[1:] == ["--check"]
    titles, old = part_titles(), []
    files = [p for top in TOPS for p in sorted(top.rglob("*.c"))]
    counts = dict.fromkeys((p for top in TOPS for p in top.rglob("*")), 0)
    for path in files:
        new, text = signed(path)
        if new != text:
            old.append(path)
            if not check:
                path.write_text(new, encoding="utf-8", errors="surrogateescape")
        n = len(functions(path)[0])
        for up in path.parents:
            if up in TOPS:
                break
            counts[up] += n
    places = [p for p in [*TOPS, *counts] if p.is_dir() and p != folders.SRC and p != folders.LIBRARIES]
    for here in places:
        new, path = readme(here, titles, counts), here / "README.md"
        if not path.exists() or path.read_text() != new:
            old.append(path)
            if not check:
                path.write_text(new)
    if check and old:
        sys.exit("out of date, run tools/signs.py:\n" + "\n".join(str(p.relative_to(where.ROOT)) for p in old[:20]))
    print(f"{len(places)} folders and {len(files)} files have their sign" + ("" if check else f"; {len(old)} written"))


if __name__ == "__main__":
    main()
