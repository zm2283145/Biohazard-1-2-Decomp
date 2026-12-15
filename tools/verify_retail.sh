#!/usr/bin/env bash
# Verify a private local copy on a Linux filesystem, including when launched from WSL.
set -euo pipefail
if (( $# > 1 )) || [[ ${1:-} != "" && $1 != "--us" ]]; then
    echo "Usage: bash tools/verify_retail.sh [--us]" >&2
    exit 2
fi
src=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d "${TMPDIR:-/tmp}/outbreak.XXXXXXXX")
echo "Linux build directory: $work"
mkdir -p "$src/build"
exec > >(tee "$src/build/verify-retail.log") 2>&1
cd "$work"
python3 -c 'import sys; assert sys.version_info >= (3, 12), "Python 3.12+ required"'
for tool in as ld objcopy; do
    command -v "${CROSS:-mips-linux-gnu-}$tool" || { echo "Install binutils-mips-linux-gnu"; exit 1; }
done
test -e /lib/ld-linux.so.2 || { echo "Install the i386 runtime for ee-gcc (libc6-i386 on Ubuntu)"; exit 1; }
cp -r "$src"/{src,include,config,configure.py,requirements.txt} .
mkdir orig
cp -r "$src"/orig/{SLPM_654.28,SLPM_656.92} orig/
mkdir tools
cp "$src"/tools/*.{py,json} tools/
if [ -d "$src/tools/compilers" ]; then cp -r "$src/tools/compilers" tools/; fi
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -q -r requirements.txt
python configure.py f1 f2 --compilers
python -I tools/bytematch.py build
echo "Verified both Japanese games. Comparing all output files again."
python - <<'PY'
import json
from pathlib import Path
for v in json.loads(Path("config/versions.json").read_text()).values():
    elf = v["elf"]
    for name, path in {"main": elf, **v["overlays"]}.items():
        a = Path("orig", elf, path).read_bytes()
        b = Path("build", elf, name, Path(path).name).read_bytes()
        if a != b:
            raise SystemExit(f"{elf}/{name} differs")
        print(f"{elf}/{name} identical ({len(a)} bytes)")
PY
python -I tools/bytematch.py verify
cp -r build/bytematch "$src/build/"
if [[ ${1:-} == "--us" ]]; then
    versions=(SLUS_207.65_v1.01 SLUS_207.65_v2.00 SLUS_209.84)
    for version in "${versions[@]}"; do
        cp -r "$src/orig/$version" orig/
    done
    python -I tools/bytematch.py stage
    python -I tools/us_gameplay.py
    python -I tools/region_progress.py --stage-us
    for version in "${versions[@]}"; do
        mkdir -p "$src/build/us/$version"
        cp "build/us/$version/matches.json" "$src/build/us/$version/"
    done
fi
echo "Done. The temporary Linux build is at $work."
