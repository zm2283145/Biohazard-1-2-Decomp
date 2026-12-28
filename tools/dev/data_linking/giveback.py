"""giveback.py [BASE]: tables BASE's data files defined that no source defines now go back to those data files"""
import sys,subprocess; sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools")
from pathlib import Path
from cparse import items
import strip as S, folders
base=sys.argv[1] if len(sys.argv)>1 else "HEAD"
show=lambda p:subprocess.run(["git","show",f"{base}:{p}"],capture_output=True).stdout.decode("utf8","surrogateescape")
D=lambda t:[n for k,n,x in items(t) if k=="def"]
ch=[l.split("\t") for l in subprocess.run(["git","diff","--name-status","--no-renames",base,"--","src","libraries"],capture_output=True,text=True).stdout.split("\n") if l]
ch=[(s,p) for s,p in ch if p.endswith(".c")]
now={p:set(D(S.rd(p))) if s!="D" else set() for s,p in ch}; old={p:set(D(show(p))) if s!="A" else set() for s,p in ch}
own=lambda p:{"f1","f2"} if folders.owner(p)==folders.BOTH else {folders.owner(p)}
have={(n,g) for p in now for n in now[p] for g in own(p)}
done=0
for s,p in ch:
    lost={n for n in old[p]-now[p] if any((n,g) not in have and (S.ALIAS.get(n),g) not in have for g in own(p))}
    if not lost: continue
    gone={n:own(p) for n in old[p]-now[p]-lost}
    Path(p).write_text(show(p),errors="surrogateescape")
    t,prob=S.strip(p,gone) if gone else (show(p),[])
    Path(p).write_text(t,errors="surrogateescape"); done+=len(lost); print(p,sorted(lost)[:8],len(lost),"back;",len(gone),"stay moved",prob)
print("given back",done)
