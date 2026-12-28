"""decide.py: pick an owner for every table. Evidence kinds: ref (one file of the same program uses it), order (link order)."""
import pickle,collections,bisect,sys
from pathlib import Path
HERE=Path(__file__).parent
def load(G): return pickle.load(open(HERE/f"own_{G}.pickle","rb"))
def decide(G):
    P=load(G); defs,use,duse,code=P["defs"],P["use"],P["duse"],P["code"]
    owner={}
    def users(mod,n,seen):
        if n in seen: return set()
        seen.add(n); r={(m,s,code[m][f][0]) for m,s,f in use.get(n,())}
        for m,s,o in duse.get(n,()):
            if (m,o) in defs and defs[m,o]["datafile"]: r|=users(m,o,seen)
            elif (m,o) in defs: r|={(m,s,None)}
        return r
    res={}
    for (mod,n),d in defs.items():
        u=users(mod,n,set())
        same={(s) for m,s,_ in u if m==mod}
        res[mod,n]=dict(d,mod=mod,name=n,same=same,other={(m,s) for m,s,_ in u if m!=mod},
                        faddr={a for m,s,a in u if m==mod and a},users=u,direct=bool(use.get(n)))
        if not d["datafile"]: res[mod,n]["owner"]=d["source"]; res[mod,n]["why"]="already"
        elif len(same)==1: res[mod,n]["owner"]=next(iter(same)); res[mod,n]["why"]="ref"
    return P,res
if __name__=="__main__":
    for G in ("SLPM_654.28","SLPM_656.92"):
        P,res=decide(G); t=collections.Counter()
        for r in res.values():
            if r["datafile"]: t[r["mod"],("ref" if len(r["same"])==1 else "several" if r["same"] else "other" if r["other"] else "none")]+=r["size"]
        for k,v in sorted(t.items()): print(G,*k,v)
        # link order: within a section kind, does the owner's text address rise with the data address?
        for mod in sorted({m for m,_ in res}):
            for kind in ("data","rodata","sdata"):
                L=sorted((r["addr"],min(r["faddr"]),r) for r in res.values() if r["mod"]==mod and r["sec"].split(".")[1]==kind and r.get("owner") and r["faddr"] and r["addr"])  if 0 else sorted(((r["addr"],min(r["faddr"]),r["name"]) for r in res.values() if r["mod"]==mod and r["sec"].split(".")[1]==kind and r.get("owner") and r["faddr"] and r["addr"]))
                if len(L)<3: continue
                # longest increasing run share
                tails=[]
                for a,f,_ in L:
                    i=bisect.bisect_right(tails,f); tails[i:i+1]=[f]
                print("  order",mod,kind,"longest rising",len(tails),"of",len(L))
