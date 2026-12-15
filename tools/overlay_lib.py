#!/usr/bin/env python3
"""Find the functions one overlay shares with another overlay's matched C, and write the list tools/build.py links
them from.

netdnas and nethttp both statically link the same crypto library. nethttp's copy is built from C; this looks for each
of those functions in netdnas (the same instruction words, outside the fields the object's relocations fill), reads
from netdnas's own words where every symbol the C uses is there, and writes:

    config/<ELF>/netdnas.lib.txt              what tools/build.py links from nethttp's sources into netdnas
    config/<ELF>/netdnas.lib.symbol_addrs.txt  function starts the splitter needs there (netdnas.yaml reads it)

The lists only propose: tools/build.py's byte comparison is the check.

    python -I tools/overlay_lib.py f1 netdnas nethttp     # after building f1.nethttp and f1.netdnas
    python -m splat split config/SLPM_654.28/netdnas.yaml  # splits netdnas at the new starts; then delete
                                                           # build/SLPM_654.28/netdnas/{obj,chunks}

To make the lists afresh, empty netdnas.lib.symbol_addrs.txt, delete netdnas.lib.txt, split and build netdnas first.
"""
import bisect
import collections
import json
import re
import struct
import sys
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import folders  # noqa: E402
import mwo_sections  # noqa: E402

R_26, R_HI16, R_LO16, R_GPREL16, R_LITERAL = 4, 5, 6, 7, 8
MASKS = {R_26: 0xFC000000, R_HI16: 0xFFFF0000, R_LO16: 0xFFFF0000, R_GPREL16: 0xFFFF0000, R_LITERAL: 0xFFFF0000}
SHN_UNDEF, SHN_RESERVED, STB_LOCAL, STT_SECTION = 0, 0xFF00, 0, 3
SYMBOL_LINE = re.compile(r"^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")


def object_name(src):
    """What tools/build.py calls the object of a source file"""
    return src.relative_to(ROOT).as_posix().replace("/", "_") + ".o"


def s16(v):
    return ((v & 0xFFFF) ^ 0x8000) - 0x8000


class Obj:
    """The parts of an ELF32 LE object this needs: sections, symbols and relocations."""

    def __init__(self, path):
        d = self.d = path.read_bytes()
        shoff, = struct.unpack_from("<I", d, 0x20)
        esz, n, strn = struct.unpack_from("<HHH", d, 0x2E)
        self.sh = [struct.unpack_from("<10I", d, shoff + i * esz) for i in range(n)]
        so = self.sh[strn][4]
        self.names = [d[so + s[0]:d.index(b"\0", so + s[0])].decode() for s in self.sh]
        self.syms = []
        for s in self.sh:
            if s[1] == 2:
                st = self.sh[s[6]][4]
                for k in range(s[5] // 16):
                    nm, val, _, info, _, shx = struct.unpack_from("<IIIBBH", d, s[4] + k * 16)
                    name = d[st + nm:d.index(b"\0", st + nm)].decode()
                    if not name and info & 15 == STT_SECTION:
                        name = self.names[shx]
                    self.syms.append((name, val, info >> 4, info & 15, shx))

    def words(self, name):
        s = self.sh[self.names.index(name)]
        return list(struct.unpack(f"<{s[5] // 4}I", self.d[s[4]:s[4] + s[5]]))

    def relocs(self, name):
        """[(word index, symbol, type)] of section `name`"""
        i = self.names.index(name)
        out = []
        for s in self.sh:
            if s[1] == 9 and s[7] == i:
                for k in range(s[5] // 8):
                    off, info = struct.unpack_from("<II", self.d, s[4] + k * 8)
                    out.append((off // 4, self.syms[info >> 8], info & 255))
        return out


class Overlay:
    def __init__(self, key, target):
        ver = json.loads((ROOT / "config/versions.json").read_text())[key]
        self.key, self.elf, self.target = key, ver["elf"], target
        cfg = yaml.safe_load((ROOT / "config" / self.elf / f"{target}.yaml").read_text())
        o = cfg["options"]
        self.symbol_lists = o["symbol_addrs_path"]
        code = next(s for s in cfg["segments"] if isinstance(s, dict) and s.get("type") == "code")
        self.gp = o["gp_value"]
        self.asm = ROOT / o["asm_path"]
        self.build = ROOT / o["build_path"]
        data = (ROOT / o["target_path"]).read_bytes()
        mwo_text = struct.unpack_from("<I", data, 12)[0]
        self.base = code["vram"]
        # one asm file per `asm` subsegment (a data subsegment inside the code, as File 1's netdnas has, splits it)
        self.texts = [self.asm / f"{sub[2]}.s" for sub in code["subsegments"]
                      if not isinstance(sub, dict) and sub[1] == "asm"]
        self.words = list(struct.unpack_from(f"<{mwo_text // 4}I", data, code["start"]))

    def pieces(self):
        """{address: name} of splat's function pieces"""
        text = "".join(t.read_text() for t in self.texts)
        out = {}
        for p in re.split(r"(?m)^(?=nonmatching )", text)[1:]:
            name = re.match(r"nonmatching ([\w.$]+)", p).group(1)
            out[int(re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", p).group(1), 16)] = name
        return out

    def listed(self, without):
        """{name: address} of the symbol lists the splitter reads for this target, but for `without`"""
        out = {}
        for f in self.symbol_lists:
            if f != without:
                for line in (ROOT / f).read_text().splitlines():
                    if m := SYMBOL_LINE.match(line):
                        out[m.group(1)] = int(m.group(2), 16)
        return out

    def own_c(self):
        """The functions the target's own and shared C define, linked or held back, from the last build's objects"""
        out = set()
        for owner in (folders.BOTH, self.elf):
            for src in folders.sources(owner, self.target):
                obj = self.build / "c" / object_name(src)
                if obj.exists():
                    out.update(n[len(".text."):] for n, _ in mwo_sections.sections(obj) if n.startswith(".text."))
        if not out:
            sys.exit(f"{self.build}: no compiled C: build {self.key}.{self.target} first")
        return out

    def linked_c(self):
        """[(object, section, address)] of the C functions the last build linked, from its link script"""
        script = (self.build / "link.ld").read_text()
        out = []
        for seg in re.finditer(r"(?ms)^    \.(\w+) (0x[0-9a-f]+) : SUBALIGN\(1\) \{(.*?)^    \}", script):
            vram = int(seg.group(2), 16)
            for off, obj, sec in re.findall(r"\. = (0x[0-9a-f]+);\s+(\S+/c/\S+\.o)\((\.text\.[\w$.]+)\);",
                                            seg.group(3)):
                out.append((obj, sec, vram + int(off, 16)))
        return out


class Func:
    def __init__(self, obj, path, sec, addr):
        self.obj, self.path, self.sec, self.addr = obj, path, sec, addr
        self.name = sec[len(".text."):]
        self.words = obj.words(sec)
        self.relocs = obj.relocs(sec)
        self.masks = [0xFFFFFFFF] * len(self.words)
        for i, _, kind in self.relocs:
            if kind not in MASKS:
                sys.exit(f"{path}: {self.name}: relocation type {kind} is not handled")
            self.masks[i] = MASKS[kind]
        while self.words and self.words[-1] == 0 and self.masks[-1] == 0xFFFFFFFF:
            self.words.pop()
            self.masks.pop()
        self.size = len(self.words)


def symbol_section(func, sym):
    """The name of the section of this object that holds a symbol, or "" for one it takes from elsewhere."""
    return func.obj.names[sym[4]] if SHN_UNDEF < sym[4] < SHN_RESERVED else ""


def symbol_offset(sym):
    """A symbol's offset into its section; a section symbol stands for the section itself."""
    return 0 if sym[3] == STT_SECTION else sym[1]


def symbol_key(func, sym):
    name, _, bind, _, shx = sym
    if shx == SHN_UNDEF or bind != STB_LOCAL:
        return name
    return (func.path, name)      # a static function or the file's read-only data, named by its section


def references(func, ov, pos):
    """{symbol key: address} the overlay's words at `pos` give each symbol the C uses, or None if they disagree."""
    out = {}
    his, last_hi = {}, {}
    pc = ov.base + pos * 4

    def put(key, value):
        value &= 0xFFFFFFFF
        return out.setdefault(key, value) == value

    for i, sym, kind in func.relocs:
        ours, theirs = func.words[i], ov.words[pos + i]
        key = symbol_key(func, sym)
        if kind == R_26:
            target = ((pc + i * 4 + 4) & 0xF0000000) | ((theirs & 0x3FFFFFF) << 2)
            if not put(key, target - ((ours & 0x3FFFFFF) << 2)):
                return None
        elif kind == R_HI16:
            his.setdefault(key, []).append((ours, theirs))
        elif kind == R_LO16:
            pending = his.pop(key, None)
            if pending:
                last_hi[key] = pending[-1]
            if key not in last_hi:
                return None
            for ho, ht in pending or [last_hi[key]]:
                value = ((ht & 0xFFFF) << 16) + s16(theirs)
                addend = ((ho & 0xFFFF) << 16) + s16(ours)
                if not put(key, value - addend):
                    return None
        else:
            if not put(key, ov.gp + s16(theirs) - s16(ours)):
                return None
    return out


def piece_names(ov, starts_list):
    """A function that gives the name the splitter uses, or will use, for a piece at an address."""
    pieces, taken = ov.pieces(), set(ov.listed(without=starts_list))
    if ov.key != "f1":      # File 1's address names mean File 1's functions in the shared C and lists
        for src in folders.sources(folders.BOTH, ov.target):
            taken.update(re.findall(r"\bfunc_[0-9A-F]{8}\b", src.read_text()))

    def name(address):
        if address in pieces:       # a piece the splitter already makes keeps its name
            return pieces[address]
        new = f"func_{address:08X}"
        return f"{ov.key}_{new}" if new in taken else new

    return name


def find(funcs, ov):
    """{func index: {position: references}}: every place in the overlay with the function's words"""
    index = collections.defaultdict(list)
    for p, w in enumerate(ov.words):
        index[w].append(p)
    out = {}
    for k, f in enumerate(funcs):
        full = [(len(index.get(w, ())), i) for i, (w, m) in enumerate(zip(f.words, f.masks)) if m == 0xFFFFFFFF]
        if not full:
            continue
        _, a = min(full)
        cands = {}
        for p in index.get(f.words[a], ()):
            p -= a
            if p < 0 or p + f.size > len(ov.words) or (ov.base + p * 4) % 8:
                continue
            if all(ov.words[p + i] & m == w & m for i, (w, m) in enumerate(zip(f.words, f.masks))):
                refs = references(f, ov, p)
                if refs is not None:
                    cands[p] = refs
        if cands:
            out[k] = cands
    return out


def solve(funcs, ov, cands):
    """{func index: position}, one position per function and one address per symbol."""
    address = lambda p: ov.base + p * 4
    by_name = {}
    for k, f in enumerate(funcs):
        by_name[f.name] = k
        by_name[(f.path, f".text.{f.name}")] = k
    # symbol addresses the clearly placed functions agree on
    votes = collections.defaultdict(collections.Counter)
    for k, c in cands.items():
        if len(c) == 1 and funcs[k].size >= 12:
            p, refs = next(iter(c.items()))
            for key, a in refs.items():
                votes[key][a] += 1
            votes[funcs[k].name][address(p)] += 1
    known = {key: v.most_common(1)[0][0] for key, v in votes.items()
             if len(v) == 1 or v.most_common(2)[0][1] > 2 * v.most_common(2)[1][1]}
    placed, taken = {}, {}
    order = sorted(range(len(funcs)), key=lambda k: funcs[k].addr)
    rank = {k: i for i, k in enumerate(order)}

    def fits(k, p):
        f, refs = funcs[k], cands[k][p]
        if p in taken:
            return False
        for name in (f.name, (f.path, f".text.{f.name}")):
            if name in known and known[name] != address(p):
                return False
        return all(known.get(key, a) == a for key, a in refs.items())

    def place(k, p):
        placed[k] = p
        taken[p] = k
        known.setdefault(funcs[k].name, address(p))
        for key, a in cands[k][p].items():
            known.setdefault(key, a)

    def beside(k, p):
        """whether a neighbour in the library's link order sits right beside this position"""
        i = rank[k]
        for step in (-1, 1):
            if not 0 <= i + step < len(order):
                continue
            n = order[i + step]
            if n not in placed:
                continue
            low, high = ((placed[n], p), (n, k)) if step < 0 else ((p, placed[n]), (k, n))
            gap = low[1] - (low[0] + funcs[high[0]].size)
            if 0 <= gap < 4 and not any(ov.words[low[1] - gap:low[1]]):
                return True
        return False

    while True:
        progress = False
        for strict in (True, False):
            for k, c in cands.items():
                if k in placed:
                    continue
                ok = [p for p in c if fits(k, p)]
                called = known.get(funcs[k].name)
                if len(ok) > 1 or (strict and ok and not (called or funcs[k].size >= 12)):
                    near = [p for p in ok if beside(k, p)]
                    if len(near) != 1:
                        continue
                    ok = near
                elif strict and ok and not (called or funcs[k].size >= 12 or beside(k, ok[0])):
                    continue
                if len(ok) == 1:
                    place(k, ok[0])
                    progress = True
            if progress:
                break
        if not progress:
            break
    # a function stays only if what it calls or reads inside its own file is placed where its words say
    while True:
        bad = []
        for k, p in placed.items():
            f = funcs[k]
            for _, sym, _ in f.relocs:
                key = symbol_key(f, sym)
                value = cands[k][p][key]
                section = symbol_section(f, sym)
                if section.startswith(".text."):
                    t = by_name.get((f.path, section))
                    wrong = t not in placed or address(placed[t]) != value - symbol_offset(sym)
                else:
                    t = by_name.get(key)
                    wrong = t in placed and address(placed[t]) != value
                if wrong:
                    bad.append(k)
                    break
        if not bad:
            return placed, known
        for k in bad:
            del taken[placed.pop(k)]
            del cands[k]


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    key, dest_name, lib_name = sys.argv[1:]
    dest, lib = Overlay(key, dest_name), Overlay(key, lib_name)
    sources = {object_name(src): src.relative_to(ROOT).as_posix() for owner in (folders.BOTH, lib.elf)
               for src in folders.sources(owner, lib_name)}
    objs = {}
    funcs = []
    for obj, sec, addr in lib.linked_c():
        if obj not in objs:
            objs[obj] = Obj(ROOT / obj)
        f = Func(objs[obj], sources[Path(obj).name], sec, addr)
        got = lib.words[(addr - lib.base) // 4:][:f.size]
        if any(g & m != w & m for g, w, m in zip(got, f.words, f.masks)):
            sys.exit(f"{f.path}: {f.name} is not {lib_name}'s bytes at {addr:#x}: rebuild {key}.{lib_name} first")
        funcs.append(f)
    cands = find(funcs, dest)
    # A function the destination's own C defines stays its own, even while a skip list holds it back (settle may
    # let it go again). A place the splitter cuts in two (a label it makes from a reference in the unsplit data)
    # can't take a function either.
    own, cuts, name_at = dest.own_c(), sorted(dest.pieces()), piece_names(dest, starts_list(dest))
    for k in list(cands):
        for p in list(cands[k]):
            a, e = dest.base + p * 4, dest.base + (p + funcs[k].size) * 4
            if name_at(a) in own or bisect.bisect_right(cuts, a) != bisect.bisect_left(cuts, e):
                del cands[k][p]
        if not cands[k]:
            del cands[k]
    placed, known = solve(funcs, dest, cands)
    report(key, funcs, dest, cands, placed, name_at)


def starts_list(ov):
    return f"config/{ov.elf}/{ov.target}.lib.symbol_addrs.txt"


def report(key, funcs, dest, cands, placed, name_at):
    address = lambda p: dest.base + p * 4
    print(f"{key}: {len(funcs)} library functions in C, {len(cands)} found in {dest.target}, {len(placed)} placed, "
          f"{sum(funcs[k].size for k in placed) * 4:,} bytes")
    lines, externs, jumps = [], {}, {}
    for k, p in sorted(placed.items(), key=lambda x: x[1]):
        f = funcs[k]
        lines.append(f"{address(p):#010x} {f.name} {f.path}")
        for _, sym, _ in f.relocs:
            name, value = sym[0], cands[k][p][symbol_key(f, sym)]
            if sym[4] == SHN_UNDEF:
                if externs.setdefault(name, value) != value:
                    sys.exit(f"{name} would be at {externs[name]:#x} and at {value:#x}")
            elif symbol_section(f, sym).startswith(".rodata"):
                start = value - symbol_offset(sym)
                if (known_start := jumps.setdefault((f.name, f.path), start)) != start:
                    sys.exit(f"{f.path}: {f.name}'s read-only data would be at {known_start:#x} and {start:#x}")
    starts = {}     # {address: size of the function that starts there, or None for the one after a function}
    for k, p in placed.items():
        end = p + funcs[k].size
        while end < len(dest.words) and dest.words[end] == 0:
            end += 1
        starts.setdefault(address(end), None)
        starts[address(p)] = funcs[k].size * 4
    listed = dest.listed(without=starts_list(dest))
    names = []
    for a in sorted(a for a in set(starts) - set(listed.values()) if a < address(len(dest.words))):
        size = f" size:{starts[a]:#x}" if starts[a] else ""      # keeps the splitter from cutting the function
        names.append(f"{name_at(a)} = {a:#010x}; // type:func{size}")
    (ROOT / starts_list(dest)).write_text("\n".join(
        [f"// Where the library functions of {dest.target}.lib.txt start and end, where no other list says.",
         "// Generated by tools/overlay_lib.py; don't edit."] + names) + "\n")
    out = ROOT / "config" / dest.elf / f"{dest.target}.lib.txt"
    head = [f"# Functions of {dest.target} built from another overlay's C: both overlays link the same library.",
            "# Generated by tools/overlay_lib.py; tools/build.py's byte comparison checks every line.",
            "#   <address here> <function> <source file>",
            "#   = <symbol the C uses> <its address here>",
            "#   jt <function> <address of its read-only data here> <source file>"]
    out.write_text("\n".join(head + lines + [f"= {n} {a:#010x}" for n, a in sorted(externs.items())] +
                             [f"jt {n} {a:#010x} {p}" for (n, p), a in sorted(jumps.items())]) + "\n")
    print(f"  {len(externs)} outside symbols, {len(jumps)} read-only data blocks, {len(names)} listed starts")


if __name__ == "__main__":
    main()
