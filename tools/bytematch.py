#!/usr/bin/env python3
"""Build and check the two Japanese ByteMatch reports without sending anything."""
import argparse
import csv
import hashlib
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build
import folders
import functions
from outbreak_report import CREDIT, is_data_only_source, report, units_for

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
        # Track nested conditional blocks so ordinary version guards aren't treated as drafts.
        guards = []
        guarded = set()
        for number, line in enumerate(text.splitlines(), 1):
            directive = re.match(r"\s*#\s*(ifn?def|if|else|endif)\b(.*)", line)
            if directive:
                op, expr = directive.groups()
                if op.startswith("if"):
                    flag = None
                    if "NON_MATCHING" in expr:
                        flag = op != "ifndef" and "!" not in expr
                    guards.append(flag)
                elif op == "endif" and guards:
                    guards.pop()
                elif op == "else" and guards and guards[-1] is not None:
                    guards[-1] = not guards[-1]
            if True in guards:
                guarded.add(number)
        for match in DEFINITION.finditer(text):
            name = aliases.get(match[1], match[1])
            definitions[name].append(source)
            if guarded and text.count("\n", 0, match.start()) + 1 in guarded:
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
                if instructions and functions.never_c(name, instructions):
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
    return rows, units_for(module, rows, sum(b - a for a, b in code), data,
                           incomplete=partial_sources(label, rows),
                           tables=tables, data_ranges=data_ranges), tables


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
                 ("build", "bytematch", "outbreak_report", "eegcc", "mwo_sections", "folders", "functions"))
    for directory, patterns in [("src", ("*.c", "*.s")), ("libraries", ("*.c", "*.s")), ("include", ("*.h",))]:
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


def write_reports(results):
    OUT.mkdir(exist_ok=True, parents=True)
    manifest = {"inputs": input_digest()}
    for game, spec in VERSIONS.items():
        elf = spec["elf"]
        hashes = references(game)
        rows, units, module_tables = [], [], {}
        for module in ["main", *spec["overlays"]]:
            records, parts, tables = results[game + "." + module]
            module_tables[module] = tables
            rows.extend(records)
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
    assembly = {(u["metadata"]["module_name"], u["metadata"].get("source_path")) for u in doc["units"]
                if "hand" in u["metadata"]["progress_categories"]}
    for unit in doc["units"]:
        meta, m = unit["metadata"], unit["measures"]
        path = meta.get("source_path")
        if path and (not path.startswith(("src/", "libraries/")) or ".." in path or not (ROOT / path).is_file()):
            raise ValueError(f"invalid source: {path}")
        functions = unit["functions"]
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
                or meta["complete"] != bool(path and path not in incomplete
                                             and (meta["module_name"], path) not in incomplete
                                             and (meta["module_name"], path) not in assembly
                                             and functions and len(matches) == len(functions))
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
                    or status not in CREDIT | {"handwritten", "original", "skipped", "draft"}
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
        units.extend(units_for(module, groups[module], sum(hi - lo for lo, hi in code), data,
                               incomplete=partial_sources(game + "." + module, groups[module]),
                               tables=tables[module], data_ranges=data_ranges))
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
            else:
                raise ValueError(f"{label}: live data section without an owning C unit: {section}")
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
