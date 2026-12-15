"""Build objdiff v2 units from a verified Outbreak link. Never serialize retail bytes."""
import re
from collections import defaultdict
from pathlib import Path

MODULES = {
    "main": "Main executable", "game": "Gameplay overlay", "submain": "Engine helpers",
    "single": "Offline mode", "demo": "Title and demo", "netwk": "Network lobby",
    "english": "English", "france": "French", "german": "German", "italia": "Italian", "spain": "Spanish",
    "netaq": "Session services", "nethttp": "HTTPS", "netdnas": "DNAS", "insdnas": "DNAS installer",
}
KINDS = {"game": "Game code", "sdk": "Sony SDK", "middleware": "Middleware",
         "runtime": "C and compiler runtime", "unknown": "Unclassified", "data": "Initialized data"}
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
CRI = re.compile(r"^(?:cri|adx|ahx|aix|adxt|sofdec|sfd|sfm|mwsf|mps|mpv|sjuni|sjrng|stmci|htci|sfxcnv)", re.I)
SDK = re.compile(r"^(?:sce[A-Z_]|_?Sif[A-Z]|i?SetAlarm|ResetEE|Gs_|_?FlushCache|i?EnableIntc|i?DisableIntc)")
CREDIT = {"shared", "version", "library"}
CATEGORIES = {**KINDS, **{k: v[0] for k, v in SUBSYSTEMS.items()},
              **{"module_" + k: v for k, v in MODULES.items()},
              "cri": "CRI ADX and Sofdec", "https": "HTTPS and crypto", "dnas": "Sony DNAS",
              "reuse": "Library code reused by another overlay", "hand": "Handwritten assembly",
              "shared": "Shared source", "overlays": "All overlays"}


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
    if "/lib/" in lower:
        return "unknown", ""
    for key in dict.fromkeys(("resources", "graphics", *SUBSYSTEMS)):
        pattern = SUBSYSTEMS[key][1]
        if re.match(pattern, stem, re.I) or (not path and re.match(pattern, name, re.I)):
            return "game", key
    if path or module in ("game", "single", "demo", "submain", "netaq"):
        return "game", "network" if module in ("netwk", "netaq") else ""
    return "unknown", ""


def measures(code=0, matched=0, data=0, functions=0, matches=0, complete=False):
    # Assembly-backed data and NOLOAD constants never earn linked data credit.
    return dict(total_code=code, matched_code=matched, total_data=data, matched_data=0,
                total_functions=functions, matched_functions=matches, complete_units=int(complete),
                total_units=1, complete_code=code if complete else 0, complete_data=0)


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


def units_for(module, rows, text_size, data_size, *, incomplete=()):
    """Keep all of a source's functions together, including omitted functions with known definitions."""
    groups = defaultdict(list)
    partial = set(incomplete)
    remaining = text_size
    for row in rows:
        remaining -= row["size"]
        source = row["source"]
        kind, subsystem = classify(module, source, row["name"])
        key = source or "unresolved/" + (subsystem or kind)
        if row["status"] == "handwritten":
            if source.endswith(".c"):
                partial.add(source)
            key = "assembly/" + (source or "startup")
        groups[key].append(row)
    if remaining < 0:
        raise ValueError(f"{module}: function bytes exceed text")
    if remaining:
        groups["unassigned/text"] = []
    if data_size:
        groups["unassigned/data"] = []
    units = []
    for key, members in sorted(groups.items()):
        source = members[0]["source"] if members else ""
        tags = {"module_" + module}
        if module != "main":
            tags.add("overlays")
        if source.startswith("src/shared/"):
            tags.add("shared")
        if any(r["status"] == "library" for r in members):
            tags.add("reuse")
        if members and all(r["status"] == "handwritten" for r in members):
            tags.add("hand")
        # Classify whole translation units so partial files never get promoted by a category split.
        kinds = [classify(module, source, r["name"]) for r in members]
        if kinds:
            kind, subsystem = max(sorted(set(kinds)), key=kinds.count)
            tags.add(kind)
            if subsystem:
                tags.add(subsystem)
        else:
            tags.add("data" if key.endswith("/data") else "unknown")
        functions = []
        matched = matches = 0
        for row in members:
            ok = row["status"] in CREDIT
            matches += int(ok)
            matched += row["size"] if ok else 0
            address = str(row["address"])
            functions.append(dict(name=row["name"], size=str(row["size"]), address=address,
                                  fuzzy_match_percent=100.0 if ok else 0.0,
                                  metadata={"virtual_address": address}))
        code = remaining if key == "unassigned/text" else sum(r["size"] for r in members)
        data = data_size if key == "unassigned/data" else 0
        complete = bool(source and source not in partial and members and matches == len(members))
        metadata = dict(complete=complete, module_name=module, progress_categories=sorted(tags))
        if source:
            metadata["source_path"] = source
        else:
            metadata["auto_generated"] = True
        count = measures(code, matched, data, len(members), matches, complete)
        section = dict(name=".data" if data else ".text", size=str(data or code),
                       fuzzy_match_percent=100 * matched / code if code else 0.0, metadata={})
        units.append(dict(name=f"{module}/{key}", metadata=metadata, measures=summarize([count]),
                          sections=[section], functions=functions))
    return units
