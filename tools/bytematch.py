#!/usr/bin/env python3
"""Build and check the two Japanese ByteMatch reports without sending anything."""
import argparse
import bisect
import csv
import hashlib
import json
import re
import struct
import sys
from collections import defaultdict, deque
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build
import csource
import folders
import functions
from outbreak_report import (
    CROSS_PROGRAM, CREDIT, UNTRACKED, UNUSED_DATA,
    is_data_only_source, is_valid_source_file, linked_without_code, report, units_for,
)

OUT = ROOT / "build/bytematch"
VERSIONS = {g: build.VERSIONS[g] for g in ("f1", "f2")}
DEFINITION = re.compile(r"^(?:[\w*]+[ \t*]+)+(\w+)\s*\([^;{}]*?\)\s*\{", re.M)


def sha256(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def source_index(label):
    """Find fallback source paths only. Never infer a match from a C definition."""
    definitions = defaultdict(list)
    assembly = set()
    drafts = set()
    for path, _ in build.sources(label):
        source = path.relative_to(ROOT).as_posix()
        text = path.read_text(errors="replace")
        aliases = dict(re.findall(r"^#define\s+(\w+)[ \t]+(\w+)$", text, re.M))
        for name in re.findall(r"^(?:static )?asm \w+ (\w+)\(", text, re.M):
            assembly.add((source, aliases.get(name, name)))
        # A shared file can have a draft in one game and a matching definition in the other.
        unit = csource.CFile(source, text, label.split(".")[0])
        for match in DEFINITION.finditer(unit.code):
            if csource.inside(unit.with_drafts[0], match.start()):
                continue
            name = aliases.get(match[1], match[1])
            definitions[name].append(source)
            if unit.is_draft(match.start()):
                drafts.add((source, name))
    return definitions, assembly, drafts


def segments(cfg):
    """Iterate file-backed load ranges only. No headers, ELF tail or zero-fill."""
    for seg in cfg["segments"]:
        if not isinstance(seg, dict) or seg.get("type") != "code":
            continue
        parts = [(p["start"], p["type"]) if isinstance(p, dict) else p[:2] for p in seg["subsegments"]]
        if parts[0][0] != seg["start"] or parts[-1][1] not in ("bss", "sbss"):
            raise ValueError("unknown load boundary")
        for (start, kind), (end, _) in zip(parts, parts[1:]):
            if end < start or kind not in ("asm", "data", "rodata", "sdata"):
                raise ValueError("invalid load range")
            yield seg["vram"] + start - seg["start"], end - start, kind


def partial_sources(label, rows):
    return {r["source"] for r in rows if r["name"] in build.ASM_GAME_TABLES.get(label, ())}


def partial_pairs(game, groups):
    return {(module, s) for module, rows in groups.items() for s in partial_sources(f"{game}.{module}", rows)}


def inventory(label, texts, linked, cfg, tables):
    game, module = label.split(".")
    elf = VERSIONS[game]["elf"]
    skip = ROOT / "config" / elf / f"{module}.shared_skip.txt"
    skipped = {line.partition("#")[0].strip() for line in skip.read_text().splitlines()} if skip.exists() else set()
    definitions, assembly, drafts = source_index(label)
    ranges = list(segments(cfg))
    code = [(a, a + size) for a, size, kind in ranges if kind == "asm"]
    data_ranges = [(a, a + size) for a, size, kind in ranges if kind != "asm"]
    data = sum(b - a for a, b in data_ranges)
    rows = []
    seen = set()
    end = 0
    for text in texts:
        for address, name, body in build.split_text(text)[1]:
            sized = re.match(r"nonmatching [^,\n]+, (0x[\da-fA-F]+)", body)
            if name not in linked and not sized:
                continue  # raw labels and gaps belong to the unassigned text unit
            if name in seen:
                raise ValueError(f"{label}: duplicate {name}")
            seen.add(name)
            if name in linked:
                source, size, library = linked[name]
                if source.endswith(".s") or (source, name) in assembly:
                    status = "handwritten"
                elif library:
                    status = "library"
                elif folders.owner(source) == folders.BOTH:
                    if name in skipped:
                        raise ValueError(f"{label}: skipped shared function linked: {name}")
                    status = "shared"
                else:
                    status = "version"
            else:
                size = int(sized[1], 16)
                source = next(iter(definitions[name]), "")
                status = "original"
                instructions = [(op, args) for _, op, args in functions.INSTRUCTION.findall(body)]
                if instructions and functions.padding(instructions):
                    status = "padding"                     # nops before a program's first function: no function
                elif instructions and functions.never_c(name, instructions):
                    status = "handwritten"
                elif name in skipped:
                    status = "skipped"
                elif (source, name) in drafts:
                    status = "draft"
            if size <= 0 or address < end or not any(a <= address and address + size <= b for a, b in code):
                raise ValueError(f"{label}: invalid or overlapping function {name} at {address:#x}")
            end = address + size
            rows.append(dict(module=module, name=name, address=address, size=size, status=status,
                             source=source, shared_skip=name in skipped, draft=(source, name) in drafts,
                             sized=bool(sized)))
    if linked.keys() - seen:
        raise ValueError(f"{label}: missing linked functions")
    tentative_cs = {(t["cross_module"], t["source"]) for t in tables if set(t) == {"source", "section", "address", "size", "cross_module"}}
    return rows, units_for(module, rows, sum(b - a for a, b in code), data,
                           incomplete=partial_sources(label, rows),
                           tables=tables, data_ranges=data_ranges,
                           complete_sources=tentative_cs or None), tables


def reference_hashes(game):
    spec = VERSIONS[game]
    elf = spec["elf"]
    paths = {"main": elf, **spec["overlays"]}
    hashes = {name: digest for digest, name in
              (line.split() for line in (ROOT / "config" / elf / "build.sha1").read_text().splitlines())}
    if set(paths.values()) != set(hashes):
        raise ValueError(f"{elf}: incomplete manifest")
    return hashes


def references(game):
    hashes = reference_hashes(game)
    spec = VERSIONS[game]
    elf = spec["elf"]
    for module, rel in {"main": elf, **spec["overlays"]}.items():
        retail = (ROOT / "orig" / elf / rel).read_bytes()
        rebuilt = ROOT / "build" / elf / module / Path(rel).name
        if hashlib.sha1(retail).hexdigest() != hashes[rel] or rebuilt.read_bytes() != retail:
            raise ValueError(f"{game}.{module}: reference or rebuild mismatch")
    return hashes


def input_digest():
    """Identify the source and configuration behind the reports, independent of CRLF checkout settings."""
    digest = hashlib.sha256()
    files = [ROOT / "config/versions.json", ROOT / "tools/compilers.json", ROOT / "configure.py"]
    files.extend(ROOT / "tools" / (name + ".py") for name in
                 ("build", "bytematch", "csource", "outbreak_report", "eegcc", "mwo_sections", "folders", "functions", "vu1asm"))
    for directory, patterns in [("src", ("*.c", "*.s", "*.vu")), ("libraries", ("*.c", "*.s")), ("include", ("*.h",))]:
        for pattern in patterns:
            files.extend((ROOT / directory).rglob(pattern))
    for spec in VERSIONS.values():
        directory = ROOT / "config" / spec["elf"]
        files += list(directory.glob("*.txt"))
        files += [directory / (name + ".yaml") for name in ["main", *spec["overlays"]]]
    # Windows sorts Path objects without regard to case. Use the same order as the Linux build.
    for path in sorted(files, key=lambda p: p.parts):
        digest.update(path.relative_to(ROOT).as_posix().encode() + b"\0")
        digest.update(hashlib.sha256(path.read_bytes().replace(b"\r\n", b"\n")).digest())
    return digest.hexdigest()



def complete_sources_of(game, groups):
    """Return {(module, source)} for tracked C units whose functions are 100% matched and jump-table complete."""
    bad = partial_pairs(game, groups)
    out = set()
    for module, rows in groups.items():
        # Allow 100%-matched game C units in netdnas/insdnas (e.g. dnas_connect_f1.c) to corroborate main-pooled constants
        by_src = defaultdict(list)
        for row in rows:
            if row["status"] in ("handwritten", "padding"):
                continue
            if row["source"]:
                by_src[row["source"]].append(row)
        for src, members in by_src.items():
            if (module, src) not in bad and all(r["status"] in CREDIT for r in members):
                out.add((module, src))
    return out


def _elf_syms_and_hi(elf_path):
    """Return ({sym_name: st_value}, bss_end_va) from a linked ELF."""
    b = elf_path.read_bytes()
    e_shoff, e_shentsize, e_shnum, _ = struct.unpack_from("<I10xHHH", b, 32)
    shdrs = [struct.unpack_from("<10I", b, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    hi = 0
    syms = {}
    for sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, _, _, sh_entsize in shdrs:
        if (sh_flags & 2) and sh_addr >= 0x100000 and sh_size > 0:
            hi = max(hi, sh_addr + sh_size)
        if sh_type == 2 and sh_entsize >= 16:  # SHT_SYMTAB
            str_off, str_sz = shdrs[sh_link][4], shdrs[sh_link][5]
            strtab = b[str_off:str_off + str_sz]
            for off in range(sh_offset, sh_offset + sh_size, sh_entsize):
                st_name, st_val, _, _, _, st_shndx = struct.unpack_from("<IIIBBH", b, off)
                if st_shndx != 0 and st_val >= 0x100000:
                    end = strtab.find(b"\0", st_name)
                    if end > st_name:
                        syms[strtab[st_name:end].decode("latin1")] = st_val
    return syms, hi


def _scan_obj_relocs(obj_path, elf_syms, fallback_syms, gp_val, lit_map):
    """Yield (sec_name, resolved_va, sym_va) for every relocation or literal load in obj_path."""
    b = obj_path.read_bytes()
    e_shoff, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<I10xHHH", b, 32)
    shdrs = [struct.unpack_from("<10I", b, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr_off, shstr_sz = shdrs[e_shstrndx][4], shdrs[e_shstrndx][5]
    shstr = b[shstr_off:shstr_off + shstr_sz]

    def sname(off):
        end = shstr.find(b"\0", off)
        return shstr[off:end].decode("latin1") if end > off else ""

    sec_names = [sname(s[0]) for s in shdrs]
    sym_sh = next((s for s in shdrs if s[1] == 2), None)
    if sym_sh is None:
        return
    str_off, str_sz = shdrs[sym_sh[6]][4], shdrs[sym_sh[6]][5]
    strtab = b[str_off:str_off + str_sz]
    syms = []
    for off in range(sym_sh[4], sym_sh[4] + sym_sh[5], sym_sh[9]):
        st_name, st_val, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", b, off)
        end = strtab.find(b"\0", st_name)
        nm = strtab[st_name:end].decode("latin1") if end > st_name else ""
        if (st_info & 0xF) == 3 and 0 < st_shndx < len(sec_names):  # STT_SECTION
            nm = sec_names[st_shndx]
        sv = lit_map.get(nm) if nm.startswith(".lit.") else (elf_syms.get(nm) or fallback_syms.get(nm))
        if sv is None and nm.startswith((".rodata.", ".data.", ".sdata.", ".text.")):
            short = nm.split(".", 2)[2]
            sv = elf_syms.get(short) or fallback_syms.get(short)
        syms.append((nm, sv, st_val if st_shndx != 0 and (st_info & 0xF) != 3 else 0))

    for sh in shdrs:
        if sh[1] not in (4, 9):  # SHT_RELA, SHT_REL
            continue
        is_rela = sh[1] == 4
        target_idx = sh[7]
        if not (0 < target_idx < len(sec_names)):
            continue
        tname = sec_names[target_idx]
        if not tname.startswith((".text", ".rodata", ".data", ".sdata")):
            continue
        tdata = b[shdrs[target_idx][4]:shdrs[target_idx][4] + shdrs[target_idx][5]]
        entsz = sh[9] or (12 if is_rela else 8)
        recs = []
        for off in range(sh[4], sh[4] + sh[5], entsz):
            if is_rela:
                r_off, r_info, r_add = struct.unpack_from("<IIi", b, off)
            else:
                r_off, r_info = struct.unpack_from("<II", b, off)
                r_add = 0
            recs.append((r_off, r_info & 0xFF, r_info >> 8, r_add))
        n = len(recs)
        used_lo = set()
        for i, (r_off, r_type, sidx, r_add) in enumerate(recs):
            if sidx >= len(syms) or r_off + 4 > len(tdata):
                continue
            nm, sv, local_ofs = syms[sidx]
            if sv is None:
                continue
            base = sv + local_ofs
            insn = struct.unpack_from("<I", tdata, r_off)[0]
            if r_type == 2:  # R_MIPS_32
                add = r_add if is_rela else struct.unpack_from("<i", tdata, r_off)[0]
                yield tname, (base + add) & 0xFFFFFFFF, base
            elif r_type == 5:  # R_MIPS_HI16
                hi_imm = r_add if is_rela else ((insn & 0xFFFF) << 16)
                for j in range(i + 1, min(n, i + 64)):
                    lo_off, lo_type, lo_sidx, lo_add = recs[j]
                    if lo_sidx == sidx and lo_type == 5:
                        break
                    if lo_sidx == sidx and lo_type == 6 and lo_off + 4 <= len(tdata):
                        used_lo.add(j)
                        lo_insn = struct.unpack_from("<I", tdata, lo_off)[0]
                        lo_s = lo_add if is_rela else struct.unpack_from("<h", struct.pack("<H", lo_insn & 0xFFFF))[0]
                        add = r_add if is_rela else (((insn & 0xFFFF) << 16) + lo_s)
                        if add >= 0x80000000:
                            add -= 0x100000000
                        yield tname, (base + add) & 0xFFFFFFFF, base
            elif r_type in (7, 8, 23):  # R_MIPS_GPREL16 / R_MIPS_LITERAL
                if nm.startswith(".lit."):
                    yield tname, sv, sv
                else:
                    s_imm = r_add if is_rela else struct.unpack_from("<h", struct.pack("<H", insn & 0xFFFF))[0]
                    # For GPREL16 against a symbol, local_ofs + addend in instruction depends on compiler:
                    # GNU/MW REL stores (sym + addend - gp_o) or 0; when insn imm == 0 or matches gp delta, base is exact.
                    if not is_rela and gp_val and s_imm != 0 and abs((gp_val + s_imm) - base) > 0x10000:
                        yield tname, (base + s_imm) & 0xFFFFFFFF, base
                    else:
                        yield tname, base, base


def classify_game_tables(game, groups, module_tables):
    """Annotate data-only sections in module_tables with verified cross_program or unused_data metadata."""
    spec = VERSIONS[game]
    elf = spec["elf"]
    modules = ["main", *spec["overlays"]]
    cs = complete_sources_of(game, groups)

    spans = {}
    data_bounds = {}
    elf_syms = {}
    gp_vals = {}
    sec_intervals = {}  # m -> sorted [(start, end, idx)]
    addr_to_sec = {}    # (m, start) -> idx

    for m in modules:
        cfg = yaml.safe_load((ROOT / "config" / elf / f"{m}.yaml").read_text())
        code_seg = next(s for s in cfg["segments"] if isinstance(s, dict) and s.get("type") == "code")
        gp_vals[m] = cfg.get("options", {}).get("gp_value", 0)
        ranges = list(segments(cfg))
        data_bounds[m] = [(a, a + sz) for a, sz, k in ranges if k != "asm"]
        syms, hi = _elf_syms_and_hi(ROOT / "build" / elf / m / "linked.elf")
        elf_syms[m] = syms
        spans[m] = (code_seg["vram"], max(hi, code_seg["vram"] + 1))
        ivs = []
        for idx, t in enumerate(module_tables[m]):
            if "padding" in t:
                continue
            ivs.append((t["address"], t["address"] + t["size"], idx))
            addr_to_sec[(m, t["address"])] = idx
        ivs.sort()
        sec_intervals[m] = ivs

    def coexists(m1, m2):
        if m1 == m2:
            return True
        return max(spans[m1][0], spans[m2][0]) >= min(spans[m1][1], spans[m2][1])

    def find_target(from_m, va, sym_va):
        # Negative addend (e.g. 1-based indexing `arr - stride`) targets `sym_va`, not the preceding section.
        q = sym_va if va < sym_va else va
        cands = [from_m] if spans[from_m][0] <= q < spans[from_m][1] else [
            m2 for m2 in modules if m2 != from_m and coexists(from_m, m2) and spans[m2][0] <= q < spans[m2][1]
        ]
        hits = []
        for m2 in cands:
            if not any(lo <= q < hi for lo, hi in data_bounds[m2]):
                continue
            ivs = sec_intervals[m2]
            pos = bisect.bisect_right(ivs, (q, 0xFFFFFFFF, 0xFFFFFFFF)) - 1
            if pos >= 0 and ivs[pos][0] <= q < ivs[pos][1]:
                if q == ivs[pos][0] and sym_va < q and pos > 0 and ivs[pos - 1][0] <= sym_va < ivs[pos - 1][1] == q:
                    hits.append((m2, ivs[pos - 1][2]))
                else:
                    hits.append((m2, ivs[pos][2]))
        return hits

    co_syms = {}
    for m in modules:
        fb = {}
        for m2 in modules:
            if m2 != m and coexists(m, m2):
                fb.update(elf_syms[m2])
        co_syms[m] = fb

    direct_origins = defaultdict(set)  # (m_t, idx_t) -> {("code", m, src, is_complete_c), ("raw", m)}
    data_edges = defaultdict(set)      # (m_s, idx_s) -> {(m_t, idx_t)}

    for m in modules:
        bdir = ROOT / "build" / elf / m
        ld_path = bdir / "link.ld"
        ld_text = ld_path.read_text(errors="replace")
        # Map placed literal sections and placed C sections in link.ld back to exact addresses
        obj_lits = defaultdict(dict)
        for addr_s, obj_s, lsec in re.findall(
                r"^\s*\.lit\d+\s+(0x[0-9a-fA-F]+)\s+\(NOLOAD\)\s*:\s*SUBALIGN\(1\)\s*\{\s*(\S+)\((\.lit\.\S+)\);\s*\}",
                ld_text, re.M):
            obj_lits[Path(obj_s).resolve()][lsec] = int(addr_s, 16)

        placed_secs = defaultdict(dict)  # obj_resolved -> {sec_name: start_va}
        for obj_s, sname_s in re.findall(r"^\s+(\S+)\((\.\S+)\);", ld_text, re.M):
            p = Path(obj_s).resolve()
            placed_secs[p].setdefault(sname_s, None)

        # Also map live functions and live data sections per object from groups[m] & module_tables[m]
        func_by_name = {r["name"]: r for r in groups[m] if r["status"] not in ("padding",)}
        # Map C object paths -> source relative path via .cmd or filename
        c_objs = sorted((bdir / "c").glob("*.o")) if (bdir / "c").is_dir() else []
        for obj in c_objs:
            if obj.name.endswith(".pre") or (obj.name.endswith(".o") and obj.with_suffix(".linked.o").exists()):
                continue
            r_obj = obj.resolve()
            if r_obj not in placed_secs:
                continue
            live_snames = set(placed_secs[r_obj])
            # Determine source path for non-pooled objects
            cmd_f = (obj.with_name(obj.name[:-9] + ".cmd") if obj.name.endswith(".linked.o")
                     else obj.with_suffix(".cmd"))
            src_rel = ""
            if cmd_f.is_file():
                m_src = re.search(r"((?:src|libraries)/\S+\.[cs])\b", cmd_f.read_text(errors="replace"))
                if m_src:
                    src_rel = m_src.group(1)
            for sname_s, va, sym_va in _scan_obj_relocs(r_obj, elf_syms[m], co_syms[m], gp_vals[m], obj_lits.get(r_obj, {})):
                if sname_s not in live_snames:
                    continue
                targets = find_target(m, va, sym_va)
                if not targets:
                    continue
                if sname_s.startswith(".text."):
                    fn = sname_s[6:]
                    row = func_by_name.get(fn)
                    fsrc = row["source"] if row and row["source"] else src_rel
                    is_comp = bool(row and row["status"] in CREDIT and (m, fsrc) in cs)
                    origin = ("code", m, fsrc, is_comp)
                    for tgt in targets:
                        direct_origins[tgt].add(origin)
                else:
                    # Live data or function jump-table rodata section
                    kind, _, tail = sname_s[1:].partition(".")
                    base_sym = tail.rsplit(".", 1)[0] if "." in tail and tail.rsplit(".", 1)[1].isdigit() else tail
                    sv = elf_syms[m].get(sname_s) or elf_syms[m].get(tail) or elf_syms[m].get(base_sym)
                    src_idx = addr_to_sec.get((m, sv)) if sv is not None else None
                    if src_idx is not None:
                        for tgt in targets:
                            if tgt != (m, src_idx):
                                data_edges[(m, src_idx)].add(tgt)
                    else:
                        origin = ("raw", m)
                        for tgt in targets:
                            direct_origins[tgt].add(origin)

        # Scan raw assembly text chunks and spliced assembly data gap chunks
        raw_objs = []
        for sub in ("obj", "chunks"):
            if (bdir / sub).is_dir():
                raw_objs.extend(sorted((bdir / sub).glob("*.o")))
        for obj in raw_objs:
            r_obj = obj.resolve()
            if r_obj not in placed_secs:
                continue
            live_snames = set(placed_secs[r_obj])
            for sname_s, va, sym_va in _scan_obj_relocs(r_obj, elf_syms[m], co_syms[m], gp_vals[m], {}):
                if sname_s not in live_snames:
                    continue
                for tgt in find_target(m, va, sym_va):
                    direct_origins[tgt].add(("raw", m))

    # Propagate origins transitively across data_edges
    reached = defaultdict(set, ((node, set(origs)) for node, origs in direct_origins.items()))
    queue = deque(reached)
    while queue:
        cur = queue.popleft()
        cur_origs = reached[cur]
        for nxt in data_edges.get(cur, ()):
            before = len(reached[nxt])
            reached[nxt].update(cur_origs)
            if len(reached[nxt]) > before:
                queue.append(nxt)

    # Classify data-only sections in tracked modules
    for m in modules:
        if m in UNTRACKED:
            continue
        code_sources = {r["source"] for r in groups[m] if r["source"]}
        for idx, t in enumerate(module_tables[m]):
            if set(t) != {"source", "section", "address", "size"}:
                continue
            src = t["source"]
            if not is_data_only_source(m, src, code_sources) or not src.endswith(".c"):
                continue
            origs = reached.get((m, idx), set())
            # 1. Any same-module code or raw gap reference -> stays uncredited until moved to C owner!
            has_same = any((o[1] == m) for o in origs)
            if has_same:
                continue
            # 2. Referenced by a 100%-complete C unit in another coexisting tracked module -> cross_program
            cross_readers = sorted((o[1], o[2]) for o in origs
                                   if o[0] == "code" and o[1] != m and o[3] and (o[1] not in UNTRACKED or o[2].startswith("src/")))
            if cross_readers:
                # Only credit when no incomplete/raw cross-module caller is the sole user (all cross callers complete, or at least one verified complete reader with no raw unknown same-mod)
                rmod, rsrc = cross_readers[0]
                t["cross_module"] = rmod
                t["reader"] = rsrc
            elif not origs:
                # 3. Zero references anywhere across all modules -> verified unused retail data
                t["unused"] = True


def write_reports(results):
    OUT.mkdir(exist_ok=True, parents=True)
    manifest = {"inputs": input_digest()}
    for game, spec in VERSIONS.items():
        elf = spec["elf"]
        hashes = references(game)
        modules = ["main", *spec["overlays"]]
        groups = {m: results[game + "." + m][0] for m in modules}
        module_tables = {m: [dict(t) for t in results[game + "." + m][2]] for m in modules}
        classify_game_tables(game, groups, module_tables)
        cs = complete_sources_of(game, groups)
        rows, units = [], []
        for module in modules:
            cfg = yaml.safe_load((ROOT / "config" / elf / f"{module}.yaml").read_text())
            ranges = list(segments(cfg))
            code_sz = sum(n for _, n, kind in ranges if kind == "asm")
            data_ranges = [(a, a + n) for a, n, kind in ranges if kind != "asm"]
            data_sz = sum(hi - lo for lo, hi in data_ranges)
            parts = units_for(module, groups[module], code_sz, data_sz,
                              incomplete=partial_sources(game + "." + module, groups[module]),
                              tables=module_tables[module], data_ranges=data_ranges,
                              complete_sources=cs)
            rows.extend(groups[module])
            if module not in UNTRACKED:
                units.extend(parts)
        doc = report(units)
        directory = OUT / (elf + "_report")
        directory.mkdir(exist_ok=True)
        dest = directory / "report.json"
        dest.write_text(json.dumps(doc, separators=(",", ":")) + "\n")
        audit = OUT / (elf + ".csv")
        with audit.open("w", newline="") as stream:
            writer = csv.DictWriter(stream, fieldnames=rows[0].keys(), lineterminator="\n")
            writer.writeheader()
            for row in rows:
                writer.writerow({**row, "address": hex(row["address"])})
        manifest[elf] = dict(retail=hashes, report=sha256(dest), audit=sha256(audit), tables=module_tables)
    (OUT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")


def validate(doc, *, incomplete=()):
    if doc["version"] != 2 or report(doc["units"]) != doc:
        raise ValueError("invalid version, totals or categories")
    for unit in doc["units"]:
        meta, m = unit["metadata"], unit["measures"]
        if "hand" in meta["progress_categories"] or unit["name"].endswith("/padding"):
            raise ValueError("excluded non-C unit in report: " + unit["name"])
        path = meta.get("source_path")
        if path and (not path.startswith(("src/", "libraries/", "regional/")) or ".." in path or not (ROOT / path).is_file()):
            raise ValueError(f"invalid source: {path}")
        unit_key = unit["name"].removeprefix(meta["module_name"] + "/")
        cats = set(meta["progress_categories"])
        if (("cross_program" in cats) != unit_key.startswith(CROSS_PROGRAM)
                or ("unused_data" in cats) != unit_key.startswith(UNUSED_DATA)):
            raise ValueError("inconsistent data category: " + unit["name"])
        functions = unit["functions"]
        if unit_key.startswith((CROSS_PROGRAM, UNUSED_DATA)):
            if functions or not path or path != unit_key.split("/", 1)[1]:
                raise ValueError("invalid categorized data unit: " + unit["name"])
        matches = [f for f in functions if f["fuzzy_match_percent"] == 100]
        size = sum(int(f["size"]) for f in functions)
        code, data = int(m["total_code"]), int(m["total_data"])
        linked_data = sum(int(section["size"]) for section in unit["sections"]
                          if section["name"] in (".rodata", ".data", ".sdata") and section["fuzzy_match_percent"] == 100)
        if (len(matches) != m["matched_functions"] or len(functions) != m["total_functions"]
                or sum(int(f["size"]) for f in matches) != int(m["matched_code"])
                or (functions and size != code) or int(m["matched_data"]) != linked_data
                or (linked_data and ((functions and not matches) or linked_data != data))
                or sum(int(s["size"]) for s in unit["sections"]) != code + data
                or meta["complete"] != (bool(path and path not in incomplete
                                              and (meta["module_name"], path) not in incomplete
                                              and functions and len(matches) == len(functions))
                                         or bool(not functions and linked_data and linked_without_code(unit_key)))
                or int(m["complete_code"]) != (code if meta["complete"] else 0)
                or int(m["complete_data"]) != (linked_data if meta["complete"] else 0)
                or m["complete_units"] != int(meta["complete"])):
            raise ValueError("inconsistent unit: " + unit["name"])


def verify():
    manifest = json.loads((OUT / "manifest.json").read_text())
    if manifest["inputs"] != input_digest():
        raise ValueError("source or configuration changed, regenerate the reports")
    for game, spec in VERSIONS.items():
        elf = spec["elf"]
        path = OUT / (elf + "_report") / "report.json"
        info = manifest[elf]
        audit = OUT / (elf + ".csv")
        if (set(info) != {"retail", "audit", "report", "tables"} or info["retail"] != references(game)
                or info["report"] != sha256(path) or info["audit"] != sha256(audit)
                or from_metadata(game, audit, info["tables"]) != json.loads(path.read_text())):
            raise ValueError(f"{elf}: stale or modified report")
        doc = json.loads(path.read_text())
        validate(doc, incomplete=partial_pairs(game, staged_rows(audit, game)))
        m = doc["measures"]
        print(f"{elf}: {m['matched_code']}/{m['total_code']} code, {m['matched_data']}/{m['total_data']} data, "
              f"{m['complete_code_percent']:.2f}% fully linked, {m['matched_functions']}/{m['total_functions']} functions")


def staged_rows(path, game):
    fields = ["module", "name", "address", "size", "status", "source", "shared_skip", "draft", "sized"]
    groups = defaultdict(list)
    with path.open(newline="") as stream:
        reader = csv.DictReader(stream)
        if reader.fieldnames != fields:
            raise ValueError("unexpected progress columns")
        for row in reader:
            status, source = row["status"], row["source"]
            if (None in row or not re.fullmatch(r"[a-zA-Z_.$][\w.$]{0,255}", row["name"])
                    or status not in CREDIT | {"handwritten", "padding", "original", "skipped", "draft"}
                    or (source and (not re.fullmatch(r"(?:src|libraries)/[\w./-]+\.[cs]", source)
                                    or ".." in source or not (ROOT / source).is_file()))
                    or (status in CREDIT and not source.endswith(".c"))
                    or (status == "shared" and (row["shared_skip"] != "False" or folders.owner(source) != folders.BOTH))
                    or (status == "version" and folders.owner(source) != game)
                    or (status == "library" and row["module"] not in build.LIBRARY_SHARING)
                    or any(row[key] not in ("True", "False") for key in fields[-3:])):
                raise ValueError(f"{path.name}: bad metadata on row {reader.line_num}")
            row["address"] = int(row["address"], 16)
            row["size"] = int(row["size"])
            groups[row["module"]].append(row)
    return groups


def from_metadata(game, path, tables):
    groups = staged_rows(path, game)
    spec = VERSIONS[game]
    modules = ["main", *spec["overlays"]]
    if set(groups) != set(modules) or not isinstance(tables, dict) or set(tables) != set(modules):
        raise ValueError(f"{game}: wrong target inventory")
    cs = complete_sources_of(game, groups)
    units = []
    for module in modules:
        cfg = ROOT / "config" / spec["elf"] / (module + ".yaml")
        ranges = list(segments(yaml.safe_load(cfg.read_text())))
        code = [(a, a + n) for a, n, kind in ranges if kind == "asm"]
        data_ranges = [(a, a + n) for a, n, kind in ranges if kind != "asm"]
        data = sum(hi - lo for lo, hi in data_ranges)
        end, seen = 0, set()
        for row in groups[module]:
            a, n = row["address"], row["size"]
            if (row["name"] in seen or n <= 0 or a < end
                    or not any(lo <= a and a + n <= hi for lo, hi in code)):
                raise ValueError(f"{module}: duplicate, overlapping or out-of-range function")
            seen.add(row["name"])
            end = a + n
        checked = units_for(module, groups[module], sum(hi - lo for lo, hi in code), data,
                            incomplete=partial_sources(game + "." + module, groups[module]),
                            tables=tables[module], data_ranges=data_ranges,
                            complete_sources=cs)
        if module not in UNTRACKED:
            units.extend(checked)
    return report(units)


def prepare(directory):
    """Regenerate both JSON artifacts using only allowlisted metadata and checked-in sources."""
    manifest = json.loads((directory / "manifest.json").read_text())
    if manifest["inputs"] != input_digest():
        raise ValueError("stale progress metadata: run the private build again")
    for game, spec in VERSIONS.items():
        elf = spec["elf"]
        audit = directory / (elf + ".csv")
        if sha256(audit) != manifest[elf]["audit"] or reference_hashes(game) != manifest[elf]["retail"]:
            raise ValueError(f"{elf}: metadata or reference digest changed")
        doc = from_metadata(game, audit, manifest[elf]["tables"])
        validate(doc, incomplete=partial_pairs(game, staged_rows(audit, game)))
        payload = (json.dumps(doc, separators=(",", ":")) + "\n").encode()
        if hashlib.sha256(payload).hexdigest() != manifest[elf]["report"]:
            raise ValueError(f"{elf}: JSON differs from verified build")
        dest = OUT / (elf + "_report") / "report.json"
        dest.parent.mkdir(exist_ok=True, parents=True)
        dest.write_bytes(payload)
        print(f"{elf}: validated {len(doc['units'])} report units")


def stage():
    """Copy only reproducible progress metadata from a previously verified private build."""
    prepare(OUT)
    directory = ROOT / "config/progress"
    directory.mkdir(exist_ok=True)
    for file in ["manifest.json", *(spec["elf"] + ".csv" for spec in VERSIONS.values())]:
        (directory / file).write_bytes((OUT / file).read_bytes())


def generate():
    results = {}

    def capture(label, texts, functions, sources):
        # build_target calls this only after the complete binary passes comparison.
        linked = {n: (sources[obj], size, obj.name.endswith(".linked.o"))
                  for n, (obj, _, size) in functions.items()}
        module = label.split(".", 1)[1]
        func_objs = {f_obj for f_obj, _, _ in functions.values()}
        code_sources = {sources[o] for o in func_objs if o in sources}
        tables = []
        for obj, section, address, size in build.LINKED_RODATA:
            kind, _, tail = section[1:].partition(".")
            name = tail.rsplit(".", 1)[0] if tail not in functions and "." in tail and tail.rsplit(".", 1)[1].isdigit() else tail
            if kind == "rodata" and name in functions and functions[name][0] == obj:
                tables.append(dict(name=name, address=address, size=size))
            elif kind in ("rodata", "data", "sdata") and obj in sources and (
                    obj in func_objs or is_data_only_source(module, sources[obj], code_sources)):
                tables.append(dict(source=sources[obj], section="." + kind, address=address, size=size))
            elif (module == "main" and kind in ("rodata", "data", "sdata") and obj in sources
                  and is_valid_source_file(sources[obj]) and folders.program_of(sources[obj]) not in ("main", *UNTRACKED)):
                tables.append(dict(source=sources[obj], section="." + kind, address=address, size=size,
                                   cross_module=folders.program_of(sources[obj])))
            else:
                raise ValueError(f"{label}: live data section without an owning C unit: {section}")
        tables += [dict(padding=align, address=address, size=size) for address, size, align in build.LINKED_PADDING]
        tables.sort(key=lambda entry: entry["address"])
        results[label] = inventory(label, texts, linked, yaml.safe_load(config.read_text()), tables)

    for label, config in build.targets(VERSIONS, ["f1", "f2"]):
        if not build.build_target(label, config, report=capture):
            raise SystemExit(f"{label}: refusing to report a mismatch")
    write_reports(results)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("build", "verify", "stage", "ci"))
    action = parser.parse_args().action
    if action == "ci":
        prepare(ROOT / "config/progress")
    elif action == "stage":
        stage()
    else:
        if action == "build":
            generate()
        verify()
