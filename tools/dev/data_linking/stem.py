"""stem.py: users that are pieces of one source file (x.c with x_port_f2.c, x_f2.c or x_scan.c) count as one. Adds to owners.json"""
import sys,collections,json,re
from pathlib import Path
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools"); from decide import decide; import folders
P="../linkdata/owners.json"; extra=json.load(open(P)); st=lambda p: re.sub(r"(_port_f2|_scan|_f1|_f2)\.c$",".c",p); N=collections.Counter()
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    for (m,n),r in decide(e)[1].items():
        k=f"{g}:{m}:{n}"
        if not r["datafile"] or r["source"].endswith(".vu") or r.get("owner") or extra.get(k) or len(r["same"])<2: continue
        S={st(x) for x in r["same"]}
        if len(S)!=1: continue
        b=next(iter(S)); c=sorted(r["same"],key=lambda x:(x!=b,"_port" in x,len(x))); o=b if Path(b).exists() and folders.owner(b) in (g,folders.BOTH) else c[0]
        if folders.program_of(o)!=m: continue
        extra[k]=o; N[g]+=r["size"]; print(r["size"],k,o,sorted(x.split("/")[-1] for x in r["same"]))
print(N); json.dump(extra,open(P,"w"),indent=1)
