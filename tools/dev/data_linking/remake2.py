"""remake2.py: moved.json for strip.py: tables a data-only file and one changed source of the same program both define"""
import sys,json,collections,subprocess
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools")
from decide import decide; from cparse import items; from pathlib import Path; from strip import games_at; import folders
D=collections.defaultdict(list); W=collections.defaultdict(dict); ok=collections.defaultdict(dict); N=0
for p in subprocess.run(["git","diff","--name-only"],capture_output=True,text=True).stdout.split():
    if p.endswith(".c") and Path(p).exists():
        o=folders.owner(p); A={"f1","f2"} if o==folders.BOTH else {o}
        L=items(Path(p).read_text(errors="surrogateescape"))
        for (k,n,t),G in zip(L,games_at(L)):
            if k=="def":
                for g in G&A: D[g,folders.program_of(p),n].append(p)
import functools
@functools.cache
def H(p): L=items(Path(p).read_text(errors="surrogateescape")); return list(zip(L,games_at(L)))
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    for (m,n),r in decide(e)[1].items():
        if r["datafile"] and Path(r["source"]).exists():
            o=[x for x in D[g,m,n] if x!=r["source"]]
            if o and any(k=="def" and x==n and g in G for (k,x,t),G in H(r["source"])): 
                assert len(set(o))==1,(n,o); W[o[0]].setdefault(g,[]).append((n,m,r["source"])); ok[o[0]][n]="top"; N+=r["size"]; print(g,n,r["source"],o[0])
json.dump({s:dict(ok=ok[s],log=[],want=W[s]) for s in W},open("../linkdata/moved.json","w"),indent=1); print(len(W),N)
