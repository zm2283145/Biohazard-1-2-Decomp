#!/usr/bin/env python3
"""Relink verified JP C objects in the other retail executables and non-game overlays.

Run after the private JP build and progress staging. Regional links use original
bytes for gaps. Only whole sections confirmed in both link maps earn credit.
"""
import argparse
import hashlib
import json
import re
import struct
import sys
from bisect import bisect_right
from collections import defaultdict
from dataclasses import dataclass, replace
from functools import partial
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build
import bytematch
import folders
import mwo_sections
from outbreak_regions import VERSIONS, loaded_sections
from outbreak_report import CREDIT, UNTRACKED

OUT = ROOT / "build/regions"
REGIONS = [v for v, spec in VERSIONS.items() if spec["region"] != "JP"]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def object_tools():
    names = ("region_objects.py", "us_gameplay.py", "outbreak_regions.py")
    return {name: digest((ROOT / "tools" / name).read_bytes().replace(b"\r\n", b"\n")) for name in names}


def eligible(row):
    return (row["status"] in CREDIT and row["source"].endswith(".c")
            and row["draft"] == "False" and row["size"] >= 8
            # The skip list leaves a function out of the files both games share. A game's own file still builds it.
            # DNAS is in no report, so its programs keep the old rule.
            and (row["shared_skip"] == "False" or row["status"] == "version" and row["module"] not in UNTRACKED))


def _cross_game_donors(version, spec, inputs):
    game = spec.get("game")
    if game not in ("f1", "f2"):
        return {}
    manifest_path = ROOT / "config/progress/manifest.json"
    if not manifest_path.is_file():
        return {}
    manifest = json.loads(manifest_path.read_text())
    if manifest.get("inputs") != inputs:
        return {}
    other_game = "f2" if game == "f1" else "f1"
    other_elf = bytematch.VERSIONS[other_game]["elf"]
    other_path = ROOT / "config/progress" / f"{other_elf}.csv"
    if not other_path.is_file() or bytematch.sha256(other_path) != manifest.get(other_elf, {}).get("audit"):
        raise ValueError(f"{version}: stale cross-game donor audit")
    return bytematch.staged_rows(other_path, other_game)


def regional_library_rows():
    """Rows for `libraries/**/*_reg.c` and `regional/library/**/*_reg.c` archive units linked only into US or PAL builds."""
    import signs

    out = defaultdict(list)
    for path in sorted(folders.LIBRARIES.rglob("*_reg.c")):
        if folders.owner(path) != folders.REGIONAL:
            continue
        module = folders.program_of(path)
        rel = path.relative_to(ROOT).as_posix()
        for fn_name, _ in signs.functions(path)[0]:
            out[module].append(dict(name=fn_name, source=rel, status="library",
                                    draft="False", shared_skip="False", size=24, address=0))
    reg_lib_dir = ROOT / "regional/library"
    if reg_lib_dir.is_dir():
        for path in sorted(reg_lib_dir.rglob("*_reg.c")):
            rel = path.relative_to(ROOT).as_posix()
            for fn_name, _ in signs.functions(path)[0]:
                out["main"].append(dict(name=fn_name, source=rel, status="library",
                                        draft="False", shared_skip="False", size=24, address=0))
    return dict(out)


def _regional_only_donors(inputs):
    manifest_path = ROOT / "config/progress/manifest.json"
    if not manifest_path.is_file():
        return {}
    manifest = json.loads(manifest_path.read_text())
    if manifest.get("inputs") != inputs:
        return {}
    return regional_library_rows()


def validated_rows(version, evidence, inputs, donors, retail=None, *, cross_donors=None, regional_donors=None):
    """Check compact evidence without a disc or build directory. Optional retail = sections(version)."""
    spec = VERSIONS[version]
    expected = dict(version=version, inputs=inputs, tools=object_tools(), retail=spec["files"])
    if (spec["region"] == "JP" or not isinstance(evidence, dict) or set(evidence) != set(expected) | {"modules"}
            or any(evidence[k] != v for k, v in expected.items())):
        raise ValueError(f"{version}: stale regional object link")
    if not isinstance(evidence["modules"], dict) or not evidence["modules"]:
        raise ValueError(f"{version}: no linked objects")
    if cross_donors is None:
        cross_donors = _cross_game_donors(version, spec, inputs)
    if regional_donors is None:
        regional_donors = _regional_only_donors(inputs)
    result, incomplete = {}, set()
    for name, group in evidence["modules"].items():
        if name == "game" or name not in donors or name not in spec["sizes"]:
            raise ValueError(f"{version}: invalid object module {name}")
        size, data_size = spec["sizes"][name]
        base_keys = {"address", "text_sha256", "matches"}
        has_tables = isinstance(group, dict) and ("tables" in group or "data_sha256" in group)
        want_keys = base_keys | ({"data_sha256", "tables"} if has_tables else set())
        # The functions that rest on a lone reference (corroborate_objects), when there are any.
        has_lone = isinstance(group, dict) and "lone" in group
        if has_lone:
            want_keys |= {"lone"}
            if (not isinstance(group["lone"], list) or not group["lone"] or group["lone"] != sorted(set(group["lone"]))
                    or not {m.get("name") for m in group.get("matches", ()) if isinstance(m, dict)} >= set(group["lone"])):
                raise ValueError(f"{version}: invalid lone-reference list for {name}")
        if (not isinstance(group, dict) or set(group) != want_keys
                or not group["matches"] or not isinstance(group["text_sha256"], str)
                or not isinstance(group["matches"], list) or not re.fullmatch("[0-9a-f]{64}", group["text_sha256"])
                or (has_tables and (not isinstance(group["data_sha256"], str)
                                    or not re.fullmatch("[0-9a-f]{64}", group["data_sha256"])
                                    or not isinstance(group["tables"], list)))):
            raise ValueError(f"{version}: invalid object evidence for {name}")
        base = group["address"]
        if type(base) is not int or base % 4 or not 0x100000 <= base < base + size + data_size <= 0x2000000:
            raise ValueError(f"{version}: invalid load address for {name}")
        # All retail main ELFs load their first segment at 0x100000. Their
        # file offsets vary, but sections() already strips the headers.
        if name == "main" and base != 0x100000:
            raise ValueError(f"{version}: wrong main load address")
        if retail is not None:
            addr, text, data_item = retail[name]
            actual_data_size = data_item if isinstance(data_item, int) else len(data_item)
            if addr != base or [len(text), actual_data_size] != spec["sizes"][name] or digest(text) != group["text_sha256"]:
                raise ValueError(f"{version}: mismatched retail text for {name}")
            if has_tables and isinstance(data_item, (bytes, bytearray)) and digest(data_item) != group["data_sha256"]:
                raise ValueError(f"{version}: mismatched retail data for {name}")
        primary = {(r["source"], r["name"]): r for r in donors[name] if eligible(r)}
        secondary = {(r["source"], r["name"]): r for r in (cross_donors or {}).get(name, ()) if eligible(r)}
        reg_only = {(r["source"], r["name"]): r for r in (regional_donors or {}).get(name, ()) if eligible(r)}
        rows, seen, used_secondary, used_regional, end = [], set(), set(), set(), base
        for match in group["matches"]:
            if (not isinstance(match, dict) or set(match) != {"name", "source", "address", "size"}
                    or not isinstance(match["name"], str) or not isinstance(match["source"], str)):
                raise ValueError(f"{version}: invalid regional match fields")
            symbol, start, length = match["name"], match["address"], match["size"]
            key = (match["source"], symbol)
            row = primary.get(key)
            if row is None:
                row = secondary.get(key)
                if row is not None:
                    used_secondary.add(match["source"])
                else:
                    row = reg_only.get(key)
                    if row is not None:
                        used_regional.add(match["source"])
            # A regional rebuild without small-data addressing can be longer than the Japanese code.
            if (not row or symbol in seen
                    or type(start) is not int or type(length) is not int or start % 4 or length % 4
                    or not end <= start < start + length <= base + size):
                raise ValueError(f"{version}: invalid {name} function {symbol}")
            rows.append(dict(match, status=row["status"]))
            seen.add(symbol)
            end = start + length
        data_end = base + size
        for table in group.get("tables", ()):
            if not isinstance(table, dict) or set(table) != {"name", "address", "size"}:
                raise ValueError(f"{version}: invalid regional table fields for {name}")
            tname, tstart, tlen = table["name"], table["address"], table["size"]
            if (tname not in seen or type(tstart) is not int or type(tlen) is not int
                    or tstart % 4 or tlen <= 0
                    or not data_end <= tstart < tstart + tlen <= base + size + data_size):
                raise ValueError(f"{version}: invalid {name} table {tname}")
            data_end = tstart + tlen
        used = {r["source"] for r in rows}
        incomplete.update(r["source"] for r in donors[name] if r["source"] in used and r["name"] not in seen)
        incomplete.update(r["source"] for r in (cross_donors or {}).get(name, ())
                          if r["source"] in used_secondary and r["name"] not in seen)
        incomplete.update(r["source"] for r in (regional_donors or {}).get(name, ())
                          if r["source"] in used_regional and r["name"] not in seen)
        result[name] = rows
    return result, incomplete


SHT_SYMTAB, SHT_REL, STT_FUNC, STT_SECTION = 2, 9, 2, 3
_SYMBOL_CACHE = {}


@dataclass(frozen=True)
class RoSlice:
    """One per-function read-only data section (`.rodata.<fn>[.<n>]`) and its relocations."""
    sym: str
    section: str
    data: bytes
    relocations: tuple = ()
    ro_symbols: tuple = ()


def ro_slices_of(f):
    if hasattr(f, "ro_slices"):
        return f.ro_slices
    if f.table:
        from us_gameplay import own_rodata

        sym = next((s for _, _, s in f.relocations if own_rodata(f, s)), ".rodata." + f.name)
        return (RoSlice(sym, ".rodata." + f.name, f.table, f.table_relocations, f.ro_symbols),)
    return ()


def own_ro_syms(f):
    return {sl.sym for sl in ro_slices_of(f)}


def rodata_matches(f, start, symbols, data, data_base):
    """Verify relocated switch destinations and literal bytes against the disc's initialized data."""
    slices = ro_slices_of(f)
    present = {
        name for name in symbols
        if name.startswith("@") or name == ".rodata." + f.name or name.startswith(".rodata." + f.name + ".")
    }
    if not slices:
        return not present
    if present != {sl.sym for sl in slices}:
        return False
    spans = []
    new_syms = dict(symbols)
    for sl in slices:
        taddr = new_syms[sl.sym]
        if taddr % 4:
            return False
        offset = taddr - data_base
        if not 0 <= offset <= len(data) - len(sl.data):
            return False
        expected = bytearray(sl.data)
        for r_off, kind, sym in sl.relocations:
            if kind != "R_MIPS_32" or r_off % 4 or not 0 <= r_off <= len(expected) - 4:
                return False
            delta, = struct.unpack_from("<I", expected, r_off)
            if sym in (f.name, ".text." + f.name):
                if delta % 4 or delta >= len(f.code):
                    return False
                struct.pack_into("<I", expected, r_off, start + delta)
            elif re.fullmatch(r"[a-zA-Z_]\w*", sym):
                actual_word, = struct.unpack_from("<I", data, offset + r_off)
                target = (actual_word - delta) & 0xffffffff
                if not 0x100000 <= target < 0x2000000 or new_syms.setdefault(sym, target) != target:
                    return False
                struct.pack_into("<I", expected, r_off, actual_word)
            else:
                return False
        if data[offset:offset + len(expected)] != expected:
            return False
        spans.append((taddr, taddr + len(expected)))
    spans.sort()
    if not all(b[0] >= a[1] for a, b in zip(spans, spans[1:])):
        return False
    symbols.update(new_syms)
    return True


def compiled_functions(elf, module, rows, base, text, data=b""):
    """Check the live JP map and each donor's unlinked object, including lender paths."""
    from us_gameplay import references

    folder = ROOT / "build" / elf / module
    map_load0 = (folder / "link.map").read_text().split("\n.load0 ", 1)[1].split("\n.load0_bss", 1)[0]
    entries = re.findall(r"^ \.text\.(\S+)\s+(0x\w+)\s+(0x\w+) (\S+)$", map_load0, re.M)
    mapped = {(name, int(a, 16), int(n, 16), ROOT / obj) for name, a, n, obj in entries}
    ro_entries = re.findall(r"^ \.rodata\.(\S+)\s+(0x\w+)\s+(0x\w+) (\S+)$", map_load0, re.M)
    mapped_ro = {(name, int(n, 16), ROOT / obj) for name, _, n, obj in ro_entries}
    files = defaultdict(list)
    for row in rows:
        if not eligible(row):
            continue
        ext = ".linked.o" if row["status"] == "library" else ".o"
        obj = folder / "c" / (row["source"].replace("/", "_") + ext)
        key = (row["name"], row["address"], row["size"], obj)
        if key not in mapped:
            raise ValueError(f"{elf}.{module}: missing JP map entry {key}")
        files[obj].append(row)

    for obj, members in files.items():
        for row, f in object_functions(obj, members, elf, mapped_ro, data):
            start = row["address"] - base
            if len(f.code) != row["size"] or not 0 <= start <= len(text) - len(f.code):
                raise ValueError(f"{elf}.{module}: wrong JP size for {row['name']}")
            jp_refs = references(f, text[start:start + len(f.code)])
            if jp_refs is not None and rodata_matches(f, row["address"], jp_refs, data, base + len(text)):
                yield f


def object_functions(obj, members, elf, mapped_ro=None, data=b""):
    """(row, Function) for each member whose relocations the regional link supports.
    mapped_ro, from the Japanese link map, also requires each literal section to be linked
    there. Without it (a regional build) a shared literal section is not supported."""
    from us_gameplay import Function

    sh_names = [nm for nm, _ in mwo_sections.sections(obj)]
    sh_info = build.shared_rodata(obj)
    shared_owner = sh_info[0] if sh_info else None
    listing = build.run([build.CROSS + "readelf", "-Wrs", obj])
    local = {line.split()[-1] for line in listing.splitlines() if re.search(r"FUNC\s+LOCAL", line)}
    at_shndx = {}
    rels = defaultdict(list)
    section = ""
    for line in listing.splitlines():
        if line.startswith("Relocation section "):
            section = line.split("'")[1].removeprefix(".rel")
        elif (section.startswith(".text.") or section.startswith(".rodata.")) and re.match(r"^[0-9a-fA-F]{8} ", line):
            offset, _, kind, _, *names = line.split()
            rels[section].append((int(offset, 16), kind, names[0] if len(names) == 1 else ""))
        else:
            parts = line.split()
            if len(parts) >= 8 and parts[0].endswith(":") and parts[7].startswith("@"):
                at_shndx[parts[7]] = parts[6]
    for row in members:
        name = row["name"]
        section = ".text." + name
        ro_section = ".rodata." + name
        if section not in sh_names:
            continue
        # GCC refers to a static function of the same file through its section symbol. Name the
        # function instead; if not linked itself, stage_objects externalizes it once corroborated.
        statics = {s[6:] for _, _, s in rels[section] if s.startswith(".text.") and s in sh_names}
        refs = [(o, k, s[6:] if s[6:] in statics and s.startswith(".text.") else s) for o, k, s in rels[section]]
        ro_subs = [nm for nm in sh_names if nm == ro_section or nm.startswith(ro_section + ".")]
        ro_sub_by_idx = {str(sh_names.index(nm)): nm for nm in ro_subs}
        peer_ro = (".rodata." + shared_owner) if shared_owner and shared_owner != name else None

        allowed = True
        used_ro = {}
        fn_local = set(local) | (statics - {name})
        for _, kind, symbol in refs:
            if kind not in ("R_MIPS_26", "R_MIPS_HI16", "R_MIPS_LO16"):
                allowed = False
                break
            if re.fullmatch(r"[a-zA-Z_]\w*", symbol):
                continue
            if symbol in ro_subs and shared_owner in (None, name):
                used_ro[symbol] = symbol
                continue
            if symbol.startswith("@") and at_shndx.get(symbol) in ro_sub_by_idx and shared_owner in (None, name):
                used_ro[symbol] = ro_sub_by_idx[at_shndx[symbol]]
                continue
            if (peer_ro and symbol == peer_ro and mapped_ro is not None
                    and any(m[0] == shared_owner and m[2] == obj for m in mapped_ro)):
                fn_local.add(shared_owner)
                continue
            allowed = False
            break
        if not allowed:
            continue

        slices = []
        if used_ro:
            if not data or len(set(used_ro.values())) != len(used_ro):
                continue
            ok_ro = True
            for sym, sec_nm in sorted(used_ro.items(), key=lambda kv: sh_names.index(kv[1])):
                tbytes = mwo_sections.section_bytes(obj, sec_nm)
                if mapped_ro is not None and sec_nm == ro_section and (name, len(tbytes), obj) not in mapped_ro:
                    ok_ro = False
                    break
                s_rels = tuple(
                    (o, k, s[6:] if s[6:] in statics and s.startswith(".text.") else s)
                    for o, k, s in rels[sec_nm]
                )
                if any(k != "R_MIPS_32" or (s not in (name, section) and not re.fullmatch(r"[a-zA-Z_]\w*", s))
                       for _, k, s in s_rels):
                    ok_ro = False
                    break
                fn_local |= ({s for _, _, s in s_rels if s in local or s in statics} - {name, section})
                s_defs = tuple(mwo_sections.defined_objects(obj, sec_nm))
                slices.append(RoSlice(sym, sec_nm, tbytes, s_rels, s_defs))
            if not ok_ro:
                continue

        code = mwo_sections.section_bytes(obj, section)
        sl0 = slices[0] if len(slices) == 1 and slices[0].section == ro_section else None
        fn = Function(name, row["source"], obj, code, refs,
                      sl0.data if sl0 else b"", fn_local,
                      sl0.relocations if sl0 else (), sl0.ro_symbols if sl0 else (),
                      game=elf, jp_address=row["address"])
        fn.ro_slices = tuple(slices)
        yield row, fn


REGION_DEFINES = {("f1", "US"): " -DVERSION_F1_US", ("f1", "PAL"): " -DVERSION_F1_PAL",
                  ("f2", "US"): " -DNETFRONT_REGIONAL -DMENU_BUTTONS_WEST -DVERSION_F2_US",
                  ("f2", "PAL"): " -DNETFRONT_REGIONAL -DMENU_BUTTONS_WEST -DVERSION_F2_PAL"}
EXTRA_REGION_DEFINES = {
    ("f2", "US"): (" -DNETFRONT_REGIONAL -DMENU_BUTTONS_WEST -DVERSION_F2_US -DVERSION_F1_US",),
    ("f2", "PAL"): (" -DNETFRONT_REGIONAL -DMENU_BUTTONS_WEST -DVERSION_F2_PAL -DVERSION_F1_US",
                    " -DNETFRONT_REGIONAL -DVERSION_F2_PAL -DVERSION_F1_PAL"),
    ("f1", "US"): (" -DVERSION_F1_US -DVERSION_F1_US_200",),
    ("f1", "PAL"): (" -DVERSION_F1_PAL -DVERSION_F1_US",),
}


def _compile_mwcc_module(game, elf, module, rows, defines_str, subdir, *, region=None, allow_fail=False,
                         cc_override=None, skip_ccs=()):
    import os
    from us_gameplay import PAL_BUILD, PAL_OLD_BUILD, regional_flags

    files = defaultdict(list)
    for row in rows:
        if eligible(row):
            files[row["source"]].append(row)
    compilers = ROOT / "tools/compilers"
    output = OUT / elf / subdir / module
    output.mkdir(parents=True, exist_ok=True)
    for source, members in sorted(files.items()):
        cc, flags = build.compiler_for(ROOT / source, game)
        if not cc.startswith("mwcps2") or cc in skip_ccs:
            continue
        if cc_override is not None:
            cc = cc_override
        elif (game, region) == ("f2", "PAL") and cc == PAL_OLD_BUILD:
            cc = PAL_BUILD  # PAL File 2 came later and used the July build throughout, as in us_gameplay.py
        if "-sdatathreshold" in flags:
            flags = re.sub(r"-sdatathreshold\s+\S+", "-sdatathreshold 0", flags)
        else:
            flags += " -sdatathreshold 0"
        flags += regional_flags(source) + defines_str
        obj = output / (source.replace("/", "_") + ".o")
        raw = obj.with_suffix(".raw.o")
        result = build.run_mwcc(compilers, cc, compilers / cc / "mwccps2.exe", flags, [f"-DVERSION_{game.upper()}"],
                                raw, source, dict(os.environ, MWCIncludes="."))
        if result.returncode:
            if allow_fail:
                continue
            raise SystemExit(source + "\n" + result.stdout + result.stderr)
        mwo_sections.rename(raw, obj)
        mwo_sections.rename_to_symbols(obj)
        mwo_sections.number_rodata(obj)
        raw.unlink()
        # Like build.compile_sources, a version-specific definition takes precedence.
        names = {row["name"] for row in members}
        unused = [s[6:] for s, _ in mwo_sections.sections(obj) if s.startswith(".text.") and s[6:] not in names]
        if unused and folders.owner(source) == folders.BOTH:
            build.run([build.CROSS + "objcopy", *(f"--weaken-symbol={n}" for n in unused), obj])
        yield source, obj, members


def regional_functions(game, elf, module, rows, region):
    """Rebuild each Metrowerks source of a module without small-data addressing.

    The US and PAL builds load small globals with absolute addresses where Japan uses GP,
    as the regional gameplay overlays do. REGION_DEFINES selects a region's own record
    layouts. A function of such an object earns credit only through the same placement and
    link checks as a Japanese object.
    """
    yield from _compile_mwcc_module(game, elf, module, rows, REGION_DEFINES.get((game, region), ""), region,
                                    region=region)


def _assign_single_gcc_rodata(obj):
    """If an ee-gcc `-ffunction-sections` object has one `.rodata` section referenced by
    exactly one `.text.<fn>` section, rename `.rodata` to `.rodata.<fn>`."""
    p = Path(obj)
    d = bytearray(p.read_bytes())
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    str_sh = shdrs[e_shstrndx]
    raw_names = bytes(d[str_sh[4]:str_sh[4] + str_sh[5]])
    sec_names = [raw_names[s[0]:raw_names.index(b"\0", s[0])].decode() for s in shdrs]
    if sec_names.count(".rodata") != 1:
        return
    ro_idx = sec_names.index(".rodata")
    sym_idx = next((i for i, s in enumerate(shdrs) if s[1] == SHT_SYMTAB), None)
    if sym_idx is None:
        return
    sym_sh = shdrs[sym_idx]
    ro_syms = {
        k for k in range(sym_sh[5] // 16)
        if struct.unpack_from("<H", d, sym_sh[4] + k * 16 + 14)[0] == ro_idx
    }
    users = set()
    for i, s in enumerate(shdrs):
        if s[1] == SHT_REL and s[6] == sym_idx and sec_names[i].startswith(".rel.text."):
            for k in range(s[5] // 8):
                _, r_info = struct.unpack_from("<II", d, s[4] + k * 8)
                if (r_info >> 8) in ro_syms:
                    users.add(sec_names[i].removeprefix(".rel.text."))
    if len(users) != 1:
        return
    (owner,) = users
    new_names = bytearray(raw_names)
    shdrs[ro_idx][0] = len(new_names)
    new_names += f".rodata.{owner}".encode() + b"\0"
    if ".rel.rodata" in sec_names:
        r_idx = sec_names.index(".rel.rodata")
        shdrs[r_idx][0] = len(new_names)
        new_names += f".rel.rodata.{owner}".encode() + b"\0"
    if len(d) % 4:
        d.extend(b"\0" * (4 - len(d) % 4))
    str_sh[4], str_sh[5] = len(d), len(new_names)
    d.extend(new_names)
    for i, s in enumerate(shdrs):
        struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
    p.write_bytes(d)


def compile_regional_library_functions(region):
    """Compile `libraries/**/*_reg.c` regional-only SDK donors for `region`."""
    import eegcc

    rows_by_mod = regional_library_rows()
    if not rows_by_mod:
        return {}
    defines = ["-DVERSION_PAL"] if region == "PAL" else []
    jobs = []
    targets = []
    for module, rows in sorted(rows_by_mod.items()):
        by_src = defaultdict(list)
        for r in rows:
            by_src[r["source"]].append(r)
        for source, members in sorted(by_src.items()):
            cc, flags = build.compiler_for(ROOT / source, "f1")
            if not eegcc.is_eegcc(cc):
                continue
            pfx = "regdir_" if source.startswith("regional/") else ""
            variants = [(cc, f"{pfx}base")]
            if region == "PAL" and cc.startswith("ee-gcc2.9-"):
                variants.append(("ee-gcc2.96", f"{pfx}gcc296"))
            for vcc, tag in variants:
                obj = OUT / "reg_only" / region / tag / module / (source.replace("/", "_") + ".o")
                obj.parent.mkdir(parents=True, exist_ok=True)
                jobs.append((vcc, flags, source, str(obj), defines))
                targets.append((module, tag, obj, members))
    if jobs:
        failed = eegcc.run_batch(jobs)
        if failed:
            raise SystemExit(f"regional library compile failed: {failed}")
    out = defaultdict(lambda: defaultdict(list))
    for module, tag, obj, members in targets:
        mwo_sections.rename_to_symbols(obj)
        _assign_single_gcc_rodata(obj)
        mwo_sections.number_rodata(obj)
        for _, fn in object_functions(obj, members, "REGIONAL", None, b"\x00"):
            out[module][tag].append(fn)
    return {m: [lst for _, lst in sorted(by_tag.items())] for m, by_tag in out.items()}


def extra_regional_variants(game, elf, module, rows, region, jp_data):
    """Additional regional macro variants (such as Western 16-byte lobby IDs on File 2)
    tried only as per-function fallbacks for unplaced functions."""
    variants = []
    if region == "PAL" and module != "netwk":
        from us_gameplay import PAL_BUILD, PAL_OLD_BUILD
        skip = (PAL_BUILD, PAL_OLD_BUILD) if game == "f2" else (PAL_BUILD,)
        fns = [f for _, obj, members in _compile_mwcc_module(
                   game, elf, module, rows, REGION_DEFINES.get((game, region), ""),
                   f"{region}_palcc", region=region, allow_fail=True,
                   cc_override=PAL_BUILD, skip_ccs=skip)
               for _, f in object_functions(obj, members, elf, None, jp_data)]
        if fns:
            variants.append(fns)
    for idx, defs_str in enumerate(EXTRA_REGION_DEFINES.get((game, region), ())):
        fns = [f for _, obj, members in _compile_mwcc_module(game, elf, module, rows, defs_str,
                                                             f"{region}_v{idx}", region=region, allow_fail=True)
               for _, f in object_functions(obj, members, elf, None, jp_data)]
        if fns:
            variants.append(fns)
    return variants


def choose_layouts(japanese, regional, base, text, data, fallback=(), cross_game=()):
    """Upgrade whole files with pal_layouts first, then allow unplaced functions (including
    verified cross-game donors) to take a non-overlapping placement when every external
    reference agrees with already-settled targets."""
    from us_gameplay import pal_layouts

    current = list(japanese)
    rebuilt = {f.source for f in regional}
    mixed = [f for f in current if f.source not in rebuilt] + list(regional)
    chosen = pal_layouts(list(placements(current, base, text, data)), list(placements(mixed, base, text, data))) & rebuilt
    current = [f for f in current if f.source not in chosen] + [f for f in regional if f.source in chosen]

    cur_placed = list(placements(current, base, text, data))
    placed_names = {f.name for _, f, _ in cur_placed}
    cur_by_name = {f.name: f for f in current}

    for allow_new_names, pools in ((False, (japanese, regional, *fallback, *cross_game)),
                                   (True, (regional, *fallback, *cross_game))):
        for var in pools:
            extra_cands = [
                f for f in var
                if f.name not in placed_names
                and (allow_new_names or f.name in cur_by_name)
            ]
            if not extra_cands:
                continue
            occupied_spans = sorted((a, a + len(f.code)) for a, f, _ in cur_placed)
            starts_only = [s for s, _ in occupied_spans]

            def free_span(a, sz):
                idx = bisect_right(starts_only, a)
                if idx > 0 and occupied_spans[idx - 1][1] > a:
                    return False
                if idx < len(occupied_spans) and a + sz > occupied_spans[idx][0]:
                    return False
                return True

            seen = defaultdict(set)
            for _, f, refs in cur_placed:
                own = own_ro_syms(f)
                for s, a in refs.items():
                    if s not in own:
                        seen[s].add(a)
            cand_names = {g.name for g in extra_cands}
            trial = [f for f in current if f.name not in cand_names] + extra_cands
            trial_placed = list(placements(trial, base, text, data))
            safe_extra = []
            used_spans = []
            for ga, g, grefs in trial_placed:
                if g.name not in cand_names or not free_span(ga, len(g.code)):
                    continue
                if any(not (ga + len(g.code) <= b0 or ga >= b1) for b0, b1 in used_spans):
                    continue
                own = own_ro_syms(g)
                if all(len(seen[s]) != 1 or a in seen[s] for s, a in grefs.items() if s not in own):
                    safe_extra.append(g)
                    used_spans.append((ga, ga + len(g.code)))
                    for s, a in grefs.items():
                        if s not in own:
                            seen[s].add(a)
            if not safe_extra:
                continue
            safe_names = {g.name for g in safe_extra}
            merged = [f for f in current if f.name not in safe_names] + safe_extra
            merged_placed = list(placements(merged, base, text, data))
            merged_names = {f.name for _, f, _ in merged_placed}
            if placed_names <= merged_names:
                for g in safe_extra:
                    if g.name in merged_names:
                        cur_by_name[g.name] = g
                current = list(cur_by_name.values())
                cur_placed = merged_placed
                placed_names = merged_names
    current = own_branches(current, cur_placed, (regional, *fallback), base, text)
    return drop_other_builds(current, japanese, regional)


def drop_other_builds(current, japanese, regional):
    """Leave out a Japanese form that is only on the disc as another function. When its own source gives other code in
    the region's form, and another function's regional form is the same code with the same references, the place
    belongs to that one. (A request number that means another request in the other build.) Twins stay: their own
    regional form is still the same code."""
    def shape(f):
        return bytes(f.code), tuple(f.relocations)

    own = {(f.source, f.name): shape(f) for f in regional}
    old = {id(f) for f in japanese}
    taken = {shape(f) for f in current if id(f) not in old and own.get((f.source, f.name)) == shape(f)}
    return [f for f in current
            if id(f) not in old or shape(f) not in taken or own.get((f.source, f.name), shape(f)) == shape(f)]


def own_branches(current, placed, pools, base, text):
    """Settle symbols that two placed functions put at different addresses. A version's branch of a source can call
    another function and still give the same instructions, so either compile fits the place. Where the one that was
    taken names a disputed symbol at an address fewer functions agree on, take the compile whose references agree."""
    from us_gameplay import references

    users = defaultdict(lambda: defaultdict(set))
    for _, f, refs in placed:
        own = own_ro_syms(f)
        for s, a in refs.items():
            if s not in own and not s.startswith((".", "@")):
                users[s][a].add(f.name)
    disputed = {s for s, places in users.items() if len(places) > 1}
    if not disputed:
        return current
    others = defaultdict(list)
    for pool in pools:
        for g in pool:
            others[g.name].append(g)

    def odd(refs, name):
        """How many references put a symbol elsewhere than most of the other functions do."""
        count = 0
        for s, a in refs.items():
            votes = {x: len(who - {name}) for x, who in users.get(s, {}).items()}
            if votes and max(votes.values()) > votes.get(a, 0):
                count += 1
        return count

    swapped = {}
    for a, f, refs in placed:
        if disputed.isdisjoint(refs):
            continue
        best = odd(refs, f.name)
        for g in others[f.name]:
            if best and len(g.code) == len(f.code) and g is not f:
                r = references(g, text[a - base:a - base + len(g.code)])
                if r is not None and odd(r, f.name) < best:
                    swapped[f.name], best = g, odd(r, f.name)
    return [swapped.get(f.name, f) for f in current]


def entry_points(base, text):
    """Direct call and tail-call targets, and the first word after each return or tail call
    and its padding. Only direct calls (calls) may not land inside a placed body."""
    starts = {base}
    calls = set()
    words = [w for w, in struct.iter_unpack("<I", text)]
    for i, w in enumerate(words):
        if w >> 26 == 3:
            calls.add((w & 0x3ffffff) * 4)
        elif w == 0x03e00008 or w >> 26 == 2:
            if w >> 26 == 2:
                target = (w & 0x3ffffff) * 4
                if base <= target < base + len(text):
                    starts.add(target)
            j = i + 2
            while j < min(i + 5, len(words)) and words[j] == 0:
                j += 1
            if j < len(words):
                starts.add(base + j * 4)
        elif w == 0x0000000c and words[i + 1:i + 3] == [0, 0]:      # the exit system call does not return
            starts.add(base + i * 4 + 12)
    starts.update(calls)
    return starts, sorted(calls)


def placements(functions, base, text, data=b"", unique_out=None):
    """GCC and MWCC use different alignments. Require a direct call or a return boundary.
    unique_out, a set, receives the names of the placed functions whose code fits exactly one place."""
    from us_gameplay import by_neighbours, called_placements, references, shape

    starts, calls = entry_points(base, text)
    keys = shape(text)
    index = {shape(f.code[:32]): [] for f in functions if len(f.code) >= 32}
    for i in range(0, len(text) - 31, 4):
        key = keys[i:i + 32]
        if key in index:
            index[key].append(i)
    found = defaultdict(list)
    data_base = base + len(text)
    candidates = []
    for f in functions:
        n = len(f.code)
        if n < 32:
            continue
        choices = []
        for off in index[shape(f.code[:32])]:
            if off + n > len(text):
                continue
            symbols = references(f, text[off:off + n])
            if symbols is not None and rodata_matches(f, base + off, symbols, data, data_base):
                choices.append((base + off, symbols))
        if choices:
            candidates.append((f, choices))
    # A body that fits at several addresses (twins that differ only in what they call or load) takes the one
    # whose references agree with the functions that fit at one address only, or the one a settled function
    # calls, when exactly one does. Each settled twin can settle others.
    def entry(f, address):
        k = bisect_right(calls, address)
        return address in starts and (k == len(calls) or calls[k] >= address + len(f.code))

    names = {f.name for f, _ in candidates}
    private = {s for f in functions for s in f.local}
    settled = {f.name: choices[0] for f, choices in candidates if len(choices) == 1 and entry(f, choices[0][0])}
    # A function that never returns (an endless loop) leaves no return in front of the next one: that one starts where
    # a settled function ends.
    sizes = {f.name: len(f.code) for f, _ in candidates}
    ends = {(address + sizes[name] + 7) & ~7 for name, (address, _) in settled.items()} - starts
    starts |= {address for address in ends if address % 4 == 0}
    settled = {f.name: choices[0] for f, choices in candidates if len(choices) == 1 and entry(f, choices[0][0])}
    # Twins (same code, another callee) can fit at one address together. One that calls a settled function
    # somewhere else, or calls an address another function settled at, is not placed, so the right twin keeps
    # the address alone.
    defined = {f.name for f in functions}
    at = defaultdict(set)
    for name, (address, _) in settled.items():
        at[address].add(name)
    wrong = {name for name, (address, symbols) in settled.items()
             if len(at[address]) > 1 and any(s != name and (s in settled and settled[s][0] != a or s in defined and at[a] and s not in at[a])
                    for s, a in symbols.items())}
    for name in wrong:
        del settled[name]
    for _ in range(4):
        unique = {name: choice[0] for name, choice in settled.items()}
        # Twins can also differ only in the offset they load from one global (the getters of the plaza, lobby and
        # room tables). A global that three or more settled functions put at one address, and none elsewhere,
        # decides between them like a settled function does.
        seen = defaultdict(list)
        for name, (_, symbols) in settled.items():
            for s, a in symbols.items():
                if s not in names and s not in private and re.fullmatch(r"[A-Za-z_]\w*", s):
                    seen[s].append(a)
        for s, where in seen.items():
            if len(where) >= 3 and len(set(where)) == 1:
                unique.setdefault(s, where[0])
        called = defaultdict(set)
        for name, (_, symbols) in settled.items():
            for s, a in symbols.items():
                if s in names:
                    called[s].add(a)
        more = {}
        for f, choices in candidates:
            if f.name in settled or len(choices) < 2:
                continue
            agree = [c for c in choices if all(unique.get(s, a) == a for s, a in c[1].items())
                     and (any(unique.get(s) == a for s, a in c[1].items()) or called[f.name] == {c[0]})]
            if len(agree) > 1 and len(called[f.name]) == 1:
                agree = [c for c in agree if c[0] in called[f.name]]
            if len(agree) == 1 and entry(f, agree[0][0]):
                more[f.name] = agree[0]
        if not more:
            break
        settled.update(more)
    for f, choices in candidates:
        if f.name in settled:
            address, symbols = settled[f.name]
            found[address].append((f, symbols))
    end = 0
    placed = []
    addresses = sorted(found)
    for address, limit in zip(addresses, addresses[1:] + [base + len(text)]):
        items = found[address]
        last = address + max(len(f.code) for f, _ in items)
        if len(items) == 1 and end <= address and last <= limit:
            placed.append((address, *items[0]))
        end = max(end, last)

    if unique_out is not None:
        single = {f.name for f, choices in candidates if len(choices) == 1}
        unique_out.update(f.name for _, f, _ in placed if f.name in single)

    def fits(f, address, symbols):
        # No direct call may land inside the body.
        k = bisect_right(calls, address)
        return (address in starts and (k == len(calls) or calls[k] >= address + len(f.code))
                and rodata_matches(f, address, symbols, data, data_base))

    games = {f.game for f in functions if f.game != "REGIONAL"}
    game = games.pop() if len(games) == 1 else None
    for _ in range(2):
        extra = [p for p in called_placements(functions, placed, base, text, calls, 4) if not ro_slices_of(p[1])]
        if extra:
            placed = sorted(placed + extra, key=lambda p: p[0])
        nxt = list(by_neighbours(functions, placed, text, base, starts, fits, game, step=4))
        if len(nxt) == len(placed):
            break
        placed = nxt
    yield from placed


def module_symbols(game, elf, modules):
    """Merged symbol addresses from link maps and splat symbol lists for `modules`."""
    from us_gameplay import linked_labels

    key = (game, elf, tuple(modules))
    cached = _SYMBOL_CACHE.get(key)
    if cached is not None:
        return cached
    out = {}
    for m in reversed(modules):
        out.update(linked_labels(elf, m))
        out.update(build.symbol_lists(f"{game}.{m}"))
    extra = {}
    for k, v in out.items():
        if match := re.fullmatch(r"(func|D|jtbl)_00([0-9A-F]{6})", k):
            extra.setdefault(f"{match.group(1)}_{match.group(2)}", v)
        elif match := re.fullmatch(r"(func|D|jtbl)_([0-9A-F]{6})", k):
            extra.setdefault(f"{match.group(1)}_00{match.group(2)}", v)
    for k, v in extra.items():
        out.setdefault(k, v)
    _SYMBOL_CACHE[key] = out
    return out


def shift_clusters(game, jp_images, us_images, uses, symbols, max_span=0x400):
    """Confirm lone BSS or data references when at least two distinct placed callers across
    neighbouring variables (at most max_span bytes apart in Japan, with no conflicting shift
    between them) witness the exact same shift (target - jp == delta). Data labels must also
    hold equal 4-byte words on both discs."""
    def source_of(name):
        if name in symbols:
            return symbols[name]
        if game == "f1" and (m := re.fullmatch(r"D_([0-9A-F]{6,8})", name)):
            return int(m.group(1), 16)
        return None

    def seg_of(images, addr):
        for mod, (base, text, data) in images.items():
            if base + len(text) <= addr < base + len(text) + len(data):
                return ("data", mod, base + len(text), data)
        if "main" in images:
            mb, mt, md = images["main"]
            if mb + len(mt) + len(md) <= addr < 0x2000000:
                return ("bss", "main", mb + len(mt) + len(md), None)
        return None

    items_by_seg = defaultdict(list)
    for name, seen in uses.items():
        if len(seen) != 1:
            continue
        (target, callers), = seen.items()
        s = source_of(name)
        if s is None:
            continue
        jseg, useg = seg_of(jp_images, s), seg_of(us_images, target)
        if jseg is None or useg is None or jseg[:2] != useg[:2]:
            continue
        real_callers = {c for c in callers if isinstance(c, int)}
        if real_callers:
            items_by_seg[jseg[:2]].append((s, target, target - s, name, real_callers, jseg, useg))

    for seg_key, entries in items_by_seg.items():
        entries.sort(key=lambda x: x[0])
        n = len(entries)
        for idx, (s, target, delta, name, callers, jseg, useg) in enumerate(entries):
            if len(callers) >= 2:
                continue
            witness_callers = set(callers)
            witness_syms = {name}
            j = idx - 1
            while j >= 0 and s - entries[j][0] <= max_span:
                if entries[j][2] != delta:
                    break
                witness_callers |= entries[j][4]
                witness_syms.add(entries[j][3])
                j -= 1
            k = idx + 1
            while k < n and entries[k][0] - s <= max_span:
                if entries[k][2] != delta:
                    break
                witness_callers |= entries[k][4]
                witness_syms.add(entries[k][3])
                k += 1
            if len(witness_callers) >= 2 and len(witness_syms) >= 2:
                if seg_key[0] == "data":
                    _, _, jstart, jdata = jseg
                    _, _, ustart, udata = useg
                    jo, uo = s - jstart, target - ustart
                    if not (0 <= jo <= len(jdata) - 4 and 0 <= uo <= len(udata) - 4
                            and jdata[jo:jo + 4] == udata[uo:uo + 4]):
                        continue
                yield name, target


def text_pointers(game, jp_images, us_images, uses, symbols):
    """Confirm a lone pointer variable by the text it points to, such as a CRI library's version text. The text must
    be the same on both discs, at least 16 characters long and there only once, with one pointer to it."""
    def image_of(images, address):
        for module, (base, text, data) in images.items():
            if base + len(text) <= address <= base + len(text) + len(data) - 4:
                return module, base + len(text), data
        return None

    def pointed_text(images, address):
        found = image_of(images, address)
        if found is None:
            return None
        module, start, data = found
        pointer = data[address - start:address - start + 4]
        at, = struct.unpack("<I", pointer)
        at -= start
        if not 0 < at < len(data) or data[at - 1]:
            return None
        end = data.find(b"\0", at)
        line = data[at:end]
        if len(line) < 16 or any(c >= 0x7F or c < 0x20 and c not in b"\t\n\r" for c in line):
            return None
        pointers = sum(data[i:i + 4] == pointer for i in range(-start % 4, len(data) - 3, 4))
        return (module, line) if pointers == 1 and data.count(line) == 1 else None

    for name, seen in list(uses.items()):
        if len(seen) != 1:
            continue
        (target, refs), = seen.items()
        source = symbols.get(name)
        if source is None and game == "f1" and (m := re.fullmatch(r"D_([0-9A-F]{6,8})", name)):
            source = int(m.group(1), 16)
        if source is None or len(refs) >= 2:
            continue
        text = pointed_text(jp_images, source)
        if text is not None and text == pointed_text(us_images, target):
            yield name, target


def main_pooled_constants(game, module, jp, retail, uses, main_syms):
    """Confirm a nonzero 4-byte word in a regional overlay's initialized data that holds a
    copy of a constant Japan pools in main's small-data area."""
    if module == "main" or "main" not in jp or module not in retail:
        return
    mb, mt, md = jp["main"]
    ub, ut, ud = retail[module]
    jdata_start, udata_start = mb + len(mt), ub + len(ut)
    for name, seen in uses.items():
        if len(seen) != 1:
            continue
        (target, _), = seen.items()
        base_name = name.partition("__")[0]
        s = main_syms.get(base_name)
        if s is None and (m := re.fullmatch(r"(?:D|jtbl)_([0-9A-F]{6,8})", base_name)):
            s = int(m.group(1), 16)
        if s is None or (target & 3) != (s & 3):
            continue
        off = s & 3
        jo, uo = (s - off) - jdata_start, (target - off) - udata_start
        if 0 <= jo <= len(md) - 4 and 0 <= uo <= len(ud) - 4:
            val = md[jo:jo + 4]
            if val != bytes(4) and ud[uo:uo + 4] == val:
                yield name, target


def private_module_constants(placements, game, elf, module, data_start, data_end, directory):
    """Give each source file its own copy of a main-executable constant when a regional
    overlay keeps per-file copies in its own initialized data."""
    if elf not in VERSIONS:
        return placements
    main_syms = module_symbols(game, elf, [module, "main"])
    main_base, main_text, main_data = loaded_sections(elf)["main"]
    main_end = main_base + len(main_text) + len(main_data)
    addresses = defaultdict(set)
    for _, f, refs in placements:
        own = own_ro_syms(f)
        for name, address in refs.items():
            if name not in own:
                addresses[name].add(address)

    def japanese(name):
        if name in main_syms:
            return main_syms[name]
        m = re.fullmatch(r"(?:D|jtbl)_([0-9A-F]{6,8})", name)
        return int(m.group(1), 16) if m else None

    pooled = {name for name, seen in addresses.items()
              if len(seen) > 1 and all(data_start <= a < data_end for a in seen)
              and (j := japanese(name)) is not None and main_base <= j < main_end}
    if not pooled:
        return placements
    used = defaultdict(set)
    for _, f, refs in placements:
        used[f.obj] |= pooled & refs.keys()
    copies = {}
    for idx, (obj, names) in enumerate(sorted(used.items(), key=lambda kv: str(kv[0]))):
        if names:
            tag = f"{idx}_{re.sub(r'[^0-9A-Za-z_]', '_', obj.stem)}"
            copy = directory / "private" / f"{idx}_{obj.name}"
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
        g.ro_slices = ro_slices_of(f)
        result.append((start, g, {new.get(n, n): a for n, a in refs.items()}))
    return result


_GAME_CALLEE_CACHE = {}
_SHAPE_CACHE = {}
_ENTRY_CACHE = {}


def _cached_shape(buf):
    key = (len(buf), hash(buf[:64]), hash(buf[-64:]))
    if key not in _SHAPE_CACHE:
        from us_gameplay import shape

        _SHAPE_CACHE[key] = shape(buf)
    return _SHAPE_CACHE[key]


def _cached_entries(base, text):
    key = (base, len(text), hash(text[:64]))
    if key not in _ENTRY_CACHE:
        _ENTRY_CACHE[key] = entry_points(base, text)
    return _ENTRY_CACHE[key]


def _verify_regional_callee(fn_map, peer_base, peer_text, nm, target):
    from us_gameplay import references, shape

    fg = fn_map.get(nm)
    if fg is None or len(fg.code) < 24:
        return False
    peer_starts, _ = _cached_entries(peer_base, peer_text)
    if target not in peer_starts:
        return False
    u = target - peer_base
    n = len(fg.code)
    if not (0 <= u <= len(peer_text) - n) or references(fg, peer_text[u:u + n]) is None:
        return False
    peer_keys = _cached_shape(peer_text)
    sh_key = shape(fg.code[:min(32, n)])
    hits = 0
    for off in range(0, len(peer_text) - n + 1, 4):
        if peer_keys[off:off + len(sh_key)] == sh_key and references(fg, peer_text[off:off + n]) is not None:
            hits += 1
            if hits > 1:
                return False
    return hits == 1


def _game_callee_map(game, region, donors_game, source):
    key = (game, region, source)
    if key not in _GAME_CALLEE_CACHE:
        elf = bytematch.VERSIONS[game]["elf"]
        jp_game_data = loaded_sections(elf)["game"][2]
        members = [r for r in donors_game if r["source"] == source and eligible(r)]
        fn_map = {
            f.name: f
            for _, obj, mem in _compile_mwcc_module(game, elf, "game_callees", members,
                                                    REGION_DEFINES.get((game, region), ""),
                                                    f"{region}_game", region=region, allow_fail=True)
            for _, f in object_functions(obj, mem, elf, None, jp_game_data)
        }
        _GAME_CALLEE_CACHE[key] = fn_map
    return _GAME_CALLEE_CACHE[key]


def exact_syscall_thunks(jp_main, us_main, uses, symbols):
    """Confirm 8..12-byte kernel syscall stubs in main.text when byte-for-byte unique in both."""
    jb, jt, _ = jp_main
    ub, ut, _ = us_main
    for name, seen in list(uses.items()):
        if len(seen) != 1:
            continue
        (target, refs), = seen.items()
        if len(refs) >= 2:
            continue
        s = symbols.get(name)
        if s is None or not (jb <= s <= jb + len(jt) - 8 and ub <= target <= ub + len(ut) - 8):
            continue
        j, u = s - jb, target - ub
        for w in (8, 12):
            if j + w <= len(jt) and u + w <= len(ut):
                sig = jt[j:j + w]
                words = struct.unpack(f"<{w // 4}I", sig)
                if 0x0000000c in words and jt.count(sig) == 1 and ut.count(sig) == 1 and ut.find(sig) == u:
                    yield name, target
                    break


PEER_MODULES = {
    "submain": ("game", "single", "netwk"),
    "single": ("game", "netwk"),
    "demo": ("game", "netwk"),
    "netwk": ("game",),
    "netaq": ("game", "single"),
    "nethttp": ("netdnas", "netwk"),
    "netdnas": ("nethttp", "insdnas"),
    "insdnas": ("nethttp", "netdnas"),
}


def disc_evidence(game, module, jp, retail, donors, uses, main_confirmed=None, *,
                  region=None, reg_by_mod=None, other_info=None):
    """Confirm lone references from content unique on both discs (us_gameplay.fingerprints).
    Addresses that an earlier relink of a resident module (main, submain, single) confirmed
    also confirm a later module's references there."""
    from us_gameplay import action_targets, bss_brackets, data_brackets, fingerprints, pointer_windows, switch_tables

    if main_confirmed:
        for name, seen in list(uses.items()):
            if len(seen) == 1:
                (address, _), = seen.items()
                owner = main_confirmed.get(name)
                if owner and owner[0] == address and owner[1] != module:
                    yield name, address

    names = [module]
    if module != "main":
        names.append("main")
    if module in ("single", "demo", "netwk", "netaq") and "submain" in jp and "submain" in retail:
        names.append("submain")
    if any(n not in jp or n not in retail for n in names):
        return

    elf = bytematch.VERSIONS[game]["elf"]
    symbols = dict(module_symbols(game, elf, names))
    main_syms = module_symbols(game, elf, ["main"])
    # Library code borrowed from another overlay refers to symbols under a prefix (build.Library).
    lib = ROOT / "config" / elf / f"{module}.lib.txt"
    if module in build.LIBRARY_SHARING and lib.exists():
        for line in lib.read_text().splitlines():
            fields = line.split()
            if len(fields) == 3 and fields[0] == "=":
                symbols.setdefault(build.Library.PREFIX + fields[1], int(fields[2], 16))
            elif len(fields) == 3 and fields[0].startswith("0x"):
                symbols.setdefault(build.Library.PREFIX + fields[1], int(fields[0], 16))
    rows = {r["name"]: r for n in names for r in donors.get(n, ())}
    starts, _ = _cached_entries(retail[module][0], retail[module][1])
    jp_imgs = {n: jp[n] for n in names}
    us_imgs = {n: retail[n] for n in names}

    yield from fingerprints(game, jp_imgs, us_imgs, uses, symbols, rows, starts)
    yield from exact_syscall_thunks(jp["main"], retail["main"], uses, main_syms)
    yield from bss_brackets(game, jp["main"], retail["main"], uses, symbols, span=0x1000,
                            confirmed={n: a for n, (a, owner) in (main_confirmed or {}).items() if owner != module})
    yield from data_brackets(game, jp_imgs, us_imgs, uses, symbols, span=0x3000)
    yield from shift_clusters(game, jp_imgs, us_imgs, uses, symbols, max_span=0x800)
    yield from text_pointers(game, jp_imgs, us_imgs, uses, symbols)
    yield from main_pooled_constants(game, module, jp, retail, uses, symbols)

    jbase, jtext, jdata = jp[module]
    ubase, utext, udata = retail[module]
    module_rows = {r["name"]: r for r in donors.get(module, ())}
    yield from switch_tables(game, uses, module_rows, jtext + jdata, jbase, jbase + len(jtext), utext + udata, ubase, symbols)
    for n in names:
        jbase_n, jtext_n, jdata_n = jp[n]
        ubase_n, utext_n, udata_n = retail[n]
        named = symbols if n == module else {**module_symbols(game, elf, [n]), **symbols}
        yield from pointer_windows(game, (jbase_n, jtext_n + jdata_n, jbase_n + len(jtext_n)),
                                   (ubase_n, utext_n + udata_n, ubase_n + len(utext_n)), uses, named)

    anchors = {}
    for nm, seen in uses.items():
        if nm in module_rows and len(seen) == 1:
            (addr, refs), = seen.items()
            if (addr in refs or len(refs) >= 2) and addr in starts:
                anchors[module_rows[nm]["address"]] = addr
    j_starts, _ = _cached_entries(jbase, jtext)
    between = action_targets(j_starts, starts, anchors)
    for nm, seen in uses.items():
        if nm in module_rows and len(seen) == 1:
            (target, refs), = seen.items()
            if len(refs) == 1 and target not in refs and between.get(module_rows[nm]["address"]) == target:
                yield nm, target

    if reg_by_mod:
        for cm in dict.fromkeys([*names, *PEER_MODULES.get(module, ())]):
            if cm == "game" or cm not in retail or cm not in reg_by_mod:
                continue
            fn_map = reg_by_mod[cm]
            cbase, ctext, _ = retail[cm]
            for nm, seen in list(uses.items()):
                if len(seen) != 1 or nm not in fn_map:
                    continue
                (target, refs), = seen.items()
                if len(refs) < 2 and target not in refs and _verify_regional_callee(fn_map, cbase, ctext, nm, target):
                    yield nm, target

    for peer in PEER_MODULES.get(module, ()):
        if peer not in jp or peer not in retail:
            continue
        peer_rows = {r["name"]: r for r in donors.get(peer, ())}
        peer_syms = module_symbols(game, elf, [peer])
        p_starts, _ = _cached_entries(retail[peer][0], retail[peer][1])
        yield from fingerprints(game, {peer: jp[peer]}, {peer: retail[peer]}, uses, peer_syms, peer_rows, p_starts)
        if peer == "game" and region is not None:
            gbase, gtext, _ = retail["game"]
            for nm, seen in list(uses.items()):
                if len(seen) != 1 or nm not in peer_rows:
                    continue
                (target, refs), = seen.items()
                if len(refs) >= 2 or target not in p_starts:
                    continue
                r = peer_rows[nm]
                if eligible(r):
                    fn_map = _game_callee_map(game, region, donors["game"], r["source"])
                    if _verify_regional_callee(fn_map, gbase, gtext, nm, target):
                        yield nm, target

    if other_info is not None:
        og, oelf, odonors, ojp = other_info
        onames = [n for n in names if n in ojp and n in retail]
        if onames:
            osyms = dict(module_symbols(og, oelf, onames))
            orows = {r["name"]: r for n in onames for r in odonors.get(n, ())}
            ojp_imgs = {n: ojp[n] for n in onames}
            ous_imgs = {n: retail[n] for n in onames}
            yield from fingerprints(og, ojp_imgs, ous_imgs, uses, osyms, orows, starts)
            if "main" in ojp:
                yield from bss_brackets(og, ojp["main"], retail["main"], uses, osyms, span=0x1000)
            yield from data_brackets(og, ojp_imgs, ous_imgs, uses, osyms, span=0x1000)
            yield from shift_clusters(og, ojp_imgs, ous_imgs, uses, osyms, max_span=0x800)


def _authoritative_targets(placements, uses, pre_confirmed=None):
    """Addresses proven either by an earlier resident module or by a unique placed
    non-local definition corroborated by at least one independent caller."""
    defs = defaultdict(list)
    for start, f, _ in placements:
        if f.name not in f.local:
            defs[f.name].append(start)
    out = {}
    if pre_confirmed:
        for name, addr in pre_confirmed.items():
            if addr in uses.get(name, ()):
                out[name] = addr
    for name, addrs in defs.items():
        if len(addrs) == 1 and len(uses.get(name, {}).get(addrs[0], ())) >= 2:
            out.setdefault(name, addrs[0])
    return out


def corroborate_objects(placements, evidence=None, confirmed_out=None, unique=(), lone_out=None, *, pre_confirmed=None):
    """Corroborate external addresses across placements, supporting 0..N rodata slices per function.
    unique and lone_out as in us_gameplay.corroborate: a function whose code fits one place only may rest on a
    lone reference, and lone_out receives its name."""
    placements = list(placements)
    uses = defaultdict(lambda: defaultdict(set))
    for start, f, symbols in placements:
        uses[f.name][start].add(start)
        slices = ro_slices_of(f)
        own = {sl.sym for sl in slices}
        for sl in slices:
            if sl.sym in symbols:
                for st_val, ro_sym in sl.ro_symbols:
                    uses[ro_sym][symbols[sl.sym] + st_val].add(start)
        for name, address in symbols.items():
            if name not in own or name.startswith(".rodata."):
                uses[name][address].add(start)
    auth = _authoritative_targets(placements, uses, pre_confirmed)
    if auth:
        outliers = {
            start for start, f, symbols in placements
            if any(name in auth and addr != auth[name]
                   for name, addr in symbols.items() if name not in own_ro_syms(f))
        }
        for name, seen in list(uses.items()):
            if name in auth:
                uses[name] = defaultdict(set, {auth[name]: seen[auth[name]] | {"authoritative"}})
            elif outliers and len(seen) > 1:
                cleaned = defaultdict(set, {a: srcs for a, srcs in seen.items() if srcs - outliers})
                if cleaned:
                    uses[name] = cleaned
    if evidence is not None:
        for _ in range(4):
            found = [(name, a) for name, a in list(evidence(uses)) if "retail" not in uses[name][a]]
            if not found:
                break
            for name, a in found:
                uses[name][a].add("retail")
    confirmed = {name: a for name, seen in uses.items() for a, sources in seen.items()
                 if len(seen) == 1 and len(sources) >= 2}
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
        slices = ro_slices_of(f)
        own = {sl.sym for sl in slices}
        if any(sl.sym not in symbols for sl in slices):
            continue
        external = {name: a for name, a in symbols.items() if name not in own}
        if accepted(f, external):
            yield start, f, external, tuple((symbols[sl.sym], sl) for sl in slices)


def _table_spans(f, tables_item):
    if tables_item is None:
        return ()
    if isinstance(tables_item, int):
        return ((tables_item, tables_item + len(f.table)),)
    return tuple((taddr, taddr + len(sl.data)) for taddr, sl in tables_item)


def exclude_overlapping_tables(selected):
    """Drop all functions involved in an overlapping read-only data claim."""
    with_tables = sorted((s, e, f.name) for _, f, _, t in selected for s, e in _table_spans(f, t))
    conflicts = set()
    for i, (s1, e1, n1) in enumerate(with_tables):
        for s2, e2, n2 in with_tables[i + 1:]:
            if s2 >= e1:
                break
            conflicts.update((n1, n2))
    if not conflicts:
        return selected
    return [entry for entry in selected if entry[1].name not in conflicts]


def rewrite_elf_for_selection(src_obj, dst_obj, kept_funcs, sym_renames):
    """Prepare a staged copy of `src_obj` for per-function linking:
    1) Weaken STB_GLOBAL symbols outside `kept_funcs` so mixed objects for one source never clash.
    2) Append undefined STB_GLOBAL symbols for `sym_renames` (`old -> new`) and redirect kept
       `.rel.text.<fn>` relocations (both FUNC LOCAL and GCC `.text.<old>` STT_SECTION) to them
       so corroborated unlinked helpers resolve at their retail addresses."""
    d = bytearray(Path(src_obj).read_bytes())
    assert d[:4] == b"\x7fELF" and d[4] == 1 and d[5] == 1, "ELF32 LE only"
    e_shoff, = struct.unpack_from("<I", d, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shdrs = [list(struct.unpack_from("<10I", d, e_shoff + i * e_shentsize)) for i in range(e_shnum)]
    sh_so = shdrs[e_shstrndx][4]
    sec_names = [d[sh_so + s[0]:d.index(b"\0", sh_so + s[0])].decode() for s in shdrs]

    sym_idx = next(i for i, s in enumerate(shdrs) if s[1] == SHT_SYMTAB)
    sym_sh = shdrs[sym_idx]
    str_idx = sym_sh[6]
    str_sh = shdrs[str_idx]
    symtab = bytearray(d[sym_sh[4]:sym_sh[4] + sym_sh[5]])
    strtab = bytearray(d[str_sh[4]:str_sh[4] + str_sh[5]])

    def sym_name(st_name):
        return bytes(strtab[st_name:strtab.index(b"\0", st_name)]).decode() if st_name else ""

    kept_ro_secs = {
        nm for nm in sec_names
        if any(nm == f".rodata.{fn}" or nm.startswith(f".rodata.{fn}.") for fn in kept_funcs)
    }
    nsyms = len(symtab) // 16
    for k in range(1, nsyms):
        st_name, _, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", symtab, k * 16)
        if 0 < st_shndx < e_shnum and (st_info >> 4) in (1, 2):
            nm = sym_name(st_name)
            sec_nm = sec_names[st_shndx]
            if not (nm in kept_funcs or sec_nm in kept_ro_secs):
                struct.pack_into("<IIIBBH", symtab, k * 16, st_name, 0, 0, (1 << 4) | (st_info & 0xf), 0, 0)

    if sym_renames:
        new_idx_for_old = {}
        for old_nm, new_nm in sorted(sym_renames.items()):
            name_off = len(strtab)
            strtab.extend(new_nm.encode() + b"\0")
            new_idx_for_old[old_nm] = len(symtab) // 16
            symtab.extend(struct.pack("<IIIBBH", name_off, 0, 0, (1 << 4) | STT_FUNC, 0, 0))
        sec_to_old = {
            i: nm[6:] for i, nm in enumerate(sec_names)
            if nm.startswith(".text.") and nm[6:] in new_idx_for_old
        }
        sym_remap = {}
        for k in range(1, nsyms):
            st_name, _, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", symtab, k * 16)
            nm = sym_name(st_name)
            if nm in new_idx_for_old:
                sym_remap[k] = new_idx_for_old[nm]
            elif (st_info & 0xf) == STT_SECTION and st_shndx in sec_to_old:
                sym_remap[k] = new_idx_for_old[sec_to_old[st_shndx]]
        kept_rel_secs = {".rel.text." + fn for fn in kept_funcs} | {".rel" + r for r in kept_ro_secs}
        for i, s in enumerate(shdrs):
            if s[1] == SHT_REL and s[6] == sym_idx and sec_names[i] in kept_rel_secs:
                for k in range(s[5] // 8):
                    off = s[4] + k * 8
                    r_off, r_info = struct.unpack_from("<II", d, off)
                    r_sym = r_info >> 8
                    if r_sym in sym_remap:
                        struct.pack_into("<II", d, off, r_off, (sym_remap[r_sym] << 8) | (r_info & 0xff))

    def append_blob(blob):
        if len(d) % 4:
            d.extend(b"\0" * (4 - len(d) % 4))
        off = len(d)
        d.extend(blob)
        return off

    sym_sh[4] = append_blob(symtab)
    sym_sh[5] = len(symtab)
    str_sh[4] = append_blob(strtab)
    str_sh[5] = len(strtab)
    for i, s in enumerate(shdrs):
        struct.pack_into("<10I", d, e_shoff + i * e_shentsize, *s)
    Path(dst_obj).parent.mkdir(parents=True, exist_ok=True)
    Path(dst_obj).write_bytes(d)


def stage_objects(selected, directory):
    """Rewrite objects that reference unkept local helpers or leave unkept global functions."""
    kept_in_obj = defaultdict(set)
    missing_locals = defaultdict(set)
    for _, f, _, _ in selected:
        kept_in_obj[f.obj].add(f.name)
    for _, f, refs, _ in selected:
        miss = (f.local & refs.keys()) - kept_in_obj[f.obj]
        if miss:
            missing_locals[f.obj] |= miss

    need_stage = set(missing_locals)
    for obj, kept in kept_in_obj.items():
        if obj in need_stage or not obj.is_file():
            continue
        sec_list = [nm for nm, _ in mwo_sections.sections(obj)]
        all_text = {nm[6:] for nm in sec_list if nm.startswith(".text.")}
        has_data = any(nm.startswith((".data.", ".sdata.")) for nm in sec_list)
        if (all_text - kept) or has_data:
            need_stage.add(obj)
    if not need_stage:
        return selected

    copies = {}
    for idx, obj in enumerate(sorted(need_stage, key=str)):
        tag = f"{idx}_{re.sub(r'[^0-9A-Za-z_]', '_', obj.stem)}"
        renames = {s: f"__local_{tag}_{s}" for s in sorted(missing_locals.get(obj, ()))}
        dst = directory / "staged" / f"{idx}_{obj.name}"
        rewrite_elf_for_selection(obj, dst, kept_in_obj[obj], renames)
        copies[obj] = (dst, renames)

    out = []
    for start, f, refs, tlist in selected:
        if f.obj not in copies:
            out.append((start, f, refs, tlist))
            continue
        dst, renames = copies[f.obj]
        g = replace(f, obj=dst,
                    relocations=[(o, k, renames.get(s, s)) for o, k, s in f.relocations],
                    local=f.local - set(renames))
        g.ro_slices = ro_slices_of(f)
        out.append((start, g, {renames.get(k, k): v for k, v in refs.items()}, tlist))
    return out


def link_object_module(directory, image, load, size, selected):
    """Link only the selected code and rodata sections. Prove every section in the GNU ld map."""
    retail = directory / "retail.bin"
    retail.write_bytes(image)
    sections = []
    externs = {}
    for start, f, symbols, tlist in selected:
        sections.append((start, f.obj, ".text." + f.name, len(f.code)))
        externs.update(symbols)
        for taddr, sl in tlist:
            if not load + size <= taddr <= load + len(image) - len(sl.data):
                raise ValueError(f"{f.name}: table outside initialized data")
            sections.append((taddr, f.obj, sl.section, len(sl.data)))
    for start, f, _, tlist in selected:
        if f.name not in f.local and externs.pop(f.name, start) != start:
            raise ValueError(f"{f.name}: inconsistent target")
        for taddr, sl in tlist:
            if externs.pop(sl.section, taddr) != taddr:
                raise ValueError(f"{f.name}: inconsistent shared rodata target")
            for st_val, ro_sym in sl.ro_symbols:
                if externs.pop(ro_sym, taddr + st_val) != taddr + st_val:
                    raise ValueError(f"{f.name}: inconsistent rodata symbol {ro_sym}")
    if any(name.startswith(".") for name in externs):
        raise ValueError("unplaced section symbol in regional link")

    fallback = directory / "fallback.o"
    asm = []
    ld = ["SECTIONS {", f"  .game {load:#x} : SUBALIGN(1) {{"]
    cursor = load
    for address, obj, sec, n in sorted(sections) + [(load + len(image), None, None, 0)]:
        if cursor > address:
            raise ValueError(f"overlap at {address:#x}")
        if cursor < address:
            name = f".gap_{cursor:x}"
            asm.extend([f'.section {name}, "a"',
                        f'.incbin "{retail.relative_to(ROOT)}", {cursor - load}, {address - cursor}'])
            ld.append(f"    {fallback.relative_to(ROOT)}({name})")
        if obj:
            ld.append(f"    {obj.relative_to(ROOT)}({sec})")
        cursor = address + n
    ld.extend(["  }", "  /DISCARD/ : { *(*) }", "}"])
    ld.extend(f"{name} = {addr:#x};" for name, addr in sorted(externs.items()))
    script = directory / "link.ld"
    gaps = directory / "fallback.s"
    linked = directory / "linked.elf"
    output = directory / "linked.text"
    link_map = directory / "link.map"
    gaps.write_text("\n".join(asm) + "\n")
    script.write_text("\n".join(ld) + "\n")
    build.run([build.CROSS + "as", *build.AS_FLAGS, "-o", fallback, gaps])
    build.run([build.CROSS + "ld", "-EL", "-T", script, "-Map", link_map, "-o", linked])
    build.run([build.CROSS + "objcopy", "-O", "binary", "-j", ".game", linked, output])
    result = output.read_bytes()
    if result != image:
        diff = next((i for i, pair in enumerate(zip(result, image)) if pair[0] != pair[1]), len(result))
        raise ValueError(f"{directory.name}: linked image differs at {load + diff:#x}")
    entries = re.findall(r"^ (\.(?:text|rodata)\.\S+)\s+(0x\w+)\s+(0x\w+) (\S+)$", link_map.read_text(), re.M)
    actual = {(int(a, 16), ROOT / obj, sec, int(n, 16)) for sec, a, n, obj in entries}
    for sec in sections:
        if sec not in actual:
            raise ValueError(f"missing linked section: {sec}")


def relink(directory, functions, base, text, data=b"", evidence=None, confirmed=None, *,
           game=None, elf=None, pre_confirmed=None):
    """Require corroborated relocation targets and an exact GNU ld link for text and live rodata."""
    unique, lone = set(), set()
    placed = list(placements(functions, base, text, data, unique))
    if game and elf and directory.name != "main":
        placed = private_module_constants(placed, game, elf, directory.name, base + len(text),
                                          base + len(text) + len(data), directory)
    selected = exclude_overlapping_tables(
        list(corroborate_objects(placed, evidence, confirmed, unique, lone, pre_confirmed=pre_confirmed))
    )
    while selected:
        ro_included = {sl.section for _, _, _, tlist in selected for _, sl in tlist}
        closed = [(a, f, refs, tlist) for a, f, refs, tlist in selected
                  if {r for r in refs if r.startswith(".")} <= ro_included]
        if len(closed) == len(selected):
            break
        selected = closed
    if not selected:
        return
    directory.mkdir(parents=True, exist_ok=True)
    selected = stage_objects(selected, directory)
    link_object_module(directory, text + data, base, len(text), selected)
    matches = sorted([dict(name=f.name, source=f.source, address=a, size=len(f.code)) for a, f, _, _ in selected],
                     key=lambda e: e["address"])
    tables = sorted([dict(name=f.name, address=taddr, size=len(sl.data))
                     for _, f, _, tlist in selected for taddr, sl in tlist], key=lambda e: e["address"])
    result = dict(address=base, text_sha256=digest(text), matches=matches)
    if data or tables:
        result["data_sha256"] = digest(data)
        result["tables"] = tables
    lone &= {m["name"] for m in matches}
    if lone:
        result["lone"] = sorted(lone)
    return result


RESIDENT = ("main", "submain", "single")
MODULE_ORDER = ("main", "submain", "single", "demo", "netwk", "netdnas", "insdnas", "nethttp", "netaq")


def main(versions):
    progress = ROOT / "config/progress"
    manifest = json.loads((progress / "manifest.json").read_text())
    inputs = bytematch.input_digest()
    if inputs != manifest["inputs"]:
        raise ValueError("stale JP progress metadata")
    needed_regions = defaultdict(set)
    for v in versions:
        if v in REGIONS:
            g, r = VERSIONS[v]["game"], VERSIONS[v]["region"]
            needed_regions[g].add(r)
            needed_regions["f2" if g == "f1" else "f1"].add(r)

    compiled_by_game = {}
    regional_by_game = {}
    extra_by_game = {}
    reg_lib_rows = regional_library_rows()
    all_regions = sorted({r for rs in needed_regions.values() for r in rs})
    reg_lib_by_region = {r: compile_regional_library_functions(r) for r in all_regions}
    for game, donor in bytematch.VERSIONS.items():
        if game not in needed_regions:
            continue
        elf = donor["elf"]
        path = progress / (elf + ".csv")
        if bytematch.sha256(path) != manifest[elf]["audit"] or bytematch.references(game) != manifest[elf]["retail"]:
            raise ValueError(f"{elf}: stale JP audit or rebuild")
        donors = bytematch.staged_rows(path, game)
        jp = loaded_sections(elf)
        functions = {name: list(compiled_functions(elf, name, rows, *jp[name]))
                     for name, rows in donors.items() if name != "game"}
        compiled_by_game[game] = (elf, donors, jp, functions)
        for region in sorted(needed_regions[game]):
            regional_by_game[game, region] = {
                name: [f for _, obj, members in regional_functions(game, elf, name, rows, region)
                       for _, f in object_functions(obj, members, elf, None, jp[name][2])]
                for name, rows in donors.items() if name != "game"
            }
            if any(VERSIONS[v]["game"] == game and VERSIONS[v]["region"] == region for v in versions if v in REGIONS):
                extra_by_game[game, region] = {
                    name: extra_regional_variants(game, elf, name, rows, region, jp[name][2])
                    for name, rows in donors.items() if name != "game"
                }

    for game in bytematch.VERSIONS:
        targets = [v for v in REGIONS if v in versions and VERSIONS[v]["game"] == game]
        if not targets:
            continue
        other_game = "f2" if game == "f1" else "f1"
        elf, donors, jp, functions = compiled_by_game[game]
        oelf, odonors, ojp, ofunctions = compiled_by_game[other_game]
        other_info = (other_game, oelf, odonors, ojp)
        for version in targets:
            spec = VERSIONS[version]
            reg = spec["region"]
            retail = loaded_sections(version)
            directory = OUT / version
            (directory / "objects.json").unlink(missing_ok=True)
            (directory / "confirmed.json").unlink(missing_ok=True)
            modules = {}
            reg_maps = {m: {f.name: f for f in flist} for m, flist in regional_by_game[game, reg].items()}
            # Relink the resident modules first. The addresses each confirms in its own text,
            # data and BSS support the later modules' references there.
            main_confirmed = {}
            netwk_confirmed = {}
            for name, (base, text, data) in sorted(retail.items(), key=lambda item: MODULE_ORDER.index(item[0])
                                                   if item[0] in MODULE_ORDER else len(MODULE_ORDER)):
                if name not in functions:
                    continue
                cross_game = []
                own_jp_addr = {r["name"]: r["address"] for r in donors[name]}
                if name in ofunctions:
                    for osrc in (ofunctions[name], regional_by_game[other_game, reg][name]):
                        adapted = []
                        for g in osrc:
                            if g.name in own_jp_addr:
                                h = replace(g, game=elf, jp_address=own_jp_addr[g.name])
                            else:
                                h = replace(g, game=oelf, jp_address=g.jp_address)
                            h.ro_slices = ro_slices_of(g)
                            adapted.append(h)
                        cross_game.append(adapted)
                for reg_pool in reg_lib_by_region.get(reg, {}).get(name, ()):
                    adapted = []
                    for g in reg_pool:
                        h = replace(g, game=elf, jp_address=own_jp_addr[g.name]) if g.name in own_jp_addr else g
                        h.ro_slices = ro_slices_of(g)
                        adapted.append(h)
                    cross_game.append(adapted)
                conf_in = dict(main_confirmed)
                if name == "nethttp":
                    for k, v in netwk_confirmed.items():
                        conf_in.setdefault(k, v)
                evidence = partial(disc_evidence, game, name, jp, retail, donors,
                                   main_confirmed=conf_in, region=reg, reg_by_mod=reg_maps, other_info=other_info)
                candidates = choose_layouts(functions[name], regional_by_game[game, reg][name],
                                            base, text, data, extra_by_game[game, reg][name], cross_game)
                found = {}
                pre_conf = {k: v[0] for k, v in conf_in.items()} if conf_in else None
                group = relink(directory / name, candidates, base, text, data, evidence,
                               found if name in RESIDENT or name == "netwk" else None,
                               game=game, elf=elf, pre_confirmed=pre_conf)
                if name in RESIDENT:
                    for symbol, address in found.items():
                        main_confirmed.setdefault(symbol, (address, name))
                    if group:
                        for match in group["matches"]:
                            main_confirmed.setdefault(match["name"], (match["address"], name))
                elif name == "netwk":
                    for symbol, address in found.items():
                        netwk_confirmed.setdefault(symbol, (address, name))
                    if group:
                        for match in group["matches"]:
                            netwk_confirmed.setdefault(match["name"], (match["address"], name))
                if group:
                    modules[name] = group
            modules = {name: modules[name] for name in retail if name in modules}
            # us_gameplay.py takes these addresses as evidence for the gameplay overlay.
            directory.mkdir(parents=True, exist_ok=True)
            (directory / "confirmed.json").write_text(
                json.dumps({n: a for n, (a, _) in sorted(main_confirmed.items())}, separators=(",", ":")) + "\n")
            doc = dict(version=version, inputs=inputs, tools=object_tools(), retail=spec["files"], modules=modules)
            rows, _ = validated_rows(version, doc, inputs, donors, retail,
                                     cross_donors=odonors, regional_donors=reg_lib_rows)
            total = sum(len(group) for group in rows.values())
            count = sum(r["size"] for group in rows.values() for r in group)
            ro_bytes = sum(t["size"] for group in modules.values() for t in group.get("tables", ()))
            (directory / "objects.json").write_text(json.dumps(doc, separators=(",", ":")) + "\n")
            print(f"{version}: {total} additional verified functions, {count:,} code bytes, {ro_bytes:,} rodata bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("versions", nargs="*", metavar="VERSION", help="retail IDs (default all US and PAL builds)")
    versions = parser.parse_args().versions or REGIONS
    if any(v not in REGIONS for v in versions):
        parser.error("expected one of " + ", ".join(REGIONS))
    main(versions)
