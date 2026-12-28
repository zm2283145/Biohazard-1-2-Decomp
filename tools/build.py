#!/usr/bin/env python3
"""Rebuild the games' binaries from splat's output and check they're byte-identical.

    python -I tools/build.py f2              # File 2: main executable + every overlay
    python -I tools/build.py f1.game f2.game # just the game overlays
    python -I tools/build.py                 # everything configured

A target is the main ELF (`f1.main`) or one Metrowerks overlay (`f1.game`, ...).

Phase 1 (now): every subsegment is assembled from asm/<ELF>/<target>/ and linked
at its original address. Bytes outside the loaded code (ELF/overlay header, ELF
section-header tail) are copied from orig/. A matching result proves the split,
the $gp value and the toolchain are right.

Phase 2 (once the compiler is pinned): C functions replace their asm; the splice
point is marked PHASE2 below.

Needs GNU binutils for MIPS on PATH (mips-linux-gnu-as/ld/objcopy, or set CROSS).
"""
import argparse
import functools
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import eegcc  # noqa: E402
import csource
import folders  # noqa: E402
import mwo_sections
import vu1asm  # noqa: E402
CROSS = os.environ.get("CROSS", "mips-linux-gnu-")
SHARED_NAMES = "f1"                # the game whose names shared C uses (File 2's twins are renamed to match)
ADDR_NAME = re.compile(r"(func|D|jtbl)_([0-9A-F]{6,8})")
AS_FLAGS = ["-EL", "-march=r5900", "-mabi=eabi", "-G0", "-no-pad-sections", "-Iinclude"]


NATIVE_B52 = Path(os.environ.get("MWCC_NATIVE_B52", Path.home() / "Developer/outbreak-decomp/native-mwcc/b52/mwccps2"))
NATIVE_WIBO_ONLY = ("src/engine/sound/sdr.c",)   # compiles natively but picks different registers (checked 2026-12-08)


def mwcc_command(cdir, cc, exe):
    """The command that runs Metrowerks compiler `cc`: the native arm64 build of mwcps2-3.0b52 (about 6 times faster than
    wibo; 1,823 of 1,831 compiles byte-identical in the full audit) unless MWCC_NATIVE=0 or it is missing, else wibo + exe."""
    if os.environ.get("MWCC_NATIVE") != "0" and cc == "mwcps2-3.0b52-030722" and NATIVE_B52.exists():
        return [str(NATIVE_B52)]
    return [str(cdir / "wibo"), str(exe)]


def run_mwcc(cdir, cc, exe, flags, defines, out, src, env):
    """Compile one file; the few files the native compiler cannot do go to wibo (listed above, or it says "not implemented")."""
    wibo = [str(cdir / "wibo"), str(exe)]
    cmd = wibo if str(src).endswith(NATIVE_WIBO_ONLY) else mwcc_command(cdir, cc, exe)
    args = ["-c", *flags.split(), "-nostdinc", "-Iinclude", *defines, "-o", str(out), str(src)]
    r = subprocess.run([*cmd, *args], cwd=ROOT, env=env, capture_output=True, text=True)
    if r.returncode and cmd != wibo and "not implemented" in r.stdout + r.stderr:
        r = subprocess.run([*wibo, *args], cwd=ROOT, env=env, capture_output=True, text=True)
    return r

def mwcc_command(cdir, cc, exe):
    """The command that runs Metrowerks compiler `cc`: the native arm64 build of mwcps2-3.0b52 when MWCC_NATIVE=1 and
    it exists (about 6 times faster than wibo; objects checked identical on 392 of 393 files), else wibo + the exe."""
    if os.environ.get("MWCC_NATIVE") == "1" and cc == "mwcps2-3.0b52-030722" and NATIVE_B52.exists():
        return [str(NATIVE_B52)]
    return [str(cdir / "wibo"), str(exe)]


def run(cmd):
    r = subprocess.run([str(c) for c in cmd], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stdout[-4000:] + r.stderr[-4000:])
        sys.exit(f"failed: {' '.join(map(str, cmd))[:300]}")
    return r.stdout


def load_segments(cfg, asm):
    """[(name, vram, file_offset, [(src, section, offset_in_segment)], [(src, section, vram)])]"""
    out = []
    for seg in cfg["segments"]:
        if not isinstance(seg, dict) or seg.get("type") != "code":
            continue
        objs, bss = [], []
        for sub in seg["subsegments"]:
            if isinstance(sub, dict):
                start, kind, name = sub["start"], sub["type"], sub.get("name")
            else:
                start, kind, name = sub[0], sub[1], (sub[2] if len(sub) > 2 else f"{sub[0]:X}")
            off = start - seg["start"]
            if kind == "asm":
                objs.append((asm / f"{name}.s", ".text", off))
            elif kind in ("data", "rodata", "sdata"):
                objs.append((asm / "data" / f"{name}.{kind}.s", f".{kind}", off))
            elif kind in ("bss", "sbss"):
                bss.append((asm / "data" / f"{name}.{kind}.s", f".{kind}", sub.get("vram")))
            else:
                sys.exit(f"subsegment type {kind} is not handled by build.py yet")
        out.append((seg["name"], seg["vram"], seg["start"], objs, bss))
    return out



# A compiled-object cache shared by every worktree (BUILD_CACHE=0 turns it off, BUILD_CACHE=DIR moves it, and
# BUILD_CACHE_AUDIT=1 recompiles each hit and fails if the bytes differ). An object is keyed by its path, the compiler
# command and the text of its source and of every header it includes, so a hit is the object the compiler would make.
# Headers are followed through their #include lines; a file with an include that can't be followed isn't cached.
_cache_env = os.environ.get("BUILD_CACHE", "")
OBJ_CACHE = None if _cache_env == "0" else Path(_cache_env or Path.home() / "Developer/outbreak-decomp/objcache")
INCLUDE_LINE = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]*[<"]([^>"\n]+)[>"]')
ODD_INCLUDE = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]+[^<"\s]')
_header_memo = {}


def _header_info(path):
    """(sha1 of the file, [names it includes], True if it has an include that can't be followed)"""
    if path not in _header_memo:
        text = path.read_text(errors="surrogateescape")
        _header_memo[path] = (hashlib.sha1(text.encode(errors="surrogateescape")).hexdigest(),
                              INCLUDE_LINE.findall(text), bool(ODD_INCLUDE.search(text)))
    return _header_memo[path]


def source_key(src):
    """sha1 over src and every header it reaches (as `include/NAME`, next to the file, or from the root: the compiler's
    search), or None when some include can't be followed."""
    seen, todo, parts = set(), [src], []
    while todo:
        f = todo.pop()
        if f in seen:
            continue
        seen.add(f)
        digest, names, odd = _header_info(f)
        if odd:
            return None
        parts.append(f"{f.relative_to(ROOT) if f.is_relative_to(ROOT) else f}={digest}")
        for n in names:
            found = [c for c in (ROOT / "include" / n, f.parent / n, ROOT / n) if c.is_file()]
            if not found:
                parts.append(f"missing:{n}")
            todo.extend(found)
    return hashlib.sha1("\n".join(sorted(parts)).encode()).hexdigest()


def object_key(rel, cmd, src):
    if OBJ_CACHE is None:
        return None
    k = source_key(src)
    return None if k is None else hashlib.sha1(f"{rel.as_posix()}\0{cmd}\0{k}".encode()).hexdigest()


def cache_file(key):
    return OBJ_CACHE / key[:2] / f"{key}.o"


def cache_get(key, obj):
    f = cache_file(key)
    if not f.exists():
        return False
    shutil.copyfile(f, obj)
    return True


def cache_put(key, obj):
    f = cache_file(key)
    f.parent.mkdir(parents=True, exist_ok=True)
    tmp = f.with_name(f"{f.name}.{os.getpid()}.tmp")
    shutil.copyfile(obj, tmp)
    os.replace(tmp, f)


def compiler_for(src, versions_key):
    """`// cc: <id> <flags>` on the first line overrides the game's default compiler."""
    first = src.read_text(errors="replace").split("\n", 1)[0]
    m = re.match(r"\s*//\s*cc:\s*(\S+)\s*(.*)$", first)
    if m:
        return m.group(1), m.group(2)
    c = VERSIONS[versions_key]["compiler"]
    return c["cc"], c["flags"]


def symbol_lists(label):
    """{name: address} from every symbol list the target's splat config reads (config/<ELF>/*symbol_addrs.txt)."""
    key, _, target = label.partition(".")
    cfg = yaml.safe_load((ROOT / "config" / VERSIONS[base_key(key)]["elf"] / f"{target}.yaml").read_text())
    known = {}
    for f in cfg["options"]["symbol_addrs_path"]:
        for line in (ROOT / f).read_text().splitlines():
            if m := re.match(r"\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", line):
                known[m.group(1)] = int(m.group(2), 16)
    return known


def base_key(key):
    """f1en -> f1: the English targets build the same game's sources."""
    return key[:-2] if key.endswith("en") else key


def sources(label, pattern="*.c"):
    """(file, shared) pairs a target is built from: the game's own (names ending in _f1 or _f2), then those of both games."""
    key, _, target = label.partition(".")
    return [(src, shared) for owner, shared in ((VERSIONS[base_key(key)]["elf"], False), (folders.BOTH, True))
            for src in folders.sources(owner, target, pattern)]


def text_files(loads):
    """The asm files of a target's code, in address order: one per `asm` subsegment of its splat config (a data
    subsegment in the middle of the code, as netdnas has, makes more than one)."""
    return [s for *_, objs, _ in loads for s, sec, _ in objs if sec == ".text"]


def shared_links(label, texts):
    """The functions of the files of both games this game links: those its asm (`texts`, text_files) has (by name; File
    2's twins carry File 1's names, config/<ELF>/*.shared.symbol_addrs.txt), less config/<ELF>/<target>.shared_skip.txt
    (twins whose shared C doesn't build this game's bytes yet, each with its reason)."""
    key, _, target = label.partition(".")
    have = {n for t in texts for n in re.findall(r"(?m)^[ga]label (\w+)$", t.read_text())}
    skip = ROOT / "config" / VERSIONS[base_key(key)]["elf"] / f"{target}.shared_skip.txt"
    skipped = {line.split("#")[0].strip() for line in skip.read_text().splitlines()} if skip.exists() else set()
    return have - skipped


def c_addr_syms(label):
    """PROVIDE an address for every symbol the C names that no asm of this target defines (another overlay's
    variable, a main-executable function only the C calls): first from the target's symbol lists, then, for an
    address-named func_XXXXXXXX / D_XXXXXX, the address in its name. Shared C names things by File 1's addresses
    (SHARED_NAMES), so in another game such a name only resolves through that game's symbol lists: one its asm
    doesn't define stays undefined and the link names the function that needs it."""
    key, _, target = label.partition(".")
    known = symbol_lists(label)
    out = []
    for src, shared in sources(label):
        text = src.read_text()
        for w in sorted(set(re.findall(r"\b[A-Za-z_]\w*\b", text))):
            if (m := ADDR_NAME.fullmatch(w)) and w not in known:
                w8 = f"{m.group(1)}_{int(m.group(2), 16):08X}"   # an overlay's func_1AF000 is func_001AF000
                if w8 in known:
                    out.append(f"PROVIDE({w} = {known[w8]:#x});")
                    continue
            if w in known:
                out.append(f"PROVIDE({w} = {known[w]:#x});")
            elif (m := ADDR_NAME.fullmatch(w)) and (not shared or base_key(key) == SHARED_NAMES):
                out.append(f"PROVIDE({w} = 0x{m.group(2)});")
    return sorted(set(out))


# C functions' jump tables: {func: (obj, section, size)}. The JP gameplay builds link them live.
JUMP_TABLES = {}
JT_PLACED = []
DATA_PLACED = []
# (object, section, address, size) from a verified game overlay. No alignment padding.
LINKED_RODATA = []
# (address, size, alignment) of the zeros the linker itself puts between C objects in a verified program.
LINKED_PADDING = []
# Sections of shared sources' functions this game doesn't link (shared_links): discarded at link
DISCARDED = []
# C float and double constants (Metrowerks `.lit.L<n>` sections): {(object, section): address}. Like jump tables they
# are linked at the address the original's constant has and keep the original's bytes; `literal_mismatches` checks
# that the C's value is what the original holds there.
LIT_PLACED = {}
LIT_USES = {}
# (object, shared rodata section, function, its offset in the section, its table's address in the original): the
# other users of a read-only section placed for the first one, checked once every function is placed
RODATA_CHECKS = []
SHARED_RODATA = {}


def resolve_data_sym(sym, known, shared, vkey):
    """Target VRAM address for global data symbol `sym`, or None if unlisted."""
    if (m := ADDR_NAME.fullmatch(sym)) and sym not in known:
        w8 = f"{m.group(1)}_{int(m.group(2), 16):08X}"
        if w8 in known:
            return known[w8]
    if sym in known:
        return known[sym]
    if (m := ADDR_NAME.fullmatch(sym)) and (not shared or vkey == SHARED_NAMES):
        return int(m.group(2), 16)
    return None


# `int name[4] __attribute__((aligned(16))) =`: a variable defined with an alignment of its own
ALIGNED_VARIABLE = re.compile(r"(?m)^[\w *]*?\b(\w+)(?:\[\w*\])*\s*__attribute__\(\(aligned\((\d+)\)\)\)\s*=")


def name_gnu_rodata(obj, rel, label):
    """Name GNU `.rodata`, `.data` and `.sdata` sections so the linker can place each at its retail address."""
    secs = dict(mwo_sections.sections(obj))
    aligned = {name: int(n) for name, n in ALIGNED_VARIABLE.findall((ROOT / rel).read_text(errors="replace"))}
    for kind in (".data", ".sdata"):
        if secs.get(kind, 0) > 0 and not mwo_sections.rename_gnu_data(obj, kind, aligned):
            sys.exit(f"[{label}] {rel}: its {kind} has no global object at offset 0")
    if secs.get(".rodata", 0) <= 0:
        return
    users, cur = set(), None
    for line in run([f"{CROSS}objdump", "-r", obj]).splitlines():
        if m := re.match(r"RELOCATION RECORDS FOR \[\.text\.(\S+)\]:", line):
            cur = m.group(1)
        elif line.startswith("RELOCATION RECORDS FOR"):
            cur = None
        elif cur and re.search(r"\s\.rodata(?:[+-]0x[0-9a-f]+)?$", line):
            users.add(cur)
    if not users:
        if not mwo_sections.rename_gnu_data(obj, ".rodata", aligned):
            sys.exit(f"[{label}] {rel}: its .rodata is used by no function and has no global object at offset 0")
        return
    # with several users the section is named after the one whose data comes first: build_target links the whole
    # section at that function's table address and checks every other user's table sits where its offset says
    offsets = mwo_sections.rodata_offsets(obj)
    first = min(users, key=lambda f: (offsets.get(f, 0), f))
    run([f"{CROSS}objcopy", f"--rename-section=.rodata=.rodata.{first}", obj])


def literal_uses(obj):
    """{function: [(offset in its code, literal section)]}: where each C function loads a float or double constant
    from (an R_MIPS_LITERAL relocation against the constant's `@<n>` symbol)."""
    if obj not in LIT_USES:
        uses, cur = {}, None
        for line in run([f"{CROSS}objdump", "-r", obj]).splitlines():
            if m := re.match(r"RELOCATION RECORDS FOR \[\.text\.(\S+)\]:", line):
                cur = m.group(1)
            elif line.startswith("RELOCATION RECORDS FOR"):
                cur = None
            elif cur and (m := re.match(r"([0-9a-f]+)\s+R_MIPS_LITERAL\s+(@\S+)$", line.strip())):
                uses.setdefault(cur, []).append((int(m.group(1), 16), mwo_sections.literal_section(m.group(2))))
        LIT_USES[obj] = uses
    return LIT_USES[obj]


def place_literals(obj, func, vram, text, gp):
    """Link the float and double constants C function `func` (at `vram`, original asm `text`) loads. Each load is
    `lwc1 / ldc1 / lw ... (gp)`; the original instruction at the same place gives the constant's address."""
    uses = literal_uses(obj).get(func)
    if not uses:
        return
    if gp is None:
        sys.exit(f"{func}: its C loads a float or double constant but the target's config has no gp_value")
    words = {int(v, 16): int.from_bytes(bytes.fromhex(w), "little")
             for v, w in re.findall(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/", text)}
    for off, sec in uses:
        word = words.get(vram + off)
        if word is None:
            sys.exit(f"{func}: the original has no instruction at {vram + off:#x}, where the C loads a constant")
        if (word >> 21) & 0x1F != 28:
            sys.exit(f"{func}: the original's instruction at {vram + off:#x} ({word:08X}) isn't a load through $gp")
        at = (gp + (word & 0xFFFF) - ((word & 0x8000) << 1)) & 0xFFFFFFFF
        if LIT_PLACED.setdefault((obj, sec), at) != at:
            sys.exit(f"{func}: the original loads one constant ({sec}) from {LIT_PLACED[obj, sec]:#x} and from {at:#x}")


def main_ranges(label):
    """[(vram, end, original bytes, file offset)] of the main program's loaded segments, for the target's game. An
    overlay's code loads some constants from the main program's data through $gp."""
    key, _, _ = label.partition(".")
    cfgp = ROOT / "config" / VERSIONS[base_key(key)]["elf"] / f"main{'.en' if key.endswith('en') else ''}.yaml"
    path = ROOT / yaml.safe_load(cfgp.read_text())["options"]["target_path"]
    if not path.exists():
        return []
    d = path.read_bytes()
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    out = []
    for i in range(phnum):
        kind, off, vaddr, _, filesz, _, _, _ = struct.unpack_from("<8I", d, phoff + i * phentsize)
        if kind == 1 and filesz:
            out.append((vaddr, vaddr + filesz, d, off))
    return out


def literal_mismatches(label, out, ranges):
    """The C float and double constants whose bytes differ from the original's at their address: in this target's
    own segments (`ranges`: [(vram, end, file offset)] into `out`) or in the main program's."""
    bad, main = [], None
    for (obj, sec), at in sorted(LIT_PLACED.items(), key=lambda kv: kv[1]):
        want = mwo_sections.section_bytes(obj, sec)
        have = None
        for vram, end, start in ranges:
            if vram <= at and at + len(want) <= end:
                have = bytes(out[start + at - vram:start + at - vram + len(want)])
                break
        else:
            main = main_ranges(label) if main is None else main
            for vram, end, buf, off in main:
                if vram <= at and at + len(want) <= end:
                    have = bytes(buf[off + at - vram:off + at - vram + len(want)])
                    break
        if have != want:
            bad.append(f"{at:#x} {sec} of {obj.relative_to(ROOT)}: the C has {want.hex()}, the original "
                       f"{have.hex() if have else 'has nothing loaded there'}")
    return bad


# netdnas, insdnas and nethttp all statically link the same crypto library: netdnas and insdnas build some of nethttp's
# sources too (config/<ELF>/<target>.lib.txt lists which functions, and where)
LIBRARY_SHARING = {"netdnas": "nethttp", "insdnas": "nethttp"}


class Library:
    """config/<ELF>/<target>.lib.txt (tools/overlay_lib.py writes it; `jt` lines give a function's jump table its
    address): the functions a target in LIBRARY_SHARING builds from its lender's sources. Each is linked as the
    target's function at the address the list gives, under that function's name, and every symbol its C uses at the
    target's address, under a prefix so that it can't meet one of the target's symbols by name. The byte comparison
    below checks them like any other C. An `other` line names a table of the lender's C where the target has a table of
    its own instead (netdnas has the socket BIO where nethttp has the memory BIO): the functions use the target's, and
    the C's copy isn't linked or counted."""

    PREFIX = "lib__"

    def __init__(self, label, texts):
        key, _, target = label.partition(".")
        elf = VERSIONS[base_key(key)]["elf"]
        self.path = ROOT / "config" / elf / f"{target}.lib.txt"
        self.funcs, self.func_addrs, self.symbols, self.jumps, self.pieces, self.dropped_syms = {}, {}, {}, {}, {}, set()
        self.others = set()
        if target not in LIBRARY_SHARING or not self.path.exists():
            return
        lender = LIBRARY_SHARING[target]
        allowed = {src.relative_to(ROOT).as_posix() for o in (folders.BOTH, elf) for src in folders.sources(o, lender)}
        for line in self.path.read_text().splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            f = line.split()
            if f[0] == "=":
                self.symbols[f[1]] = int(f[2], 16)
            elif f[0] == "other":
                self.others.add(f[1])
            elif f[0] == "jt":
                self.jumps[f[3], f[1]] = int(f[2], 16)
            elif f[2] not in allowed:
                sys.exit(f"{self.path.relative_to(ROOT)}: {f[2]} isn't one of {lender}'s sources")
            else:
                self.funcs.setdefault(f[2], {})[f[1]] = int(f[0], 16)
        self.pieces = {a: n for t in texts for a, n, _ in split_text(t)[1]}
        self.func_addrs = {fn: a for m in self.funcs.values() for fn, a in m.items()}

    def adapt(self, src, obj, orig_bytes=None, loads=None):
        """The object to link for one of the lender's sources, compiled as `obj`: the listed functions renamed after
        this target's pieces at their addresses, the symbols it takes from elsewhere prefixed, the other functions
        made weak. Returns ({piece name: (object, section, size)}, [sections to discard])."""
        mine = self.funcs[src]
        if unknown := [f for f, a in mine.items() if a not in self.pieces]:
            sys.exit(f"{self.path.relative_to(ROOT)}: no function starts where {', '.join(unknown)} should go")
        for name in self.others:
            mwo_sections.undefine(obj, name)
        # every outside symbol is prefixed; the link fails on one a linked function uses and the list gives no address
        used = mwo_sections.undefined_symbols(obj)
        text = [n[len(".text."):] for n, _ in mwo_sections.sections(obj) if n.startswith(".text.")]
        if gone := set(mine) - set(text):
            sys.exit(f"{self.path.relative_to(ROOT)}: {src} doesn't define {', '.join(sorted(gone))}")
        names = {f: self.pieces[a] for f, a in mine.items()}
        mwo_sections.number_rodata(obj)
        sec_sizes = dict(mwo_sections.sections(obj))
        sections = list(sec_sizes)
        data_secs, data_defs, data_rel_syms = {}, {}, set()
        own_tables = {n for n in sections if n.startswith((".data.", ".sdata.", ".rodata."))
                      and n.split(".", 2)[2] in self.symbols and mwo_sections.defined_objects(obj, n)}
        for sec, sz in sec_sizes.items():
            if not sz or not sec.startswith((".data.", ".sdata.")):
                continue
            kind, _, tail = sec[1:].partition(".")
            defs = mwo_sections.defined_objects(obj, sec)
            data_defs[sec] = [nm for _, nm in defs]
            first = defs[0][1] if defs and defs[0][0] == 0 else None
            ro_sec = f".rodata.{tail}" if f".rodata.{tail}" in sec_sizes and not mwo_sections.defined_objects(obj, f".rodata.{tail}") else None
            ro_addr = None
            if ro_sec and first in self.symbols and orig_bytes is not None and loads is not None:
                r_off = mwo_sections.data_rodata_offset(obj, sec, ro_sec)
                if r_off is not None:
                    ro_addr = orig_word_at(orig_bytes, loads, self.symbols[first] + r_off)
            rel_syms = mwo_sections.relocation_symbols(obj, sec)
            known = (set(self.func_addrs) | set(self.symbols) | set(data_defs[sec])
                     | {sec} | ({ro_sec} if ro_addr else set()) | {f'.rodata.{f}' for f in mine}
                     | {f'.text.{f}' for f in mine} | own_tables)
            if first and first in self.symbols and (not ro_sec or ro_addr) and rel_syms <= known:
                data_secs[sec] = (f".{kind}.{self.PREFIX}{first}", self.symbols[first])
                data_rel_syms.update(s for s in rel_syms if not s.startswith(".") and s not in mine)
                if ro_sec:
                    data_secs[ro_sec] = (f".rodata.{self.PREFIX}{first}", ro_addr)
            else:
                data_secs[sec] = None
                if ro_sec:
                    data_secs[ro_sec] = None
                self.dropped_syms.update(data_defs[sec])
        for sec, sz in sec_sizes.items():
            if not sz or not sec.startswith(".rodata.") or sec in data_secs:
                continue
            _, _, tail = sec[1:].partition(".")
            if tail.split(".", 1)[0] in text:
                continue
            defs = mwo_sections.defined_objects(obj, sec)
            data_defs[sec] = [nm for _, nm in defs]
            first = defs[0][1] if defs and defs[0][0] == 0 else None
            rel_syms = mwo_sections.relocation_symbols(obj, sec)
            known = set(self.func_addrs) | set(self.symbols) | set(data_defs[sec]) | {sec} | {f'.rodata.{f}' for f in mine}
            if first and first in self.symbols and rel_syms <= known:
                data_secs[sec] = (f".rodata.{self.PREFIX}{first}", self.symbols[first])
                data_rel_syms.update(s for s in rel_syms if not s.startswith(".") and s not in mine)
            else:
                data_secs[sec] = None
                self.dropped_syms.update(data_defs[sec])
        ro_defs = {nm for f in mine if f'.rodata.{f}' in sec_sizes
                   for _, nm in mwo_sections.defined_objects(obj, f'.rodata.{f}')}
        sym_pairs = [(n, self.PREFIX + n)
                     for n in used | ro_defs | data_rel_syms | {nm for ds in data_defs.values() for nm in ds}]
        sym_pairs.extend((f, n) for f, n in names.items() if f != n)
        renames = obj.with_suffix(".renames")
        renames.write_text("".join(f"{old} {new}\n" for old, new in sorted(set(sym_pairs))))
        ro_renames = [f"--rename-section={sec}=.rodata.{n}{sec[len('.rodata.' + f):]}"
                      for f, n in names.items() if f != n
                      for sec in sections if sec == f".rodata.{f}" or sec.startswith(f".rodata.{f}.")]
        data_renames = [f"--rename-section={sec}={info[0]}" for sec, info in data_secs.items() if info]
        linked = obj.with_suffix(".linked.o")
        run([f"{CROSS}objcopy", f"--redefine-syms={renames}",
             *(f"--weaken-symbol={n}" for n in text if n not in mine),
             *(f"--rename-section=.text.{f}=.text.{n}" for f, n in names.items() if f != n and f".text.{f}" in sections),
             *ro_renames, *data_renames, obj, linked])
        live_data = {info[0]: info[1] for info in data_secs.values() if info}
        dropped_data = {sec for sec, info in data_secs.items() if not info}
        out, drop = {}, []
        for name, size in mwo_sections.sections(linked):
            kind, _, func = name[1:].partition(".")
            base_func = func.split(".", 1)[0]
            if name in live_data:
                DATA_PLACED.append((linked, name, live_data[name]))
            elif name in dropped_data:
                drop.append((linked, name))
            elif kind == "text" and func in names.values():
                out[func] = (linked, name, size)
            elif kind in ("text", "rodata") and func:
                own = next((f for f, n in names.items() if n == base_func), None)
                if kind == "rodata" and own and size:
                    if "." not in func:
                        if (src, own) not in self.jumps:
                            sys.exit(f"{self.path.relative_to(ROOT)}: no address for the read-only data of {own} ({src})")
                        JT_PLACED.append((linked, name, self.jumps[src, own]))
                else:
                    drop.append((linked, name))
            elif name in (".data", ".rodata", ".sdata", ".bss", ".sbss") and size:
                sys.exit(f"{src}: C data ({name}) isn't supported yet; keep data in asm")
        return out, drop

    def provides(self):
        merged = {**self.func_addrs, **self.symbols}
        return [(f"{self.PREFIX}{n} = {a:#x};" if n in self.dropped_syms else f"PROVIDE({self.PREFIX}{n} = {a:#x});")
                for n, a in sorted(merged.items())]


def run_as(src, obj):
    """Assemble src to obj. Newer binutils (2.45 on) read `-mabi=eabi` with the 64-bit register names, where $t0-$t3
    are other registers and $t4-$t7 do not exist, so the temporaries are given to it as numbers ($t0 = $8)."""
    text = src.read_text(errors="surrogateescape")
    numbered = obj.with_suffix(".numbered.s")
    numbered.write_text(re.sub(r"\$t([0-7])\b", lambda m: f"${8 + int(m[1])}", text), errors="surrogateescape")
    run([f"{CROSS}as", *AS_FLAGS, "-o", obj, numbered])
    numbered.unlink()


def assemble_sources(label, b):
    """Assemble a game's own .s files: code that was written in assembly (Sony's kernel call stubs, exception
    handlers, the start code). Each function sits in its own `.text.<name>` section, as the C functions do, so it is
    placed at its address the same way. Returns [(rel, obj, "own")]."""
    out = []
    for src, shared in sources(label, "*.s"):
        if shared:
            continue
        rel = src.relative_to(ROOT)
        obj = b / "c" / (rel.as_posix().replace("/", "_") + ".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        if not obj.exists() or obj.stat().st_mtime < src.stat().st_mtime:
            run_as(src, obj)
        out.append((rel, obj, "own"))
    # VU1 microprograms: data to the main CPU, one object each, placed at its symbol's address like C data
    for src, shared in sources(label, "*.vu"):
        rel = src.relative_to(ROOT)
        obj = b / "c" / (rel.as_posix().replace("/", "_") + ".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        if not obj.exists() or obj.stat().st_mtime < max(src.stat().st_mtime, Path(vu1asm.__file__).stat().st_mtime):
            listing = obj.with_suffix(".s")
            try:
                listing.write_text(vu1asm.gas(src))
            except ValueError as error:
                sys.exit(f"[{label}] {rel}: {error}")
            run_as(listing, obj)
        out.append((rel, obj, "shared" if shared else "own"))
    return out


def orig_word_at(orig_bytes, loads, vram_addr):
    for _, seg_vram, seg_start, objs, _ in loads:
        for _, sec, off in objs:
            if sec == ".text":
                continue
            if vram_addr >= seg_vram + off:
                pos = seg_start + (vram_addr - seg_vram)
                if 0 <= pos <= len(orig_bytes) - 4:
                    return struct.unpack_from("<I", orig_bytes, pos)[0]
    return None


def config_data_bounds(label):
    """Return [(lo_va, hi_va), ...] for initialized data subsegments of `label`."""
    key, _, target = label.partition(".")
    elf = VERSIONS[base_key(key)]["elf"]
    suffix = ".en" if key.endswith("en") else ""
    cfg_path = ROOT / "config" / elf / f"{target}{suffix}.yaml"
    if not cfg_path.exists():
        cfg_path = ROOT / "config" / elf / f"{target}.yaml"
    cfg = yaml.safe_load(cfg_path.read_text())
    out = []
    for seg in cfg["segments"]:
        if not isinstance(seg, dict) or seg.get("type") != "code":
            continue
        parts = [(p["start"], p["type"]) if isinstance(p, dict) else p[:2] for p in seg["subsegments"]]
        for (start, kind), (end, _) in zip(parts, parts[1:]):
            if kind in ("data", "rodata", "sdata") and end > start:
                out.append((seg["vram"] + start - seg["start"], seg["vram"] + end - seg["start"]))
    return out


_POOLED_DEF_RE = re.compile(
    r"^(?!(?:extern|static|typedef|struct\s+\w+\s*\{|enum\s+\w*\s*\{|#|\s|/\*|//))"
    r"[^\n;={]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]\n]*\]\s*)*(?:__attribute__\s*\(\([^)]*\)\)\s*)?=",
    re.M,
)


def _in_bounds(addr, bounds):
    return addr is not None and any(lo <= addr < hi for lo, hi in bounds)


def compile_sources(label, o, b, library, texts, source_paths=None, orig_bytes=None, loads=None):
    """Compile the target's C (`sources`) and the lender's sources `library` lists. Returns {name: (obj, section, size)}
    of the functions to link."""
    key, _, target = label.partition(".")
    english = key.endswith("en")
    vkey = base_key(key)
    known = symbol_lists(label)
    own_data_bounds = config_data_bounds(label)
    main_data_bounds = own_data_bounds if target == "main" else config_data_bounds(f"{key}.main")
    main_known = known if target == "main" else symbol_lists(f"{key}.main")
    overlay_known = {}
    out = {}
    cdir = ROOT / "tools/compilers"
    defines = [f"-DVERSION_{vkey.upper()}", *(["-DENGLISH"] if english else [])]
    links = None
    srcs, gcc_jobs, made = [], [], []
    files = [(src, "shared" if shared else "own") for src, shared in sources(label)]
    files += [(ROOT / path, "library") for path in sorted(library.funcs)]
    if target == "main":
        # Also compile overlay C sources that define initialized data pooled into `main`'s load segment.
        aliases = None
        for ov_mod in sorted(m for m in VERSIONS[vkey].get("overlays", {}) if m not in LIBRARY_SHARING):
            ov_label = f"{key}.{ov_mod}"
            if english and not (ROOT / "config" / VERSIONS[vkey]["elf"] / f"{ov_mod}.en.yaml").exists():
                ov_label = f"{vkey}.{ov_mod}"
            ov_syms = symbol_lists(ov_label)
            overlay_known[ov_mod] = ov_syms
            for src, is_sh in sources(f"{vkey}.{ov_mod}"):
                txt = src.read_text(errors="replace")
                cand_names = _POOLED_DEF_RE.findall(txt)
                if not cand_names:
                    continue
                if aliases is None:
                    aliases = {}
                    for hp in (ROOT / "include").rglob("*.h"):
                        for dm in re.finditer(r"^\s*#\s*define\s+(D_[0-9A-Fa-f]{8})\s+([A-Za-z_]\w*)\b",
                                              hp.read_text(errors="replace"), re.M):
                            aliases.setdefault(dm.group(2), []).append(dm.group(1))
                hit = False
                for nm in cand_names:
                    for qnm in (nm, *aliases.get(nm, ())):
                        va = resolve_data_sym(qnm, ov_syms, is_sh, vkey)
                        if va is None:
                            va = resolve_data_sym(qnm, known, is_sh, vkey)
                        if _in_bounds(va, own_data_bounds):
                            hit = True
                            break
                    if hit:
                        break
                if hit and csource.parse(src.relative_to(ROOT).as_posix(), txt).functions:
                    files.append((src, f"pooled:{ov_mod}:{'shared' if is_sh else 'own'}"))
    for src, origin in files:
        shared = origin == "shared"
        if shared and links is None:
            links = shared_links(label, texts)
        cc, flags = compiler_for(src, vkey)
        rel = src.relative_to(ROOT)
        prefix = "pooled_" if origin.startswith("pooled:") else ""
        raw = b / "c" / (prefix + rel.as_posix().replace("/", "_") + ".raw.o")
        obj = raw.with_name(raw.name.replace(".raw.o", ".o"))
        raw.parent.mkdir(parents=True, exist_ok=True)
        stamp = obj.with_suffix(".cmd")
        cmd = f"{cc} {flags} {' '.join(defines)}"
        key = object_key(rel, cmd, src)
        stamp_text = cmd + (f" key:{key}" if key else "")   # the skip list isn't part of it: weakening is redone below
        srcs.append((rel, obj, origin))
        weak, pre = obj.with_suffix(".weak"), obj.with_suffix(".pre")
        if weak.exists() and not pre.exists():   # weakened by an older build.py, which left no unweakened copy
            obj.unlink(missing_ok=True)
        if obj.exists() and stamp.exists() and stamp.read_text() == stamp_text and \
                (key or obj.stat().st_mtime >= src.stat().st_mtime):
            continue
        weak.unlink(missing_ok=True)
        pre.unlink(missing_ok=True)
        audit = None
        if key and cache_file(key).exists():
            if not os.environ.get("BUILD_CACHE_AUDIT"):
                cache_get(key, obj)
                stamp.write_text(stamp_text)
                continue
            audit = cache_file(key).read_bytes()
        if eegcc.is_eegcc(cc):
            # Sony's and CRI's libraries: GNU names each function's section itself (-ffunction-sections)
            gcc_jobs.append((cc, flags, str(rel), str(obj), defines))
            made.append((obj, key, audit, stamp, stamp_text))
            continue
        exe = cdir / cc / "mwccps2.exe"
        if not exe.exists():
            sys.exit(f"[{label}] compiler {cc} missing: python configure.py --compilers")
        env = dict(os.environ, MWCIncludes=".")
        r = run_mwcc(cdir, cc, exe, flags, defines, raw, rel, env)
        if r.returncode:
            sys.stderr.write(r.stdout + r.stderr)
            sys.exit(f"[{label}] {rel} failed to compile")
        mwo_sections.rename(raw, obj)
        made.append((obj, key, audit, stamp, stamp_text))
        stamp.write_text(stamp_text)
    failed = eegcc.run_batch(gcc_jobs)
    if failed:
        for objp, err in failed.items():
            Path(objp).with_suffix(".cmd").unlink(missing_ok=True)
            sys.stderr.write(err)
        sys.exit(f"[{label}] {len(failed)} ee-gcc file(s) failed to compile")
    for obj, key, audit, stamp, stamp_text in made:
        if audit is not None and obj.read_bytes() != audit:
            sys.exit(f"[{label}] build cache audit: {obj.name} differs from the cached object")
        if key and audit is None:
            cache_put(key, obj)
        stamp.write_text(stamp_text)
    srcs += assemble_sources(label, b)
    borrowed = {}
    for rel, obj, origin in srcs:
        if source_paths is not None:
            linked = obj.with_suffix(".linked.o") if origin == "library" else obj
            source_paths[linked] = rel.as_posix()
        shared = origin == "shared"
        # sections after symbols, not C names (`__asm__("name")` labels); a no-op once done, so an
        # object compiled by a run that stopped early still gets it
        mwo_sections.rename_to_symbols(obj)
        name_gnu_rodata(obj, rel, label)
        mwo_sections.name_table_references(obj)
        if origin == "library":
            funcs, drop = library.adapt(rel.as_posix(), obj, orig_bytes=orig_bytes, loads=loads)
            borrowed.update(funcs)
            DISCARDED.extend(drop)
            continue
        if origin.startswith("pooled:"):
            _, ov_mod, ov_sh = origin.split(":")
            ov_is_sh = ov_sh == "shared"
            ov_syms = overlay_known[ov_mod]
            mwo_sections.name_literals(obj)
            mwo_sections.number_rodata(obj)
            all_secs = mwo_sections.sections(obj)
            obj_funcs = {n[6:] for n, _ in all_secs if n.startswith(".text.")}
            sec_set = {n for n, _ in all_secs}
            for name, size in all_secs:
                if name.startswith(".text.") or (name.startswith(".rodata.") and name.split(".")[2] in obj_funcs):
                    DISCARDED.append((obj, name))
                elif name.startswith((".rodata.", ".data.", ".sdata.")) and size:
                    kind, _, sym = name[1:].partition(".")
                    base_sym = sym.rsplit(".", 1)[0] if "." in sym and sym.rsplit(".", 1)[1].isdigit() else sym
                    if kind == "rodata" and not mwo_sections.defined_objects(obj, name):
                        parent_sec = next((f"{k}.{base_sym}" for k in (".data", ".sdata")
                                           if f"{k}.{base_sym}" in sec_set), None)
                        p_addr = ((resolve_data_sym(base_sym, ov_syms, ov_is_sh, vkey)
                                   or resolve_data_sym(base_sym, known, ov_is_sh, vkey)) if parent_sec else None)
                        if not _in_bounds(p_addr, own_data_bounds):
                            DISCARDED.append((obj, name))
                            continue
                        r_off = mwo_sections.data_rodata_offset(obj, parent_sec, name)
                        addr = orig_word_at(orig_bytes, loads, p_addr + r_off) if (r_off is not None and orig_bytes is not None) else None
                        if not _in_bounds(addr, own_data_bounds):
                            DISCARDED.append((obj, name))
                            continue
                        DATA_PLACED.append((obj, name, addr))
                        continue
                    if base_sym != sym:
                        continue
                    addr = resolve_data_sym(sym, ov_syms, ov_is_sh, vkey) or resolve_data_sym(sym, known, ov_is_sh, vkey)
                    if not _in_bounds(addr, own_data_bounds):
                        for _, osym in mwo_sections.defined_objects(obj, name):
                            mwo_sections.undefine(obj, osym)
                        mwo_sections.undefine(obj, sym)
                        DISCARDED.append((obj, name))
                        continue
                    for st_val, other_sym in mwo_sections.defined_objects(obj, name):
                        other_addr = (resolve_data_sym(other_sym, ov_syms, ov_is_sh, vkey)
                                      or resolve_data_sym(other_sym, known, ov_is_sh, vkey))
                        if other_addr is None or other_addr != addr + st_val:
                            sys.exit(f"[{label}] {rel}: {other_sym} at +{st_val:#x} in {name} disagrees with symbol address")
                    DATA_PLACED.append((obj, name, addr))
            continue
        weak, pre = obj.with_suffix(".weak"), obj.with_suffix(".pre")
        if shared and not weak.exists():
            shutil.copyfile(obj, pre)   # the object as compiled: the skip list can change under it
        unlinked = sorted(n.split(".", 2)[2] for n, _ in mwo_sections.sections(obj)
                          if shared and n.startswith(".text.") and n.split(".", 2)[2] not in links)
        want = hashlib.sha1(" ".join(unlinked).encode()).hexdigest()
        if shared and (not weak.exists() or weak.read_text() != want):
            if weak.exists():
                shutil.copyfile(pre, obj)
            if unlinked:
                # their names stay defined here but weak: the asm's definitions are the ones every caller links to
                run([f"{CROSS}objcopy", *(f"--weaken-symbol={n}" for n in unlinked), obj])
            weak.write_text(want)
        mwo_sections.name_literals(obj)
        mwo_sections.number_rodata(obj)
        all_secs = mwo_sections.sections(obj)
        obj_funcs = {n[6:] for n, _ in all_secs if n.startswith(".text.")}
        for name, size in all_secs:
            if name.startswith(".text."):
                if shared and name[6:] not in links:
                    DISCARDED.append((obj, name))
                else:
                    out[name[6:]] = (obj, name, size)
            elif name.startswith(".rodata.") and name.split(".")[2] in obj_funcs:
                if shared and name.split(".")[2] not in links:
                    DISCARDED.append((obj, name))
                elif "." not in name[8:]:
                    JUMP_TABLES[name[8:]] = (obj, name, size)
            elif name.startswith((".rodata.", ".data.", ".sdata.")) and size:
                kind, _, sym = name[1:].partition(".")
                base_sym = sym.rsplit(".", 1)[0] if "." in sym and sym.rsplit(".", 1)[1].isdigit() else sym
                if target != "main" and target not in LIBRARY_SHARING:
                    chk_addr = (resolve_data_sym(base_sym, known, shared, vkey)
                                or resolve_data_sym(base_sym, main_known, shared, vkey))
                    if not _in_bounds(chk_addr, own_data_bounds) and _in_bounds(chk_addr, main_data_bounds):
                        for _, osym in mwo_sections.defined_objects(obj, name):
                            mwo_sections.undefine(obj, osym)
                        mwo_sections.undefine(obj, base_sym)
                        DISCARDED.append((obj, name))
                        continue
                if kind == "rodata" and not mwo_sections.defined_objects(obj, name):
                    sec_set = {n for n, _ in all_secs}
                    parent_sec = next((f"{k}.{base_sym}" for k in (".data", ".sdata")
                                       if f"{k}.{base_sym}" in sec_set), None)
                    parent_addr = resolve_data_sym(base_sym, known, shared, vkey) if parent_sec else None
                    r_off = mwo_sections.data_rodata_offset(obj, parent_sec, name) if parent_addr is not None else None
                    addr = orig_word_at(orig_bytes, loads, parent_addr + r_off) if (r_off is not None and orig_bytes is not None) else None
                    if not addr:
                        sys.exit(f"[{label}] {rel}: cannot locate string pool {name} for {parent_sec}")
                    DATA_PLACED.append((obj, name, addr))
                    continue
                if base_sym != sym:
                    continue
                addr = resolve_data_sym(sym, known, shared, vkey)
                if addr is None:
                    sys.exit(f"[{label}] {rel}: unknown address for C data section {name}")
                for st_val, other_sym in mwo_sections.defined_objects(obj, name):
                    other_addr = resolve_data_sym(other_sym, known, shared, vkey)
                    if other_addr is None or other_addr != addr + st_val:
                        sys.exit(f"[{label}] {rel}: {other_sym} at +{st_val:#x} in {name} disagrees with symbol address")
                DATA_PLACED.append((obj, name, addr))
            elif name in (".data", ".rodata", ".sdata", ".bss", ".sbss") and size or name.startswith((".bss.", ".sbss.")) and size:
                sys.exit(f"[{label}] {rel}: unsupported C section {name}; keep zero-initialized BSS in asm")
    if both := set(out) & set(borrowed):
        sys.exit(f"[{label}] given by the target's own C and by {library.path.name}: {', '.join(sorted(both))}")
    return {**out, **borrowed}


def split_text(text_s):
    """(header, [(addr, name, chunk_text)]) cut at splat's `nonmatching` markers."""
    src = text_s.read_text()
    parts = re.split(r"(?m)^(?=nonmatching )", src)
    pieces = []
    for p in parts[1:]:
        name = re.match(r"nonmatching ([\w.$]+)", p).group(1)
        a = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", p)
        pieces.append((int(a.group(1), 16), name, p))
    return parts[0], pieces


def hi_lo_addresses(text):
    """{symbol: address} from the %hi/%lo pairs' encoded immediates. File 2's asm names its twins of File 1's data
    after File 1's addresses, so a `D_<address>` name isn't always where the symbol is."""
    hi, lo = {}, {}
    for word, sym in re.findall(r"/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s+lui\s+\$\w+, %hi\(([\w.]+)\)", text):
        hi.setdefault(sym, int.from_bytes(bytes.fromhex(word), "little") & 0xFFFF)
    for word, sym in re.findall(r"/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s+\w+\s+[^\n]*%lo\(([\w.]+)\)", text):
        imm = int.from_bytes(bytes.fromhex(word), "little") & 0xFFFF
        lo.setdefault(sym, imm - 0x10000 if imm & 0x8000 else imm)
    return {s: (h << 16) + lo[s] for s, h in hi.items() if s in lo}


def shared_rodata(obj):
    """(function the object's one `.rodata.<function>` section is named after, {user: its offset into it}) for an
    ee-gcc object whose read-only data several functions use, or whose one user starts past its beginning (constants the
    compiler wrote out but the code never loads); None for any other object."""
    if obj not in SHARED_RODATA:
        names = {n for n, _ in mwo_sections.sections(obj)}
        secs = [n for n in names if n.startswith(".rodata.")]
        if len(secs) == 1 and ".text." + secs[0][len(".rodata."):] not in names:
            secs = []    # a const table in a section of its own: placed by its symbol
        offsets = mwo_sections.rodata_offsets(obj) if len(secs) == 1 else {}
        SHARED_RODATA[obj] = (secs[0][len(".rodata."):], offsets) if len(offsets) > 1 or any(offsets.values()) else None
    return SHARED_RODATA[obj]


def rodata_address(name, jobj, t, a, jsec=None, known=None, vkey=None, data_bounds=()):
    """Where the original keeps the read-only data (switch jump tables, string literals, or const tables) of C function
    `name`, whose asm is `t` at `a`."""
    undef = mwo_sections.undefined_symbols(jobj)
    # a global table in a read-only section of its own is placed by its symbol, so it isn't this function's
    own = {n[len(".rodata."):] for n, _ in mwo_sections.sections(jobj) if n.startswith(".rodata.") and n != jsec}
    excluded_syms = undef | mwo_sections.non_rodata_symbols(jobj) | (own - {name})
    at = hi_lo_addresses(t)
    obj_syms = {sym for _, sym in mwo_sections.defined_objects(jobj, jsec)} if jsec else set()
    def in_data(addr):
        return not data_bounds or any(lo <= addr < hi for lo, hi in data_bounds)

    sym_bases = {}
    for sym in excluded_syms:
        addr = at.get(sym)
        if addr is None and known is not None:
            addr = resolve_data_sym(sym, known, True, vkey)
            if addr is None:
                addr = resolve_data_sym(sym, known, False, vkey)
        if addr is not None:
            sym_bases[sym] = addr
    excluded_addrs = set(sym_bases.values())
    for sym, addend in mwo_sections.text_symbol_offsets(jobj, f".text.{name}"):
        if sym in sym_bases:
            excluded_addrs.add(sym_bases[sym] + addend)

    refs = sorted(addr for addr in ({at[s] for s in obj_syms if s in at} |
                  {at.get(s_, int(a_, 16)) for s_, a_ in
                   re.findall(r"%hi\(((?:jtbl|D)_([0-9A-F]{8}))\)", t)
                   if s_ not in excluded_syms and at.get(s_, int(a_, 16)) not in excluded_addrs})
                  if in_data(addr))
    if not refs:
        refs = sorted(addr for sym, addr in at.items()
                      if sym not in excluded_syms and addr not in excluded_addrs and addr % 4 == 0
                      and in_data(addr))
    if not refs:
        sys.exit(f"{name}: its C has read-only data (jump tables or strings) but I can't "
                 f"tell where the original's is")
    return refs[0]


def splice(text_s, vram, cfuncs, b, gp=None, known=None, vkey=None, data_bounds=()):
    """Replace C-provided functions in one asm text file. Returns ([(file, section, offset)], abs_syms)."""
    header, pieces = split_text(text_s)
    by_name = {n: a for a, n, _ in pieces}
    chosen = {}
    for name, (obj, sec, size) in cfuncs.items():
        if name in by_name:
            chosen[by_name[name]] = (obj, sec, name, size)
    if not chosen:
        return None, []
    cdir = b / "chunks"
    cdir.mkdir(parents=True, exist_ok=True)
    for old in cdir.glob(f"{text_s.stem}_*.s"):
        old.unlink()
    out, abs_syms, cur = [], [], None
    for a, n, t in pieces:
        if a in chosen:
            obj, sec, name, size = chosen[a]
            out.append((obj, sec, a - vram))
            place_literals(obj, name, a, t, gp)
            sh = shared_rodata(obj)
            if name in JUMP_TABLES:
                jobj, jsec, _ = JUMP_TABLES[name]
                # the section can start before the first data this function reads
                JT_PLACED.append((jobj, jsec, rodata_address(name, jobj, t, a, jsec, known, vkey, data_bounds) - (sh[1][name] if sh else 0)))
            elif sh and name in sh[1]:
                RODATA_CHECKS.append((obj, f".rodata.{sh[0]}", name, sh[1][name], rodata_address(name, obj, t, a, f".rodata.{sh[0]}", known, vkey, data_bounds)))
            for lab, la in re.findall(r"(?m)^[jgd]label (\w+)\n(?:.*\n)*?\s*/\* [0-9A-F]+ ([0-9A-F]{8})", t):
                if lab != name:
                    abs_syms.append((lab, int(la, 16)))
            cur = None
            continue
        if cur is None:
            cur = [a, []]
            out.append((cur, ".text", a - vram))
        cur[1].append(t)
    files = []
    for item, sec, off in out:
        if isinstance(item, list):
            f = cdir / f"{text_s.stem}_{item[0]:08X}.s"
            body = "".join(item[1])
            # a data label splat ends past a C function (the DNAS overlays' data in .text) starts in another
            # chunk: its end can't size it here
            starts = set(re.findall(r"(?m)^[gad]label (\S+)$", body))
            body = re.sub(r"(?m)^end(?:d)?label (\S+)\n", lambda m: m.group(0) if m.group(1) in starts else "", body)
            f.write_text(header + body)
            files.append((f, sec, off, False))
        else:
            files.append((item, sec, off, True))
    return files, abs_syms


def assemble(src, b):
    obj = b / "obj" / src.name.replace(".s", ".o")
    if src.parent.name == "data":
        obj = b / "obj" / "data" / src.name.replace(".s", ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    if not obj.exists() or obj.stat().st_mtime < src.stat().st_mtime:
        run_as(src, obj)
    return obj


# {program: {function}} for switches whose instructions match but whose compiled table points at
# different labels. They keep the original table and earn no data credit. None are left.
ASM_GAME_TABLES = {}
PROGRAM_ALIGN = 128


@functools.cache
def source_words():
    """Every name the C of both games and the libraries mentions."""
    return frozenset(w for top in ("src", "libraries") for pattern in ("*.c", "*.h") for f in (ROOT / top).rglob(pattern)
                     for w in re.findall(r"[A-Za-z_]\w*", f.read_text(errors="replace")))


def game_tables(tables):
    """Expand per-function rodata. A function may own multiple aligned switch or literal sections."""
    exact = {(obj, sec) for obj, sec, _ in tables}
    expanded = []
    for obj, sec, address in sorted(tables, key=lambda t: t[2]):
        aligns = mwo_sections.section_alignments(obj)
        matches = [(s, size) for s, size in mwo_sections.sections(obj)
                   if s == sec or (s.startswith(sec + ".") and (obj, s) not in exact)]
        if not matches:
            sys.exit(f"{obj}: invalid game table {sec} at {address:#x}")
        for idx, (s, size) in enumerate(matches):
            align = aligns.get(s, 16)       # a 2-byte variable may start between two words
            if idx:
                align = max(align, 4)
                address = (address + align - 1) & ~(align - 1)
            if size <= 0 or address % align:
                sys.exit(f"{obj}: invalid or overlapping game table {s} at {address:#x}")
            expanded.append((obj, s, address, size))
            address += size
    result = sorted(expanded, key=lambda t: t[2])
    for prev, cur in zip(result, result[1:]):
        if cur[2] < prev[2] + prev[3]:
            sys.exit(f"{cur[0]}: invalid or overlapping game table {cur[1]} at {cur[2]:#x} "
                     f"(after {prev[1]} of {prev[0].name}, {prev[2]:#x}+{prev[3]:#x})")
    return result


def splice_game_data(src, live, tables, b, vram, off, abs_syms, section=".data", pads=None, end_align=0,
                     overlay=False, named=None):
    """Keep the original data object's bytes and relocations around live C data sections."""
    base_obj = assemble(src, b)
    sub_vram = vram + off
    sub_size = dict(mwo_sections.sections(base_obj))[section]
    sub_tables = [t for t in tables if sub_vram <= t[2] < sub_vram + sub_size]
    if not sub_tables:
        return [(base_obj, section, off)]
    out_obj = b / "chunks" / f"{src.stem}_spliced.o"
    exact = {(obj, sec) for obj, sec, _ in live}
    return mwo_sections.splice_data_elf(base_obj, section, sub_tables, out_obj, sub_vram, vram, abs_syms, exact=exact,
                                        pads=pads, end_align=end_align, overlay=overlay, named=named)


def verify_game_tables(link_map, tables):
    """Require every live C data section in .load0 with its exact object, address and size."""
    text = link_map.read_text().split("\n.load0 ", 1)[1].split("\n.load0_bss", 1)[0]
    entries = re.findall(r"^ (\.(?:rodata|data|sdata)\.\S+)\s+(0x\w+)\s+(0x\w+) (\S+)$", text, re.M)
    actual = [(ROOT / obj, sec, int(a, 16), int(n, 16)) for sec, a, n, obj in entries]
    if actual != tables:
        sys.exit(f"{link_map}: linked game tables differ from the expected input sections")


def build_target(label, cfgp, quiet=False, report=None):
    LINKED_RODATA.clear()
    LINKED_PADDING.clear()
    cfg = yaml.safe_load(cfgp.read_text())
    o = cfg["options"]
    orig, asm, b = ROOT / o["target_path"], ROOT / o["asm_path"], ROOT / o["build_path"]
    if not orig.exists() or not asm.exists():
        sys.exit(f"[{label}] missing {orig.relative_to(ROOT) if not orig.exists() else asm.relative_to(ROOT)}: "
                 "run configure.py first")
    b.mkdir(parents=True, exist_ok=True)
    loads = load_segments(cfg, asm)
    srcs = [s for *_, objs, _ in loads for s, _, _ in objs] + [s for *_, bss in loads for s, _, _ in bss]
    missing = [s for s in srcs if not s.exists()]
    if missing:
        sys.exit(f"[{label}] splat did not produce {missing[0].relative_to(ROOT)}")
    # Phase 2: C functions replace their asm, pinned at the same address
    JUMP_TABLES.clear()
    JT_PLACED.clear()
    DATA_PLACED.clear()
    DISCARDED.clear()
    LIT_PLACED.clear()
    LIT_USES.clear()
    RODATA_CHECKS.clear()
    SHARED_RODATA.clear()
    texts = text_files(loads)
    library = Library(label, texts)
    source_paths = {} if report else None
    orig_bytes = orig.read_bytes()
    cfuncs = compile_sources(label, o, b, library, texts, source_paths, orig_bytes, loads)
    abs_syms, n_c, c_bytes = [], 0, 0
    if cfuncs:
        new_loads = []
        for name, vram, start, objs, bss in loads:
            new_objs = []
            for s_, sec, off in objs:
                files = None
                if sec == ".text":
                    seg_end = bss[0][2] if bss and bss[0][2] else vram + len(orig_bytes) - start
                    dbounds = [(vram + o_, vram + objs[idx + 1][2] if idx + 1 < len(objs) else seg_end)
                               for idx, (_, sec_, o_) in enumerate(objs) if sec_ != ".text"]
                    files, syms = splice(s_, vram + off, cfuncs, b, o.get("gp_value"), symbol_lists(label), base_key(label.partition(".")[0]), dbounds)
                    abs_syms += syms
                if files is None:
                    new_objs.append((s_, sec, off))
                    continue
                for f, fsec, foff, is_c in files:
                    new_objs.append((f, fsec, off + foff))
                    if is_c:
                        n_c += 1
                        c_bytes += next(v[2] for v in cfuncs.values() if v[1] == fsec)
            new_loads.append((name, vram, start, new_objs, bss))
        loads = new_loads
        for jobj, jsec, fn, off, want in RODATA_CHECKS:
            have = next((ja for o_, s_, ja in JT_PLACED if o_ == jobj and s_ == jsec), None)
            if have is None or have + off != want:
                sys.exit(f"[{label}] {fn}: its read-only data sits {off:#x} into {jsec}'s section, which is placed at "
                         f"{have if have is None else hex(have)}; the original has it at {want:#x}")
        missing = set(cfuncs) - {sec[6:] for *_, objs, _ in loads for _, sec, _ in objs if sec.startswith(".text.")}
        if missing:
            sys.exit(f"[{label}] C functions not found in the asm: {', '.join(sorted(missing))}")
    srcs = [s_ for *_, objs, _ in loads for s_, sec, _ in objs if not sec.startswith(".text.")] + \
           [s_ for *_, bss in loads for s_, _, _ in bss]
    with ThreadPoolExecutor(max_workers=int(os.environ.get("BUILD_JOBS", "3"))) as ex:
        objmap = dict(zip(srcs, ex.map(lambda s_: assemble(s_, b), srcs)))
    for *_, objs, _ in loads:
        for s_, sec, _ in objs:
            if sec.startswith(".text."):
                objmap[s_] = s_

    known_syms = symbol_lists(label)
    vkey_bt = base_key(label.partition(".")[0])
    for jobj, jsec, ja in JT_PLACED:
        if jobj.name.endswith(".linked.o"):
            continue
        for st_val, sym in mwo_sections.defined_objects(jobj, jsec):
            sym_addr = resolve_data_sym(sym, known_syms, True, vkey_bt) or resolve_data_sym(sym, known_syms, False, vkey_bt)
            if sym_addr is not None and sym_addr != ja + st_val:
                sys.exit(f"[{label}] {sym} at +{st_val:#x} in {jsec} ({ja + st_val:#x}) disagrees with {sym_addr:#x}")
    if not label.partition(".")[0].endswith("en"):
        live, noload, by_addr = [], [], {}
        fallback = ASM_GAME_TABLES.get(label, ())
        ordered_jt = sorted(JT_PLACED, key=lambda t: (t[2], str(t[0]), t[1]))
        for is_jt, (obj, sec, addr) in [(False, x) for x in DATA_PLACED] + [(True, x) for x in ordered_jt]:
            name = sec.removeprefix(".rodata.")
            if is_jt and name in fallback:
                noload.append((obj, sec, addr))
                continue
            # Split files from one retail TU can emit identical pooled string literals at the same address.
            if addr in by_addr:
                prev_obj, prev_sec = by_addr[addr]
                exact_set = {(o, s) for o, s, _ in DATA_PLACED}
                prev_subs = [s for s, _ in mwo_sections.sections(prev_obj)
                             if s == prev_sec or (s.startswith(prev_sec + ".") and (prev_obj, s) not in exact_set)]
                cur_subs = [s for s, _ in mwo_sections.sections(obj)
                            if s == sec or (s.startswith(sec + ".") and (obj, s) not in exact_set)]
                if (len(prev_subs) == len(cur_subs) == 1
                        and not mwo_sections.has_relocations(prev_obj, prev_sec)
                        and not mwo_sections.has_relocations(obj, sec)
                        and mwo_sections.section_bytes(prev_obj, prev_sec) == mwo_sections.section_bytes(obj, sec)):
                    noload.append((obj, sec, addr))
                    continue
            by_addr[addr] = (obj, sec)
            live.append((obj, sec, addr))
    else:
        live, noload = [], JT_PLACED + DATA_PLACED
    tables = game_tables(live)
    noload_tables = [sub for entry in noload for sub in game_tables([entry])]
    spliced_tables = 0
    pads = []
    # names the code uses: a label splat made that is in none of it is no object of its own
    named = source_words().union(*(mwo_sections.undefined_symbols(objmap[s]) for *_, objs, _ in loads
                                   for s, sec, _ in objs if sec == ".text"))
    ld = ["SECTIONS", "{"]
    if o.get("gp_value") is not None:
        ld.append(f"    _gp = {o['gp_value']:#x};")
    for name, vram, _, objs, bss in loads:
        # SUBALIGN(1): every piece is pinned to its original offset, so the 16-byte
        # section alignment gas gives MIPS objects must not move it
        ld.append(f"    .{name} {vram:#x} : SUBALIGN(1) {{")
        for n_obj, (s, sec, off) in enumerate(objs):
            pieces = [(objmap[s], sec, off)]
            aligned = {}
            if tables and sec in (".data", ".rodata", ".sdata"):
                sub_vram = vram + off
                sub_size = dict(mwo_sections.sections(objmap[s]))[sec]
                sub_tables = [t for t in tables if sub_vram <= t[2] < sub_vram + sub_size]
                if sub_tables:
                    spliced_tables += len(sub_tables)
                    # a program's file is rounded up to PROGRAM_ALIGN
                    last = n_obj == len(objs) - 1 and name == loads[-1][0]
                    found = []
                    pieces = splice_game_data(s, live, sub_tables, b, vram, off, abs_syms, sec, found,
                                              PROGRAM_ALIGN if last else 0, not label.endswith(".main"), named)
                    aligned = {address + size - vram: align for address, size, align in found}
                    pads += found
            for obj, section, offset in pieces:
                # the linker makes the zeros before this object itself, from the object's own alignment
                where = f"ALIGN({aligned.pop(offset)})" if offset in aligned else f"{offset:#x}"
                ld.append(f"        . = {where};")
                ld.append(f"        {obj.relative_to(ROOT)}({section});")
            ld += [f"        . = ALIGN({align});" for align in aligned.values()]
        ld.append("    }")
        for s, sec, bvram in bss:
            at = f"{bvram:#x} " if bvram is not None else ""
            ld.append(f"    .{name}_bss {at}(NOLOAD) : {{ {objmap[s].relative_to(ROOT)}({sec}); }}")
    if spliced_tables != len(tables):
        sys.exit(f"[{label}] {len(tables) - spliced_tables} live data section(s) fell outside data subsegments")
    for idx, (jobj, jsec, ja, _) in enumerate(noload_tables):
        ld.append(f"    .jt{idx}_{jsec.replace('.', '_')} {ja:#x} (NOLOAD) : SUBALIGN(1) {{ {jobj.relative_to(ROOT)}({jsec}); }}")
    for n, ((lobj, lsec), la) in enumerate(sorted(LIT_PLACED.items(), key=lambda kv: kv[1])):
        ld.append(f"    .lit{n} {la:#x} (NOLOAD) : SUBALIGN(1) {{ {lobj.relative_to(ROOT)}({lsec}); }}")
    ld += [f"    /DISCARD/ : {{ {obj.relative_to(ROOT)}({sec}) }}" for obj, sec in DISCARDED]
    # .discard.*: code a library file needs only to compile to the game's bytes (a donor's same-TU stubs)
    ld += ["    /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.gnu.attributes) *(.comment) *(.mdebug*)"
           " *(.mwcats*) *(.rel.mwcats*) *(.rel.pdr) *(.note*) *(.discard.*) *(.lit.*) }",
           "}"] + [f"PROVIDE({lab} = {la:#x});" for lab, la in abs_syms] + c_addr_syms(label) + library.provides() + [""]
    script = b / "link.ld"
    script.write_text("\n".join(ld))
    extra = []
    for auto in ("undefined_syms_auto_path", "undefined_funcs_auto_path"):
        if o.get(auto) and (ROOT / o[auto]).exists():
            extra += ["-T", o[auto]]
    linked = b / "linked.elf"
    run([f"{CROSS}ld", "-EL", *extra, "-T", script.relative_to(ROOT), "-Map", b / "link.map",
         "--no-check-sections", "-o", linked])

    data = orig_bytes
    out = bytearray(data)          # header and non-loaded tail stay as in the original
    first = min(start for _, _, start, _, _ in loads)
    tail = next((s["start"] for s in cfg["segments"] if isinstance(s, dict) and s.get("name") == "elf_tail"),
                len(data))
    out[first:tail] = bytes(tail - first)
    ranges = []
    for i, (name, vram, start, _, _) in enumerate(loads):
        nxt = loads[i + 1][2] if i + 1 < len(loads) else tail
        binf = b / f"{name}.bin"
        run([f"{CROSS}objcopy", "-O", "binary", "-j", f".{name}", linked, binf])
        blob = binf.read_bytes()
        if start + len(blob) > nxt:
            sys.exit(f"[{label}] {name} is {len(blob):#x} bytes and overruns the next segment")
        out[start:start + len(blob)] = blob
        ranges.append((vram, vram + len(blob), start))
    (b / Path(o["target_path"]).name).write_bytes(out)
    if bad := literal_mismatches(label, out, ranges):
        print(f"[{label}] MISMATCH: C constants differ from the original's:\n  " + "\n  ".join(bad))
        return False

    cnote = f"  ({n_c} functions from C, {c_bytes:,} bytes)" if n_c else ""
    if out == data:
        if tables:
            verify_game_tables(b / "link.map", tables)
            LINKED_RODATA.extend(tables)
            LINKED_PADDING.extend(sorted(pads))
        if report:
            report(label, texts, cfuncs, source_paths)
        if not quiet:
            print(f"[{label}] OK   {hashlib.sha1(out).hexdigest()}  {len(out):>9,} bytes{cnote}")
        return True
    diff = next(i for i in range(len(data)) if out[i] != data[i])
    where = ""
    for name, vram, start, _, _ in loads:
        if diff >= start:
            where = f" ({name}, vram {vram + diff - start:#x})"
    print(f"[{label}] MISMATCH at file offset {diff:#x}{where}; see {(b / 'link.map').relative_to(ROOT)}{cnote}")
    return False


def targets(versions, wanted):
    """(label, config) for every target: <key>.<target>, plus <key>en.<target> for the English patch."""
    out = []
    for key, ver in versions.items():
        cdir = ROOT / "config" / ver["elf"]
        names = ["main", *ver.get("overlays", {})]
        for variant, suffix in ((key, ""), (f"{key}en", ".en")):
            for t in names:
                label, cfgp = f"{variant}.{t}", cdir / f"{t}{suffix}.yaml"
                if wanted and variant not in wanted and label not in wanted:
                    continue
                if suffix and cfgp.exists() and not wanted:
                    # English targets only when the user has a patched image in orig/<ELF>/english/
                    tp = yaml.safe_load(cfgp.read_text())["options"]["target_path"]
                    if not (ROOT / tp).exists():
                        continue
                if cfgp.exists() or (wanted and not suffix):
                    out.append((label, cfgp))
    known = set(versions) | {f"{k}en" for k in versions} | {l for l, _ in out}
    unknown = set(wanted) - known
    if unknown:
        sys.exit(f"unknown target(s): {', '.join(sorted(unknown))}")
    return out


VERSIONS = json.loads((ROOT / "config/versions.json").read_text())


def main():
    versions = VERSIONS
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("targets", nargs="*",
                    help="f1, f2, f1en, f2en, f1.main, f2en.game, ... (default: everything configured)")
    ap.add_argument("--keep-going", action="store_true", help="build every target even after a mismatch")
    a = ap.parse_args()
    ok = True
    for label, cfgp in targets(versions, a.targets):
        if not cfgp.exists():
            sys.exit(f"[{label}] {cfgp.relative_to(ROOT)} missing: run configure.py first")
        good = build_target(label, cfgp)
        ok &= good
        if not good and not a.keep_going:
            break
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
