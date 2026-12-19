#!/usr/bin/env python3
"""Run every check a change has to pass that needs no disc. The pre-commit hook and GitHub run this.

    python3 -I tools/checks.py

docs/CHECKS.md says what each one is for. tools/build.py is the other half: it needs your disc.
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# The labels over every function's comment (docs/CHECKS.md, "Labels"). Switch this on in the commit that runs
# tools/game_lines.py --mark and tools/name_lines.py --mark on the whole tree: before that they would all fail.
CHECK_LABELS = True
CHECKS = (("firewall.py",), ("ratchet.py",), ("names.py", "--check"), ("bugs.py", "--check"),
          *((("game_lines.py", "--check"), ("name_lines.py", "--check")) if CHECK_LABELS else ()))


def main():
    failed = [name for name, *args in CHECKS
              if subprocess.run([sys.executable, "-I", str(ROOT / "tools" / name), *args], cwd=ROOT).returncode]
    if failed:
        sys.exit(f"checks: refused by {', '.join(failed)}")


if __name__ == "__main__":
    main()
