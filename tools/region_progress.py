#!/usr/bin/env python3
"""Generate regional ByteMatch reports and stage verified US and PAL code metadata."""
import argparse
import csv
import hashlib
import io
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import bytematch
import region_functions
import region_objects
import region_only
from bytematch import OUT, validate
from outbreak_regions import VERSIONS, loaded_sections, unpack
from outbreak_report import CREDIT, MODULES, UNTRACKED, report, units_for

PROGRESS = ROOT / "config/progress"
REGIONS = {
    region: [v for v, spec in VERSIONS.items() if spec["region"] == region]
    for region in ("US", "PAL")
}
FIELDS = ("address", "size", "name", "source")
FUNCTION_FIELDS = ("module", "address", "size", "status")
TITLES = {
    "SLUS_207.65_v1.01": "US File 1 v1.01", "SLUS_207.65_v2.00": "US File 1 v2.00", "SLES_515.89": "PAL File 1",
    "SLUS_209.84": "US File 2", "SLES_533.19": "PAL File 2",
}
TABLE = re.compile(r"(?<=<!-- region progress -->\n).*?(?=<!-- /region progress -->)", re.S)


def baseline(spec, gameplay=(), incomplete=(), objects=None, tables=None, base=None, object_tables=None):
    """Use measured sizes for every module, including the ones without a source link."""
    sizes = spec["sizes"]
    if "main" not in sizes or len(sizes) != len(spec["files"]):
        raise ValueError("incomplete module inventory")
    units = []
    for name, pair in sizes.items():
        if (name not in MODULES or len(pair) != 2
                or any(type(n) is not int or n <= 0 or n % 4 for n in pair)):
            raise ValueError(f"invalid section sizes for {name}")
        rows = gameplay if name == "game" else (objects or {}).get(name, [])
        if name == "game":
            mod_tables = tables
            data_start = base + pair[0] if base is not None else None
        elif object_tables and name in object_tables:
            mod_base, mod_tables = object_tables[name]
            data_start = mod_base + pair[0]
        else:
            mod_tables, data_start = None, None
        checked = units_for(name, rows, *pair, incomplete=incomplete, tables=mod_tables, data_start=data_start)
        if name not in UNTRACKED:
            units.extend(checked)
    doc = report(units)
    validate(doc, incomplete=incomplete)
    return doc


def game_starts(base, text):
    """Estimate aligned starts for the gameplay overlay. These labels earn no match credit."""
    words = [word for word, in struct.iter_unpack("<I", text)]
    starts = {base}
    for i, word in enumerate(words):
        # Direct jumps and calls can point outside the overlay.
        if word >> 26 in (2, 3):
            target = (word & 0x03ffffff) << 2
            if base <= target < base + len(text) and target % 16 == 0:
                starts.add(target)
        # Skip the delay slot and alignment padding after jr ra or a direct tail call.
        # Other indirect jumps can lead into the middle of a switch.
        if word == 0x03e00008 or word >> 26 == 2:
            j = (i + 2 + 3) & ~3
            if j < len(words) and words[j] and not any(words[i + 2:j]):
                starts.add(base + 4 * j)
    return starts


def inventory(base, text, matches, starts=None):
    """Fill gaps between linked functions with provisional ranges from the overlay.

    starts, when given, are boundaries found by region_functions.py outside the linked functions.
    """
    linked = {}
    for match in matches:
        start, size = match["address"], match["size"]
        if (type(start) is not int or type(size) is not int or start in linked or size <= 0
                or start % 16 or size % 4 or not base <= start < start + size <= base + len(text)):
            raise ValueError("invalid gameplay link range")
        linked[start] = match
    starts = sorted((game_starts(base, text) if starts is None else set(starts)) | linked.keys())
    stream = io.StringIO()
    writer = csv.writer(stream, lineterminator="\n")
    writer.writerow(FIELDS)
    for start, end in zip(starts, starts[1:] + [base + len(text)]):
        if start in linked:
            m = linked[start]
            if start + m["size"] > end:
                raise ValueError(f"gameplay link crosses a function boundary at {end:#x}")
            writer.writerow((hex(start), m["size"], m["name"], m["source"]))
        else:
            writer.writerow((hex(start), end - start, "", ""))
    return stream.getvalue().encode()


def game_rows(payload, base, size, donors, region="US"):
    """Only verified ranges with a matching donor name and source can earn credit."""
    reader = csv.DictReader(io.StringIO(payload.decode()))
    if reader.fieldnames != list(FIELDS):
        raise ValueError("invalid gameplay progress columns")
    eligible = {(d["source"], d["name"]): d["status"] for d in donors if d["status"] in CREDIT}
    rows, names, linked = [], set(), set()
    end = base
    for row in reader:
        start, length = int(row["address"], 16), int(row["size"])
        name, source = row["name"], row["source"]
        if (None in row or source is None or name is None or start % 16 or length <= 0 or length % 4
                or start < end or start + length > base + size):
            raise ValueError(f"bad gameplay progress range on line {reader.line_num}")
        end = start + length
        status = "original"
        if name or source:
            if (source, name) not in eligible:
                raise ValueError(f"invalid gameplay source on line {reader.line_num}")
            status = eligible[source, name]
            linked.add((source, name))
        else:
            name = f"{region.lower()}_func_{start:08X}"
        if name in names:
            raise ValueError(f"duplicate gameplay function {name}")
        names.add(name)
        rows.append(dict(address=start, size=length, name=name, source=source, status=status))
    if not linked:
        raise ValueError("no verified gameplay matches")
    # A partial link cannot prove a unit complete if other known functions are missing.
    incomplete = {d["source"] for d in donors if d["source"] and (d["source"], d["name"]) not in linked}
    return rows, incomplete


def function_rows(payload, spec, objects, evidence, region):
    """Add the functions without a match to each program's verified ones. They earn no credit."""
    reader = csv.DictReader(io.StringIO(payload.decode()))
    if reader.fieldnames != list(FUNCTION_FIELDS):
        raise ValueError("invalid function list columns")
    groups = {name: list(objects.get(name, ())) for name in spec["sizes"] if name != "game"}
    for row in reader:
        module, status = row["module"], row["status"]
        address, size = int(row["address"], 16), int(row["size"])
        if (None in row or module not in groups or module in region_functions.DNAS
                or status not in ("original", "handwritten") or address % 4 or size <= 0 or size % 4):
            raise ValueError(f"bad function range on line {reader.line_num}")
        groups[module].append(dict(address=address, size=size, name=f"{region.lower()}_func_{address:08X}",
                                   source="", status=status))
    for module, rows in groups.items():
        rows.sort(key=lambda r: r["address"])
        base = evidence["modules"].get(module, {}).get("address", rows[0]["address"] if rows else 0)
        end = base
        for row in rows:
            if row["address"] < end:
                raise ValueError(f"{module}: overlapping function at {row['address']:#x}")
            end = row["address"] + row["size"]
        if end > base + spec["sizes"][module][0]:
            raise ValueError(f"{module}: function outside the program")
    return groups


def function_list(retail, evidence):
    """Functions of a disc outside GAME.BIN and DNAS that no verified link covers."""
    stream = io.StringIO()
    writer = csv.writer(stream, lineterminator="\n")
    writer.writerow(FUNCTION_FIELDS)
    for module, (base, text, data) in retail.items():
        if module != "game" and module not in region_functions.DNAS:
            matches = evidence["modules"].get(module, {}).get("matches", [])
            for address, size, status in region_functions.unmatched(module, base, text, data, matches):
                writer.writerow((module, hex(address), size, status))
    return stream.getvalue().encode()


def lone_names(names, matches, where):
    """The sorted names of matched functions that rest on a lone reference (us_gameplay.corroborate)."""
    if (not isinstance(names, list) or names != sorted(set(names)) or not all(isinstance(n, str) for n in names)
            or not set(names) <= set(matches)):
        raise ValueError(f"{where}: invalid lone-reference list")
    return names


def progress_table(counts, regional=None, lone=None):
    """PROGRESS.md's rows for {version: {module: (functions, matching)}}."""
    lines = ["| Disc | Functions (estimate) | Matching | Of those, only on this region's discs "
             "| Of those, resting on a lone reference | Left (estimate) "
             "| Gameplay matching | Gameplay left (estimate) |",
             "|---|---|---|---|---|---|---|---|"]
    for version, modules in counts.items():
        cells = []
        for total, matching in (map(sum, zip(*modules.values())), modules["game"]):
            cells.append((f"{total:,}", f"{matching:,} ({100 * matching / total:.1f}%)", f"{total - matching:,}"))
        (total, matching, left), game = cells
        lines.append(f"| {TITLES[version]} | {total} | {matching} | {(regional or {}).get(version, 0):,} "
                     f"| {(lone or {}).get(version, 0):,} | {left} "
                     f"| {game[1]} | {game[2]} |")
    return "\n".join(lines) + "\n"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def gameplay_tools():
    return {name: digest((ROOT / "tools" / name).read_bytes().replace(b"\r\n", b"\n"))
             for name in ("us_gameplay.py", "outbreak_regions.py", "region_functions.py", "region_progress.py",
                         "region_only.py")}


def verified_inventory(version, inputs, base, text, overlay, evidence, data=None):
    expected = dict(version=version, module="game", inputs=inputs, tools=gameplay_tools(), address=base,
                    overlay_sha256=overlay, text_sha256=digest(text))
    if (set(evidence) - {"lone"} != set(expected) | {"matches", "tables"}
            or any(evidence.get(k) != v for k, v in expected.items())):
        raise ValueError(f"{version}: stale or incorrect regional gameplay link")
    lone_names(evidence.get("lone", []), {m.get("name") for m in evidence["matches"]}, version)
    if any(set(m) != set(FIELDS) for m in evidence["matches"]):
        raise ValueError(f"{version}: unexpected gameplay metadata")
    matches = evidence["matches"]
    starts = None if data is None else [
        a for a, _, _ in region_functions.unmatched("game", base, text, data, matches)]
    return inventory(base, text, matches, starts)


def regional_reports(region, stage, discs, inputs):
    """CI reproduces the reports from metadata. Only a local build can stage new matches."""
    versions = REGIONS[region]
    path = PROGRESS / (region.lower() + ".json")
    tools = gameplay_tools()
    manifest = dict(inputs=inputs, tools=tools)
    old = {} if stage else json.loads(path.read_text())
    if not stage and (set(old) != set(manifest) | set(versions) or any(old[k] != v for k, v in manifest.items())):
        raise ValueError(f"{region} inputs changed, rebuild gameplay and stage progress")
    pending, reports, counts, only, lone = {}, {}, {}, {}, {}
    for version in versions:
        spec = VERSIONS[version]
        audit = PROGRESS / (version + ".csv")
        if version in discs:
            base, text, data = discs[version]["game"]
            overlay = digest(unpack((ROOT / "orig" / version / "BIN/2.DAT").read_bytes()))
        if stage:
            evidence = json.loads((ROOT / "build" / region.lower() / version / "matches.json").read_text())
            payload = verified_inventory(version, inputs, base, text, overlay, evidence, data)
            pending[audit] = payload
            tables = evidence["tables"]
            alone = evidence.get("lone", [])
        else:
            payload = audit.read_bytes()
            tables = old[version]["tables"]
            alone = old[version].get("lone", [])
            if version not in discs:
                base, overlay = old[version]["address"], old[version]["overlay_sha256"]
        game = spec["game"]
        donor = PROGRESS / (bytematch.VERSIONS[game]["elf"] + ".csv")
        donors = bytematch.staged_rows(donor, game)
        rows, incomplete = game_rows(payload, base, spec["sizes"]["game"][0], donors["game"], region)
        lone_names(alone, {r["name"] for r in rows if r["source"]}, version)

        # These records contain only verified function metadata and hashes.
        # Unidentified ranges remain unassigned text in the report.
        target = PROGRESS / (version + ".objects.json")
        source = ROOT / "build/regions" / version / "objects.json" if stage else target
        evidence = json.loads(source.read_text())
        objects, partial = region_objects.validated_rows(version, evidence, inputs, donors, discs.get(version))
        object_tables = {name: (group["address"], group.get("tables", []))
                         for name, group in evidence["modules"].items()}
        metadata = encode(evidence)
        listing = PROGRESS / (version + ".functions.csv")
        found = function_list(discs[version], evidence) if stage else listing.read_bytes()
        if stage:
            pending[target] = metadata
            pending[listing] = found
        objects = function_rows(found, spec, objects, evidence, region)
        # Functions with no Japanese counterpart, verified by region_only.py. Each takes the place of a row the lists
        # above already have without a match, so the totals stay as they were.
        own = PROGRESS / (version + ".regional.json")
        built = ROOT / "build/regional" / version / "regional.json"
        if stage:
            regional = json.loads(built.read_text()) if built.exists() else region_only.empty(version, inputs)
        else:
            regional = json.loads(own.read_text())
        added = region_only.validated(version, regional, inputs)
        if stage:
            pending[own] = encode(regional)
        for module, group in added.items():
            region_only.apply(rows if module == "game" else objects[module], group, module)
        only[version] = sum(map(len, added.values()))
        # Counted apart, so that a change of this rule never reads as new matches. DNAS is left out as elsewhere.
        lone[version] = len(alone) + sum(len(group.get("lone", ())) for module, group in evidence["modules"].items()
                                         if module not in region_functions.DNAS)
        partial = partial | set(regional["sources"])
        counts[version] = region_functions.totals({"game": rows, **objects})
        if not isinstance(tables, list):
            raise ValueError(f"{version}: missing gameplay table records")
        doc = baseline(spec, rows, incomplete | partial, objects, tables, base, object_tables)
        reports[version] = doc
        manifest[version] = dict(address=base, overlay_sha256=overlay, retail=spec["files"]["BIN/2.DAT"],
                                 audit=digest(payload), objects=digest(metadata), functions=digest(found),
                                 regional=digest(encode(regional)), report=digest(encode(doc)),
                                 tables=tables, lone=alone)
        if not stage and old[version] != manifest[version]:
            raise ValueError(f"{version}: verification metadata or report changed")
    if stage:
        for audit, payload in pending.items():
            audit.write_bytes(payload)
        path.write_bytes((json.dumps(manifest, indent=2) + "\n").encode())
    return reports, counts, only, lone


def encode(doc):
    return (json.dumps(doc, separators=(",", ":")) + "\n").encode()


def generate(verify=False, stage=()):
    """Stage only the requested regions. With no staging flags, reproduce all reports."""
    inputs = bytematch.input_digest()
    reports, counts, only, lone = {}, {}, {}, {}
    for region, versions in REGIONS.items():
        if stage and region not in stage:
            continue
        discs = {}
        for version in versions:
            if not re.fullmatch(r"SL(?:US|ES)_\d{3}\.\d{2}(?:_v\d\.\d{2})?", version):
                raise ValueError(f"invalid retail version {version}")
            if verify or stage:
                retail = loaded_sections(version)
                sizes = {name: [len(text), len(data)] for name, (_, text, data) in retail.items()}
                if sizes != VERSIONS[version]["sizes"]:
                    raise ValueError(f"{version}: section sizes differ from the disc")
                discs[version] = retail
        for total, part in zip((reports, counts, only, lone), regional_reports(region, bool(stage), discs, inputs)):
            total.update(part)
    if set(stage) == set(REGIONS):
        path = ROOT / "PROGRESS.md"
        page, found = TABLE.subn(lambda _: progress_table(counts, only, lone), path.read_text(encoding="utf-8"))
        if found != 1:
            raise ValueError("PROGRESS.md has no regional table")
        path.write_text(page, encoding="utf-8", newline="\n")
    for version, doc in reports.items():
        dest = OUT / (version + "_report") / "report.json"
        dest.parent.mkdir(exist_ok=True, parents=True)
        dest.write_bytes(encode(doc))
        m = doc["measures"]
        print(f"{version}: {m['matched_code']}/{m['total_code']} code, {m['matched_data']}/{m['total_data']} data, "
              f"{m['complete_code']} fully linked bytes, {m['matched_functions']}/{m['total_functions']} functions")
        total, matching = map(sum, zip(*counts[version].values()))
        print(f"    by the rules of PROGRESS.md: {matching:,} of about {total:,} functions match, about {total - matching:,} left"
              + (f"; {only[version]:,} of the matching ones are only on this region's discs" if only[version] else "")
              + (f"; {lone[version]:,} rest on a lone reference" if lone[version] else ""))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true", help="check all regional files in orig/ first")
    parser.add_argument("--stage-us", action="store_true", help="stage verified US links")
    parser.add_argument("--stage-pal", action="store_true", help="stage verified PAL links")
    args = parser.parse_args()
    stage = {region for region, enabled in (("US", args.stage_us), ("PAL", args.stage_pal)) if enabled}
    generate(args.verify, stage)
