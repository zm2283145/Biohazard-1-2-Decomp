#!/usr/bin/env python3
"""Verify the functions that only a US or PAL disc has.

A regional disc has code with no Japanese counterpart: another lobby backend, other network libraries, added
screens. Its source is in regional/, outside the Japanese build. config/regional/<VERSION>.csv says where each of
its functions is on that disc:

    module,address,name,source
    netwk,0x5866D0,cnLBS_Get_PlazaCount,regional/online/lobby_backend.c    a function of that source
    netwk,0x622040,.rodata.SomeFunction,regional/online/lobby_backend.c    a data section of that source's object
    netwk,0x643E10,CnetSys_w,                                               a label the code refers to

A function counts only when all of this holds:
  - its address is the start of a function that the disc's own lists already have, without a match
    (config/progress/<VERSION>.functions.csv, or an unnamed range of the gameplay list), so no total moves;
  - the source, compiled as that disc's build compiles it and linked at the listed addresses, gives the disc's
    bytes for the whole function, and only zero padding follows up to the next function;
  - every data section of the object that the function refers to is listed and gives the disc's bytes too.
A source that starts with a `// cc: ee-gcc...` line is compiled with that compiler and those flags, and its
$gp-relative references use the disc's own $gp. A variable it declares without a value has no bytes to compare: it
takes the address of its label, like any other name.
A reference resolves to the address this list gives a name, or else to the address the disc's verified links give a
Japanese-named function or label. A name with no address links as zero, so the function cannot match.

The result is build/regional/<VERSION>/regional.json. region_progress.py stages it as
config/progress/<VERSION>.regional.json and reports these functions apart from the ones with Japanese names.
"""
import argparse
import csv
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build
import bytematch
import eegcc
import mwo_sections
import region_functions
from outbreak_regions import VERSIONS, loaded_sections

LISTS = ROOT / "config/regional"
SOURCES = "regional/"
OUT = ROOT / "build/regional"
REGIONS = [v for v, spec in VERSIONS.items() if spec["region"] != "JP"]
FIELDS = ("module", "address", "name", "source")
RESULT = ("module", "address", "size", "name", "source")
# What the regional builds define besides VERSION_F1 or VERSION_F2 (as region_objects.py and us_gameplay.py do).
DEFINES = {("f1", "US"): ["-DVERSION_F1_US"], ("f1", "PAL"): ["-DVERSION_F1_PAL"],
           ("f2", "US"): ["-DNETFRONT_REGIONAL", "-DMENU_BUTTONS_WEST", "-DVERSION_F2_US"],
           ("f2", "PAL"): ["-DNETFRONT_REGIONAL", "-DMENU_BUTTONS_WEST", "-DVERSION_F2_PAL"]}
JUNK = 0x0F000000          # where the linker puts the sections this list does not place
RESIDENT = ("main", "submain", "single")
BUILT = {}                 # {(version, name): (address, linked code, the disc's bytes there)} of the last verify()


def digest(data):
    return hashlib.sha256(data.replace(b"\r\n", b"\n")).hexdigest()


def source_digest(source):
    """A source's hash. It covers the headers of regional/ that the source includes, directly or not: they are not
    among the build's inputs."""
    path = ROOT / source
    done, todo, parts = set(), [path], []
    while todo:
        path = todo.pop(0)
        if path in done or not path.is_file():
            continue
        done.add(path)
        data = path.read_bytes().replace(b"\r\n", b"\n")
        parts.append(data)
        todo.extend(ROOT / name.decode() for name in re.findall(rb'(?m)^\s*#\s*include\s+"(regional/[^"]+)"', data))
    return digest(parts[0]) if len(parts) == 1 else digest("".join(digest(part) for part in parts).encode())


def tools():
    return {name: digest((ROOT / "tools" / name).read_bytes()) for name in ("region_only.py", "outbreak_regions.py")}


def listed(version):
    """The rows of config/regional/<VERSION>.csv: functions and sections (with a source) and labels (without)."""
    path = LISTS / (version + ".csv")
    if not path.exists():
        return []
    with path.open(newline="") as f:
        reader = csv.DictReader(f)
        if reader.fieldnames != list(FIELDS):
            raise ValueError(f"{path.name}: expected the columns {','.join(FIELDS)}")
        rows = []
        for row in reader:
            if None in row.values() or not re.fullmatch(r"0x[0-9A-Fa-f]+", row["address"]) or not row["name"]:
                raise ValueError(f"{path.name}: bad line {reader.line_num}")
            source = row["source"]
            if source and (not source.startswith(SOURCES) or ".." in source or not (ROOT / source).is_file()):
                raise ValueError(f"{path.name}: line {reader.line_num}: no such regional source {source}")
            if row["module"] not in VERSIONS[version]["sizes"]:
                raise ValueError(f"{path.name}: line {reader.line_num}: no program {row['module']} on this disc")
            rows.append(dict(module=row["module"], address=int(row["address"], 16), name=row["name"], source=source))
    seen = set()
    for row in rows:
        key = (row["module"] if row["name"].startswith(".") else "", row["source"] if row["name"].startswith(".") else "",
               row["name"])
        if key in seen:
            raise ValueError(f"{path.name}: {row['name']} is listed twice")
        seen.add(key)
    return rows


def list_digest(version):
    path = LISTS / (version + ".csv")
    return digest(path.read_bytes()) if path.exists() else ""


def verified_names(version, objects, gameplay, confirmed):
    """{module: {name: address}} of what the disc's verified links place: functions with Japanese names, and the
    labels the resident programs confirmed."""
    names = defaultdict(dict)
    for module, group in objects["modules"].items():
        for m in group["matches"]:
            names[module][m["name"]] = m["address"]
    for m in gameplay:
        names["game"][m["name"]] = m["address"]
    for name, address in confirmed.items():
        names["main"].setdefault(name, address)
    return names


def free_functions(retail, objects, gameplay):
    """{module: {address: size}} of each program's functions that no verified link covers."""
    free = {}
    for module, (base, text, data) in retail.items():
        if module in region_functions.DNAS:
            continue
        matches = gameplay if module == "game" else objects["modules"].get(module, {}).get("matches", [])
        free[module] = {a: size for a, size, status in region_functions.unmatched(module, base, text, data, matches)
                        if status == "original"}
    return free


def prepare_symbols(data):
    """Make an ee-gcc object fit for the linker. Common symbols (variables without a value, which the linker would
    place) become references, and local symbols move in front of the global ones: the old assembler writes them in
    the order of the source, which today's linker refuses."""
    out = bytearray(data)
    shoff, = struct.unpack_from("<I", out, 32)
    size, count = struct.unpack_from("<HH", out, 46)
    headers = [struct.unpack_from("<10I", out, shoff + i * size) for i in range(count)]
    for i, (_, kind, _, _, offset, length, *_) in enumerate(headers):
        if kind != 2:  # SHT_SYMTAB
            continue
        symbols = [bytes(out[at:at + 16]) for at in range(offset, offset + length, 16)]
        for k, symbol in enumerate(symbols):
            if struct.unpack_from("<H", symbol, 14)[0] in (0xFFF2, 0xFF03):  # SHN_COMMON, SHN_MIPS_SCOMMON
                symbols[k] = symbol[:4] + bytes(8) + symbol[12:14] + bytes(2)
        order = sorted(range(len(symbols)), key=lambda k: symbols[k][12] >> 4 != 0)  # STB_LOCAL first
        moved = {old: new for new, old in enumerate(order)}
        out[offset:offset + length] = b"".join(symbols[k] for k in order)
        struct.pack_into("<I", out, shoff + i * size + 28, sum(symbol[12] >> 4 == 0 for symbol in symbols))
        for _, kind, _, _, start, total, link, *_ in headers:
            if kind != 9 or link != i:  # SHT_REL
                continue
            for at in range(start + 4, start + total, 8):
                info, = struct.unpack_from("<I", out, at)
                struct.pack_into("<I", out, at, moved[info >> 8] << 8 | info & 0xFF)
    return bytes(out)


def global_pointer(version):
    """The main program's $gp, from the .reginfo section of the disc's executable. None without one."""
    for path in VERSIONS[version]["files"]:
        raw = (ROOT / "orig" / version / path).read_bytes()
        if not raw.startswith(b"\x7fELF"):
            continue
        shoff, = struct.unpack_from("<I", raw, 32)
        size, count = struct.unpack_from("<HH", raw, 46)
        for i in range(count):
            kind, _, _, offset, length = struct.unpack_from("<5I", raw, shoff + i * size + 4)
            if kind == 0x70000006 and length >= 24:  # SHT_MIPS_REGINFO: ri_gp_value is its last word
                return struct.unpack_from("<I", raw, offset + 20)[0]
    return None


def compile_source(version, source):
    spec = VERSIONS[version]
    game, region = spec["game"], spec["region"]
    cc, flags = build.compiler_for(ROOT / source, game)
    if not cc.startswith("mwcps2") and not eegcc.is_eegcc(cc):
        raise ValueError(f"{source}: only Metrowerks and ee-gcc sources are supported")
    directory = OUT / version / "obj"
    directory.mkdir(parents=True, exist_ok=True)
    obj = directory / (source.replace("/", "_") + ".o")
    defines = [f"-DVERSION_{game.upper()}", *DEFINES[game, region]]
    if eegcc.is_eegcc(cc):
        failed = eegcc.run_batch([(cc, flags, source, str(obj), defines)])
        if failed:
            raise SystemExit(source + "\n" + "\n".join(failed.values()))
        obj.write_bytes(prepare_symbols(obj.read_bytes()))
        return obj
    flags = re.sub(r"-sdatathreshold\s+\S+", "", flags) + " -sdatathreshold 0"
    raw = obj.with_suffix(".raw.o")
    compilers = ROOT / "tools/compilers"
    result = build.run_mwcc(compilers, cc, compilers / cc / "mwccps2.exe", flags,
                            defines, raw, source,
                            dict(os.environ, MWCIncludes="."))
    if result.returncode:
        raise SystemExit(source + "\n" + result.stdout + result.stderr)
    mwo_sections.rename(raw, obj)
    mwo_sections.rename_to_symbols(obj)
    mwo_sections.number_rodata(obj)
    raw.unlink()
    return obj


def references(obj):
    """{section: the symbol and section names its relocations use}."""
    out = defaultdict(set)
    section = None
    for line in build.run([build.CROSS + "readelf", "-Wr", obj]).splitlines():
        if line.startswith("Relocation section "):
            section = line.split("'")[1].removeprefix(".rel")
        elif re.match(r"^[0-9a-fA-F]{8} ", line) and len(line.split()) >= 5:
            out[section].add(line.split()[4])
    return out


def link(version, module, source, obj, placed, symbols, gp=None):
    """Link the placed sections of one object at their addresses. Returns {section: bytes}."""
    directory = OUT / version / "link"
    directory.mkdir(parents=True, exist_ok=True)
    stem = module + "_" + source.replace("/", "_")
    rel = obj.relative_to(ROOT)
    lines = ["SECTIONS {"]
    outputs = {}
    for i, (section, address) in enumerate(sorted(placed.items(), key=lambda kv: kv[1])):
        outputs[section] = f".p{i}"
        lines.append(f"  .p{i} {address:#x} : SUBALIGN(1) {{ {rel}({section}) }}")
    lines.append(f"  .junk {JUNK:#x} : {{ *(*) }}")
    lines.append("}")
    if gp is not None:
        lines.append(f"_gp = {gp:#x};")
    lines.extend(f"PROVIDE({name} = {address:#x});" for name, address in sorted(symbols.items())
                 if re.fullmatch(r"[A-Za-z_$][\w$]*", name))
    script = directory / (stem + ".ld")
    linked = directory / (stem + ".elf")
    script.write_text("\n".join(lines) + "\n")
    result = subprocess.run([build.CROSS + "ld", "-EL", "--unresolved-symbols=ignore-all", "--no-check-sections",
                             "-T", str(script), "-o", str(linked)],
                            cwd=ROOT, capture_output=True, text=True)
    if result.returncode:
        raise ValueError(f"{source}: the link failed\n{result.stderr[-2000:]}")
    return {section: mwo_sections.section_bytes(linked, out) for section, out in outputs.items()}


def verify(version):
    """Compile, link and compare. Returns (the result document, [(name, why not)])."""
    spec = VERSIONS[version]
    region = spec["region"].lower()
    rows = listed(version)
    retail = loaded_sections(version)
    objects = json.loads((ROOT / "build/regions" / version / "objects.json").read_text())
    gameplay = json.loads((ROOT / "build" / region / version / "matches.json").read_text())["matches"]
    confirmed_path = ROOT / "build/regions" / version / "confirmed.json"
    confirmed = json.loads(confirmed_path.read_text()) if confirmed_path.exists() else {}
    names = verified_names(version, objects, gameplay, confirmed)
    free = free_functions(retail, objects, gameplay)

    labels = {}
    for row in rows:
        if not row["name"].startswith("."):
            if labels.setdefault(row["name"], row["address"]) != row["address"]:
                raise ValueError(f"{version}: {row['name']} has two addresses")
    for module, group in names.items():
        for name, address in group.items():
            if name in labels and labels[name] != address:
                raise ValueError(f"{version}: {name} is listed at {labels[name]:#x}, but the verified {module} link "
                                 f"has it at {address:#x}")

    by_object = defaultdict(list)
    for row in rows:
        if row["source"]:
            by_object[row["module"], row["source"]].append(row)

    functions, tables, failed, sources = [], [], [], {}
    for (module, source), members in sorted(by_object.items()):
        base, text, data = retail[module]
        image = text + data
        sources[source] = source_digest(source)
        obj = compile_source(version, source)
        sizes = dict(mwo_sections.sections(obj))
        refs = references(obj)
        symbols = {}
        for other in [m for m in names if m not in (module, *RESIDENT)] + [m for m in reversed(RESIDENT) if m != module]:
            symbols.update(names[other])
        symbols.update(names.get(module, {}))
        symbols.update(labels)
        placed, wanted = {}, []
        for row in members:
            section = row["name"] if row["name"].startswith(".") else ".text." + row["name"]
            if not sizes.get(section):
                failed.append((row["name"], f"{source} has no section {section}"))
                continue
            placed[section] = row["address"]
            wanted.append((row, section))
        if not placed:
            continue
        gp = global_pointer(version) if eegcc.is_eegcc(build.compiler_for(ROOT / source, spec["game"])[0]) else None
        linked = link(version, module, source, obj, placed, symbols, gp)
        good = {}
        for row, section in wanted:
            code, address = linked[section], row["address"]
            if not (base <= address and address + len(code) <= base + len(image)):
                good[section] = "outside the program"
            elif image[address - base:address - base + len(code)] != code:
                differ = next(i for i, pair in enumerate(zip(code, image[address - base:])) if pair[0] != pair[1])
                good[section] = f"differs from the disc at {address + differ & ~3:#x}"
            else:
                good[section] = ""
            BUILT[version, row["name"]] = (address, code, image[address - base:address - base + len(code)])
        for row, section in wanted:
            why = good[section]
            if section.startswith(".text."):
                size = free[module].get(row["address"]) if module in free else None
                code = linked[section]
                # A data section the object has but the list does not place links far away, so the code that loads
                # from it cannot match: no need to look for those here.
                needs = [s for s in refs.get(section, ()) if s in placed and s != section]
                if size is None and names.get(module, {}).get(row["name"]) == row["address"]:
                    # A verified link already has this function here under this name, and counts it. The regional
                    # source may hold it too, so that its file is whole and compiles as the original did; the copy
                    # must still give the disc's bytes, and it earns nothing.
                    if why:
                        failed.append((row["name"], why))
                    continue
                if size is None:
                    why = why or "its address is not the start of a function without a match"
                elif len(code) > size or any(text[row["address"] - base + len(code):row["address"] - base + size]):
                    why = why or "it does not end where the disc's function ends"
                why = why or next((f"its section {s} {good[s]}" for s in needs if s.startswith(".") and good.get(s)), "")
                if why:
                    failed.append((row["name"], why))
                else:
                    functions.append(dict(module=module, address=row["address"], size=size, name=row["name"],
                                          source=source))
            elif why:
                failed.append((row["name"] + " of " + source, why))
            else:
                tables.append(dict(module=module, address=row["address"], size=len(linked[section]), name=row["name"],
                                   source=source))
    order = list(spec["sizes"])
    functions.sort(key=lambda r: (order.index(r["module"]), r["address"]))
    tables.sort(key=lambda r: (order.index(r["module"]), r["address"]))
    doc = dict(version=version, inputs=bytematch.input_digest(), tools=tools(), list=list_digest(version),
               sources=dict(sorted(sources.items())), retail=spec["files"], functions=functions, tables=tables)
    return doc, failed


def empty(version, inputs=None):
    return dict(version=version, inputs=inputs or bytematch.input_digest(), tools=tools(), list=list_digest(version),
                sources={},
                retail=VERSIONS[version]["files"], functions=[], tables=[])


def validated(version, doc, inputs):
    """Check a staged result against the build's inputs, the tool, the list and the sources.
    Returns {module: [function rows]}."""
    spec = VERSIONS[version]
    if (not isinstance(doc, dict) or set(doc) != set(empty(version, inputs)) or doc["version"] != version
            or doc["inputs"] != inputs
            or doc["tools"] != tools() or doc["list"] != list_digest(version) or doc["retail"] != spec["files"]
            or not isinstance(doc["sources"], dict) or not isinstance(doc["functions"], list)
            or not isinstance(doc["tables"], list)):
        raise ValueError(f"{version}: stale regional-only functions, run tools/region_only.py and stage them")
    for source, value in doc["sources"].items():
        path = ROOT / source
        if not source.startswith(SOURCES) or not path.is_file() or source_digest(source) != value:
            raise ValueError(f"{version}: {source} changed, run tools/region_only.py and stage again")
    wanted = {(r["module"], r["address"], r["name"], r["source"]) for r in listed(version) if r["source"]}
    out, seen = defaultdict(list), set()
    for row in doc["functions"]:
        if (not isinstance(row, dict) or tuple(row) != RESULT or row["source"] not in doc["sources"]
                or (row["module"], row["address"], row["name"], row["source"]) not in wanted
                or type(row["size"]) is not int or row["size"] <= 0 or row["size"] % 4
                or (row["module"], row["address"]) in seen):
            raise ValueError(f"{version}: invalid regional-only function record")
        seen.add((row["module"], row["address"]))
        out[row["module"]].append(row)
    return out


def apply(rows, regional, module):
    """Give the regional-only functions of one program their names in its report rows. Each must be a row the lists
    already have, without a match and of the same size."""
    at = {r["address"]: r for r in rows}
    for f in regional:
        row = at.get(f["address"])
        if row is None or row["status"] != "original" or row["size"] != f["size"] or row["source"]:
            raise ValueError(f"{module}: the regional-only function {f['name']} is not an unmatched function of the disc")
        row.update(name=f["name"], source=f["source"], status="version")
    return rows


def show_difference(version, name, limit=24):
    """Print the instructions of a listed function that differ from the disc's: address, the disc's, the build's."""
    import rabbitizer
    address, code, disc = BUILT[version, name]
    shown = 0
    for i in range(0, len(code), 4):
        if code[i:i + 4] != disc[i:i + 4] and shown < limit:
            shown += 1
            words = [struct.unpack("<I", part.ljust(4, b"\0"))[0] for part in (disc[i:i + 4], code[i:i + 4])]
            there, here = (rabbitizer.Instruction(w, vram=address + i).disassemble() for w in words)
            print(f"      {address + i:x}: {' '.join(there.split()):42s} | {' '.join(here.split())}")


def main(versions, differences=False):
    for version in versions:
        directory = OUT / version
        directory.mkdir(parents=True, exist_ok=True)
        if listed(version):
            doc, failed = verify(version)
        else:
            doc, failed = empty(version), []
        (directory / "regional.json").write_text(json.dumps(doc, separators=(",", ":")) + "\n")
        for name, why in failed:
            print(f"  {version}: {name}: {why}")
            if differences and (version, name) in BUILT:
                show_difference(version, name)
        print(f"{version}: {len(doc['functions'])} regional-only functions verified, {len(failed)} listed entries "
              f"not verified, {sum(t['size'] for t in doc['tables']):,} data bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("versions", nargs="*", metavar="VERSION", help="retail IDs (default all US and PAL builds)")
    parser.add_argument("--diff", action="store_true", help="show how each unverified function differs from the disc")
    args = parser.parse_args()
    chosen = args.versions or REGIONS
    if any(v not in REGIONS for v in chosen):
        parser.error("expected one of " + ", ".join(REGIONS))
    main(chosen, args.diff)
