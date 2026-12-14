#!/usr/bin/env python3
"""Publish module sizes for retail versions that do not have their own link yet."""
import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from bytematch import OUT, validate
from outbreak_regions import VERSIONS, sections
from outbreak_report import MODULES, report, units_for


def baseline(spec):
    """Use the measured sizes only. No source, symbol or match is inferred from another disc."""
    sizes = spec["sizes"]
    if "main" not in sizes or len(sizes) != len(spec["files"]):
        raise ValueError("incomplete module inventory")
    units = []
    for name, pair in sizes.items():
        if (name not in MODULES or len(pair) != 2
                or any(type(n) is not int or n <= 0 or n % 4 for n in pair)):
            raise ValueError(f"invalid section sizes for {name}")
        units.extend(units_for(name, [], *pair))
    doc = report(units)
    validate(doc)
    return doc


def generate(verify):
    for version, spec in VERSIONS.items():
        if spec["region"] == "JP":
            continue
        if not re.fullmatch(r"SL(?:US|ES)_\d{3}\.\d{2}(?:_v\d\.\d{2})?", version):
            raise ValueError(f"invalid retail version {version}")
        if verify:
            sizes = {name: [len(text), data] for name, (_, text, data) in sections(version).items()}
            if sizes != spec["sizes"]:
                raise ValueError(f"{version}: section sizes differ from the disc")
        doc = baseline(spec)
        dest = OUT / (version + "_report") / "report.json"
        dest.parent.mkdir(exist_ok=True, parents=True)
        dest.write_bytes((json.dumps(doc, separators=(",", ":")) + "\n").encode())
        m = doc["measures"]
        print(f"{version}: {m['total_code']} code bytes, {m['total_data']} data bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true", help="check all regional files in orig/ first")
    generate(parser.parse_args().verify)
