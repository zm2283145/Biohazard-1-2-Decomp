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
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build
import bytematch
import mwo_sections
from outbreak_regions import VERSIONS, sections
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
        size = spec["sizes"][name][0]
        if (not isinstance(group, dict) or set(group) != {"address", "text_sha256", "matches"}
                or not group["matches"] or not isinstance(group["text_sha256"], str)
                or not isinstance(group["matches"], list) or not re.fullmatch("[0-9a-f]{64}", group["text_sha256"])):
            raise ValueError(f"{version}: invalid object evidence for {name}")
        base = group["address"]
        if type(base) is not int or base % 4 or not 0x100000 <= base < base + size <= 0x2000000:
            raise ValueError(f"{version}: invalid load address for {name}")
        # All retail main ELFs load their first segment at 0x100000. Their
        # file offsets vary, but sections() already strips the headers.
        if name == "main" and base != 0x100000:
            raise ValueError(f"{version}: wrong main load address")
        if retail is not None:
            addr, text, data = retail[name]
            if addr != base or [len(text), data] != spec["sizes"][name] or digest(text) != group["text_sha256"]:
                raise ValueError(f"{version}: mismatched retail text for {name}")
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
        used = {r["source"] for r in rows}
        incomplete.update(r["source"] for r in donors[name] if r["source"] in used and r["name"] not in seen)
        result[name] = rows
    return result, incomplete


def compiled_functions(elf, module, rows, base, text):
    """Check the live JP map and each donor's unlinked object, including lender paths."""
    from us_gameplay import Function, references

    folder = ROOT / "build" / elf / module
    entries = re.findall(r"^ \.text\.(\S+)\s+(0x\w+)\s+(0x\w+) (\S+)$", (folder / "link.map").read_text(), re.M)
    mapped = {(name, int(a, 16), int(n, 16), ROOT / obj) for name, a, n, obj in entries}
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
        listing = build.run([build.CROSS + "readelf", "-Wrs", obj])
        local = {line.split()[-1] for line in listing.splitlines() if re.search(r"FUNC\s+LOCAL", line)}
        rels = defaultdict(list)
        section = ""
        for line in listing.splitlines():
            if line.startswith("Relocation section "):
                section = line.split("'")[1].removeprefix(".rel")
            elif section.startswith(".text.") and re.match(r"^[0-9a-fA-F]{8} ", line):
                offset, _, kind, _, *names = line.split()
                rels[section].append((int(offset, 16), kind, names[0] if len(names) == 1 else ""))
        for row in members:
            section = ".text." + row["name"]
            refs = rels[section]
            # Tables, local constants and section-relative relocations require
            # separate placements. Do not turn them into absolute symbols.
            if any(not re.fullmatch(r"[a-zA-Z_]\w*", symbol) for _, _, symbol in refs):
                continue
            code = mwo_sections.section_bytes(obj, section)
            start = row["address"] - base
            if len(code) != row["size"] or not 0 <= start <= len(text) - len(code):
                raise ValueError(f"{elf}.{module}: wrong JP size for {row['name']}")
            f = Function(row["name"], row["source"], obj, code, refs, b"", local)
            if references(f, text[start:start + len(code)]) is not None:
                yield f


def placements(functions, base, text):
    """GCC and MWCC use different alignments. Require a direct call or a return boundary."""
    from us_gameplay import called_placements, references, shape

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
    calls = sorted(calls)
    keys = shape(text)
    index = {shape(f.code[:32]): [] for f in functions if len(f.code) >= 32}
    for i in range(0, len(text) - 31, 4):
        key = keys[i:i + 32]
        if key in index:
            index[key].append(i)
    found = defaultdict(list)
    for f in functions:
        n = len(f.code)
        if n < 32:
            continue
        choices = []
        for off in index[shape(f.code[:32])]:
            if off + n > len(text):
                continue
            symbols = references(f, text[off:off + n])
            if symbols is not None:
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
    yield from sorted(placed + list(extra), key=lambda p: p[0])


def relink(directory, functions, base, text):
    """Require corroborated relocation targets and an exact GNU ld link for the whole text."""
    from us_gameplay import corroborate, link

    selected = list(corroborate(list(placements(functions, base, text))))
    while selected:
        included = {f.name for _, f, _, _ in selected}
        closed = [(a, f, refs, table) for a, f, refs, table in selected if f.local & refs.keys() <= included]
        if len(closed) == len(selected):
            break
        selected = closed
    if not selected:
        return
    directory.mkdir(parents=True, exist_ok=True)
    link(directory, text, base, len(text), selected)
    (directory / "GAME.BIN").replace(directory / "linked.text")
    matches = [dict(name=f.name, source=f.source, address=a, size=len(f.code)) for a, f, _, _ in selected]
    return dict(address=base, text_sha256=digest(text), matches=matches)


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
        jp = sections(elf)
        functions = {name: list(compiled_functions(elf, name, rows, *jp[name][:2]))
                     for name, rows in donors.items() if name != "game"}
        for version in targets:
            spec = VERSIONS[version]
            retail = sections(version)
            directory = OUT / version
            (directory / "objects.json").unlink(missing_ok=True)
            modules = {}
            for name, (base, text, _) in retail.items():
                if name not in functions:
                    continue
                group = relink(directory / name, functions[name], base, text)
                if group:
                    modules[name] = group
            doc = dict(version=version, inputs=inputs, tools=object_tools(), retail=spec["files"], modules=modules)
            rows, _ = validated_rows(version, doc, inputs, donors, retail)
            total = sum(len(group) for group in rows.values())
            count = sum(r["size"] for group in rows.values() for r in group)
            (directory / "objects.json").write_text(json.dumps(doc, separators=(",", ":")) + "\n")
            print(f"{version}: {total} additional verified functions, {count:,} code bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("versions", nargs="*", metavar="VERSION", help="retail IDs (default all US and PAL builds)")
    versions = parser.parse_args().versions or REGIONS
    if any(v not in REGIONS for v in versions):
        parser.error("expected one of " + ", ".join(REGIONS))
    main(versions)
