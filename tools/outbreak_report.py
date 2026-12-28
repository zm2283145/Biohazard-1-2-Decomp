"""Build objdiff v2 units from a verified Outbreak link. Never serialize retail bytes."""
import re
from collections import defaultdict
from pathlib import Path

import csource
import folders

MODULES = {
    "main": "Main executable", "game": "Gameplay overlay", "submain": "Engine helpers",
    "single": "Offline mode", "demo": "Title and demo", "netwk": "Network lobby",
    "english": "English", "france": "French", "german": "German", "italia": "Italian", "spain": "Spanish",
    "netaq": "Session services", "nethttp": "HTTPS", "netdnas": "DNAS", "insdnas": "DNAS installer",
}
# Sony's online disc check is middleware, not game code, and most of it is library code nobody has listed. The
# programs are still built and compared byte for byte, but no report counts their code, functions or data.
UNTRACKED = frozenset({"netdnas", "insdnas"})
KINDS = {"game": "Game code", "sdk": "Sony SDK", "middleware": "Middleware",
         "runtime": "C and compiler runtime", "unknown": "Unclassified", "data": "Unassigned data"}
# Prefer the linked file. A symbol prefix is only a fallback for assembly with no source.
SUBSYSTEMS = {
    "actors": ("Characters and AI", r"^(?:b_actor|char|actor|player|enemy|em[0-9a-f]{2}|partner|npc)"),
    "resources": ("Resources and streaming", r"^(?:enemyload|charload|cdfile|rescache|asset|load_|texture|modelcache|texset)"),
    "rooms": ("Rooms and collision", r"^(?:room|doors|aots|collision|wall|zone|hitcheck)"),
    "script": ("Scripts and scenarios", r"^(?:script|scr_|netscript|scenario|b_script|event)"),
    "graphics": ("Rendering and animation", r"^(?:lights|anim|charmot|motion|render|draw|scene|model|gfx|flmat|mtx_|camera|projection)"),
    "audio": ("Sound and music", r"^(?:sebank|sdr|sound|audio|music|bgm|play_sound)"),
    "ui": ("Menus and UI", r"^(?:menu|ui_|hud|msg|message|inventory|b_inventory|a_menus|status_screen)"),
    "input": ("Input", r"^(?:ctrl|pad|keyboard|mouse|input)"),
    "network": ("Network services", r"^(?:net|aqcmd|cninet|cng|cnlbs|cnmsg|cpinet|online)"),
    "system": ("System and memory", r"^(?:boot|memory|task|blockmem|f_mc|mcact|card_task|kernel)"),
}
SUBJECTS = {
    "game/enemies": "actors", "game/player": "actors", "game/partner_ai": "actors",
    "game/other_characters": "actors", "game/rooms": "rooms", "game/doors": "rooms",
    "game/items": "items", "game/scripts": "script", "game/game_flow": "script",
    "game/effects": "graphics", "game/camera": "graphics", "game/sound": "audio",
    "engine/sound": "audio", "engine/drawing": "graphics", "engine/models_and_animation": "graphics",
    "engine/pictures_and_textures": "graphics", "engine/controllers_and_keyboard": "input",
    "engine/files_and_disc": "resources", "engine/memory": "system", "engine/starting_up": "system",
    "engine/memory_cards": "system",
}
CRI = re.compile(r"^(?:cri|adx|ahx|aix|adxt|sofdec|sfd|sfm|mwsf|mps|mpv|sjuni|sjrng|stmci|htci|sfxcnv)", re.I)
SDK = re.compile(r"^(?:sce[A-Z_]|_?Sif[A-Z]|i?SetAlarm|ResetEE|Gs_|_?FlushCache|i?EnableIntc|i?DisableIntc)")
CREDIT = {"shared", "version", "library"}
CATEGORIES = {**KINDS, **{k: v[0] for k, v in SUBSYSTEMS.items()},
              **{"module_" + k: v for k, v in MODULES.items()},
              "cri": "CRI ADX and Sofdec", "https": "HTTPS and crypto", "dnas": "Sony DNAS",
              "items": "Items", "reuse": "Library code reused by another overlay", "hand": "Handwritten assembly",
              "shared": "Shared source", "overlays": "All overlays", "alignment": "Alignment made by the linker",
              "cross_program": "Cross-program and main-pooled data", "unused_data": "Unused retail data"}


def classify(module, path, name):
    """Return ownership and an optional subsystem. Leave ambiguous symbols unclassified."""
    lower = path.lower()
    stem = Path(path).stem
    if module == "nethttp" or "/nethttp/" in lower or "/openbn/" in lower:
        return "middleware", "https"
    if module in ("netdnas", "insdnas"):
        return "sdk", "dnas"
    if any(x in lower for x in ("/newlib/", "/libc/", "/libgcc/", "/gcc/")):
        return "runtime", ""
    if any(x in lower for x in ("/sdk/", "/sony/", "/sce/", "/handwritten/")) or SDK.match(name):
        return "sdk", ""
    if "cri/" in lower or CRI.match(name) or CRI.match(stem):
        return "middleware", "cri"
    if lower.startswith(("libraries/access/", "libraries/rsa/", "libraries/open_source/")):
        return "middleware", ""
    if lower.startswith("libraries/") or "/lib/" in lower:
        return "unknown", ""
    if path.startswith("regional/"):         # code that only the US or PAL discs have (tools/region_only.py)
        return "game", "network" if "/online/" in path or module in ("netwk", "netaq") else ""
    if path.startswith("src/"):
        subject = folders.subject(path)
        if subject in SUBJECTS:
            return "game", SUBJECTS[subject]
        if subject.startswith("online/"):
            return "game", "network"
        if subject.startswith("menus/"):
            return "game", "ui"
    for key in dict.fromkeys(("resources", "graphics", *SUBSYSTEMS)):
        pattern = SUBSYSTEMS[key][1]
        if re.match(pattern, stem, re.I) or (not path and re.match(pattern, name, re.I)):
            return "game", key
    if path or module in ("game", "single", "demo", "submain", "netaq"):
        return "game", "network" if module in ("netwk", "netaq") else ""
    return "unknown", ""


def measures(code=0, matched=0, data=0, functions=0, matches=0, complete=False, linked_data=0):
    # Assembly-backed data and NOLOAD constants never earn linked data credit.
    return dict(total_code=code, matched_code=matched, total_data=data, matched_data=linked_data,
                total_functions=functions, matched_functions=matches, complete_units=int(complete),
                total_units=1, complete_code=code if complete else 0, complete_data=linked_data if complete else 0)


def summarize(items):
    sums = {k: sum(int(item.get(k, 0)) for item in items) for k in measures()}
    for key in ("matched_code", "matched_data", "matched_functions", "complete_code", "complete_data"):
        total = sums["total_" + key.split("_")[1]]
        sums[key + "_percent"] = 100 * sums[key] / total if total else 0.0
    sums["fuzzy_match_percent"] = sums["matched_code_percent"]
    for key in ("total_code", "matched_code", "total_data", "matched_data", "complete_code", "complete_data"):
        sums[key] = str(sums[key])  # uint64 in protobuf JSON
    return sums


def report(units):
    units = sorted(units, key=lambda unit: unit["name"])
    if len({unit["name"] for unit in units}) != len(units):
        raise ValueError("duplicate unit name")
    groups = defaultdict(list)
    for unit in units:
        for key in unit["metadata"]["progress_categories"]:
            groups[key].append(unit["measures"])
    categories = [dict(id=k, name=CATEGORIES[k], measures=summarize(groups[k])) for k in sorted(groups)]
    return dict(version=2, measures=summarize([u["measures"] for u in units]), categories=categories, units=units)


DATA_SECTIONS = (".rodata", ".data", ".sdata")
ALIGNMENT = "linker/alignment"       # the unit of the zeros the linker puts between C objects
CROSS_PROGRAM = "cross_program/"     # data owned or read across program boundaries (main-pooled or exported tables)
UNUSED_DATA = "unused_data/"         # retail data sections that no code or live table references anywhere on the disc


def linked_without_code(name):
    """Data that is fully linked although no same-module C function owns it: linker alignment, VU1 microcode built
    from its source, verified cross-program/main-pooled data, and verified unused retail data (docs/BYTEMATCH.md)."""
    return (name == ALIGNMENT
            or (name.startswith("src/") and name.endswith(".vu"))
            or name.startswith((CROSS_PROGRAM, UNUSED_DATA)))


def is_valid_source_file(source):
    return (isinstance(source, str) and ".." not in source
            and source.startswith(("src/", "libraries/")) and source.endswith((".c", ".vu"))
            and (folders.ROOT / source).is_file())


def is_data_only_source(module, source, code_sources):
    if not is_valid_source_file(source) or source in code_sources:
        return False
    p = folders.ROOT / source
    return (folders.program_of(source) == module
            and (source.endswith(".vu") or not csource.parse(source, p.read_text(errors='replace')).functions))


def section_sizes(module, rows, tables, data_ranges, *, complete_sources=None):
    """Map each C source or verified data bucket to its live {.rodata, .data, .sdata} byte counts."""
    code_sources = {r["source"] for r in rows if r["source"]}
    func_sources = {r["name"]: r["source"] for r in rows if r["status"] in CREDIT and r["source"]}
    matched_sources = set(func_sources.values())
    sizes = defaultdict(lambda: defaultdict(int))
    if not isinstance(tables, list):
        raise ValueError("expected a list of live data sections")
    end = data_ranges[0][0] if data_ranges else 0
    previous = None
    for number, table in enumerate(tables):
        if not isinstance(table, dict):
            raise ValueError("unexpected live data section metadata")
        keys = set(table)
        if keys == {"padding", "address", "size"}:
            # Only the zeros between two C objects, or after the last one, and only what the alignment explains.
            address, length, align = table["address"], table["size"], table["padding"]
            after = tables[number + 1].get("address") if number + 1 < len(tables) else None
            if (any(type(x) is not int for x in (address, length, align)) or align not in (4, 8, 16, 32, 64, 128)
                    or previous is None or "padding" in previous or address != end or length <= 0
                    or length != -address % align
                    or not (after == address + length or any(hi == address + length for _, hi in data_ranges))
                    or not any(lo <= address < address + length <= hi for lo, hi in data_ranges)):
                raise ValueError("invalid linker alignment")
            sizes[ALIGNMENT][".data"] += length
            end, previous = address + length, table
            continue
        if keys == {"name", "address", "size"}:
            name = table["name"]
            if not isinstance(name, str) or name not in func_sources:
                raise ValueError("invalid live rodata owner")
            unit_key, kind = func_sources[name], ".rodata"
        elif keys == {"source", "section", "address", "size"}:
            source, kind = table["source"], table["section"]
            if (not isinstance(source, str) or kind not in DATA_SECTIONS
                    or (source not in matched_sources and not is_data_only_source(module, source, code_sources))):
                raise ValueError("invalid live data section owner or kind")
            unit_key = source
        elif keys == {"source", "section", "address", "size", "cross_module"}:
            source, kind, cross_mod = table["source"], table["section"], table["cross_module"]
            if (module != "main" or not is_valid_source_file(source) or not source.endswith(".c")
                    or kind not in DATA_SECTIONS or not isinstance(cross_mod, str)
                    or cross_mod not in MODULES or cross_mod == "main" or cross_mod in UNTRACKED
                    or folders.program_of(source) != cross_mod
                    or complete_sources is None or (cross_mod, source) not in complete_sources):
                raise ValueError("invalid main-pooled cross-program data section")
            unit_key = CROSS_PROGRAM + source
        elif keys == {"source", "section", "address", "size", "cross_module", "reader"}:
            source, kind = table["source"], table["section"]
            cross_mod, reader = table["cross_module"], table["reader"]
            if (module in UNTRACKED or kind not in DATA_SECTIONS
                    or not is_data_only_source(module, source, code_sources) or not source.endswith(".c")
                    or not isinstance(cross_mod, str) or not isinstance(reader, str)
                    or cross_mod not in MODULES or cross_mod == module or (cross_mod in UNTRACKED and not reader.startswith("src/"))
                    or complete_sources is None or (cross_mod, reader) not in complete_sources):
                raise ValueError("invalid cross-program exported data section")
            unit_key = CROSS_PROGRAM + source
        elif keys == {"source", "section", "address", "size", "unused"}:
            source, kind = table["source"], table["section"]
            if (module in UNTRACKED or table["unused"] is not True or kind not in DATA_SECTIONS
                    or not is_data_only_source(module, source, code_sources) or not source.endswith(".c")):
                raise ValueError("invalid unused data section")
            unit_key = UNUSED_DATA + source
        else:
            raise ValueError("unexpected live data section metadata")
        address, length = table["address"], table["size"]
        if (type(address) is not int or type(length) is not int or address % (4 if length > 2 else length or 1) or length <= 0
                or address < end
                or not any(lo <= address < address + length <= hi for lo, hi in data_ranges)):
            raise ValueError("invalid or overlapping live data section")
        sizes[unit_key][kind] += length
        end, previous = address + length, table
    return sizes


def units_for(module, rows, text_size, data_size, *, incomplete=(), tables=None, data_start=None, data_ranges=None,
              complete_sources=None):
    """Keep all of a source's functions together, including omitted functions with known definitions."""
    if module not in MODULES:
        raise ValueError(f"unknown module: {module}")
    groups = defaultdict(list)
    partial = set(incomplete)
    if tables is not None:
        if data_ranges is None:
            if data_start is None:
                raise ValueError("live data sections need initialized data bounds")
            data_ranges = [(data_start, data_start + data_size)] if data_size else []
        if sum(hi - lo for lo, hi in data_ranges) != data_size:
            raise ValueError("data ranges disagree with total data size")
    linked = section_sizes(module, rows, tables, data_ranges, complete_sources=complete_sources) if tables is not None else {}
    remaining = text_size
    for row in rows:
        remaining -= row["size"]
        if row["status"] in ("handwritten", "padding"):
            continue
        source = row["source"]
        kind, subsystem = classify(module, source, row["name"])
        key = source or "unresolved/" + (subsystem or kind)
        groups[key].append(row)
    if remaining < 0:
        raise ValueError(f"{module}: function bytes exceed text")
    for data_src in linked:
        groups.setdefault(data_src, [])
    if not rows and module not in ("netdnas", "insdnas") and remaining:
        groups["unassigned/text"] = []
    unassigned = data_size - sum(sum(sec.values()) for sec in linked.values())
    if unassigned < 0:
        raise ValueError(f"{module}: linked data exceeds initialized data")
    if unassigned:
        groups["unassigned/data"] = []
    units = []
    for key, members in sorted(groups.items()):
        data_only = bool(not members and key in linked and linked[key])
        raw_source = (key[len(CROSS_PROGRAM):] if key.startswith(CROSS_PROGRAM)
                      else key[len(UNUSED_DATA):] if key.startswith(UNUSED_DATA) else key)
        source = "" if key == ALIGNMENT else raw_source if data_only else (members[0]["source"] if members else "")
        tags = {"module_" + module}
        if key.startswith(CROSS_PROGRAM):
            tags.add("cross_program")
        elif key.startswith(UNUSED_DATA):
            tags.add("unused_data")
        if module != "main":
            tags.add("overlays")
        if source and folders.owner(source) == folders.BOTH:
            tags.add("shared")
        if any(r["status"] == "library" for r in members):
            tags.add("reuse")
        if members and all(r["status"] == "handwritten" for r in members):
            tags.add("hand")
        # Classify whole translation units so partial files never get promoted by a category split.
        kinds = [("alignment", "")] if key == ALIGNMENT else [classify(module, source, "")] if data_only else [classify(module, source, r["name"]) for r in members]
        if kinds:
            kind, subsystem = max(sorted(set(kinds)), key=kinds.count)
            tags.add(kind)
            if subsystem:
                tags.add(subsystem)
        else:
            tags.add("data" if key.endswith("/data") else "unknown")
        functions = []
        matched = matches = 0
        for row in (r for r in members if r["status"] != "padding"):
            ok = row["status"] in CREDIT
            matches += int(ok)
            matched += row["size"] if ok else 0
            address = str(row["address"])
            functions.append(dict(name=row["name"], size=str(row["size"]), address=address,
                                  fuzzy_match_percent=100.0 if ok else 0.0,
                                  metadata={"virtual_address": address}))
        code = remaining if key == "unassigned/text" else sum(r["size"] for r in members)
        by_sec = linked.get(key, {})
        linked_data = sum(by_sec.values())
        data = unassigned if key == "unassigned/data" else linked_data
        complete = (bool(source and source not in partial and (module, source) not in partial
                         and members and matches == len(members))
                    or bool(not members and linked_data and linked_without_code(key)))
        metadata = dict(complete=complete, module_name=module, progress_categories=sorted(tags))
        if source:
            metadata["source_path"] = source
        else:
            metadata["auto_generated"] = True
        count = measures(code, matched, data, len(functions), matches, complete, linked_data)
        sections = []
        if not data_only:
            sections.append(dict(name=".text" if code else ".data", size=str(code or data),
                                 fuzzy_match_percent=100 * matched / code if code else 0.0, metadata={}))
        for sec_kind in DATA_SECTIONS:
            if by_sec.get(sec_kind):
                sections.append(dict(name=sec_kind, size=str(by_sec[sec_kind]), fuzzy_match_percent=100.0, metadata={}))
        units.append(dict(name=f"{module}/{key}", metadata=metadata, measures=summarize([count]),
                          sections=sections, functions=functions))
    return units
