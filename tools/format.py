#!/usr/bin/env python3
"""Lay out the games' own C with clang-format, and prove that doing so changes no compiled byte.

    python3 -I tools/format.py --check              # lists the files clang-format would change; changes nothing
    python3 -I tools/format.py                      # formats them
    python3 -I tools/format.py --compare OLD NEW    # compares two build/ folders' objects, section by section

The settings are in .clang-format (clang-format 22: `pip install "clang-format>=22,<23"`, or set CLANG_FORMAT). Library
code, and the assembly in the C, are left as they were. Only whitespace and braces change, but a moved line can still
change code (a __LINE__ in an assert), so the proof is a build: copy build/ aside, format, build again, and --compare the
two. docs/STYLE.md has the steps.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402

ROOT = csource.ROOT
LEFT_OUT = (".comment", ".mwcats", ".debug", ".line", ".note", ".rel.debug", ".rel.line", ".mdebug", ".pdr", ".reginfo",
            ".gnu", ".rel.mdebug", ".rel.pdr")      # what says where the code came from, not what it is
SYMBOLS = 2


def clang_format():
    found = os.environ.get("CLANG_FORMAT") or shutil.which("clang-format")
    if not found:
        sys.exit("format: clang-format 22 is missing: pip install \"clang-format>=22,<23\", or set CLANG_FORMAT")
    version = subprocess.run([found, "--version"], capture_output=True, text=True).stdout
    if "version 22." not in version:
        sys.exit(f"format: {found} is not clang-format 22 ({version.strip()}); other versions lay code out differently")
    return found


def own_files():
    """The games' own .c and .h files: library code keeps its makers' layout."""
    return [p for p in csource.project_files() if not csource.is_library(p)]


WHOLE = re.compile(r"^[^\n;{}]*\basm\b[^\n;{}]*\)\s*\{", re.M)              # asm void f(...) {
BLOCK = re.compile(r"\b(?:asm|__asm__)\b\s*(?:volatile\s*)?[{(]")              # asm { ... } and asm("...")


def assembly(text):
    """[(first line, last line)] of the assembly in a file: clang-format reads it as C and breaks it."""
    code, out = csource.without_comments(text), []
    for m in WHOLE.finditer(code):
        end = code.find("\n}", m.end())
        out.append((code.count("\n", 0, m.start()) + 1, code.count("\n", 0, end if end >= 0 else len(code)) + 2))
    for m in BLOCK.finditer(code):
        depth, at = 1, m.end()
        while depth and at < len(code):
            depth += (code[at] in "{(") - (code[at] in "})")
            at += 1
        out.append((code.count("\n", 0, m.start()) + 1, code.count("\n", 0, at) + 1))
    return out


OFF = "// clang-format off: tools/format.py"


def formatted(tool, path):
    """The file as clang-format lays it out, less its assembly, which stays as it is: the assembly goes between
    `// clang-format off` and `on` lines for the run, and they come out again afterwards."""
    text = (ROOT / path).read_text(errors="surrogateescape")
    lines = text.split("\n")
    merged = []
    for first, last in sorted(assembly(text)):
        while first > 1 and lines[first - 2].endswith("\\"):  # assembly in a macro: the fence goes above the #define
            first -= 1                 # one pair of lines around blocks that touch
        if merged and first <= merged[-1][1] + 1:
            merged[-1][1] = max(merged[-1][1], last)
        else:
            merged.append([first, last])
    for first, last in reversed(merged):
        lines[last:last] = [OFF.replace("off", "on")]
        lines[first - 1:first - 1] = [OFF]
    out = subprocess.run([tool, f"--style=file:{ROOT / '.clang-format'}", f"--assume-filename={path}"],
                         input="\n".join(lines).encode(errors="surrogateescape"), capture_output=True, check=True).stdout
    out = re.sub(rb"^[ \t]*// clang-format (?:off|on): tools/format.py\n", b"", out, flags=re.M)
    return re.sub(rb"[ \t]*// clang-format (?:off|on): tools/format.py", b"", out)         # one put after a }


def sections(path):
    """{name: bytes} of an object's sections that hold code, data or symbols, less the symbols' order."""
    d = path.read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    size, count, names = struct.unpack_from("<HHH", d, 0x2E)
    heads = [struct.unpack_from("<10I", d, shoff + i * size) for i in range(count)]
    table = heads[names]

    def name(h):
        start = table[4] + h[0]
        return d[start:d.index(b"\0", start)].decode()

    out = {}
    for h in heads:
        n = name(h)
        if not n or n.startswith(LEFT_OUT):
            continue
        body = d[h[4]:h[4] + h[5]] if h[1] != 8 else b""          # .bss has no bytes, only a size
        if h[1] == SYMBOLS:
            strings = heads[h[6]]
            entries = []
            for at in range(h[4], h[4] + h[5], 16):
                nm, value, length, info, other, index = struct.unpack_from("<IIIBBH", d, at)
                text = d[strings[4] + nm:d.index(b"\0", strings[4] + nm)]
                entries.append((text, value, length, info, index))
            body = repr(sorted(entries)).encode()
        out[n] = (h[1], h[5], body)
    return out


def compare(old, new):
    """[what differs] between the objects of two build/ folders."""
    found = sorted(p.relative_to(old) for p in old.rglob("*.o") if "/c/" in p.as_posix())
    said = []
    for path in found:
        if not (new / path).exists():
            said.append(f"{path}: missing from {new}")
        elif (a := sections(old / path)) != (b := sections(new / path)):
            said.append(f"{path}: {', '.join(sorted(n for n in a.keys() | b.keys() if a.get(n) != b.get(n)))} differ")
    print(f"format: compared {len(found):,} objects; {len(said)} differ")
    return said


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    what = ap.add_mutually_exclusive_group()
    what.add_argument("--check", action="store_true")
    what.add_argument("--compare", nargs=2, type=Path, metavar=("OLD", "NEW"))
    args = ap.parse_args()
    if args.compare:
        said = compare(*args.compare)
        if said:
            sys.exit("\n".join(said))
        return
    tool, files = clang_format(), own_files()
    with ThreadPoolExecutor(4) as pool:
        new = dict(zip(files, pool.map(lambda p: formatted(tool, p), files)))
    changed = [p for p in files if new[p] != (ROOT / p).read_bytes()]
    if args.check:
        print("".join(f"{p}\n" for p in changed) + f"format: {len(changed):,} of {len(files):,} files would change")
        sys.exit(1 if changed else 0)
    for p in changed:
        (ROOT / p).write_bytes(new[p])
    print(f"format: {len(changed):,} of {len(files):,} files laid out")


if __name__ == "__main__":
    main()
