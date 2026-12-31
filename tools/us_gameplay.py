#!/usr/bin/env python3
"""Compile existing gameplay C for US and PAL discs and link it into each loaded GAME.BIN.

Run python -I tools/us_gameplay.py --all-regions after staging the Japanese builds.
The JP gameplay overlay and main executable supply extra evidence for single-caller symbols.
Only a verified linker section earns credit. The disc supplies all gaps between code and switch tables.
"""
import argparse
import hashlib
import json
import os
import re
import struct
import sys
from bisect import bisect_right
from collections import defaultdict
from dataclasses import dataclass, replace
from functools import partial
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build
import folders
import bytematch
import mwo_sections
from outbreak_regions import VERSIONS, loaded_sections, unpack
from region_progress import REGIONS, game_starts, gameplay_tools, inventory

OUT = ROOT / "build/us"
US = REGIONS["US"]


def verified_source(row):
    """Reuse only existing C linked in the Japanese GAME.BIN, without editing its source."""
    path = Path(row["source"])
    return (row["status"] in ("shared", "version") and row["draft"] == "False"
            and path.suffix == ".c" and row["source"].startswith("src/")
            and folders.program_of(row["source"]) == "game")


def regional_flags(source):
    # The JP record buffer and the array of 0x60-byte actor records share
    # one label. On the regional discs their bases differ by 16 bytes.
    if source == "src/game/player/player_5.c":
        return " -DgNetMsg=actor_records"
    # JP pools these two floats. The regional overlay keeps private copies
    # beside the 6D actor's other constants.
    if source == "src/game/enemies/giant_spider/giant_spider.c":
        return " -DD_00239E14=enemy6d_min_drop -DD_00239D7C=enemy6d_turn_step"
    # The Japanese linker pooled full turns across enemies. Regional builds
    # keep distinct copies, each corroborated by calls within its own group.
    if source.startswith("src/game/enemies/zombie/"):
        return " -DkTwoPi=zombie_full_turn"
    if source.startswith("src/game/enemies/giant_bee/"):
        return " -DkTwoPi=giant_bee_full_turn"
    # Both Leechman grabs share the same local copy of 2 pi on each regional disc.
    if source == "src/game/enemies/leechman/leechman_6_f1.c":
        return " -DkTwoPi=leechman_full_turn"
    # The 60BD20 actor has its own minimum drop and full turn on regional discs.
    if source == "src/game/enemies/type_30/flight.c":
        return " -DD_00239E14=flight_min_drop -DkTwoPi=flight_full_turn"
    if source.startswith("src/game/enemies/type_30/"):
        return " -DkTwoPi=enemy30_full_turn"
    return ""


LOCAL_RODATA = ("@", ".rodata.")


def own_rodata(f, symbol):
    return symbol.startswith("@") or symbol == ".rodata." + f.name


@dataclass
class Function:
    name: str
    source: str
    obj: Path
    code: bytes
    relocations: list
    table: bytes
    local: set
    table_relocations: tuple = ()
    ro_symbols: tuple = ()
    game: str = ""
    jp_address: int = 0
    literals: tuple = ()
    tables: tuple = ()


def split_jump_tables(path):
    """Give each switch jump table of a multi-switch function its own .rodata.<func>.<n> section.

    mwo_sections.rename names every jump table right before .text.<func> as .rodata.<func>.
    When a function has two or more switch tables, distinct section names let GNU ld place each
    verified table independently. Single-switch functions keep .rodata.<func> unchanged.
    Returns {func_name: (("@<n>", section_name, table_bytes), ...)}.
    """
    d = bytearray(Path(path).read_bytes())
    assert d[:4] == b"\x7fELF" and d[4] == 1 and d[5] == 1, "ELF32 LE only"
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    shstr = bytearray(d[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def sec_name(idx):
        off = shdrs[idx][0]
        return shstr[off:shstr.index(b"\0", off)].decode()

    sym_idx = next((i for i, s in enumerate(shdrs) if s[1] == mwo_sections.SHT_SYMTAB), None)
    if sym_idx is None:
        return {}
    sym_sh = shdrs[sym_idx]
    str_sh = shdrs[sym_sh[6]]
    symtab = bytes(d[sym_sh[4]:sym_sh[4] + sym_sh[5]])
    strtab = bytes(d[str_sh[4]:str_sh[4] + str_sh[5]])

    def sym_name(idx):
        st_name, = struct.unpack_from("<I", symtab, idx * 16)
        return strtab[st_name:strtab.index(b"\0", st_name)].decode()

    at_by_sec = {}
    for k in range(len(symtab) // 16):
        st_name, st_value, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", symtab, k * 16)
        if st_value == 0 and (st_info & 0xf) == mwo_sections.STT_OBJECT and 0 < st_shndx < e_shnum:
            nm = strtab[st_name:strtab.index(b"\0", st_name)].decode()
            if nm.startswith("@"):
                at_by_sec[st_shndx] = nm

    rel_by_target = {s[7]: i for i, s in enumerate(shdrs) if s[1] == mwo_sections.SHT_REL}
    by_fn = defaultdict(list)
    for i, s in enumerate(shdrs):
        sname = sec_name(i)
        if sname.startswith(".rodata.") and i in rel_by_target:
            by_fn[sname[len(".rodata."):]].append(i)

    out = {}
    renamed = False
    for fn, sec_indices in by_fn.items():
        if len(sec_indices) < 2:
            continue
        entries = []
        ok = True
        for sec_i in sec_indices:
            sec = shdrs[sec_i]
            rel_sh = shdrs[rel_by_target[sec_i]]
            at_sym = at_by_sec.get(sec_i)
            if not at_sym or sec[5] == 0 or sec[5] % 4 or rel_sh[5] != (sec[5] // 4) * 8:
                ok = False
                break
            rels = []
            for off in range(rel_sh[4], rel_sh[4] + rel_sh[5], 8):
                r_off, r_info = struct.unpack_from("<II", d, off)
                rels.append((r_off, r_info & 0xff, sym_name(r_info >> 8)))
            if sorted(rels) != [(k, 2, fn) for k in range(0, sec[5], 4)]:
                ok = False
                break
            entries.append((sec_i, rel_by_target[sec_i], at_sym, bytes(d[sec[4]:sec[4] + sec[5]])))
        if not ok:
            continue
        fn_tables = []
        for sec_i, rel_i, at_sym, raw in entries:
            new_ro = f".rodata.{fn}.{at_sym[1:]}"
            new_rel = f".rel{new_ro}"
            shdrs[sec_i][0] = len(shstr)
            shstr += new_ro.encode() + b"\0"
            shdrs[rel_i][0] = len(shstr)
            shstr += new_rel.encode() + b"\0"
            fn_tables.append((at_sym, new_ro, raw))
            renamed = True
        out[fn] = tuple(fn_tables)

    if renamed:
        if len(d) % 4:
            d += bytes(4 - len(d) % 4)
        shdrs[e_shstrndx][4], shdrs[e_shstrndx][5] = len(d), len(shstr)
        d += shstr
        for i, s in enumerate(shdrs):
            struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
        Path(path).write_bytes(d)
    return out


def externalize_literals(path):
    """Rewrite per-function 4/8-byte @<n> float/double literal relocations to undefined global symbols.

    Under -sdatathreshold 0, MWCC emits non-immediate float and double constants as 4- or 8-byte
    unrelocated .rodata/.lit4/.lit8 sections owned by local @<n> symbols. Giving each function's
    reference its own undefined symbol lets table_matches and retail_evidence verify the exact
    IEEE-754 bytes in the retail overlay while GNU ld resolves the HI16/LO16 pair from link.ld.
    Returns {func_name: ((sym_name, literal_bytes), ...)}.
    """
    d = bytearray(Path(path).read_bytes())
    assert d[:4] == b"\x7fELF" and d[4] == 1 and d[5] == 1, "ELF32 LE only"
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    shstr = bytes(d[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]])

    def sec_name(idx):
        off = shdrs[idx][0]
        return shstr[off:shstr.index(b"\0", off)].decode()

    rel_targets = {s[7] for s in shdrs if s[1] == mwo_sections.SHT_REL}
    sym_idx = next((i for i, s in enumerate(shdrs) if s[1] == mwo_sections.SHT_SYMTAB), None)
    if sym_idx is None:
        return {}
    sym_sh = shdrs[sym_idx]
    str_idx = sym_sh[6]
    str_sh = shdrs[str_idx]
    symtab = bytearray(d[sym_sh[4]:sym_sh[4] + sym_sh[5]])
    strtab = bytearray(d[str_sh[4]:str_sh[4] + str_sh[5]])

    lit_by_sym = {}
    for k in range(len(symtab) // 16):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", symtab, k * 16)
        if st_value != 0 or st_info != mwo_sections.STT_OBJECT or not 0 < st_shndx < e_shnum:
            continue
        if st_shndx in rel_targets:
            continue
        sname = sec_name(st_shndx)
        if sname not in (".rodata", ".lit4", ".lit8") and not sname.startswith(".rodata."):
            continue
        sec = shdrs[st_shndx]
        if sec[5] not in (4, 8) or st_size not in (0, sec[5]) or sec[8] not in (4, 8):
            continue
        nm = strtab[st_name:strtab.index(b"\0", st_name)].decode()
        if not nm.startswith("@"):
            continue
        raw = bytes(d[sec[4]:sec[4] + sec[5]])
        if raw == bytes(len(raw)):
            continue
        lit_by_sym[k] = (nm[1:], raw)

    if not lit_by_sym:
        return {}

    tag = re.sub(r"\W", "_", Path(path).stem)
    out = {}
    rewrote = False
    for i, s in enumerate(shdrs):
        if s[1] != mwo_sections.SHT_REL:
            continue
        rname = sec_name(i)
        if not rname.startswith(".rel.text."):
            continue
        fn = rname[len(".rel.text."):]
        assigned = {}
        for off in range(s[4], s[4] + s[5], 8):
            r_offset, r_info = struct.unpack_from("<II", d, off)
            old_sym = r_info >> 8
            if old_sym not in lit_by_sym:
                continue
            num, raw = lit_by_sym[old_sym]
            if old_sym not in assigned:
                new_name = f"__lit_{tag}_{fn}_{num}"
                name_off = len(strtab)
                strtab += new_name.encode() + b"\0"
                new_sym_idx = len(symtab) // 16
                symtab += struct.pack("<IIIBBH", name_off, 0, 0, 0x10, 0, 0)
                assigned[old_sym] = (new_sym_idx, new_name, raw)
            new_sym_idx = assigned[old_sym][0]
            struct.pack_into("<II", d, off, r_offset, (new_sym_idx << 8) | (r_info & 0xff))
            rewrote = True
        if assigned:
            out[fn] = tuple((nm, raw) for _, nm, raw in sorted(assigned.values(), key=lambda x: x[1]))

    if rewrote:
        if len(d) % 4:
            d += bytes(4 - len(d) % 4)
        sym_sh[4], sym_sh[5] = len(d), len(symtab)
        d += symtab
        str_sh[4], str_sh[5] = len(d), len(strtab)
        d += strtab
        for i, s in enumerate(shdrs):
            struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
        Path(path).write_bytes(d)
    return out


PAL_OLD_BUILD, PAL_BUILD = "mwcps2-3.0b38-030307", "mwcps2-3.0b52-030722"
# What SLUS_207.65 v2.00 defines besides VERSION_F1_US, as region_objects.py does for the main and demo programs.
US_200 = "VERSION_F1_US_200"


def compile_gameplay(game, manifest, *, pal_actors=False, pal_sources=(), pal_enemy_ver=False, us_layout=False,
                     file2_region=None, pal_build=False, us_200=False):
    if us_200 and not (us_layout and game == "f1"):
        raise ValueError("the v2.00 variant is specific to the US layout of File 1")
    if pal_sources and game != "f2":
        raise ValueError("the PAL source overrides are specific to File 2")
    if pal_actors and game != "f1":
        raise ValueError("the PAL actor layout is specific to File 1")
    elf = build.VERSIONS[game]["elf"]
    path = ROOT / "config/progress" / (elf + ".csv")
    if bytematch.sha256(path) != manifest[elf]["audit"]:
        raise ValueError(f"{elf}: JP progress digest changed")
    rows = bytematch.staged_rows(path, game)["game"]
    files = defaultdict(set)
    japanese = {row["name"]: row["address"] for row in rows}
    for row in rows:
        if verified_source(row):
            files[row["source"]].add(row["name"])

    compilers = ROOT / "tools/compilers"
    output = ROOT / "build/pal" / game if pal_actors or pal_sources else OUT / game
    if pal_enemy_ver:
        output = output.with_name(game + "_ver")
    if us_layout:
        output = output.with_name(game + ("_us200" if us_200 else "_us"))
    if file2_region:
        if game != "f2":
            raise ValueError("the regional File 2 layout is specific to File 2")
        output = ROOT / "build" / file2_region.lower() / ("f2_layout_build" if pal_build else "f2_layout")
    output.mkdir(parents=True, exist_ok=True)
    for source, names in sorted(files.items()):
        if pal_sources and source not in pal_sources:
            continue
        if us_200 and US_200 not in (ROOT / source).read_text(errors="replace"):
            continue  # only a file that names the macro itself can differ from the build shared by both US discs
        cc, flags = build.compiler_for(ROOT / source, game)
        if pal_build:
            # The PAL disc of File 2 came later than the Japanese one. Where a Japanese file needs an earlier
            # build of the compiler, PAL code fits the July build that the rest of the game uses (the earlier builds
            # write `addi` for subtracted constants or jump tables where the PAL code has `addiu`). Same options otherwise.
            if cc == PAL_BUILD:
                continue
            cc = PAL_BUILD
        # The regional overlays use absolute loads for small globals that the JP
        # compiler addresses through GP, including the enemy route motion IDs.
        if "-sdatathreshold" not in flags:
            flags += " -sdatathreshold 0"
        flags += regional_flags(source)
        if pal_actors:
            flags += " -DVERSION_F1_PAL" + (" -DPAL_ENEMY_VER" if pal_enemy_ver else "")
        elif pal_sources:
            flags += " -DVERSION_F2_PAL"
        elif us_layout:
            flags += " -DVERSION_F1_US" + (" -D" + US_200 if us_200 else "")
        elif file2_region:
            flags += " -DVERSION_F2_" + file2_region
        exe = compilers / cc / "mwccps2.exe"
        obj = output / (source.replace("/", "_") + ".o")
        raw = obj.with_suffix(".raw.o")
        result = build.run_mwcc(compilers, cc, exe, flags, [f"-DVERSION_{game.upper()}"],
                                raw, source, dict(os.environ, MWCIncludes="."))
        if result.returncode and (pal_enemy_ver or (us_layout and not us_200) or file2_region):
            continue  # VER() of something that is not a number: no such variant
        if result.returncode:
            raise SystemExit(source + "\n" + result.stdout + result.stderr)
        mwo_sections.rename(raw, obj)
        mwo_sections.rename_to_symbols(obj)
        sections = dict(mwo_sections.sections(obj))
        # Like build.compile_sources, let the version-specific function take
        # precedence over an unselected definition from the shared file.
        if folders.owner(source) == folders.BOTH:
            unused = [s[6:] for s in sections if s.startswith(".text.") and s[6:] not in names]
            if unused:
                build.run([build.CROSS + "objcopy", *(f"--weaken-symbol={n}" for n in unused), obj])
        literals_by_fn = externalize_literals(obj)
        multi_tables = split_jump_tables(obj)
        sections = dict(mwo_sections.sections(obj))
        rels = defaultdict(list)
        for line in build.run([build.CROSS + "readelf", "-Wr", obj]).splitlines():
            if line.startswith("Relocation section "):
                section = line.split("'")[1].removeprefix(".rel")
            elif re.match(r"^[0-9a-fA-F]{8} ", line):
                offset, _, kind, _, symbol = line.split()
                rels[section].append((int(offset, 16), kind, symbol))
        symbols = build.run([build.CROSS + "readelf", "-Ws", obj])
        local = {line.split()[-1] for line in symbols.splitlines() if re.search(r"FUNC\s+LOCAL", line)}
        for name in sorted(names):
            text = ".text." + name
            table = ".rodata." + name
            code = mwo_sections.section_bytes(obj, text)
            if name in multi_tables:
                yield Function(name, source, obj, code, rels[text], b"", local,
                               game=game, jp_address=japanese[name],
                               literals=literals_by_fn.get(name, ()), tables=multi_tables[name])
                continue
            data = mwo_sections.section_bytes(obj, table) if table in sections and rels[table] else b""
            if data and sorted(rels[table]) != [(i, "R_MIPS_32", name) for i in range(0, len(data), 4)]:
                continue
            yield Function(name, source, obj, code, rels[text], data, local,
                           game=game, jp_address=japanese[name], literals=literals_by_fn.get(name, ()))


def shape(code):
    """Coarse search key only. Keep branch offsets, registers and operation order."""
    out = bytearray(code)
    for i, (word,) in enumerate(struct.iter_unpack("<I", code)):
        op = word >> 26
        if op in (2, 3):
            struct.pack_into("<I", out, 4 * i, word & 0xfc000000)
        elif op in (8, 9, 15, 24, 25, 30, 31) or op >= 32:
            struct.pack_into("<I", out, 4 * i, word & 0xffff0000)
    return bytes(out)


def references(function, block):
    """Read call targets and address relocations from a possible placement.

    MW pairs each R_MIPS_HI16 with the R_MIPS_LO16 right after it. GCC follows the MIPS ABI:
    one or more HI16 relocations of a symbol pair with its next LO16, and a later LO16
    with no HI16 before it reuses the last pair's HI16. Every HI16 must pair. Every other
    bit must agree with the compiler output, including immediate constants.
    """
    def word(data, off):
        return struct.unpack_from("<I", data, off)[0]

    def address(data, hi, lo):
        return ((word(data, hi) & 0xffff) << 16) + struct.unpack_from("<h", data, lo)[0]

    obj = function.code
    ignore = bytearray(len(obj))
    symbols = {}
    pending, last = defaultdict(list), {}
    for offset, kind, symbol in function.relocations:
        if kind == "R_MIPS_26":
            targets = [((word(block, offset) & 0x3ffffff) - (word(obj, offset) & 0x3ffffff)) * 4]
            struct.pack_into("<I", ignore, offset, 0x3ffffff)
        elif kind == "R_MIPS_HI16":
            pending[symbol].append(offset)
            continue
        elif kind == "R_MIPS_LO16":
            highs = pending.pop(symbol, None) or ([last[symbol]] if symbol in last else [])
            if not highs:
                return None
            last[symbol] = highs[-1]
            targets = [address(block, hi, offset) - address(obj, hi, offset) for hi in highs]
            for i in (*highs, offset):
                struct.pack_into("<H", ignore, i, 0xffff)
        else:
            return None
        for target in targets:
            if not 0x100000 <= target < 0x2000000 or symbols.setdefault(symbol, target) != target:
                return None
    if pending:
        return None
    if all(((a ^ b) & ~mask) == 0 for a, b, mask in zip(block, obj, ignore)):
        return symbols


def literals_match(f, refs, overlay, base, size):
    """Verify every compiler-emitted 4/8-byte float or double literal against the retail data."""
    for sym, value in f.literals:
        target = refs.get(sym)
        if not value or value == bytes(len(value)) or target is None or target % len(value):
            return False
        offset = target - base + 64
        if not 64 + size <= offset <= len(overlay) - len(value):
            return False
        if overlay[offset:offset + len(value)] != value:
            return False
    return True


def table_matches(f, start, refs, overlay, base, size):
    """Check every relocated case and float literal against the disc before using a placement."""
    if not literals_match(f, refs, overlay, base, size):
        return False
    if f.tables:
        if {name for name in refs if name.startswith("@")} != {sym for sym, _, _ in f.tables}:
            return False
        for sym, _, tbytes in f.tables:
            if not tbytes or len(tbytes) % 4:
                return False
            offset = refs[sym] - base + 64
            if not 64 + size <= offset <= len(overlay) - len(tbytes):
                return False
            for i, (delta,) in enumerate(struct.iter_unpack("<I", tbytes)):
                if (delta % 4 or delta >= len(f.code)
                        or struct.unpack_from("<I", overlay, offset + 4 * i)[0] != start + delta):
                    return False
        return True
    tables = [a for name, a in refs.items() if name.startswith("@")]
    if not f.table:
        return not tables
    if len(tables) != 1 or len(f.table) % 4:
        return False
    offset = tables[0] - base + 64
    if not 64 + size <= offset <= len(overlay) - len(f.table):
        return False
    for i, (delta,) in enumerate(struct.iter_unpack("<I", f.table)):
        if delta % 4 or delta >= len(f.code) or struct.unpack_from("<I", overlay, offset + 4 * i)[0] != start + delta:
            return False
    return True


def called_placements(functions, placed, base, text, starts, alignment, overlay=None, size=None):
    """Resolve small or repeated bodies from direct calls in uniquely placed functions."""
    calls = defaultdict(lambda: defaultdict(set))
    names = defaultdict(set)
    occupied = {f.name for _, f, _ in placed}
    ends = {a: a + len(f.code) for a, f, _ in placed}
    entries = sorted(ends)
    for start, caller, refs in placed:
        for offset, kind, name in caller.relocations:
            # A JAL with a nonzero addend can call an internal label.
            if kind != "R_MIPS_26" or struct.unpack_from("<I", caller.code, offset)[0] != 0x0c000000:
                continue
            address = refs[name]
            calls[name][address].add(start)
            names[address].add(name)

    boundaries = sorted(set(starts) | set(entries) | set(names) | {base + len(text)})
    for f in functions:
        if f.name in occupied or f.name not in calls or len(calls[f.name]) != 1 or f.table:
            continue
        if f.literals and overlay is None:
            continue
        (address, callers), = calls[f.name].items()
        n = len(f.code)
        if (n < 8 or address % alignment or len(names[address]) != 1
                or not base <= address < base + len(text)
                or address + n > boundaries[bisect_right(boundaries, address)]):
            continue
        # An internal call can target a suffix of an already placed body.
        i = bisect_right(entries, address)
        if i and ends[entries[i - 1]] > address:
            continue
        offset = address - base
        block = text[offset:offset + n]
        refs = references(f, block)
        if refs is None or any(name.startswith(LOCAL_RODATA) for name in refs):
            continue
        if f.literals and not literals_match(f, refs, overlay, base, size):
            continue
        # A single caller can identify an exact, unique leaf. Repeated stubs
        # and functions with relocations require two different calling bodies.
        if len(callers) < 2 and (refs or text.find(block) != text.rfind(block)):
            continue
        yield address, f, refs


def locate(functions, overlay, base, size):
    """Accept only distinct whole functions at aligned entry points in the retail text."""
    code = overlay[64:64 + size]
    # Some dispatch targets are visible only in the action tables.
    pointers = {word for word, in struct.iter_unpack("<I", overlay[64 + size:])}
    pointers.update(game_starts(base, code))
    index = defaultdict(list)
    keys = shape(code)
    for i in range(0, len(keys) - 31, 16):
        index[keys[i:i + 32]].append(i)
    candidates = defaultdict(list)
    for f in functions:
        n = len(f.code)
        if n < 32:
            continue
        places = []
        for offset in index.get(shape(f.code[:32]), []):
            if offset + n > size:
                continue
            refs = references(f, code[offset:offset + n])
            if refs is not None:
                places.append((base + offset, refs))
        if len(places) == 1:
            address, refs = places[0]
            if address in pointers and table_matches(f, address, refs, overlay, base, size):
                candidates[address].append((f, refs))
    # Exclude aliases and internal entry points before using any of them as evidence.
    starts = sorted(candidates)
    end = 0
    for i, start in enumerate(starts):
        choices = candidates[start]
        limit = starts[i + 1] if i + 1 < len(starts) else base + size
        last = max(start + len(f.code) for f, _ in choices)
        if len(choices) == 1 and end <= start and last <= limit:
            f, refs = choices[0]
            yield start, f, refs
        end = max(last, end)


def address_shape(text):
    """Retain constants and field offsets. Ignore only jumps and paired address loads."""
    out = bytearray(text)
    high = {}
    for i, (word,) in enumerate(struct.iter_unpack("<I", text)):
        op = word >> 26
        if op in (2, 3):
            struct.pack_into("<I", out, i * 4, word & 0xfc000000)
        elif op == 15 and 0x10 <= word & 0xffff <= 0x200:  # LUI for a PS2 RAM address
            high[(word >> 16) & 31] = i
        elif op in (8, 9, 24, 25, 30, 31) or op >= 32:
            at = high.pop((word >> 21) & 31, None)
            if at is not None and i - at <= 8:
                struct.pack_into("<H", out, at * 4, 0)
                struct.pack_into("<H", out, i * 4, 0)
    return bytes(out)


def flight_tables(game, jp, load, text_size, unique):
    """Locate the ten attachment slots and the separate group of flight vectors."""
    slots, vectors = ((0x6DAC10, 0x6DAD50) if game == "f1" else (0x71CA50, 0x71CB90))
    slot_symbol = "D_006DAC10" if game == "f1" else "D_0071CA50"
    # Entry and retry use identical velocities. Only the entire group distinguishes them.
    for start, size, names in (
        (slots, 10 * 16, [(slot_symbol, 0)]),
        (vectors, 0x80, [("D_006DAD50", 0), ("D_006DADA0", 0x50),
                         ("D_006DADB0", 0x60), ("D_006DADC0", 0x70)]),
    ):
        offset = start - load
        if not 64 + text_size <= offset <= len(jp) - size:
            continue
        block = jp[offset:offset + size]
        if jp.count(block) != 1:
            continue
        address = unique(block)
        if address is not None and address % 8 == 0:
            for symbol, delta in names:
                yield symbol, address + delta


def drop_constants(literal, unique):
    """Locate the 6D enemy's three floats together, including alignment padding."""
    names = ("D_00239E58", "D_00239D7C", "D_00239E14")
    values = [literal(name, 4) for name in names]
    if not all(len(value) == 4 for value in values):
        return
    address = unique(b"".join(value + bytes(4) for value in values))
    if address is not None and address % 8 == 0:
        yield "D_00239E58", address
        yield "enemy6d_turn_step", address + 8
        yield "enemy6d_min_drop", address + 16


def call_sequence(jp, us, anchors):
    """Require identical call order and reuse, with at least four distinct independently known targets."""
    def calls(code):
        return [(i * 4, (w & 0x3ffffff) * 4)
                for i, (w,) in enumerate(struct.iter_unpack("<I", code)) if w >> 26 == 3]

    left, right = calls(jp), calls(us)
    if len(left) != len(right):
        return False
    pairs = {}
    shift = 0
    for (i, src), (j, dst) in zip(left, right):
        if not shift <= j - i <= len(us) - len(jp):
            return False
        shift = j - i
        if pairs.setdefault(src, dst) != dst or anchors.get(src, dst) != dst:
            return False
    return len(set(pairs.values())) == len(pairs) and len(pairs.keys() & anchors.keys()) >= 4


def action_targets(jp_starts, us_starts, anchors):
    """Locate callbacks between known functions in short, order-preserving runs.
    The regional compiler can expand a small-data access and add one alignment unit.
    """
    jp, us = sorted(jp_starts), sorted(us_starts)
    positions = {a: i for i, a in enumerate(us)}
    pairs = [(i, positions[anchors[a]]) for i, a in enumerate(jp) if anchors.get(a) in positions]
    result = {jp[i]: us[j] for i, j in pairs}
    for (i, j), (end, stop) in zip(pairs, pairs[1:]):
        n = end - i
        if n != stop - j or not 2 <= n <= 8:
            continue
        shifts = [us[j + k] - jp[i + k] for k in range(n + 1)]
        if set(shifts) <= {shifts[0], shifts[0] + 16} and shifts == sorted(shifts):
            result.update(zip(jp[i + 1:end], us[j + 1:stop]))
    return result


def action_data(record, targets, text):
    """Translate a complete action table or retain a distinctive block of static data."""
    if len(record) != 64:
        return b""
    callbacks = []
    for (word,) in struct.iter_unpack("<I", record):
        if word not in text:
            break
        if word not in targets:
            return b""
        callbacks.append(targets[word])
    else:
        return b""  # The window ended before we saw the end of the table.
    if len(set(callbacks)) >= 4:
        return struct.pack(f"<{len(callbacks)}I", *callbacks)
    if not callbacks and len(set(record)) >= 8:
        return record
    return b""


def leechman_offsets(jp, load, size, unique):
    """Two equal Vec3 offsets occur together only once. Neither one is unique alone."""
    start = 0x006D6FE8 - load
    if start < 64 + size or start + 28 > len(jp):
        return
    pair = jp[start:start + 28]
    if pair[:12] != pair[16:] or not any(pair[:12]) or jp.count(pair) != 1:
        return
    address = unique(pair)
    if address is not None and address % 4 == 0:
        yield "D_006D6FE8", address
        yield "D_006D6FF8", address + 16


def field_addresses(game, uses, symbols):
    """Check a lone field reference against two independently placed members of its record."""
    # EnemySet (enemy.h), Options (options.h), GameState (game.h) and the scene bit arrays
    # (scripts.c). File 2 inserts 16 bytes into Options and names some fields by its own address.
    f2 = game == "f2"
    layouts = [
        ("gEnemySets", "gEnemySetsDead", 0x45,
         {"D_0071A044": 0x14, "D_0071A069": 0x39, "D_0071A074": 0x44}),
        ("gOptions", "gOptionsScenario", 0x1A,
         {"D_003065A8": 0x18, "D_003065B2": 0x22, "D_003065F8": 0x78 if f2 else 0x68}),
        ("gGame", "gGameDifficulty", 0xBA,
         {"D_0048BF9A": 0x3A, "D_0048C007": 0xA7, ("D_0049135E" if f2 else "D_0048C01E"): 0xBE}),
        ("D_0048AC10", "gEventFlags", 0x180,
         {"D_0048FE74": 4, "D_0048FFFC": 0x18C} if f2 else {"D_0048AC14": 4, "D_0048AD9C": 0x18C}),
    ]

    # Eight face motion slots precede the 0x148-byte MarkQueue. The registry follows it.
    # Require independent callers for both ends of this layout on the regional disc.
    if f2:
        layouts.append(("D_0070F7B0", "gRoomEntityRegistry", 0x248, {"D_0070F8B0": 0x100}))

    # In File 1 several record labels now carry names instead of their addresses.
    file1 = {
        "gEnemySets": 0x71A030, "gEnemySetsDead": 0x71A075,
        "gOptions": 0x306590, "gOptionsScenario": 0x3065AA,
        "gGame": 0x48BF60, "gGameDifficulty": 0x48C01A, "gEventFlags": 0x48AD90,
    }

    def japanese(name):
        if f2 and name not in {"D_0049135E", "D_0048FE74", "D_0048FFFC"}:
            return symbols.get(name)
        return file1[name] if name in file1 else int(name[2:], 16)

    for base, anchor, offset, fields in layouts:
        jp = japanese(base)
        if jp is None or japanese(anchor) != jp + offset:
            continue
        if len(uses.get(base, {})) != 1 or len(uses.get(anchor, {})) != 1:
            continue
        (start, callers), = uses[base].items()
        (other, witnesses), = uses[anchor].items()
        if start % 4 or other != start + offset:
            continue
        for name, delta in fields.items():
            seen = uses.get(name, {})
            target = start + delta
            if japanese(name) != jp + delta or len(seen) != 1 or target not in seen:
                continue
            refs = seen[target]
            if len(refs) == 1 and len(callers - refs) >= 2 and len(witnesses - refs) >= 2:
                yield name, target


def fingerprints(game, jp_images, us_images, uses, symbols, rows, starts=None):
    """Locate lone references by content that occurs exactly once on both discs.

    jp_images and us_images map the same module names (the referencing module and main)
    to (text address, text, data). A data label is confirmed when the Japanese bytes at
    its address, or just before it, form a pattern that is unique in the Japanese module
    image and unique in the regional one at exactly the referenced address. A function
    needs its whole shape to be unique in both modules, or a unique head of at least 32
    bytes at an entry point (starts, when given, lists the regional entry points of the
    referencing module). Only addresses come from this. No function earns credit by it.
    """
    shapes, images = {}, {}
    for side, modules in (("jp", jp_images), ("us", us_images)):
        for module, (base, text, data) in modules.items():
            shapes[side, module] = (base, address_shape(text[:len(text) & ~3]))
            images[side, module] = (base, text + data)

    def unique_at(sig, jshape, ushape, u):
        return jshape.count(sig) == 1 and ushape.find(sig) == u and ushape.count(sig) == 1

    def unique_head(module, j, n, u):
        """The shortest unique head of 32 to 128 bytes must sit at u on the regional disc."""
        jshape, ushape = shapes["jp", module][1], shapes["us", module][1]
        for w in (32, 48, 64, 96, 128):
            sig = jshape[j:j + min(w, n)]
            if len(sig) < 32 or len(set(sig)) < 8:
                return False
            if jshape.count(sig) == 1:
                return unique_at(sig, jshape, ushape, u)
            if w >= n:
                return False
        return False

    def exact_stub(module, j, n, u):
        """A short body, such as a system call stub that its number makes unique, must be
        byte-for-byte unique in the code of both modules, at u on the regional disc."""
        jcode = images["jp", module][1][:len(shapes["jp", module][1])]
        ucode = images["us", module][1][:len(shapes["us", module][1])]
        for w in (12, 16, 20, 24):
            if w > n:
                return False
            sig = jcode[j:j + w]
            if len(sig) < w or len(set(sig)) < 6 or jcode.count(sig) != 1:
                continue
            return ucode.find(sig) == u and ucode.count(sig) == 1
        return False

    def located(address, side):
        return next((m for m in jp_images if images[side, m][0] <= address
                     < images[side, m][0] + len(images[side, m][1])), None)

    for name, seen in list(uses.items()):
        if len(seen) != 1:
            continue
        (target, refs), = seen.items()
        if len(refs) >= 2:
            continue
        row = rows.get(name)
        if row is not None:
            module = row["module"]
            if module not in jp_images or located(target, "us") != module:
                continue
            (jbase, jshape), (ubase, ushape) = shapes["jp", module], shapes["us", module]
            j, u, n = row["address"] - jbase, target - ubase, row["size"]
            if j % 4 or u % 4 or not 0 <= u < len(ushape):
                continue
            sig = jshape[j:j + n]
            if n >= 24 and len(sig) == n and unique_at(sig, jshape, ushape, u):
                yield name, target
                continue
            if (starts is None or module == "main" or target in starts) and (
                    unique_head(module, j, n, u) or exact_stub(module, j, n, u)):
                yield name, target
            continue
        source = symbols.get(name)
        if source is None and game == "f1" and (m := re.fullmatch(r"(?:D|func)_([0-9A-F]{6,8})", name)):
            source = int(m.group(1), 16)
        if source is None:
            continue
        # A main executable constant can move into the regional overlay.
        jmod, umod = located(source, "jp"), located(target, "us")
        if jmod is None or umod is None:
            continue
        # Code without a function row (undecompiled library code) is compared by shape.
        jbase, jshape = shapes["jp", jmod]
        if jbase <= source < jbase + len(jshape):
            ubase, ushape = shapes["us", umod]
            j, u = source - jbase, target - ubase
            if (jmod == umod and j % 4 == 0 and u % 4 == 0 and 0 <= u < len(ushape)
                    and (starts is None or umod == "main" or target in starts)
                    and (unique_head(jmod, j, len(jshape) - j, u)
                         or exact_stub(jmod, j, len(jshape) - j, u))):
                yield name, target
            continue
        ja, jb = images["jp", jmod]
        ua, ub = images["us", umod]
        for back, w in ((back, w) for back in (0, 4, 8, 16) for w in (8, 12, 16, 24, 32, 48, 64)):
            s, t = source - ja - back, target - ua - back
            if s < 0 or t < 0 or s + w > len(jb):
                continue
            pattern = jb[s:s + w]
            # Zero runs, fills and single repeated floats are not distinctive.
            distinct = len(set(pattern))
            words = {pattern[k:k + 4] for k in range(0, w, 4)} if w % 4 == 0 else set()
            if distinct < 3 or (distinct == 3 and (back != 0 or w < 16 or len(words) < 3)):
                continue
            if jb.count(pattern) != 1:
                continue
            pos = ub.find(pattern)
            if pos >= 0 and ub.rfind(pattern) == pos:
                if pos == t:
                    yield name, target
                break


def data_brackets(game, jp_images, us_images, uses, symbols, span=0x100):
    """Locate a lone reference into initialized data between two confirmed labels.

    Each image is (text address, text, data) for one module. The nearest confirmed
    labels on both sides, at most span bytes apart in Japan, must have moved by the same
    distance as the lone label, and every byte from the lower label to the end of the
    upper one must be the same on both discs. Only addresses come from this.
    """
    def source(name):
        if name in symbols:
            return symbols[name]
        if game == "f1" and (m := re.fullmatch(r"D_([0-9A-F]{6,8})", name)):
            return int(m.group(1), 16)
        return None

    def region(images, address):
        for module, (base, text, data) in images.items():
            start = base + len(text)
            if start <= address < start + len(data):
                return module, start, data
        return None

    anchors, lone = defaultdict(list), []
    for name, seen in uses.items():
        if len(seen) != 1:
            continue
        (target, refs), = seen.items()
        s = source(name)
        if s is None or (j := region(jp_images, s)) is None or (u := region(us_images, target)) is None:
            continue
        if j[0] != u[0]:
            continue
        if len(refs) >= 2:
            anchors[j[0]].append((s, target))
        else:
            lone.append((name, s, target, j, u))
    for points in anchors.values():
        points.sort()
    for name, s, target, (module, jstart, jdata), (_, ustart, udata) in lone:
        points = anchors[module]
        i = bisect_right(points, (s, float("inf")))
        below = [p for p in points[:i] if p[0] < s][-1:]
        above = [p for p in points[i:] if p[0] > s][:1]
        delta = target - s
        if not (below and above and above[0][0] - below[0][0] <= span
                and below[0][1] - below[0][0] == delta == above[0][1] - above[0][0]):
            continue
        lo, hi = below[0][0], above[0][0] + 4
        a, b = lo - jstart, lo + delta - ustart
        if a >= 0 and b >= 0 and jdata[a:a + hi - lo] == udata[b:b + hi - lo] and a + hi - lo <= len(jdata):
            yield name, target


def switch_tables(game, uses, rows, jp, jload, jdata, overlay, load, symbols, elsewhere=None):
    """Confirm a lone pointer table (a jump table, step functions or records) by its entries.

    The one placed function that uses the table must be a Japanese function row. The
    table runs to its first zero word on either disc, and at most 256
    words; only words that point into the Japanese image are entries (jdata is where
    its data starts). An entry inside the user's body must point to the same place in
    its placed body, an entry at another placed function to that function's regional
    copy. An entry into data counts when it points to the same place shifted as far as
    the table itself, or as far as the nearest label below it that two callers confirm.
    At least two entries must check out, and no code entry may disagree. A table that
    Japan keeps in another image, elsewhere = (address, bytes), is read from there.
    Only addresses come from this.
    """
    def source_of(name):
        if name in symbols:
            return symbols[name]
        if game == "f1" and (m := re.fullmatch(r"(?:jtbl|D)_([0-9A-F]{6,8})", name)):
            return int(m.group(1), 16)
        return None

    sym_addrs = set(symbols.values())
    anchors = sorted((s, next(iter(seen))) for name, seen in uses.items()
                     if len(seen) == 1 and len(next(iter(seen.values()))) >= 2
                     and (s := source_of(name)) is not None and jdata <= s < jload + len(jp))
    keys = [a for a, _ in anchors]

    def anchor_delta(entry):
        k = bisect_right(keys, entry)
        return anchors[k - 1][1] - anchors[k - 1][0] if k else None

    by_start, placed = {}, {}
    for name, seen in uses.items():
        if name in rows and len(seen) == 1:
            (start, refs), = seen.items()
            if start in refs:
                by_start[start] = rows[name]
                placed[rows[name]["address"]] = start
    for name, seen in uses.items():
        if name in rows or len(seen) != 1:
            continue
        (target, refs), = seen.items()
        if len(refs) != 1:
            continue
        caller, = refs
        row = by_start.get(caller)
        source = source_of(name)
        if row is None or source is None:
            continue
        table, tbase = jp, jload
        if elsewhere is not None and not jload <= source < jload + len(jp):
            tbase, table = elsewhere
        j, u = source - tbase, target - load
        if j < 0 or u < 0 or j % 4 or u % 4:
            continue
        lo, hi = row["address"], row["address"] + row["size"]
        checked, i = 0, 0
        while j + 4 * i + 4 <= len(table) and u + 4 * i + 4 <= len(overlay) and i < 256:
            if i > 0 and (source + 4 * i) in sym_addrs and checked >= 2:
                break
            entry, = struct.unpack_from("<I", table, j + 4 * i)
            regional, = struct.unpack_from("<I", overlay, u + 4 * i)
            if entry == 0 or regional == 0:
                break
            if not jload <= entry < jload + len(jp):
                i += 1
                continue
            if lo <= entry < hi:
                expected = entry - lo + caller
            elif entry >= jdata:
                # Data can move apart, so only a data entry that agrees counts.
                if regional - entry in (target - source, anchor_delta(entry)):
                    checked += 1
                else:
                    jo, uo = entry - jload, regional - load
                    if (0 <= jo < len(jp) and 0 <= uo < len(overlay)
                            and (jo == 0 or jp[jo - 1] == 0) and (uo == 0 or overlay[uo - 1] == 0)):
                        je, ue = jp.find(b"\0", jo), overlay.find(b"\0", uo)
                        if (je - jo >= 6 and je - jo == ue - uo and jp[jo:je] == overlay[uo:ue]
                                and all(0x20 <= b < 0x7f for b in jp[jo:je])):
                            checked += 1
                i += 1
                continue
            else:
                expected = placed.get(entry)
            if expected is not None:
                if regional != expected:
                    checked = 0
                    break
                checked += 1
            i += 1
        if checked >= 2:
            yield name, target


def pointer_windows(game, jp_image, us_image, uses, symbols):
    """Locate a lone reference into initialized data by the words around it.

    Each image is (address, bytes, data start) for one module. Every word that points
    into its own image becomes one marker on each disc, so tables of pointers compare
    equal although their targets moved. A window of 2, 4 or 8 words on each side of the
    label, with at least four different words and three that are not markers or zero,
    must occur exactly once in the module's data on each disc, on the regional disc
    around the referenced address. Only addresses come from this.
    """
    marker = struct.pack("<I", 0xFFFFFFFE)

    def normalized(image):
        base, raw, start = image
        out = bytearray(raw[start - base:len(raw) & ~3])
        for i in range(0, len(out), 4):
            if base <= int.from_bytes(out[i:i + 4], "little") < base + len(raw):
                out[i:i + 4] = marker
        return bytes(out)

    def source(name):
        if name in symbols:
            return symbols[name]
        if game == "f1" and (m := re.fullmatch(r"D_([0-9A-F]{6,8})", name)):
            return int(m.group(1), 16)
        return None

    jdata, udata = normalized(jp_image), normalized(us_image)
    jstart, ustart = jp_image[2], us_image[2]
    for name, seen in uses.items():
        if len(seen) != 1:
            continue
        (target, refs), = seen.items()
        s = source(name)
        if len(refs) != 1 or s is None or (s - jstart) % 4 or (target - ustart) % 4:
            continue
        j, u = s - jstart, target - ustart
        if not 0 <= j < len(jdata) or not 0 <= u < len(udata):
            continue
        for k in (8, 16, 32):
            if j < k or u < k:
                break
            window = jdata[j - k:j + k]
            values = [window[i:i + 4] for i in range(0, len(window), 4)]
            if len(values) * 4 != 2 * k:
                break
            if len(set(values)) < 4 or sum(v not in (marker, bytes(4)) for v in values) < 3:
                continue
            if jdata.count(window) == 1:
                if udata.count(window) == 1 and udata.find(window) == u - k:
                    yield name, target
                break


def bss_brackets(game, jp_main, us_main, uses, symbols, span=0x100, confirmed=None):
    """Locate a lone reference into the main executable's uninitialized data by its neighbours.

    jp_main and us_main are (text address, text, data). The label must lie between two
    labels that at least two callers each confirm, at most span bytes apart in Japan, and
    all three must have moved by the same distance. Equal distances leave no room for a
    variable added or removed between the two confirmed labels. confirmed, {name: address},
    adds labels that another module's relink confirmed. Only addresses come from this.
    """
    def source(name):
        if name in symbols:
            return symbols[name]
        if game == "f1" and (m := re.fullmatch(r"D_([0-9A-F]{6,8})", name)):
            return int(m.group(1), 16)
        return None

    def bss(address, image):
        base, text, data = image
        return base + len(text) + len(data) <= address < 0x2000000

    anchors, lone = [], []
    for name, seen in uses.items():
        if len(seen) != 1:
            continue
        (target, refs), = seen.items()
        s = source(name)
        if s is None or not bss(s, jp_main) or not bss(target, us_main):
            continue
        if len(refs) >= 2:
            anchors.append((s, target))
        else:
            lone.append((name, s, target))
    for name, target in (confirmed or {}).items():
        s = source(name)
        if s is not None and bss(s, jp_main) and bss(target, us_main):
            anchors.append((s, target))
    anchors.sort()
    for name, s, target in lone:
        delta = target - s
        i = bisect_right(anchors, (s, float("inf")))
        below = [p for p in anchors[:i] if p[0] < s][-1:]
        above = [p for p in anchors[i:] if p[0] > s][:1]
        if (below and above and above[0][0] - below[0][0] <= span
                and below[0][1] - below[0][0] == delta == above[0][1] - above[0][0]):
            yield name, target


def linked_labels(elf, module):
    """{name: address} of the labels in a Japanese link map (build/<ELF>/<module>/link.map)."""
    path = ROOT / "build" / elf / module / "link.map"
    if not path.exists():
        return {}
    return {m.group(2): int(m.group(1), 16)
            for m in re.finditer(r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_]\w*)\s*$", path.read_text(), re.M)}


def retail_evidence(game, overlay, load, size, uses, us_main=None, us_more=None, resident=None, literals=None):
    """Find independent addresses for unlinked calls and tables. No donor bytes enter the link.

    resident, {name: address}, holds what region_objects.py confirmed while relinking the
    resident modules (main, submain, single) of the same disc. A lone reference to the same
    address is confirmed by it."""
    if literals:
        for name, seen in uses.items():
            base_name, _, _ = name.partition("__")
            val = literals.get(name) or literals.get(base_name)
            if val is None or len(seen) != 1 or val == bytes(len(val)):
                continue
            (target, _), = seen.items()
            u = target - load
            if (target % len(val) == 0 and 64 + size <= u <= len(overlay) - len(val)
                    and overlay[u:u + len(val)] == val):
                yield name, target
    spec = build.VERSIONS[game]
    elf = spec["elf"]
    rows = bytematch.staged_rows(ROOT / "config/progress" / (elf + ".csv"), game)["game"]
    functions = {r["name"]: r for r in rows}
    paths = [spec["overlays"]["game"], elf]
    if any(not (ROOT / "orig" / elf / path).is_file() for path in paths):
        return
    original = [(ROOT / "orig" / elf / path).read_bytes() for path in paths]
    for path, raw in zip(paths, original):
        if hashlib.sha1(raw).hexdigest() != VERSIONS[elf]["files"][path]:
            raise ValueError(f"{elf}: bad reference {path}")
    jp, main = original
    jload, jsize = struct.unpack_from("<II", jp, 8)
    jp_text, us_text = jp[64:64 + jsize], overlay[64:64 + size]
    jp_shape, us_shape = address_shape(jp_text), address_shape(us_text)
    starts = game_starts(load + 64, us_text)
    # The Japanese overlay's labels and whole function shapes also locate
    # unported callees. Never infer a match for the callee itself this way.
    known = {name: a for name, seen in uses.items() for a, refs in seen.items()
             if len(seen) == 1 and len(refs) > 1}
    for name, seen in uses.items():
        if name not in functions or len(seen) != 1:
            continue
        (target, refs), = seen.items()
        if len(refs) != 1 or target in refs or target not in starts:
            continue
        row = functions[name]
        n = row["size"]
        j = row["address"] - jload - 64
        u = target - load - 64
        signature = jp_shape[j:j + n]
        if (n >= 24 and len(signature) == n and signature == us_shape[u:u + n]
                and jp_shape.count(signature) == us_shape.count(signature) == 1):
            known[name] = target
            yield name, target

    data = overlay[64 + size:]
    # Labels the C defines are missing from the symbol lists. The Japanese link map gives
    # their Japanese addresses.
    symbols = {**linked_labels(elf, "game"), **build.symbol_lists(game + ".game")}
    yield from field_addresses(game, uses, symbols)
    cfg = yaml.safe_load((ROOT / "config" / elf / "game.yaml").read_text())
    gp = cfg["options"].get("gp_value")
    phoff, = struct.unpack_from("<I", main, 28)
    offset, vram, _, length = struct.unpack_from("<4I", main, phoff + 4)

    def literal(symbol, n):
        addr = int(symbol[2:], 16) if game == "f1" else symbols.get(symbol)
        if addr is None or not vram <= addr <= vram + length - n:
            return b""
        i = offset + addr - vram
        return main[i:i + n]

    def unique(pattern):
        if not pattern:
            return None
        pos = data.find(pattern)
        if pos >= 0 and data.rfind(pattern) == pos:
            return load + 64 + size + pos

    # A long callee can change in the middle when globals move out of GP
    # range. Check both unique ends and all calls. This locates a fallback
    # helper only, never awarding it source credit.
    anchors = {functions[name]["address"]: addr for name, addr in known.items() if name in functions}
    # A unique placement of a compiled body anchors a function even when
    # some symbols in that body still need independent confirmation.
    for name, seen in uses.items():
        if name in functions and len(seen) == 1:
            (addr, refs), = seen.items()
            if addr in refs and addr in starts:
                anchors[functions[name]["address"]] = addr
    boundaries = sorted(starts | {load + 64 + size})
    ends = dict(zip(boundaries, boundaries[1:]))
    helpers = {}
    for name, seen in uses.items():
        if name not in functions or name in known or len(seen) != 1:
            continue
        addr, = seen
        if addr not in ends:
            continue
        row = functions[name]
        if row["address"] in anchors:
            continue
        j = row["address"] - jload - 64
        u = addr - load - 64
        n = row["size"]
        if n < 384 or not n <= ends[addr] - addr <= n + 32:
            continue
        head, tail = jp_shape[j:j + 256], jp_shape[j + n - 64:j + n]
        if not all(jp_shape.count(s) == us_shape.count(s) == 1 for s in (head, tail)):
            continue
        finish = us_shape.find(tail) + len(tail)
        if (us_shape.startswith(head, u) and u + n <= finish <= u + n + 16
                and ((finish + 15) & ~15) == ends[addr] - load - 64
                and call_sequence(jp_text[j:j + n], us_text[u:finish], anchors)):
            yield name, addr
            helpers[row["address"]] = addr

    text = range(jload + 64, jload + 64 + jsize)
    targets = action_targets(game_starts(jload + 64, jp_text), starts, {**anchors, **helpers})
    for name, seen in uses.items():
        if len(seen) != 1 or name in known or name in functions:
            continue
        # Named tables use the same address and uniqueness checks as D_ labels.
        src = symbols.get(name)
        if game == "f1" and src is None and re.fullmatch(r"D_[0-9A-F]{6,8}", name):
            src = int(name[2:], 16)
        if src is None or not jload + 64 + jsize <= src <= jload + len(jp) - 64:
            continue
        record = jp[src - jload:src - jload + 64]
        pattern = action_data(record, targets, text)
        if pattern and jp.count(record[:len(pattern)]) == 1:
            addr = unique(pattern)
            # Only callback tables require word alignment. A static record can start with an s16.
            if addr in seen and (len(pattern) == 64 or addr % 4 == 0):
                yield name, addr

    if us_main is not None:
        staged = bytematch.staged_rows(ROOT / "config/progress" / (elf + ".csv"), game)
        jp_loaded = loaded_sections(elf)
        jp_images = {"game": (jload + 64, jp_text, jp[64 + jsize:]), "main": jp_loaded["main"]}
        us_images = {"game": (load + 64, us_text, overlay[64 + size:]), "main": us_main}
        # Gameplay also calls into the overlays loaded beside it (submain, single).
        for module, image in (us_more or {}).items():
            if module in jp_loaded and module in staged:
                jp_images[module], us_images[module] = jp_loaded[module], image
        every = {r["name"]: r for module in jp_images for r in staged[module]}
        yield from fingerprints(game, jp_images, us_images, uses, symbols, every, starts)
        yield from bss_brackets(game, jp_images["main"], us_main, uses, symbols, confirmed=resident)
        yield from bss_brackets(game, jp_images["game"], us_images["game"], uses, symbols)
        yield from data_brackets(game, jp_images, us_images, uses, symbols)

    for name, seen in uses.items():
        if resident and (address := resident.get(name)) in seen:
            yield name, address

    jp_main = loaded_sections(elf)["main"]
    yield from switch_tables(game, uses, functions, jp, jload, jload + 64 + jsize, overlay, load, symbols,
                             (jp_main[0], jp_main[1] + jp_main[2]))
    yield from pointer_windows(game, (jload, jp, jload + 64 + jsize), (load, overlay, load + 64 + size), uses, symbols)

    # A per-file copy of a constant that Japan pools in main (private_constants, or a
    # regional object that keeps it in the overlay) holds the same value as the Japanese
    # original. Only words that are not zero count. A word that points into the Japanese
    # overlay counts when the regional word moved as far as the nearest label at or below
    # the Japanese target, at most 0x100 below it, that two callers confirm, or points
    # directly at a confirmed target or at the static record right before the pointer.
    main_symbols = {**symbols, **linked_labels(elf, "main")}

    def jp_address(name):
        base_name = name.partition("__")[0]
        if base_name == "gFallingPoseAccel":
            base_name = "D_00239D7C"
        if base_name in main_symbols:
            return main_symbols[base_name]
        if re.fullmatch(r"(?:D|jtbl)_[0-9A-F]{6,8}", base_name):
            return int(base_name.split("_")[1], 16)
        return None

    # Under -sdatathreshold 0, 4- and 8-byte uninitialized globals that Japan places in
    # main .sbss move into the regional gameplay overlay's .bss in declaration order.
    jm_bss = jp_main[0] + len(jp_main[1]) + len(jp_main[2])
    ov_bss = load + len(overlay)
    sb_anchors, sb_lone = [], []
    for name, seen in uses.items():
        if len(seen) != 1:
            continue
        (target, srcs), = seen.items()
        s = jp_address(name)
        if s is not None and jm_bss <= s < 0x260000 and ov_bss <= target < 0x2000000:
            if len(srcs) >= 2:
                sb_anchors.append((s, target))
            else:
                sb_lone.append((name, s, target))
    sb_anchors.sort()
    for name, s, target in sb_lone:
        delta = target - s
        k = bisect_right(sb_anchors, (s, float("inf")))
        lo_sb = [p for p in sb_anchors[:k] if p[0] < s][-1:]
        hi_sb = [p for p in sb_anchors[k:] if p[0] > s][:1]
        if (lo_sb and hi_sb and hi_sb[0][0] - lo_sb[0][0] <= 0x100
                and lo_sb[0][1] - lo_sb[0][0] == delta == hi_sb[0][1] - hi_sb[0][0]):
            yield name, target

    anchors = dict(anchors)
    for name, seen in uses.items():
        if len(seen) == 1:
            (target, sources), = seen.items()
            if len(sources) >= 2 and (j := jp_address(name)) is not None:
                anchors[j] = target
    below = sorted(anchors)
    for name, seen in uses.items():
        base_name, sep, _ = name.partition("__")
        if len(seen) != 1:
            continue
        (target, _), = seen.items()
        addr = jp_address(base_name)
        if addr is None or not vram <= addr <= vram + length - 4:
            continue
        value = main[offset + addr - vram:offset + addr - vram + 4]
        u = target - load
        if len(value) != 4 or value == bytes(4) or not 64 + size <= u <= len(overlay) - 4:
            continue
        if overlay[u:u + 4] == value:
            yield name, target
            continue
        pointer = int.from_bytes(value, "little")
        rptr = int.from_bytes(overlay[u:u + 4], "little")
        if target % 4 == 0 and anchors.get(pointer) == rptr:
            yield name, target
            continue
        if target % 4 == 0 and 16 <= target - rptr <= 128:
            span = target - rptr
            if (jload + 64 + jsize <= pointer <= jload + len(jp) - span
                    and load + 64 + size <= rptr
                    and data.count(struct.pack("<I", rptr)) == 1):
                rec = jp[pointer - jload:pointer - jload + span]
                if any(rec) and overlay[rptr - load:target - load] == rec:
                    yield name, target
                    continue
        if not jload + 64 <= pointer < jload + len(jp) or target % 4:
            continue
        i = bisect_right(below, pointer)
        if i and pointer - below[i - 1] <= 0x100:
            j0 = below[i - 1]
            if rptr - pointer == anchors[j0] - j0:
                yield name, target

    if game == "f1":
        yield from leechman_offsets(jp, jload, jsize, unique)
    yield from drop_constants(literal, unique)
    yield from flight_tables(game, jp, jload, jsize, unique)

    # The route motion IDs and two adjacent enemy action tables move out of
    # the main executable's small-data area into the regional gameplay overlay.
    if addr := unique(literal("D_0023AE18", 8)):
        yield "D_0023AE18", addr
    if addr := unique(literal("D_0023AFD8", 16)):
        yield "D_0023AFD8", addr
        yield "D_0023AFE0", addr + 8
    # The eight pairs of signed effect offsets remain in the overlay in both regions.
    effects = "D_006FB8E0" if game == "f1" else "D_0073C9C0"
    pos = int(effects[2:], 16) - jload
    if addr := unique(jp[pos:pos + 32]):
        yield effects, addr

    # The death speed follows the six-way joint oscillator switch. The float
    # alone occurs repeatedly, so require the whole table and its adjacent 2pi.
    speed = "D_00239D4C" if game == "f1" else "D_249198"
    floats = literal("D_00239D4C", 4) + bytes(4) + literal("D_00239E18", 4)
    switches = uses.get("QueenLeech_StepJointSwing", {})
    if len(switches) == 1 and len(floats) == 12:
        oscillator = next(iter(switches))
        branches = (0x44, 0x70, 0xe0, 0x160, 0x1c4, 0x220)
        table = struct.pack("<6I", *(oscillator + case for case in branches))
        if oscillator in starts and (addr := unique(table + floats)):
            yield speed, addr + len(table)

    # One File 1 room event tests IDs 0x13, 0x1c and 0x21. The regional routine
    # materializes its flag-pair address in the prologue instead of using GP.
    if gp is None:
        return
    if game == "f1" and "func_005457D0" in functions:
        name = "func_005457D0"
        row = functions[name]
        j = row["address"] - jload - 64
        tail = jp_shape[j + 20:j + row["size"]]
        u = us_shape.find(tail) - 28
        if (u >= 0 and len(tail) == 92 and us_shape.count(tail) == 1 and u + load + 64 in starts
                and gp + struct.unpack_from("<h", jp_text, j + 16)[0] == 0x23a7b4):
            ids = literal("D_0023A7B4", 4)
            if (us_text[u:u + 4] == jp_text[j:j + 4] and us_text[u + 24:u + 28] == jp_text[j + 4:j + 8]
                    and pair_address(us_text, u + 4, u + 12) == unique(ids)
                    and pair_address(us_text, u + 36, u + 44) - 0x1a == known.get("gOptions")
                    and pair_address(us_text, u + 52, u + 60) - 0x1c == known.get("gOptions")
                    and call_address(us_text, u + 100) == known.get("EvFlag_PutAsOurs")):
                yield name, load + 64 + u
    elif game == "f2" and "func_00587840" in functions and "func_005877E0" in functions:
        # File 2's item-quantity handler has one additional LUI before
        # the player-count load. Check the same global and all branches
        # that cross this instruction, as well as both neighboring handlers.
        name = "func_00587840"
        row = functions[name]
        j = row["address"] - jload - 64
        u = us_text.find(jp_text[j:j + 52])
        if u >= 0 and row["size"] == 524 and us_text.count(jp_text[j:j + 52]) == 1:
            target = load + 64 + u
            n = row["size"]
            prior = functions["func_005877E0"]["address"]
            if (target in starts and target - (row["address"] - prior) == known.get("func_005877E0")
                    and target + n + 4 == known.get("func_00587A50")
                    and gp + struct.unpack_from("<h", jp_text, j + 0xec)[0] == symbols.get("D_0023BE14")
                    and pair_address(us_text, u + 0xe8, u + 0xf0) == known.get("D_0023BE14")
                    and quantity_handler(jp_shape[j:j + n], us_shape[u:u + n + 4])):
                yield name, target


def pair_address(code, hi, lo):
    return (struct.unpack_from("<H", code, hi)[0] << 16) + struct.unpack_from("<h", code, lo)[0]


def call_address(code, offset):
    return (struct.unpack_from("<I", code, offset)[0] & 0x3ffffff) * 4


def quantity_handler(jp, us):
    """Confirm the only structural change is the longer absolute address load."""
    if len(us) != len(jp) + 4 or len(jp) < 0xf0 or len(jp) % 4:
        return False
    extra, = struct.unpack_from("<I", us, 0xe8)
    if extra != 0x3c010000:
        return False
    for offset in range(0, len(jp), 4):
        src, = struct.unpack_from("<I", jp, offset)
        dst, = struct.unpack_from("<I", us, offset + (4 if offset >= 0xe8 else 0))
        if offset == 0xec:
            if src >> 16 != 0x8f82 or dst != 0x8c220000:
                return False
        elif offset < 0xe8 and src >> 26 in (4, 5):
            displacement, = struct.unpack_from("<h", jp, offset)
            target = offset + 4 * (1 + displacement)
            if dst != src + int(target >= 0xe8):
                return False
        elif src != dst:
            return False
    return True


def corroborate(placements, evidence=None, confirmed_out=None, unique=(), lone_out=None):
    """Every external address needs a second caller, a known body or independent retail evidence.
    confirmed_out, a dict, receives every confirmed name and address.

    unique names the functions whose code fits exactly one place on the disc. Such a function may also refer
    to an address that nothing else confirms (a lone reference), as long as no other placement puts that label
    somewhere else. lone_out, a set, receives the names of the functions accepted that way. A lone reference
    confirms nothing: it never enters confirmed_out."""
    uses = defaultdict(lambda: defaultdict(set))
    for start, f, symbols in placements:
        uses[f.name][start].add(start)
        own_tables = [address for name, address in symbols.items() if own_rodata(f, name)]
        if f.table and len(own_tables) == 1:
            for st_val, ro_sym in f.ro_symbols:
                uses[ro_sym][own_tables[0] + st_val].add(start)
        for name, address in symbols.items():
            if not own_rodata(f, name) or name.startswith(".rodata."):
                uses[name][address].add(start)
    if evidence is not None:
        # A label the discs confirm can anchor the next pass, as a second caller would.
        for _ in range(4):
            found = [(name, a) for name, a in list(evidence(uses)) if "retail" not in uses[name][a]]
            if not found:
                break
            for name, a in found:
                uses[name][a].add("retail")
    confirmed = {
        name: a
        for name, seen in uses.items()
        for a, sources in seen.items()
        if len(sources) >= 2 and (
            len(seen) == 1
            or ("retail" in sources and all(len(s2) == 1 and "retail" not in s2 for a2, s2 in seen.items() if a2 != a))
        )
    }
    if confirmed_out is not None:
        confirmed_out.update(confirmed)

    def accepted(f, external):
        """An address that only this function refers to passes when the function's code fits one place only."""
        alone = False
        for name, a in external.items():
            if confirmed.get(name) == a:
                continue
            if f.name not in unique or name in confirmed or len(uses[name]) != 1:
                return False
            alone = True
        if alone and lone_out is not None:
            lone_out.add(f.name)
        return True

    for start, f, symbols in placements:
        if f.tables:
            own = {name: address for name, address in symbols.items() if own_rodata(f, name)}
            if own.keys() != {sym for sym, _, _ in f.tables}:
                continue
            external = {name: a for name, a in symbols.items() if not own_rodata(f, name)}
            if accepted(f, external):
                yield start, f, external, tuple((own[sym], sec_name, tbytes) for sym, sec_name, tbytes in f.tables)
            continue
        tables = [address for name, address in symbols.items() if own_rodata(f, name)]
        if len(tables) != (1 if f.table else 0):
            continue
        external = {name: a for name, a in symbols.items() if not own_rodata(f, name)}
        if accepted(f, external):
            yield start, f, external, tables[0] if tables else None


def link(directory, overlay, load, size, selected, header=64):
    """Link only the selected sections. Fill every other range with uncredited original bytes."""
    retail = directory / "retail.bin"
    retail.write_bytes(overlay)
    sections = []
    externs = {}
    for start, f, symbols, table in selected:
        sections.append((start, f.obj, ".text." + f.name, len(f.code)))
        externs.update(symbols)
        if isinstance(table, tuple):
            for t_addr, sec_name, t_bytes in table:
                if not load + header + size <= t_addr <= load + len(overlay) - len(t_bytes):
                    raise ValueError(f"{f.name}: table outside initialized data")
                sections.append((t_addr, f.obj, sec_name, len(t_bytes)))
        elif table is not None:
            if not load + header + size <= table <= load + len(overlay) - len(f.table):
                raise ValueError(f"{f.name}: table outside initialized data")
            sections.append((table, f.obj, ".rodata." + f.name, len(f.table)))
    for start, f, _, table in selected:
        # Other source files may call a helper that this file keeps static.
        # Supply its verified entry address to those outside callers as well.
        if f.name not in f.local and externs.pop(f.name, start) != start:
            raise ValueError(f"{f.name}: inconsistent target")
        if isinstance(table, int):
            if externs.pop(".rodata." + f.name, table) != table:
                raise ValueError(f"{f.name}: inconsistent shared rodata target")
            for st_val, ro_sym in f.ro_symbols:
                if externs.pop(ro_sym, table + st_val) != table + st_val:
                    raise ValueError(f"{f.name}: inconsistent rodata symbol {ro_sym}")
    if any(name.startswith(".") for name in externs):
        raise ValueError("unplaced section symbol in regional link")

    fallback = directory / "fallback.o"
    asm = []
    ld = ["SECTIONS {", f"  .game {load:#x} : SUBALIGN(1) {{"]
    cursor = load
    for address, obj, section, n in sorted(sections) + [(load + len(overlay), None, None, 0)]:
        if cursor > address:
            raise ValueError(f"overlap at {address:#x}")
        if cursor < address:
            name = f".gap_{cursor:x}"
            asm.extend([f'.section {name}, "a"',
                        f'.incbin "{retail.relative_to(ROOT)}", {cursor - load}, {address - cursor}'])
            ld.append(f"    {fallback.relative_to(ROOT)}({name})")
        if obj:
            ld.append(f"    {obj.relative_to(ROOT)}({section})")
        cursor = address + n
    ld.extend(["  }", "  /DISCARD/ : { *(*) }", "}"])
    ld.extend(f"{name} = {addr:#x};" for name, addr in sorted(externs.items()))
    script = directory / "link.ld"
    gaps = directory / "fallback.s"
    linked = directory / "linked.elf"
    output = directory / "GAME.BIN"
    link_map = directory / "link.map"
    gaps.write_text("\n".join(asm) + "\n")
    script.write_text("\n".join(ld) + "\n")
    build.run([build.CROSS + "as", *build.AS_FLAGS, "-o", fallback, gaps])
    build.run([build.CROSS + "ld", "-EL", "-T", script, "-Map", link_map, "-o", linked])
    build.run([build.CROSS + "objcopy", "-O", "binary", "-j", ".game", linked, output])
    result = output.read_bytes()
    if result != overlay:
        diff = next((i for i, pair in enumerate(zip(result, overlay)) if pair[0] != pair[1]), len(result))
        raise ValueError(f"{directory.name}: linked image differs at {load + diff:#x}")
    # Discarded sections have address zero. Require a live map entry from the
    # precise C object, for the whole section, including each relocated jump table.
    entries = re.findall(r"^ (\.(?:text|rodata)\.\S+)\s+(0x\w+)\s+(0x\w+) (\S+)$", link_map.read_text(), re.M)
    actual = {(int(a, 16), ROOT / obj, sec, int(n, 16)) for sec, a, n, obj in entries}
    for section in sections:
        if section not in actual:
            raise ValueError(f"missing linked section: {section}")


def neighbour_placements(functions, placed, text, base, starts, fits, game, step=16):
    """Place repeated or short bodies by the order of the Japanese module.

    The candidate must be the only entry point between the regional copies of its
    nearest placed Japanese neighbours where the body fits, and lie at the same
    distance as in Japan from one of them. When several entry points fit, the gap must
    be exactly as long as in Japan and every Japanese candidate in it must fit at its
    own Japanese distance. Every bit outside relocations must agree, and
    fits(f, start, refs) must accept the entry point and any switch table.
    """
    keys = shape(text)
    index = defaultdict(list)
    for i in range(0, len(keys) - 31, step):
        index[keys[i:i + 32]].append(i)
    starts = sorted(starts)
    have = {f.name for _, f, _ in placed}
    anchors = sorted((f.jp_address, start, start + len(f.code)) for start, f, _ in placed if f.game == game)
    japanese = [a for a, _, _ in anchors]
    by_address = sorted((f for f in functions if f.game == game), key=lambda f: f.jp_address)
    addresses = [f.jp_address for f in by_address]
    for f in functions:
        n = len(f.code)
        if f.name in have or f.game != game or n < 8:
            continue
        i = bisect_right(japanese, f.jp_address)
        if i == 0 or i >= len(anchors) or japanese[i - 1] == f.jp_address:
            continue
        (prev_jp, prev_us, prev_end), (next_jp, next_us, _) = anchors[i - 1], anchors[i]
        if n < 32:
            offsets = [s - base for s in starts[bisect_right(starts, prev_end - 1):bisect_right(starts, next_us - 1)]]
        else:
            offsets = index.get(shape(f.code[:32]), [])
        places = []
        for offset in offsets:
            start = base + offset
            if not prev_end <= start or start + n > next_us:
                continue
            refs = references(f, text[offset:offset + n])
            if refs is not None and fits(f, start, refs):
                places.append((start, refs))
        if len(places) == 1:
            start, refs = places[0]
            if start - prev_us == f.jp_address - prev_jp or next_us - start == next_jp - f.jp_address:
                yield start, f, refs
                continue
        # Several look-alikes (such as system call wrappers): the gap between the
        # neighbours must be exactly as long as in Japan, and every candidate the
        # Japanese gap holds must fit at its own Japanese distance from them.
        in_gap = by_address[bisect_right(addresses, prev_jp):bisect_right(addresses, next_jp - 1)]
        expected = prev_us + f.jp_address - prev_jp
        if next_us - prev_us == next_jp - prev_jp and expected in dict(places):
            if all(references(g, text[prev_us + g.jp_address - prev_jp - base:
                                      prev_us + g.jp_address - prev_jp - base + len(g.code)]) is not None
                   for g in in_gap):
                yield expected, f, dict(places)[expected]
            continue
        # Under -sdatathreshold 0, consecutive look-alikes can grow while still tiling
        # [prev_end, next_us) at exact aligned entry points with zero-filled padding.
        cursor = (prev_end + step - 1) & ~(step - 1)
        if text[prev_end - base:cursor - base] != bytes(cursor - prev_end) or not in_gap:
            continue
        slots, target_slot, ok_gap = [], None, True
        for g in in_gap:
            end_g = cursor + len(g.code)
            next_slot = (end_g + step - 1) & ~(step - 1)
            if next_slot > next_us or text[end_g - base:next_slot - base] != bytes(next_slot - end_g):
                ok_gap = False
                break
            g_refs = references(g, text[cursor - base:end_g - base])
            if g_refs is None or not fits(g, cursor, g_refs):
                ok_gap = False
                break
            if g.name == f.name:
                target_slot = cursor
            slots.append(cursor)
            cursor = next_slot
        gap_starts = starts[bisect_right(starts, prev_end - 1):bisect_right(starts, next_us - 1)]
        if ok_gap and cursor == next_us and gap_starts == slots and target_slot in dict(places):
            yield target_slot, f, dict(places)[target_slot]


def by_neighbours(functions, found, text, base, starts, fits, game, step=16):
    """Add neighbour placements until none remain. Drop any address two functions claim."""
    while game:
        more = list(neighbour_placements(functions, found, text, base, starts, fits, game, step))
        claims = defaultdict(int)
        for start, _, _ in more:
            claims[start] += 1
        more = [p for p in more if claims[p[0]] == 1]
        if not more:
            break
        found = sorted(found + more, key=lambda p: p[0])
        end = 0
        for start, f, _ in found:
            if start < end:
                raise ValueError(f"overlapping placement of {f.name} at {start:#x}")
            end = start + len(f.code)
    return found


def find_placements(functions, overlay, base, size, game=None, unique_out=None):
    """unique_out, a set, receives the names of the functions whose code fits exactly one place."""
    text = overlay[64:64 + size]
    starts = game_starts(base, text)
    found = list(locate(functions, overlay, base, size))
    if unique_out is not None:
        unique_out.update(f.name for _, f, _ in found)
    extra = called_placements(functions, found, base, text, starts, 16, overlay, size)
    found = sorted(found + list(extra), key=lambda p: p[0])
    pointers = {word for word, in struct.iter_unpack("<I", overlay[64 + size:])} | starts

    def fits(f, start, refs):
        return start in pointers and table_matches(f, start, refs, overlay, base, size)

    return by_neighbours(functions, found, text, base, starts, fits, game)


def pal_layouts(early, late):
    """Choose one layout per source file. Keep every existing placement and the addresses it refers to. A label
    the two builds name differently (VER_LABEL) at the same address is the same reference. A label the existing
    placements already put at different addresses can never be confirmed (corroborate), so an existing placement
    that refers to one earns nothing and need not be kept."""
    seen = defaultdict(set)
    for start, f, refs in early:
        for name, address in refs.items():
            seen[name].add(address)
    def index(rows):
        return {(f.source, f.name): (start, len(f.code), sorted(refs.values())) for start, f, refs in rows}

    def items_index(rows):
        return {(f.source, f.name): sorted(refs.items()) for _, f, refs in rows}

    before, after = index(early), index(late)
    early_items, late_items = items_index(early), items_index(late)
    added = {source for source, name in after.keys() - before.keys()}
    creditable = {(f.source, f.name) for start, f, refs in early
                  if all(n.startswith(".") or len(seen[n]) < 2 for n in refs)}
    conflicts = {key[0] for key, value in before.items() if key in creditable and after.get(key) != value}
    # A source that keeps its placements but moves or renames an uncreditable one's references may resolve the ambiguity.
    moved = {key[0] for key, value in before.items() if key not in creditable and after.get(key, value) != value}
    renamed = {key[0] for key, value in before.items()
               if key not in creditable and after.get(key) == value and late_items.get(key) != early_items.get(key)}
    return (added | moved | renamed) - conflicts


def file1_pal(functions, later, actors, overlay, base, size, enemy_ver=(), same_game=None):
    # SLES_515.89 uses the later layout in parts of GAME.BIN (e.g. Enemy.sceneFlag at 0xBC1).
    # Try only the very same C functions already verified in File 1. Never mix objects within
    # a file. Recheck all placements together before corroborating relocations and linking.
    eligible = {(f.source, f.name) for f in functions}
    for variants in (later, actors, enemy_ver):
        shared = [f for f in variants if (f.source, f.name) in eligible]
        if not shared:
            continue
        game = shared[0].game if shared[0].game == "f1" else same_game
        rebuilt = {f.source for f in shared}
        mixed = [f for f in functions if f.source not in rebuilt] + shared
        chosen = pal_layouts(find_placements(functions, overlay, base, size, game),
                             find_placements(mixed, overlay, base, size, game)) & rebuilt
        functions = ([f for f in functions if f.source not in chosen] +
                     [f for f in shared if f.source in chosen])
    return functions


def private_constants(placements, game, data_start, data_end, directory):
    """Give each source file its own copy of a constant that Japan pools in the main executable.

    Like the -DkTwoPi=... cases in regional_flags: when placed code refers to one Japanese main
    executable label at several addresses, all inside the regional overlay's data, each source
    file's references become a symbol of their own (a renamed copy of its object). Each copy
    then needs its own corroboration like any other symbol.
    """
    elf = build.VERSIONS[game]["elf"]
    symbols = {**build.symbol_lists(game + ".game"), **linked_labels(elf, "main")}
    main_base, main_text, main_data = loaded_sections(elf)["main"]
    main_end = main_base + len(main_text) + len(main_data)
    addresses = defaultdict(set)
    for _, f, refs in placements:
        for name, address in refs.items():
            if not own_rodata(f, name):
                addresses[name].add(address)

    def japanese(name):
        if name in symbols:
            return symbols[name]
        m = re.fullmatch(r"(?:D|jtbl)_([0-9A-F]{6,8})", name)
        return int(m.group(1), 16) if m else None

    pooled = {name for name, seen in addresses.items()
              if len(seen) > 1 and all(data_start <= a < data_end for a in seen)
              and (j := japanese(name)) is not None and main_base <= j < main_end}
    if not pooled:
        return placements
    # Rename in every placed function of an affected object, so that one object serves the file.
    used = defaultdict(set)
    for _, f, refs in placements:
        used[f.obj] |= pooled & refs.keys()
    copies = {}
    for obj, names in used.items():
        if names:
            tag = re.sub(r"\W", "_", obj.name)
            copy = directory / "private" / obj.name
            copy.parent.mkdir(parents=True, exist_ok=True)
            copy.write_bytes(obj.read_bytes())
            new = {name: f"{name}__{tag}" for name in sorted(names)}
            build.run([build.CROSS + "objcopy", *(f"--redefine-sym={a}={b}" for a, b in new.items()), copy])
            copies[obj] = copy, new
    result = []
    for start, f, refs in placements:
        if f.obj not in copies:
            result.append((start, f, refs))
            continue
        copy, new = copies[f.obj]
        g = replace(f, obj=copy, relocations=[(o, k, new.get(s, s)) for o, k, s in f.relocations])
        result.append((start, g, {new.get(n, n): a for n, a in refs.items()}))
    return result


def verify(version, functions, inputs, later=(), actors=(), enemy_ver=(), us_layout=()):
    spec = VERSIONS[version]
    directory = ROOT / "build" / spec["region"].lower() / version
    directory.mkdir(parents=True, exist_ok=True)
    report = directory / "matches.json"
    report.unlink(missing_ok=True)
    packed = (ROOT / "orig" / version / "BIN/2.DAT").read_bytes()
    if hashlib.sha1(packed).hexdigest() != spec["files"]["BIN/2.DAT"]:
        raise ValueError(f"{version}: wrong disc or revision")
    overlay = unpack(packed)
    load, size, data = struct.unpack_from("<III", overlay, 8)
    if [size, data] != spec["sizes"]["game"] or len(overlay) != 64 + size + data:
        raise ValueError(f"{version}: unsupported gameplay overlay")
    base = load + 64
    if version == "SLES_515.89":
        functions = file1_pal(functions, later, actors, overlay, base, size, enemy_ver)
    elif us_layout:
        # The same whole-file choice for a US File 1 disc (VERSION_F1_US) and for the US and PAL discs of File 2
        # (VERSION_F2_US, VERSION_F2_PAL): a file is rebuilt with the disc's own layout only where that adds
        # placements and moves none. For PAL File 2, enemy_ver holds the files rebuilt with the later compiler
        # build as well (compile_gameplay pal_build), chosen by the same rule.
        functions = file1_pal(functions, (), us_layout, overlay, base, size, enemy_ver,
                              same_game="f2" if spec["game"] == "f2" else None)
    unique, lone = set(), set()
    placements = find_placements(functions, overlay, base, size, spec["game"], unique)
    placements = private_constants(placements, spec["game"], base + size, base + size + data, directory)
    us_main = loaded_sections(version)["main"]
    loaded = loaded_sections(version)
    us_more = {m: loaded[m] for m in ("submain", "single") if m in loaded}
    confirmed = ROOT / "build/regions" / version / "confirmed.json"
    resident = json.loads(confirmed.read_text()) if confirmed.exists() else None
    literals = {sym: val for _, f, _ in placements for sym, val in f.literals}
    evidence = partial(retail_evidence, spec["game"], overlay, load, size, us_main=us_main, us_more=us_more,
                       resident=resident, literals=literals)
    selected = list(corroborate(placements, evidence, unique=unique, lone_out=lone))
    # A static helper cannot resolve to a linker-script symbol. If a helper
    # remains in retail, retain the callers that require its original object too.
    while selected:
        included = {f.name for _, f, _, _ in selected}
        closed = [(address, f, symbols, table) for address, f, symbols, table in selected
                  if (f.local & symbols.keys()) <= included]
        if len(closed) == len(selected):
            break
        selected = closed
    if not selected:
        raise ValueError(f"{version}: no gameplay matches")
    link(directory, overlay, load, size, selected)
    matches = [dict(name=f.name, source=f.source, address=start, size=len(f.code)) for start, f, _, _ in selected]
    tables = []
    for _, f, _, table in selected:
        if isinstance(table, tuple):
            for t_addr, _, t_bytes in table:
                tables.append(dict(name=f.name, address=t_addr, size=len(t_bytes)))
        elif table is not None:
            tables.append(dict(name=f.name, address=table, size=len(f.table)))
    tables.sort(key=lambda entry: entry["address"])
    doc = dict(version=version, module="game", address=base, inputs=inputs, tools=gameplay_tools(), tables=tables,
               text_sha256=hashlib.sha256(overlay[64:64 + size]).hexdigest(),
               overlay_sha256=hashlib.sha256(overlay).hexdigest(), matches=matches,
               lone=sorted(lone & {m["name"] for m in matches}))
    inventory(base, overlay[64:64 + size], matches)
    report.write_text(json.dumps(doc, indent=2) + "\n")
    print(f"{version}: OK {len(matches)} functions, {sum(m['size'] for m in matches):,} code bytes"
          f" ({len(doc['lone'])} of the functions rest on a lone reference)")


def file2_pal(functions, manifest):
    """Replace whole translation units so PAL and US sections never mix within a file."""
    sources = {"src/game/player/player_4.c"}
    other = [f for f in functions if f.source not in sources]
    return other + list(compile_gameplay("f2", manifest, pal_sources=sources))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--all-regions", action="store_true", help="link all three US and both PAL builds")
    parser.add_argument("versions", nargs="*", help="US or PAL version IDs (default all US versions)")
    args = parser.parse_args()
    supported = US + REGIONS["PAL"]
    if args.all_regions and args.versions:
        parser.error("choose --all-regions or individual versions")
    versions = supported if args.all_regions else (args.versions or US)
    if not set(versions) <= set(supported):
        parser.error("expected a US or PAL version from config/bytematch.json")
    inputs = bytematch.input_digest()
    manifest = json.loads((ROOT / "config/progress/manifest.json").read_text())
    if manifest["inputs"] != inputs:
        raise ValueError("stale JP progress, stage the Japanese builds first")
    games = {VERSIONS[v]["game"] for v in versions}
    if "SLES_515.89" in versions:
        games.add("f2")  # alternate layout of shared File 1 gameplay sources
    compiled = {game: list(compile_gameplay(game, manifest)) for game in sorted(games)}
    for version in versions:
        functions = compiled[VERSIONS[version]["game"]]
        if version == "SLES_515.89":
            actors = list(compile_gameplay("f1", manifest, pal_actors=True))
            enemy_ver = list(compile_gameplay("f1", manifest, pal_actors=True, pal_enemy_ver=True))
            verify(version, functions, inputs, compiled["f2"], actors, enemy_ver)
        elif version == "SLES_533.19":
            layout = list(compile_gameplay("f2", manifest, file2_region="PAL"))
            newer = list(compile_gameplay("f2", manifest, file2_region="PAL", pal_build=True))
            verify(version, file2_pal(functions, manifest), inputs, us_layout=layout, enemy_ver=newer)
        elif VERSIONS[version]["game"] == "f1":
            if "f1_us" not in compiled:
                compiled["f1_us"] = list(compile_gameplay("f1", manifest, us_layout=True))
            # v2.00 changed a little gameplay code of its own: those files are built once more with its macro,
            # and chosen by the same whole-file rule.
            newer = (list(compile_gameplay("f1", manifest, us_layout=True, us_200=True))
                     if version == "SLUS_207.65_v2.00" else ())
            verify(version, functions, inputs, us_layout=compiled["f1_us"], enemy_ver=newer)
        else:
            if "f2_us" not in compiled:
                compiled["f2_us"] = list(compile_gameplay("f2", manifest, file2_region="US"))
            verify(version, functions, inputs, us_layout=compiled["f2_us"])


if __name__ == "__main__":
    main()
