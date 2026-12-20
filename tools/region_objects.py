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
from functools import partial
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build
import bytematch
import mwo_sections
from outbreak_regions import VERSIONS, loaded_sections
from outbreak_report import CREDIT

OUT = ROOT / "build/regions"
REGIONS = [v for v, spec in VERSIONS.items() if spec["region"] != "JP"]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def object_tools():
    names = ("region_objects.py", "us_gameplay.py", "outbreak_regions.py")
    return {name: digest((ROOT / "tools" / name).read_bytes().replace(b"\r\n", b"\n")) for name in names}


def eligible(row):
    return (row["status"] in CREDIT and row["source"].endswith(".c")
            and row["draft"] == "False" and row["shared_skip"] == "False" and row["size"] >= 8)


def validated_rows(version, evidence, inputs, donors, retail=None):
    """Check compact evidence without a disc or build directory. Optional retail = sections(version)."""
    spec = VERSIONS[version]
    expected = dict(version=version, inputs=inputs, tools=object_tools(), retail=spec["files"])
    if (spec["region"] == "JP" or not isinstance(evidence, dict) or set(evidence) != set(expected) | {"modules"}
            or any(evidence[k] != v for k, v in expected.items())):
        raise ValueError(f"{version}: stale regional object link")
    if not isinstance(evidence["modules"], dict) or not evidence["modules"]:
        raise ValueError(f"{version}: no linked objects")
    result, incomplete = {}, set()
    for name, group in evidence["modules"].items():
        if name == "game" or name not in donors or name not in spec["sizes"]:
            raise ValueError(f"{version}: invalid object module {name}")
        size, data_size = spec["sizes"][name]
        base_keys = {"address", "text_sha256", "matches"}
        has_tables = isinstance(group, dict) and ("tables" in group or "data_sha256" in group)
        want_keys = base_keys | ({"data_sha256", "tables"} if has_tables else set())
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
        approved = {r["name"]: r for r in donors[name] if eligible(r)}
        rows, seen, end = [], set(), base
        for match in group["matches"]:
            if (not isinstance(match, dict) or set(match) != {"name", "source", "address", "size"}
                    or not isinstance(match["name"], str)):
                raise ValueError(f"{version}: invalid regional match fields")
            symbol, start, length = match["name"], match["address"], match["size"]
            row = approved.get(symbol)
            if (not row or symbol in seen or match["source"] != row["source"] or length != row["size"]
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
        result[name] = rows
    return result, incomplete


def rodata_matches(f, start, symbols, data, data_base):
    """Verify relocated switch destinations and literal bytes against the disc's initialized data."""
    from us_gameplay import own_rodata

    tables = [a for name, a in symbols.items() if own_rodata(f, name)]
    if not f.table:
        return not tables
    if len(tables) != 1 or tables[0] % 4:
        return False
    offset = tables[0] - data_base
    if not 0 <= offset <= len(data) - len(f.table):
        return False
    expected = bytearray(f.table)
    for r_off, kind, sym in f.table_relocations:
        if (kind != "R_MIPS_32" or sym not in (f.name, ".text." + f.name)
                or r_off % 4 or not 0 <= r_off <= len(expected) - 4):
            return False
        delta, = struct.unpack_from("<I", expected, r_off)
        if delta % 4 or delta >= len(f.code):
            return False
        struct.pack_into("<I", expected, r_off, start + delta)
    return data[offset:offset + len(expected)] == expected


def compiled_functions(elf, module, rows, base, text, data=b""):
    """Check the live JP map and each donor's unlinked object, including lender paths."""
    from us_gameplay import Function, references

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
            refs = rels[section]
            ro_subs = [nm for nm in sh_names if nm == ro_section or nm.startswith(ro_section + ".")]
            has_single_ro = len(ro_subs) == 1 and ro_subs[0] == ro_section and shared_owner in (None, name)
            ro_idx = str(sh_names.index(ro_section)) if has_single_ro else None
            peer_ro = (".rodata." + shared_owner) if shared_owner and shared_owner != name else None

            table = b""
            ro_rels = ()
            ro_syms = ()
            allowed = True
            need_ro = False
            fn_local = set(local)
            for _, _, symbol in refs:
                if re.fullmatch(r"[a-zA-Z_]\w*", symbol):
                    continue
                if has_single_ro and (symbol == ro_section or (symbol.startswith("@") and at_shndx.get(symbol) == ro_idx)):
                    need_ro = True
                    continue
                if peer_ro and symbol == peer_ro and any(m[0] == shared_owner and m[2] == obj for m in mapped_ro):
                    fn_local.add(shared_owner)
                    continue
                allowed = False
                break
            if not allowed:
                continue
            if need_ro or has_single_ro:
                if not data or not has_single_ro:
                    continue
                table = mwo_sections.section_bytes(obj, ro_section)
                if (name, len(table), obj) not in mapped_ro:
                    continue
                ro_rels = tuple(rels[ro_section])
                if any(k != "R_MIPS_32" or s not in (name, section) for _, k, s in ro_rels):
                    continue
                ro_syms = tuple(mwo_sections.defined_objects(obj, ro_section))
            code = mwo_sections.section_bytes(obj, section)
            start = row["address"] - base
            if len(code) != row["size"] or not 0 <= start <= len(text) - len(code):
                raise ValueError(f"{elf}.{module}: wrong JP size for {name}")
            f = Function(name, row["source"], obj, code, refs, table, fn_local, ro_rels, ro_syms,
                         game=elf, jp_address=row["address"])
            jp_refs = references(f, text[start:start + len(code)])
            if jp_refs is not None and rodata_matches(f, row["address"], jp_refs, data, base + len(text)):
                yield f


def entry_points(base, text):
    """Direct call targets, and the first word after each return and its padding."""
    starts = {base}
    calls = set()
    words = [w for w, in struct.iter_unpack("<I", text)]
    for i, w in enumerate(words):
        if w >> 26 == 3:
            calls.add((w & 0x3ffffff) * 4)
        elif w == 0x03e00008:
            j = i + 2
            while j < min(i + 5, len(words)) and words[j] == 0:
                j += 1
            if j < len(words):
                starts.add(base + j * 4)
    starts.update(calls)
    return starts, sorted(calls)


def placements(functions, base, text, data=b""):
    """GCC and MWCC use different alignments. Require a direct call or a return boundary."""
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
        if len(choices) != 1:
            continue
        address, symbols = choices[0]
        k = bisect_right(calls, address)
        if address in starts and (k == len(calls) or calls[k] >= address + n):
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
    extra = called_placements(functions, placed, base, text, calls, 4)
    placed = sorted(placed + list(extra), key=lambda p: p[0])

    def fits(f, address, symbols):
        # No direct call may land inside the body.
        k = bisect_right(calls, address)
        return (address in starts and (k == len(calls) or calls[k] >= address + len(f.code))
                and rodata_matches(f, address, symbols, data, data_base))

    games = {f.game for f in functions}
    game = games.pop() if len(games) == 1 else None
    yield from by_neighbours(functions, placed, text, base, starts, fits, game, step=4)


def disc_evidence(game, module, jp, retail, donors, uses):
    """Confirm lone references from content unique on both discs (us_gameplay.fingerprints)."""
    from us_gameplay import fingerprints

    names = (module, "main") if module != "main" else ("main",)
    if any(n not in jp or n not in retail for n in names):
        return
    rows = {r["name"]: r for n in names for r in donors.get(n, ())}
    symbols = build.symbol_lists(f"{game}.{module}")
    starts, _ = entry_points(retail[module][0], retail[module][1])
    yield from fingerprints(game, {n: jp[n] for n in names}, {n: retail[n] for n in names},
                            uses, symbols, rows, starts)


def exclude_overlapping_tables(selected):
    """Drop all functions involved in an overlapping read-only data claim."""
    with_tables = sorted((t, t + len(f.table), f.name) for _, f, _, t in selected if t is not None)
    conflicts = set()
    for i, (s1, e1, n1) in enumerate(with_tables):
        for s2, e2, n2 in with_tables[i + 1:]:
            if s2 >= e1:
                break
            conflicts.update((n1, n2))
    if not conflicts:
        return selected
    return [entry for entry in selected if entry[1].name not in conflicts]


def relink(directory, functions, base, text, data=b"", evidence=None):
    """Require corroborated relocation targets and an exact GNU ld link for text and live rodata."""
    from us_gameplay import corroborate, link

    placed = list(placements(functions, base, text, data))
    selected = exclude_overlapping_tables(list(corroborate(placed, evidence)))
    while selected:
        included = {f.name for _, f, _, _ in selected}
        ro_included = {".rodata." + f.name for _, f, _, t in selected if t is not None}
        closed = [(a, f, refs, table) for a, f, refs, table in selected
                  if f.local & refs.keys() <= included
                  and {r for r in refs if r.startswith(".")} <= ro_included]
        if len(closed) == len(selected):
            break
        selected = closed
    if not selected:
        return
    directory.mkdir(parents=True, exist_ok=True)
    link(directory, text + data, base, len(text), selected, header=0)
    (directory / "GAME.BIN").replace(directory / "linked.text")
    matches = [dict(name=f.name, source=f.source, address=a, size=len(f.code)) for a, f, _, _ in selected]
    tables = sorted([dict(name=f.name, address=t, size=len(f.table))
                     for _, f, _, t in selected if t is not None], key=lambda e: e["address"])
    result = dict(address=base, text_sha256=digest(text), matches=matches)
    if data or tables:
        result["data_sha256"] = digest(data)
        result["tables"] = tables
    return result


def main(versions):
    progress = ROOT / "config/progress"
    manifest = json.loads((progress / "manifest.json").read_text())
    inputs = bytematch.input_digest()
    if inputs != manifest["inputs"]:
        raise ValueError("stale JP progress metadata")
    for game, donor in bytematch.VERSIONS.items():
        targets = [v for v in REGIONS if v in versions and VERSIONS[v]["game"] == game]
        if not targets:
            continue
        elf = donor["elf"]
        path = progress / (elf + ".csv")
        if bytematch.sha256(path) != manifest[elf]["audit"] or bytematch.references(game) != manifest[elf]["retail"]:
            raise ValueError(f"{elf}: stale JP audit or rebuild")
        donors = bytematch.staged_rows(path, game)
        jp = loaded_sections(elf)
        functions = {name: list(compiled_functions(elf, name, rows, *jp[name]))
                     for name, rows in donors.items() if name != "game"}
        for version in targets:
            spec = VERSIONS[version]
            retail = loaded_sections(version)
            directory = OUT / version
            (directory / "objects.json").unlink(missing_ok=True)
            modules = {}
            for name, (base, text, data) in retail.items():
                if name not in functions:
                    continue
                evidence = partial(disc_evidence, game, name, jp, retail, donors)
                group = relink(directory / name, functions[name], base, text, data, evidence)
                if group:
                    modules[name] = group
            doc = dict(version=version, inputs=inputs, tools=object_tools(), retail=spec["files"], modules=modules)
            rows, _ = validated_rows(version, doc, inputs, donors, retail)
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
