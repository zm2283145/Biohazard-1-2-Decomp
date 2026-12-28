import sys,collections,json
sys.path.insert(0,"../linkdata"); from decide import decide
extra=json.load(open("../linkdata/owners.json"))
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    R=[]
    for (m,n),r in decide(e)[1].items():
        if r["datafile"] and not r["source"].endswith(".vu") and not (r.get("owner") or extra.get(f"{g}:{m}:{n}")): R.append((r["size"],m,n,r["source"].split("/")[-1],"none" if not r["users"] else f"{len(r[chr(115)+chr(97)+chr(109)+chr(101)])}+{len(r[chr(111)+chr(116)+chr(104)+chr(101)+chr(114)])}",[s.split("/")[-1] for s in sorted(r["same"])][:5] or [s.split("/")[-1] for m,s in sorted(r["other"])][:4]))
    R.sort(reverse=True); C=collections.Counter()
    for x in R: C["none" if x[4]=="none" else "other program" if x[4][0]=="0" else "several"]+=x[0]
    print(e,C); [print(*x) for x in R[:45]]
