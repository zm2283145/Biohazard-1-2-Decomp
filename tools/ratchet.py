#!/usr/bin/env python3
"""Refuse a change that makes the code harder to read.

    python3 -I tools/ratchet.py                      # one line when all is well, else the lines that made it worse
    python3 -I tools/ratchet.py --update             # after a clean-up or a move: keep the better numbers
    python3 -I tools/ratchet.py --add func_005C9A80  # after finishing a new function: allow its unnamed fields and data

config/ratchet.tsv holds how much of each problem (tools/problems.py) each folder may have. It is a ratchet: --update only
lowers the numbers. Code that moves takes its share along, so moving files does not count as damage; to see what moved, the
tool compares with the commit that last changed the numbers. Library code is left out. It needs no disc.
docs/CHECKS.md says what to do when it refuses something.
"""
import argparse
import collections
import io
import re
import subprocess
import sys
import tarfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import csource  # noqa: E402
import folders  # noqa: E402
import problems  # noqa: E402
from problems import PROBLEMS  # noqa: E402

ROOT = csource.ROOT
NUMBERS = ROOT / "config" / "ratchet.tsv"
SHOWN = 40                                                   # lines listed for one problem
# a newly finished function may bring these: nobody knows the names yet
WITH_NEW_CODE = ("fields", "addresses")


def counted(found):
    return collections.Counter((f.folder, f.problem) for f in found)


def read_numbers():
    head, *rows = [line.split("\t") for line in NUMBERS.read_text().splitlines() if not line.startswith("#")]
    if head != ["folder", *PROBLEMS]:
        sys.exit(f"{NUMBERS.relative_to(ROOT)}: its columns are not the problems in tools/problems.py")
    return collections.Counter({(row[0], p): int(n) for row in rows for p, n in zip(PROBLEMS, row[1:], strict=True) if int(n)})


def write_numbers(allowed):
    folders = sorted({folder for (folder, _), n in allowed.items() if n})
    NUMBERS.write_text("# How much of each problem a folder may have. tools/ratchet.py writes this; do not raise a number "
                       "by hand.\n" +
                       "\t".join(["folder", *PROBLEMS]) + "\n" +
                       "".join("\t".join([f, *(str(allowed[f, p]) for p in PROBLEMS)]) + "\n" for f in folders))


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, check=True).stdout


def before():
    """(commit, {path: text}) of the project when the numbers last changed."""
    commit = git("log", "-1", "--format=%H", "--", str(NUMBERS.relative_to(ROOT))).decode().strip()
    if not commit:
        commit = git("rev-parse", "HEAD").decode().strip()   # the numbers are new and not committed yet
    elif git("rev-parse", "--is-shallow-repository").strip() == b"true":
        sys.exit("ratchet: this copy has no history, so it cannot tell what moved: git fetch --unshallow "
                 "(on GitHub: fetch-depth: 0)")
    had = [f for f in git("ls-tree", "--name-only", commit).decode().split() if f in csource.FOLDERS]
    with tarfile.open(fileobj=io.BytesIO(git("archive", commit, *had))) as tar:
        return commit, {m.name: tar.extractfile(m).read().decode(errors="replace")
                        for m in tar if m.isfile() and m.name.endswith((".c", ".h"))}


ADDRESS_NAMES = ("func_{:08X}", "f2_func_{:08X}")          # what code calls a function no list names
WORD = re.compile(r"\w+")
ENTRY = re.compile(r"^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", re.M)


def renames(commit):
    """What the functions renamed since commit are called now, from the symbol lists. Two answers:
    {old name: new name} where a list had a name at that address and has another now; and
    {the address name, func_005C0080 or f2_func_005C0080: {the other game, f1 or f2: new name}} where no list had one,
    so the code knew the function only by its address."""
    lists = [p for p in git("ls-tree", "-r", "--name-only", commit, "config").decode().split()
             if p.endswith("symbol_addrs.txt")]
    listed, unlisted = {}, collections.defaultdict(dict)
    for path in lists:
        if not (ROOT / path).exists():
            continue
        was = {int(a, 16): n for n, a in ENTRY.findall(git("show", f"{commit}:{path}").decode(errors="replace"))}
        others = [game for elf, game in folders.ONLY.items() if elf != path.split("/")[1]]
        for name, address in ENTRY.findall((ROOT / path).read_text(errors="replace")):
            old = was.get(int(address, 16))
            if old and old != name:
                listed[old] = name
            elif not old:
                for form in ADDRESS_NAMES:
                    claims = unlisted[form.format(int(address, 16))]
                    other = others[0]
                    claims[other] = name if claims.get(other, name) == name else None   # two names: take neither
    return listed, unlisted


def under_new_names(old, now, listed, unlisted):
    """The old findings under the names their code has now, so that renamed code is known again when it moves. An address
    name is only read as a function's new name if that finding is gone: another function at that address may remain."""
    still = {(f.problem, identity(f), f.folder) for f in now}
    out = []
    for f in old:
        names = dict(listed)
        if (f.problem, identity(f), f.folder) not in still:
            for word in set(WORD.findall(f"{f.key} {f.text}")) & unlisted.keys():
                for other, name in unlisted[word].items():
                    if name and folders.owner(f.path) != other:
                        names[word] = name
        out.append(f._replace(key=names.get(f.key, f.key), text=WORD.sub(lambda m: names.get(m[0], m[0]), f.text)))
    return out


def identity(f):
    """What a problem is known by when code moves: its function, or for a problem of a whole file or of lines outside
    any function, the line's text, since splitting or joining files changes their names but not their lines."""
    return f.text if f.key == f.path.rsplit("/", 1)[-1] else f.key


def follow_moves(allowed, now, old):
    """Give a folder the numbers of the code that moved into it, and take them from the folder it left."""
    keyed_now = collections.Counter((f.problem, identity(f), f.folder) for f in now)
    keyed_old = collections.Counter((f.problem, identity(f), f.folder) for f in old)
    left, came = collections.defaultdict(list), []
    for problem, key, folder in keyed_now.keys() | keyed_old.keys():
        more = keyed_now[problem, key, folder] - keyed_old[problem, key, folder]
        if more > 0:
            came.append((problem, key, folder, more))
        elif more < 0:
            left[problem, key].append([folder, -more])
    moved = allowed.copy()
    for problem, key, folder, more in sorted(came):
        for source in left[problem, key]:
            n = min(more, source[1], moved[source[0], problem])
            moved[source[0], problem] -= n
            moved[folder, problem] += n
            source[1] -= n
            more -= n
    return moved


def new_lines(now, old, folder, problem):
    """The places in a folder that were not there before, as near as the text can tell."""
    had = collections.Counter((identity(f), f.text) for f in old if f.problem == problem)
    had.subtract((identity(f), f.text) for f in now if f.problem == problem and f.folder != folder)
    out = []
    for f in now:
        if (f.folder, f.problem) == (folder, problem):
            if had[identity(f), f.text] > 0:
                had[identity(f), f.text] -= 1
            else:
                out.append(f)
    return out


def worse(now, allowed):
    """(allowed numbers with moves followed, [what to say about each folder that got worse])"""
    count = counted(now)
    if all(n <= allowed[k] for k, n in count.items()):
        return allowed, []
    commit, files = before()
    old = under_new_names(problems.find(files), now, *renames(commit))
    allowed = follow_moves(allowed, now, old)
    said = []
    for (folder, problem), n in sorted(count.items()):
        if n <= allowed[folder, problem]:
            continue
        _, what, instead = PROBLEMS[problem]
        said.append(f"{folder}: {what}: {n}, and {allowed[folder, problem]} allowed. Instead: {instead}.")
        found = new_lines(now, old, folder, problem)
        said += [f"  {f.path}:{f.line}: {f.text}" for f in found[:SHOWN]]
        if len(found) > SHOWN:
            said.append(f"  and {len(found) - SHOWN} more")
        if not found:
            said.append(f"  no line is new since {commit[:9]}; was {NUMBERS.relative_to(ROOT)} changed by hand?")
    return allowed, said


def allow_new(names, now, allowed):
    """Raise the numbers by the unnamed fields and addresses that newly finished functions use."""
    files = csource.project_files()
    _, old = before()
    for name in names:
        is_defined = re.compile(rf"\b{re.escape(name)}\b")
        here, there = ([fn for p, t in side.items() if p.endswith(".c") and not csource.is_library(p) and is_defined.search(t)
                        for fn in csource.parse(p, t).functions if fn.name == name] for side in (files, old))
        if not here:
            sys.exit(f"ratchet: no C file of the games' own code defines {name}")
        if there:
            sys.exit(f"ratchet: {name} is not new: it was already in {there[0].file.path}")
        for f in now:
            if f.key == name and f.problem in WITH_NEW_CODE:
                allowed[f.folder, f.problem] += 1
    return allowed


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    what = ap.add_mutually_exclusive_group()
    what.add_argument("--update", action="store_true")
    what.add_argument("--add", nargs="+", metavar="FUNCTION")
    args = ap.parse_args()
    now = problems.find(csource.project_files())
    if not NUMBERS.exists():
        if not args.update or git("log", "-1", "--format=%H", "--", str(NUMBERS.relative_to(ROOT))):
            sys.exit(f"ratchet: {NUMBERS.relative_to(ROOT)} is missing: git checkout {NUMBERS.relative_to(ROOT)}")
        write_numbers(counted(now))
        print(f"ratchet: wrote the first {NUMBERS.relative_to(ROOT)}")
        return
    allowed = read_numbers()
    if args.add:
        allowed = allow_new(args.add, now, allowed)
    followed, said = worse(now, allowed)
    if said:
        print("\n".join(said))
        sys.exit("ratchet: this makes the code harder to read (docs/CHECKS.md says what to do)")
    count = counted(now)
    kept = collections.Counter({k: min(n, count[k]) for k, n in followed.items()})
    if args.update or args.add:
        write_numbers(kept)
        print(f"ratchet: {sum(allowed.values()):,} problems allowed before, {sum(kept.values()):,} now")
    elif +kept != +allowed:
        print("ratchet: fine, and better or moved: keep it with tools/ratchet.py --update")
    else:
        print("ratchet: fine")


if __name__ == "__main__":
    main()
