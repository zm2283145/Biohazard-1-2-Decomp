"""inner.py: names code uses that point inside a data-file table"""
import re,sys,collections,subprocess,bisect
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools"); sys.argv=["x"]
from pathlib import Path
from decide import decide
from secs import known
import folders,build,json
H={}
def rd(p): return Path(p).read_text(errors="surrogateescape")
srcs=[p for p in subprocess.run(["git","ls-files","src","libraries"],capture_output=True,text=True).stdout.split() if p.endswith(".c") and Path(p).exists()]
NM=re.compile(r"\b[A-Za-z_]\w+\b"); out={}
for g,e in (("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    res=decide(e)[1]; T=collections.defaultdict(list)
    for (m,n),r in res.items():
        if r["datafile"] and not r["source"].endswith(".vu") and r["addr"]: T[m].append((r["addr"],r["size"],n,r["source"]))
    df={r["source"] for r in res.values() if r["datafile"]}
    for m in T: T[m].sort()
    K={m:known(g,m) for m in T}; got=collections.defaultdict(lambda:collections.defaultdict(set))
    st={m:[x[0] for x in T[m]] for m in T}
    for p in srcs:
        if p in df: continue
        o=folders.owner(p)
        if o not in (g,folders.BOTH): continue
        pm=folders.program_of(p); W=set(NM.findall(rd(p)))
        for m in {pm,"main"}:
            if m not in T: continue
            for w in W:
                if w not in K[m] and not re.match(r"(f2_)?D_[0-9A-F]{8}$",w): continue
                a=build.resolve_data_sym(w,K[m],True,g) if not isinstance(K[m].get(w) if isinstance(K[m],dict) else None,int) else K[m][w]
                if not isinstance(a,int): continue
                i=bisect.bisect_right(st[m],a)-1
                if i>=0 and T[m][i][0]<a<T[m][i][0]+T[m][i][1]: got[m,T[m][i]][a,w].add(p)
    tot=0
    for (m,t),A in sorted(got.items(),key=lambda x:-x[0][1][1]):
        tot+=t[1]; out[f"{g}:{m}:{t[2]}"]={"addr":t[0],"size":t[1],"file":t[3],"cuts":[(a,w,sorted(P)) for (a,w),P in sorted(A.items())]}
    print(e,len(got),"tables",tot,"bytes")
    for (m,t),A in sorted(got.items(),key=lambda x:-x[0][1][1])[:25]: print("  ",m,t[2],t[1],t[3].split("/")[-1],[(hex(a),w,[q.split("/")[-1] for q in sorted(P)][:2]) for (a,w),P in sorted(A.items())][:3])
json.dump(out,open("../linkdata/inner.json","w"),indent=1)
