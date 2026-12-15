#!/usr/bin/env python3
"""Compile a C file with the game's compiler and compare each function against the original.

    python -I tools/try.py f1.game scratch.c                          # every function in the file
    python -I tools/try.py f1.game src/.../moth_f1.c func_005CB470 -v    # one function, both sides shown
    python -I tools/try.py f1.game scratch.c --flags "-O4,p" --cc mwcps2-2.4-001213

Drafts (under #ifdef NON_MATCHING) are compared too, on lines that start with "draft". Functions are matched by name:
`func_005B47E0` in the C file is compared with the function splat named func_005B47E0 in asm/<ELF>/<target>/text.s.
Fields the object file relocates (jal targets, %hi/%lo, gp offsets) are compared without their address bits, so a
function that differs only by addresses still counts as a match; tools/build.py then checks the real bytes.
Exit code 0 when every finished function matches, or, when you name functions, when those do. A shared function that this
game has its own copy of does not count against the file.
"""
import argparse
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import build as _build   # noqa: E402  (its compilers and its object cache: what it compares is what the build links)
import csource  # noqa: E402
import eegcc  # noqa: E402
import folders  # noqa: E402
GAMES = {"f1": "File 1", "f2": "File 2"}
DRAFTS_ON = "-DNON_MATCHING -DNON_EQUIVALENT"
LINE = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/")


def original_functions(asm_text):
    out, cur = {}, None
    for line in asm_text.read_text().splitlines():
        if line.startswith("glabel "):
            cur = line.split()[1]
            out[cur] = []
            continue
        m = LINE.search(line)
        if m and cur:
            out[cur].append(int.from_bytes(bytes.fromhex(m.group(2)), "little"))
    for k, w in out.items():                 # drop alignment padding after the last instruction
        while len(w) > 1 and w[-1] == 0 and not is_jump(w[-2]):
            w.pop()
    return out


def is_jump(w):
    """Instructions with a delay slot: the nop after them belongs to the function."""
    op = w >> 26
    if op in (1, 2, 3, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17):   # REGIMM, j, jal, beq/bne/blez/bgtz(+l)
        return True
    if op == 0x11 and ((w >> 21) & 31) == 8:                  # bc1x
        return True
    return op == 0 and (w & 0x3F) in (8, 9)                   # jr, jalr


def compile_errors(src, cc, flags, out):
    """Compile src to out. Returns what the compiler said when it failed, else ""."""
    if eegcc.is_eegcc(cc):
        return eegcc.run_batch([(cc, flags, str(src), str(out), ())]).get(str(out), "")
    cdir = ROOT / "tools/compilers"
    exe = cdir / cc / "mwccps2.exe"
    if not exe.exists():
        sys.exit(f"{exe.relative_to(ROOT)} missing: python configure.py --compilers")
    r = _build.run_mwcc(cdir, cc, exe, flags, [], out, src, dict(os.environ, MWCIncludes="."))
    msgs = [l for l in (r.stdout + r.stderr).splitlines() if l.strip() and "MWCIncludes" not in l
            and not l.startswith("#   Environment")]
    return "\n".join(msgs) or f"the compiler stopped with code {r.returncode}" if r.returncode else ""


def compile_c(src, cc, flags, out):
    if errors := compile_errors(src, cc, flags, out):
        sys.exit(errors)


def object_functions(obj):
    """{name: (words, {word_index: reloc_type})} from an MW object (one .text section per function)."""
    d = obj.read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
    relocs = {}
    for s in sh:
        if s[1] == 9:                        # SHT_REL: info = section it applies to
            for k in range(s[5] // 8):
                r_off, r_info = struct.unpack_from("<II", d, s[4] + k * 8)
                relocs.setdefault(s[7], {})[r_off // 4] = r_info & 0xFF
    out = {}
    for s in sh:
        if s[1] != 2:                        # SHT_SYMTAB
            continue
        strtab = sh[s[6]]
        for k in range(s[5] // 16):
            name_off, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
            if info & 0xF != 2 or shndx >= shnum:  # STT_FUNC
                continue
            no = strtab[4] + name_off
            name = d[no:d.index(b"\0", no)].decode()
            sec = sh[shndx]
            size = size or sec[5]
            body = d[sec[4] + value:sec[4] + value + size]
            rel = {i - value // 4: t for i, t in relocs.get(shndx, {}).items()}
            out[name] = (list(struct.unpack(f"<{len(body) // 4}I", body)), rel)
    return out


R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL = 4, 5, 6, 7, 8


def mask_rel(w, rtype):
    if rtype == R_MIPS_26:
        return w & 0xFC000000
    if rtype in (R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL):
        return w & 0xFFFF0000
    return w


def asm_digest(asm):
    """sha1 of a target's text.s, remembered beside it until it changes"""
    side = asm.with_name(asm.name + ".sha1")
    if side.exists() and side.stat().st_mtime >= asm.stat().st_mtime:
        return side.read_text().strip()
    digest = hashlib.sha1(asm.read_bytes()).hexdigest()
    side.write_text(digest)
    return digest


def compiled(src, cc, flags):
    """({function: (words, relocations)}, "") of a C file, or ({}, what the compiler said)."""
    (ROOT / "build").mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="try-", dir=ROOT / "build") as own:      # so that several can run at once
        obj = Path(own) / "try.o"
        errors = compile_errors(src, cc, flags, obj)
        return ({}, errors) if errors else (object_functions(obj), "")


def draft_functions(src, text, cc, flags, finished, names):
    """({draft: (words, relocations)}, what the compiler said) of the functions under #ifdef NON_MATCHING. When the file
    does not compile with all its drafts in, the ones asked for (names) are tried alone."""
    everything, errors = compiled(src, cc, f"{flags} {DRAFTS_ON}")
    if not errors:
        return {n: f for n, f in everything.items() if n not in finished}, ""
    out = {}
    for start, end in csource.CFile(src.name, text).drafts:
        if any(re.search(rf"\b{re.escape(n)}\b", text[start:end]) for n in names):
            line = text.rfind("\n", 0, start) + 1
            alone = ROOT / "build" / f"try-{os.getpid()}.c"
            alone.write_text(text[:line] + "#if 1" + text[start:], errors="surrogateescape")
            try:
                found, why = compiled(alone, cc, f"{flags} -I{src.parent}")
            finally:
                alone.unlink(missing_ok=True)
            errors = why or ""
            out |= {n: f for n, f in found.items() if n not in finished}
    return out, errors


def compare(name, words, rel, want, kind=""):
    """(whether they are the same, the line that says so, both sides)"""
    while len(words) > 1 and words[-1] == 0 and not is_jump(words[-2]):
        words = words[:-1]
    # relocated fields are compared without their address bits; everything else exactly
    mx = [mask_rel(w, rel[i]) if i in rel else w for i, w in enumerate(words)]
    my = [mask_rel(w, rel[i]) if i in rel else w for i, w in enumerate(want)]
    same = len(words) == len(want) and mx == my
    diff = sum(x != y for x, y in zip(mx, my)) + abs(len(words) - len(want))
    line = f"  {kind or ('OK' if same else 'XX')} {name}: {len(words)} vs {len(want)} instructions"
    if not same:
        line += f", {diff} differ"
    elif kind:
        line += ": the same. Unless it is built elsewhere, take it out of #ifdef NON_MATCHING and run tools/build.py"
    sides = []
    for i in range(max(len(words), len(want))):
        x = f"{words[i]:08x}" if i < len(words) else "--------"
        y = f"{want[i]:08x}" if i < len(want) else "--------"
        flag = "" if i < min(len(mx), len(my)) and mx[i] == my[i] else "  <"
        sides.append(f"      {i * 4:4x}  mine {x}  orig {y}{flag}")
    return same, line, sides


def why_not(name, text, label, errors):
    """Why a function that was asked for could not be compared."""
    here = [f for f in csource.CFile("", text).functions if f.name == name]
    if not here:
        return f"no function called {name} in this file"
    if here[0].draft and errors:
        return f"{name} is a draft that does not compile:\n{errors}"
    if re.search(r"\b(?:static|inline)\b", here[0].returns):
        return f"{name} is static or inline, and the compiler leaves it out on its own: compare the function that uses it"
    return f"{name} is under an #if that leaves it out of {label}: try the other game"


def not_used(label, elf, target, name):
    """The skip list's reason why this game has its own copy of a function both games share; "" when it has none."""
    skip = ROOT / "config" / elf / f"{target}.shared_skip.txt"
    for line in skip.read_text().splitlines() if skip.exists() else ():
        skipped, _, why = line.partition("#")
        if skipped.strip() == name:
            return f"     {GAMES[label[:2]]} does not use this shared copy ({why.strip()})"
    return ""


def other_game(key, versions, target, name):
    """The other game, when it is the one that has this function; "" when neither has."""
    other = "f2" if key[:2] == "f1" else "f1"
    asm = ROOT / "asm" / versions[other]["elf"] / target / "text.s"
    return GAMES[other] if asm.exists() and re.search(rf"(?m)^glabel {re.escape(name)}$", asm.read_text()) else ""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("target", help="f1.game, f2.main, ...")
    ap.add_argument("src", type=Path)
    ap.add_argument("names", nargs="*", metavar="function", help="only these (default: every function in the file)")
    ap.add_argument("--cc", help="compiler id (default: the file's `// cc:` line, else the game's, from config/versions.json)")
    ap.add_argument("--flags", help="compiler flags (default: the same)")
    ap.add_argument("-v", "--verbose", action="store_true", help="show both sides of non-matching functions")
    a = ap.parse_args()
    versions = json.loads((ROOT / "config/versions.json").read_text())
    key, _, t = a.target.partition(".")
    en = key.endswith("en")
    if _build.base_key(key) not in versions or not t:
        ap.error(f"{a.target} is not a game and a program, such as f1.game or f2.main")
    elf = versions[_build.base_key(key)]["elf"]
    src = a.src.resolve()
    if not src.is_file():
        ap.error(f"there is no file {a.src}")
    asm = ROOT / "asm" / elf / ("en/" + t if en else t) / "text.s"
    if not asm.exists():
        sys.exit(f"{asm.relative_to(ROOT)} is missing: run configure.py with your disc first, and check the program's name")
    cc, flags = _build.compiler_for(src, _build.base_key(key))
    cc, flags = a.cc or cc, a.flags or flags
    flags_full = f"{flags} -DVERSION_{_build.base_key(key).upper()}" + (" -DENGLISH" if en else "")
    # a result is kept for the same source, headers, compiler and original (BUILD_CACHE=0 turns it off; -v isn't kept)
    cached = None
    if _build.OBJ_CACHE is not None and not a.verbose:
        k = _build.object_key(src.relative_to(ROOT) if src.is_relative_to(ROOT) else src,
                              f"try4 {cc} {flags_full} asm:{asm_digest(asm)} {' '.join(a.names)}", src)
        if k:
            cached = _build.OBJ_CACHE / "try" / k[:2] / f"{k}.txt"
            if cached.exists():
                code, _, body = cached.read_text().partition("\n")
                sys.stdout.write(body)
                sys.exit(int(code))
    text = src.read_text(errors="surrogateescape")
    orig = original_functions(asm)
    finished, errors = compiled(src, cc, flags_full)
    if errors:
        sys.exit(errors)
    drafts, errors = draft_functions(src, text, cc, flags_full, finished, a.names) if csource.CFile("", text).drafts else ({}, "")
    symbol = dict(re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+(\w+)[ \t]*$", text))   # a name the C gives a func_
    wanted = {symbol.get(n, n): n for n in a.names}
    both = folders.owner(src.name) == folders.BOTH
    emitted, ok = [], True

    def say(line):
        emitted.append(line)
        print(line)

    for name, (words, rel) in {**finished, **drafts}.items():
        if wanted and name not in wanted:
            continue
        decides = name in finished or name in wanted
        if name not in orig:
            other = f"; it is {theirs}'s" if both and (theirs := other_game(key, versions, t, name)) else ""
            say(f"  ?  {name}: no such function in {a.target}{other}")
            ok &= not decides or bool(other) and not wanted
            continue
        same, line, sides = compare(name, words, rel, orig[name], "" if name in finished else "draft")
        say(line)
        unused = not_used(key, elf, t, name) if both else ""
        if unused:
            say(unused)
        ok &= same or not decides or bool(unused) and not wanted
        if not same and a.verbose:
            print("\n".join(sides))
    for name in sorted(wanted.keys() - finished.keys() - drafts.keys()):
        say(f"  ?  {why_not(wanted[name], text, a.target, errors)}")
        ok = False
    if errors and not wanted:
        say("The drafts in this file were not compared, because they do not compile together. Name one to try it alone.\n"
            + errors)
    if cached is not None:
        cached.parent.mkdir(parents=True, exist_ok=True)
        tmp = cached.with_name(f"{cached.name}.{os.getpid()}.tmp")
        tmp.write_text(f"{0 if ok else 1}\n" + "".join(l + "\n" for l in emitted))
        os.replace(tmp, cached)
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
