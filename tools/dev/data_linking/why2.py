import sys,collections,json,os
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools")
from decide import decide; import re,folders
HOLD=re.compile(re.search(r"HOLD=re.compile\(r\"(.*?)\"\)\n",open("../linkdata/move.py").read())[1])
extra=json.load(open("../linkdata/owners.json"))
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    P,res=decide(e); C=collections.Counter(); N=collections.Counter(); ex=collections.defaultdict(list)
    for (mod,n),r in res.items():
        if not r["datafile"]: continue
        o=r.get("owner") or extra.get(f"{g}:{mod}:{n}")
        k=("vu" if r["source"].endswith(".vu") else "held owner" if o and HOLD.search(o) else "owner is not .c" if o and not o.endswith(".c") else "owner in other program" if o and folders.program_of(o)!=mod else "has owner, move failed" if o else "no owner: "+str(r.get("why") or r.get("reason")))
        C[k]+=r["size"]; N[k]+=1; ex[k].append((r["size"],mod,n,o or r["source"]))
    print("==",e,sum(C.values()))
    for k,v in C.most_common(): print(v,N[k],k,[x for x in sorted(ex[k],reverse=True)[:4]])
