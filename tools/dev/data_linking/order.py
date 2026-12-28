"""order.py [--write]: owners for tables with several users or none, from the link order.
A file's data lies together, so a table between two tables of one file is that file's. Writes owners.json."""
import sys,json,collections
from pathlib import Path
HERE=Path("../linkdata"); sys.path.insert(0,str(HERE))
from decide import decide
out={}; tot=collections.Counter(); left=collections.Counter(); why={}
for g,G in (("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    P,res=decide(G)
    B=collections.defaultdict(list)
    for (mod,n),r in res.items():
        if r["addr"]: B[mod,r["sec"].split(".")[1]].append(r)
    for (mod,kind),L in B.items():
        L.sort(key=lambda r:r["addr"])
        own=[r.get("owner") if not(r["source"].endswith(".vu")) else r["source"] for r in L]
        for i,r in enumerate(L):
            if own[i]: continue
            a=next((own[j] for j in range(i-1,-1,-1) if own[j]),None); b=next((own[j] for j in range(i+1,len(L)) if own[j]),None)
            cand={x for x in (a,b) if x}; k="several" if r["same"] else "other" if r["other"] else "none"
            pick=None
            if a and a==b: pick=a; w="between"
            elif len(cand&r["same"])==1: pick=next(iter(cand&r["same"])); w="neighbour that uses it"
            if pick and pick.endswith(".c"): out[f"{g}:{mod}:{r['name']}"]=pick; why[f"{g}:{mod}:{r['name']}"]=w; tot[g,mod,k,w]+=r["size"]
            else: left[g,mod,k]+=r["size"]
for k,v in sorted(tot.items()): print("pick",*k,v)
for k,v in sorted(left.items()): print("left",*k,v)
if "--write" in sys.argv: (HERE/"owners.json").write_text(json.dumps(out,indent=0)); (HERE/"why.json").write_text(json.dumps(why,indent=0))
