"""putback.py KEEP,.. EXTRA,..: undo moves in moved_13.json whose only evidence is a reference to the middle of the table (all but KEEP), and those named in EXTRA"""
import json,sys,collections,re,subprocess
keep=set(sys.argv[1].split(",")); more=set(sys.argv[2].split(",")); sys.argv=["x"]
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools")
from decide import decide; from pathlib import Path; import strip as S
M=json.load(open("../linkdata/moved_13.json")); back=collections.defaultdict(dict); dfs=set(); no=[]
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    D=decide(e)[1]; ins=set(); start=set()
    for l in open(f"../linkdata/byaddr_{e}.txt"):
        x=l.split(); m,n,a=x[1],x[2],int(x[3],16); r=D.get((m,n))
        if r: (start if a==r["addr"] else ins).add((m,n))
    for s,x in M.items():
        for n,m,df in x["want"].get(g,[]):
            if n not in x["ok"] or n in keep or (m,n) not in D: continue
            if n not in more:
                if (m,n) not in ins or (m,n) in start: continue
                t=re.sub(r"\b"+n+r"\[[^;]*?=.*?\};","",Path(s).read_text(errors="surrogateescape"),flags=re.S)
                if re.search(r"\b"+n+r"\b",t): continue
            back[s].setdefault(n,set()).add(g); dfs.add(df); no.append(f"{g}:{m}:{n}")
for s,B in back.items():
    t,p=S.strip(s,B); Path(s).write_text(t,errors="surrogateescape"); print("from",s,sorted(B),p)
for d in dfs: subprocess.run(["git","checkout","-q","HEAD","--",d]); print("restored",d)
p=Path("../linkdata/notowned.json"); old=json.loads(p.read_text()) if p.exists() else []; p.write_text(json.dumps(sorted(set(old)|set(no)),indent=1))
