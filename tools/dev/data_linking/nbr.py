"""nbr.py: unowned tables grouped in address runs, with the nearest owned data before and after"""
import sys,collections,json
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools"); from decide import decide
extra=json.load(open("../linkdata/owners.json")); S=lambda s:s.split("/")[-1]
tot=collections.Counter()
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    M=collections.defaultdict(list)
    for (m,n),r in decide(e)[1].items():
        if not r["addr"] or r["source"].endswith(".vu"): continue
        o=(r.get("owner") or extra.get(f"{g}:{m}:{n}")) if r["datafile"] else r["source"]
        M[m].append((r["addr"],r["size"],n,o,r))
    print("=====",e); out=[]
    for m,L in M.items():
        L.sort(key=lambda x:x[0]); i=0
        while i<len(L):
            if L[i][3]: i+=1; continue
            j=i
            while j<len(L) and not L[j][3]: j+=1
            a=L[i-1] if i else None; b=L[j] if j<len(L) else None; run=L[i:j]; z=sum(x[1] for x in run)
            same=bool(a and b and a[3]==b[3])
            U=collections.Counter(S(s) for x in run for s in x[4]["same"]); tot[g,"same both sides" if same else "between files"]+=z
            out.append((z,m,hex(run[0][0]),len(run),S(a[3]) if a else None,S(b[3]) if b else None,"SAME" if same else "",[x[2] for x in run][:3],U.most_common(3)))
            i=j
    out.sort(key=lambda x:-x[0])
    for x in out[:55]: print(*x)
print(tot)
