import json,re,collections,pickle,sys
sys.path.insert(0,"../linkdata")
from decide import load
sz={}
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    for (m,n),d in load(e)["defs"].items(): sz[g,m,n]=d["size"]
d=json.load(open("../linkdata/moved.json")); C=collections.Counter(); K=collections.Counter(); ex=collections.defaultdict(list)
def kind(l):
    if "past the extern" in l: return "past extern type"
    if "longer than its extern" in l: return "longer than extern"
    if "extern larger" in l: return "extern larger"
    if "pycparser" in l: return "parse"
    if "undefined identifier" in l: return "compile undefined "
    if "redeclared" in l: return "compile redeclared"
    if "compile" in l[:60]: return "compile other"
    if "nothing declares" in l: return "nothing declares"
    if "no definition text" in l: return "no def text"
    if ": code" in l or "changes" in l: return "code changes"
    return "other "+l[-60:].replace("\n"," ")
for s,x in d.items():
    why={}
    for l in x["log"]:
        m=re.match(r"(\w+): ",l)
        if m: why[m[1]]=l
    for g,L in x["want"].items():
        for n,m,src in L:
            if n in x["ok"]: continue
            l=why.get(n) or "stuck "+(x["log"][-1] if x["log"] else "?"); k=kind(l); b=sz[g,m,n]; C[k]+=b; K[k]+=1; ex[k].append((b,g,n,s,l[:int(sys.argv[2])].replace("\n"," ") if len(sys.argv)>2 else ""))
for k,v in C.most_common(): print(v,K[k],k); [print("     ",*e) for e in sorted(ex[k],reverse=True)[:int(sys.argv[1])]]
