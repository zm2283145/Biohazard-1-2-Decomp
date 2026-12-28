"""Parallel form of tools/bytematch.py build (or, with --only, of build.py): the same build_target and capture per
program, one process each. usage: pbm.py [--only f1.single,...]   run in a clone"""
import sys, os, time, io, contextlib, traceback
sys.path.insert(0, os.path.join(os.getcwd(), "tools"))
os.environ.setdefault("BUILD_JOBS", "2")
from multiprocessing import Pool
import bytematch as bm, build
from bytematch import *

def one(a):
    label, config = a
    t = time.time(); got = {}
    def capture(label, texts, functions, sources):
        linked = {n: (sources[obj], size, obj.name.endswith(".linked.o")) for n, (obj, _, size) in functions.items()}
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
        tables += [dict(padding=align, address=address, size=size) for address, size, align in build.LINKED_PADDING]
        tables.sort(key=lambda e: e["address"])
        got[label] = inventory(label, texts, linked, yaml.safe_load(config.read_text()), tables)
    out = io.StringIO(); ok = False
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
        try:
            ok = build.build_target(label, config, report=capture)
        except SystemExit as e:
            print(e)
        except Exception:
            traceback.print_exc()
    return label, ok, got.get(label), out.getvalue()[-6000:], time.time() - t

if __name__ == "__main__":
    only = sys.argv[sys.argv.index("--only") + 1].split(",") if "--only" in sys.argv else None
    todo = [t for t in build.targets(bm.VERSIONS, ["f1", "f2"]) if not only or t[0] in only]
    todo.sort(key=lambda t: -["insdnas","netaq","netdnas","single","demo","submain","nethttp","netwk","main","game"].index(t[0].split(".")[1]))
    results, bad = {}, 0
    with Pool(int(os.environ.get("PB", "7"))) as p:
        for label, ok, r, text, dt in p.imap_unordered(one, todo, chunksize=1):
            print(f"{dt:5.1f}s {text.strip() if ok else 'FAILED ' + label + chr(10) + text}", flush=True)
            bad += not ok; results[label] = r
    import json as J, yaml as Y
    G={}
    for l,r in results.items():
        if not r: continue
        g,m=l.split("."); c=Y.safe_load(open(f"config/{bm.VERSIONS[g]['elf']}/{m}.yaml")); T=sorted((t["address"],t["size"]) for t in r[2]); L=[]
        for a,n,k in bm.segments(c):
            if k=="asm": continue
            x=a
            for b,z in T:
                if a<=b<a+n:
                    if b>x: L.append((x,b-x))
                    x=max(x,b+z)
            if x<a+n: L.append((x,a+n-x))
        G[l]=L
    old=J.load(open("../linkdata/gaps.json")) if Path("../linkdata/gaps.json").exists() else {}
    J.dump(old|G,open("../linkdata/gaps.json","w"))
    if bad: sys.exit(f"{bad} failed")
    if not only:
        write_reports(results); verify()
        import json
        for v in ("SLPM_654.28", "SLPM_656.92"):
            m = json.load(open(f"build/bytematch/{v}_report/report.json"))["measures"]
            print(v, "linked data", m["complete_data"], "/", m["total_data"], "matched", m["matched_data"], "linked code", m["complete_code"], m["total_code"])
