"""evidence.py OUT: write OUT/<disc>_tables_left.tsv, every table still in a data-only file with what is known about its owner (run own2.py first)"""
import sys,re,json,collections
from pathlib import Path
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools"); out=Path(sys.argv[1]); sys.argv=["x"]
from decide import decide; import folders
HOLD=re.compile(re.search(r"HOLD=re.compile\(r\"(.*?)\"\)\n",open("../linkdata/move.py").read())[1])
extra=json.load(open("../linkdata/owners.json")); no=set(json.load(open("../linkdata/notowned.json"))); M=json.load(open("../linkdata/moved_13.json"))
log={}
for s,x in M.items():
    for l in x["log"]:
        m=re.match(r"(\w+): (.*)",l,re.S)
        if m: log[s,m[1]]=" ".join(m[2].split())[:160]
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    P,res=decide(e); C=collections.Counter(); R=[]
    for (mod,n),r in res.items():
        if not r["datafile"]: continue
        o=r.get("owner") or extra.get(f"{g}:{mod}:{n}") or ""; why=""
        if r["source"].endswith(".vu"): continue
        if f"{g}:{mod}:{n}" in no: k="weak"; why="only the middle of the table is referenced, so it may belong to the table before it"
        elif o and HOLD.search(o): k="held"; why="owner file was in use by another thread"
        elif o and not o.endswith(".c"): k="owner not C"
        elif o and folders.program_of(o)!=mod: k="other program"
        elif o and n in M.get(o,{}).get("ok",[]): k="ready"; why="moved in the stopped batch; code stayed identical"
        elif o: k="failed" if (o,n) in log else "ready to try"; why=log.get((o,n),"")
        elif r["same"]: k="shared"; why="used by "+" ".join(sorted(r["same"]))
        elif r["other"]: k="other program"; why="used by "+" ".join(sorted(m+":"+s for m,s in r["other"]))
        else: k="no user"
        C[k]+=r["size"]; R.append((mod,r["addr"] or 0,r["size"],n,r["source"],k,o,why))
    R.sort()
    with open(out/f"{e}_tables_left.tsv","w") as f:
        f.write("program\taddress\tbytes\tname\tfile\tstate\towner\tnote\n")
        for x in R: f.write("\t".join([x[0],f"0x{x[1]:08X}",str(x[2]),*x[3:]])+"\n")
    print(e,len(R),sum(C.values()),dict(C.most_common()))
