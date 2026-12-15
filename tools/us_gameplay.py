#!/usr/bin/env python3
"""Compile existing gameplay C for the three US discs and link it into each loaded GAME.BIN.

Run python -I tools/us_gameplay.py with the compilers installed and JP progress staged.
Only a verified linker section earns credit. Gaps and data still come from the disc.
"""
import argparse
import hashlib
import json
import os
import re
import struct
import sys
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build
import bytematch
import mwo_sections
from outbreak_regions import VERSIONS, unpack
from region_progress import game_starts, inventory

OUT = ROOT / "build/us"
US = [name for name, spec in VERSIONS.items() if spec["region"] == "US"]
# Limit transfers to the gameplay work already reviewed in Japanese. Some actor
# batches also contain UI or network code, so leave mixed batches out.
GAMEPLAY = re.compile(
    r"enemy\w+|room\w+|items|doors|aots|npcs|script(?:ops|matrix)?|b_grid_objects\w*|"
    r"b_actor(?:_holds|_states|_substates|_state_selectors|_route_states|_waits|_wait_timers|s2?)|"
    r"b_glued_\w+|b_phase_\w+|b_run6_(?:chase\w*|actor_ticks|motion_\w+|turn_routes|idle|recovery|"
    r"patrols|hidden_dispatch|variant_hold|reactions|home|routes)|b_run8_batch1|b_run9_(?:glued|small[234])|"
    r"b_run10_batch[345]|b_run11_batch[245678]|b_run12_batch2|b_run13_(?:shared|batch[1-4])|"
    r"b_run14_(?:actors|switches)|b_run15_actors|f_easy4|f3_enemy_ai|(?:c_\w+_)?enemyupd"
)


@dataclass
class Function:
    name: str
    source: str
    obj: Path
    code: bytes
    relocations: list
    table: bytes
    local: set


def compile_gameplay(game, manifest):
    elf = build.VERSIONS[game]["elf"]
    path = ROOT / "config/progress" / (elf + ".csv")
    if bytematch.sha256(path) != manifest[elf]["audit"]:
        raise ValueError(f"{elf}: JP progress digest changed")
    rows = bytematch.staged_rows(path, game)["game"]
    files = defaultdict(set)
    for row in rows:
        if (row["status"] in ("shared", "version") and row["draft"] == "False"
                and not re.search(r"(?:^|_)(?:session|menu|online|net|ui|keyboard|mouse)(?:_|$)", row["name"], re.I)
                and GAMEPLAY.fullmatch(Path(row["source"]).stem)):
            files[row["source"]].add(row["name"])

    compilers = ROOT / "tools/compilers"
    output = OUT / game
    output.mkdir(parents=True, exist_ok=True)
    for source, names in sorted(files.items()):
        cc, flags = build.compiler_for(ROOT / source, game)
        # The US overlays use absolute loads for small globals that the JP
        # compiler addresses through GP, including the enemy route motion IDs.
        if "-sdatathreshold" not in flags:
            flags += " -sdatathreshold 0"
        exe = compilers / cc / "mwccps2.exe"
        obj = output / (source.replace("/", "_") + ".o")
        raw = obj.with_suffix(".raw.o")
        result = build.run_mwcc(compilers, cc, exe, flags, [f"-DVERSION_{game.upper()}"],
                                raw, source, dict(os.environ, MWCIncludes="."))
        if result.returncode:
            raise SystemExit(source + "\n" + result.stdout + result.stderr)
        mwo_sections.rename(raw, obj)
        mwo_sections.rename_to_symbols(obj)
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
            data = mwo_sections.section_bytes(obj, table) if table in sections else b""
            yield Function(name, source, obj, code, rels[text], data, local)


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
    """Read ordinary MW call targets and paired address relocations from a possible placement.
    Every other bit must agree with the compiler output, including immediate constants.
    """
    def word(data, off):
        return struct.unpack_from("<I", data, off)[0]

    def address(data, hi, lo):
        return ((word(data, hi) & 0xffff) << 16) + struct.unpack_from("<h", data, lo)[0]

    obj = function.code
    ignore = bytearray(len(obj))
    symbols = {}
    rels = iter(function.relocations)
    for offset, kind, symbol in rels:
        if kind == "R_MIPS_26":
            target = ((word(block, offset) & 0x3ffffff) - (word(obj, offset) & 0x3ffffff)) * 4
            struct.pack_into("<I", ignore, offset, 0x3ffffff)
        elif kind == "R_MIPS_HI16":
            low, other, name = next(rels, (0, None, None))
            if other != "R_MIPS_LO16" or symbol != name:
                return None
            target = address(block, offset, low) - address(obj, offset, low)
            for i in (offset, low):
                struct.pack_into("<H", ignore, i, 0xffff)
        else:
            return None
        if not 0x100000 <= target < 0x2000000 or symbols.setdefault(symbol, target) != target:
            return None
    if all(((a ^ b) & ~mask) == 0 for a, b, mask in zip(block, obj, ignore)):
        return symbols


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
            if address in pointers:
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


def corroborate(placements):
    """Each external address must have another witness, either a body or a distinct caller."""
    uses = defaultdict(lambda: defaultdict(set))
    for start, f, symbols in placements:
        uses[f.name][start].add(start)
        for name, address in symbols.items():
            if not name.startswith("@"):
                uses[name][address].add(start)
    confirmed = {name: a for name, seen in uses.items() for a, sources in seen.items()
                 if len(seen) == 1 and len(sources) >= 2}
    for start, f, symbols in placements:
        tables = [address for name, address in symbols.items() if name.startswith("@")]
        if len(tables) != (1 if f.table else 0):
            continue
        external = {name: a for name, a in symbols.items() if not name.startswith("@")}
        if all(confirmed.get(name) == a for name, a in external.items()):
            yield start, f, external, tables[0] if tables else None


def link(directory, overlay, load, size, selected):
    """Link only the selected sections. Fill every other range with uncredited original bytes."""
    retail = directory / "retail.bin"
    retail.write_bytes(overlay)
    sections = []
    externs = {}
    for start, f, symbols, table in selected:
        sections.append((start, f.obj, ".text." + f.name, len(f.code)))
        externs.update(symbols)
        if table is not None:
            if not load + 64 + size <= table < load + len(overlay):
                raise ValueError(f"{f.name}: table outside initialized data")
            sections.append((table, f.obj, ".rodata." + f.name, len(f.table)))
    for start, f, _, _ in selected:
        if externs.pop(f.name, start) != start:
            raise ValueError(f"{f.name}: inconsistent target")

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


def verify(version, functions, inputs):
    spec = VERSIONS[version]
    directory = OUT / version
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
    placements = list(locate(functions, overlay, base, size))
    selected = list(corroborate(placements))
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
    doc = dict(version=version, module="game", address=base, inputs=inputs,
               text_sha256=hashlib.sha256(overlay[64:64 + size]).hexdigest(),
               overlay_sha256=hashlib.sha256(overlay).hexdigest(), matches=matches)
    inventory(base, overlay[64:64 + size], matches)
    report.write_text(json.dumps(doc, indent=2) + "\n")
    print(f"{version}: OK {len(matches)} functions, {sum(m['size'] for m in matches):,} code bytes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("versions", nargs="*", help="US versions from config/bytematch.json (default all)")
    args = parser.parse_args()
    versions = args.versions or US
    if not set(versions) <= set(US):
        parser.error("expected a US version from config/bytematch.json")
    inputs = bytematch.input_digest()
    manifest = json.loads((ROOT / "config/progress/manifest.json").read_text())
    if manifest["inputs"] != inputs:
        raise ValueError("stale JP progress, stage the Japanese builds first")
    for game in sorted({VERSIONS[v]["game"] for v in versions}):
        functions = list(compile_gameplay(game, manifest))
        for version in versions:
            if VERSIONS[version]["game"] == game:
                verify(version, functions, inputs)


if __name__ == "__main__":
    main()
