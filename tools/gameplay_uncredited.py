"""Sort the gameplay functions that a US or PAL disc does not credit by reason.

Usage: python -I tools/gameplay_uncredited.py VERSION

Repeats what us_gameplay.verify does up to the corroboration of addresses, then says for each Japanese-verified
function left over why it earned nothing: its code differs, it fits in several places, a label it names is seen at
several addresses, or it is placed but names an address nothing else confirms (a lone reference). It ends with a
count of how often one use of a label, taken alone, names another address than the label's other uses.
Writes one line per function to /tmp/gameplay_uncredited_<VERSION>.txt. Compiled objects are cached in /tmp:
delete /tmp/gameplay_uncredited_*.pkl after a source change. It changes nothing in the build.
"""
import hashlib, json, struct, sys, collections, pickle
from pathlib import Path
from functools import partial
from collections import defaultdict
ROOT = Path.cwd()
sys.path.insert(0, str(ROOT / "tools"))
import us_gameplay as U
from outbreak_regions import VERSIONS, unpack, loaded_sections

version = sys.argv[1]
spec = VERSIONS[version]
manifest = json.loads((ROOT / "config/progress/manifest.json").read_text())

def cached(tag, make):
    p = Path("/tmp/gameplay_uncredited_%s.pkl" % tag)
    if p.exists():
        return pickle.loads(p.read_bytes())
    v = list(make()); p.write_bytes(pickle.dumps(v)); return v

game = spec["game"]
functions = cached(game, lambda: U.compile_gameplay(game, manifest))
overlay = unpack((ROOT / "orig" / version / "BIN/2.DAT").read_bytes())
load, size, data = struct.unpack_from("<III", overlay, 8)
base = load + 64
text = overlay[64:64 + size]
# The same choice of layouts as us_gameplay.main and verify make for each disc.
if version == "SLES_515.89":
    later = cached("f2", lambda: U.compile_gameplay("f2", manifest))
    actors = cached("f1_actors", lambda: U.compile_gameplay("f1", manifest, pal_actors=True))
    ev = cached("f1_ev", lambda: U.compile_gameplay("f1", manifest, pal_actors=True, pal_enemy_ver=True))
    variants = {"f2": later, "actors": actors, "enemy_ver": ev}
    functions = U.file1_pal(functions, later, actors, overlay, base, size, ev)
elif game == "f1":
    us = cached("f1_us", lambda: U.compile_gameplay("f1", manifest, us_layout=True))
    variants = {"us": us}
    newer = ()
    if version == "SLUS_207.65_v2.00":
        newer = cached("f1_us200", lambda: U.compile_gameplay("f1", manifest, us_layout=True, us_200=True))
        variants["us200"] = newer
    functions = U.file1_pal(functions, (), us, overlay, base, size, newer)
else:
    region = spec["region"]
    if version == "SLES_533.19":
        functions = U.file2_pal(functions, manifest)
    layout = cached("f2_" + region, lambda: U.compile_gameplay("f2", manifest, file2_region=region))
    variants = {region.lower(): layout}
    functions = U.file1_pal(functions, (), layout, overlay, base, size, same_game="f2")
unique, lone = set(), set()
placements = U.find_placements(functions, overlay, base, size, spec["game"], unique)
directory = Path("/tmp/gameplay_uncredited_dir_" + version); directory.mkdir(exist_ok=True)
placements = U.private_constants(placements, spec["game"], base + size, base + size + data, directory)
loaded = loaded_sections(version)
us_more = {m: loaded[m] for m in ("submain", "single") if m in loaded}
cpath = ROOT / "build/regions" / version / "confirmed.json"
resident = json.loads(cpath.read_text()) if cpath.exists() else None
literals = {sym: val for _, f, _ in placements for sym, val in f.literals}
evidence = partial(U.retail_evidence, spec["game"], overlay, load, size, us_main=loaded["main"], us_more=us_more,
                   resident=resident, literals=literals)
confirmed = {}
selected = list(U.corroborate(placements, evidence, confirmed, unique, lone))
while selected:
    included = {f.name for _, f, _, _ in selected}
    closed = [s for s in selected if (s[1].local & s[2].keys()) <= included]
    if len(closed) == len(selected): break
    selected = closed
sel = {f.name for _, f, _, _ in selected}
# the uses table, as corroborate builds it (without the retail pass: confirmed tells what was accepted)
uses = defaultdict(lambda: defaultdict(set))
for start, f, symbols in placements:
    uses[f.name][start].add(start)
    for name, address in symbols.items():
        if not U.own_rodata(f, name) or name.startswith(".rodata."):
            uses[name][address].add(start)
placed = {f.name: (start, f, symbols) for start, f, symbols in placements}

keys = U.shape(text)
pointers = {w for w, in struct.iter_unpack("<I", overlay[64 + size:])} | set(U.game_starts(base, text))
def everywhere(f):
    """(exact placements with consistent references, shape-only hits)"""
    n = len(f.code); k = U.shape(f.code); exact = []; loose = 0
    pos = keys.find(k)
    while pos >= 0:
        if pos % 4 == 0:
            loose += 1
            refs = U.references(f, text[pos:pos + n])
            if refs is not None: exact.append((base + pos, refs))
        pos = keys.find(k, pos + 4)
    return exact, loose

byname = defaultdict(dict)
for tag, fs in variants.items():
    for f in fs: byname[f.name][tag] = f
out = []; cats = collections.Counter()
for f in functions:
    if f.name in sel:
        continue
    detail = ""
    if f.name in placed:
        start, _, symbols = placed[f.name]
        ext = {n: a for n, a in symbols.items() if not U.own_rodata(f, n)}
        bad = {n: a for n, a in ext.items() if confirmed.get(n) != a}
        if not bad:
            if (f.local & symbols.keys()) - sel:
                cat = "placed: a file-private helper it calls is not credited"
                detail = ",".join(sorted((f.local & symbols.keys()) - sel))
            else:
                cat = "placed: its own table or constants not settled"
        else:
            conflict = {n for n in bad if len(uses[n]) > 1}
            if conflict:
                cat = "placed: a label it names is put at several addresses"
                detail = " ".join("%s@%s" % (n, "/".join("%X(%d)" % (a, len(s)) for a, s in sorted(uses[n].items()))) for n in sorted(conflict))
            else:
                cat = "placed: lone reference, and its code fits several places"
                detail = " ".join("%s@%X" % (n, a) for n, a in sorted(bad.items()))
        detail = "%X %s" % (start, detail)
    else:
        exact, loose = everywhere(f)
        if len(exact) > 1:
            cat = "not placed: several places fit"
            detail = " ".join("%X" % a for a, _ in exact[:6])
        elif len(exact) == 1:
            a, refs = exact[0]
            why = []
            if len(f.code) < 32: why.append("short")
            if a % 16: why.append("not 16-aligned")
            if a not in pointers: why.append("no entry evidence")
            if not U.table_matches(f, a, refs, overlay, base, size): why.append("table differs")
            cat = "not placed: one place fits (" + (", ".join(why) or "taken or overlapping") + ")"
            detail = "%X" % a
        else:
            other = []
            for tag, g in byname.get(f.name, {}).items():
                e2, _ = everywhere(g)
                if e2: other.append("%s:%s" % (tag, "/".join("%X" % a for a, _ in e2[:3])))
            if other:
                cat = "not placed: fits only with another layout of its file"
                detail = " ".join(other)
            elif loose:
                cat = "not placed: same instructions, different constants or references"
            else:
                cat = "not placed: code differs"
    cats[cat] += 1
    out.append((cat, f.name, len(f.code) // 4, f.source, detail))
out.sort()
with open("/tmp/gameplay_uncredited_%s.txt" % version, "w") as fh:
    for cat, name, n, source, detail in out:
        fh.write("%s | %s | %d | %s | %s\n" % (cat, name, n, source, detail[:300]))
print(version, "functions", len(functions), "credited", len(sel), "of which on a lone reference", len(lone & sel),
      "not credited", len(out))
for c, n in cats.most_common(): print("%5d  %s" % (n, c))

# The wrong-credit test: labels that two or more placed functions refer to. If each use is taken alone, as a lone
# reference would be, how often would it name another address than the rest?
multi = {n: seen for n, seen in uses.items() if sum(len(s) for s in seen.values()) >= 2 and n not in placed}
agree = sum(1 for seen in multi.values() if len(seen) == 1)
usecount = sum(len(s) for seen in multi.values() for s in seen.values())
minority = sum(sum(len(s) for s in seen.values()) - max(len(s) for s in seen.values()) for seen in multi.values())
print('labels with two or more uses: %d, all uses agree: %d, disagree: %d; uses %d, uses naming a minority address %d'
      % (len(multi), agree, len(multi) - agree, usecount, minority))
for n, seen in sorted(multi.items()):
    if len(seen) > 1:
        print('   ', n, ' '.join('%X(%d)' % (a, len(s)) for a, s in sorted(seen.items())))
lone = {n for n, seen in uses.items() if n not in placed and sum(len(s) for s in seen.values()) == 1 and n not in confirmed}
print('labels with a single use and no other evidence:', len(lone))
