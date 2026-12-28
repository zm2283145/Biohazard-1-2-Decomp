"""usename.py [--write]: a data-file table gets the name the code reaches its start by, when that differs"""
import sys,re,json,collections,subprocess
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools")
from decide import decide; from pathlib import Path; import folders
extra=json.load(open("../linkdata/owners.json")); W="--write" in sys.argv; tot=collections.Counter()
rd=lambda p:Path(p).read_text(errors="surrogateescape")
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    D=decide(e)[1]; H=collections.defaultdict(collections.Counter); inner=collections.defaultdict(set)
    for l in open(f"../linkdata/byaddr_{e}.txt"):
        G,m,n,a,sym,k,um,src=l.replace("(","").replace(")","").replace("'","").replace(",","").split()[:8]
        r=D.get((m,n))
        if not r or not r["datafile"] or r["source"].endswith(".vu"): continue
        o=r.get("owner") or extra.get(f"{g}:{m}:{n}")
        if not o: continue
        if int(l.split()[-1],16)==r["addr"]: H[m,n][sym]+=10 if src==o else 1
        else: inner[m,n].add((int(a,16)-r["addr"],sym))
    ren=collections.defaultdict(dict)
    J=collections.defaultdict(set)
    for l in open(f"../linkdata/byaddr_{e}.txt"):
        x=l.split(); sa=int(x[-1],16); r=D.get((x[1],x[2]))
        if r and r["datafile"] and sa<r["addr"]: J[x[1],x[4],hex(sa)].add((hex(r["addr"]),x[2],r["size"]))
    print(g,"JOIN",sorted(((sum(z for _,_,z in v),k,sorted(v)[:4]) for k,v in J.items()),reverse=True)[:16])
    for (m,n),C in H.items():
        s=max(C,key=lambda x:(C[x],x)); r=D[m,n]
        if not s.isidentifier() or any(k[1]==s for k in D): tot[g,"name defined elsewhere"]+=r["size"]; continue
        if r["direct"] and [u for u in r["users"] if u[2]] and re.search(r"\b"+n+r"\b",rd(r.get("owner") or extra[f"{g}:{m}:{n}"])): tot[g,"both names used by owner"]+=r["size"]; print("both",g,n,s,r["size"]); continue
        ren[m][n]=s; tot[g,"renamed"]+=r["size"]
        if r["size"]>=200: print(g,m,n,"->",s,r["size"],r.get("owner") or extra.get(f"{g}:{m}:{n}"))
    print(g,"inside only:",sum(D[k]["size"] for k in inner if k not in H),sorted(((D[k]["size"],k[1],sorted(v)[:2]) for k,v in inner.items() if k not in H),reverse=True)[:14])
    if W:
        df={r["source"] for r in D.values() if r["datafile"]}
        for p in df:
            if folders.owner(p)==folders.BOTH or not Path(p).exists(): continue
            pm=folders.program_of(p); R=ren.get(pm,{}); t=rd(p)
            u=re.sub(r"\b[A-Za-z_]\w+\b",lambda x:R.get(x[0],x[0]),t)
            for h in re.findall(r'#include "(\w+_f[12]\.h)"',t):
                for q in subprocess.run(["git","ls-files","*/"+h],capture_output=True,text=True).stdout.split():
                    a=rd(q); b=re.sub(r"\b[A-Za-z_]\w+\b",lambda x:R.get(x[0],x[0]),a)
                    if a!=b: Path(q).write_text(b,errors="surrogateescape")
            if u!=t: Path(p).write_text(u,errors="surrogateescape")
print(tot)
