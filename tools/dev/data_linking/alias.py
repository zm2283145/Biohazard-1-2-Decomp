"""alias.py [--write] BASE: func_X/D_X names added since BASE whose address already has a proper name in the same list"""
import re,subprocess,sys,collections; from pathlib import Path
W="--write" in sys.argv; base=sys.argv[-1]; ren={}
for p in sorted(Path("config").glob("*/*symbol_addrs.txt")):
    old=subprocess.run(["git","show",f"{base}:{p}"],capture_output=True,text=True).stdout; on=set(re.findall(r"(?m)^(\w+) =",old))
    L=p.read_text().split("\n"); at=collections.defaultdict(list)
    for i,l in enumerate(L):
        if m:=re.match(r"(\w+) = 0x([0-9A-Fa-f]+);",l): at[int(m[2],16)].append((i,m[1]))
    drop=[]
    for a,N in at.items():
        good=[n for i,n in N if not re.fullmatch(r"(func|D|f2_\w+|jtbl)_[0-9A-F]{8}",n)]
        for i,n in N:
            if n not in on and good and re.fullmatch(r"(func|D)_[0-9A-F]{8}",n): ren[n]=(good[0],p.name,a); drop.append(i)
    if W and drop: p.write_text("\n".join(l for i,l in enumerate(L) if i not in set(drop)))
for n,(g,f,a) in ren.items():
    us=subprocess.run(["grep","-rlw",n,"src","include","libraries"],capture_output=True,text=True).stdout.split(); print(n,"->",g,f,us)
    if W:
        for u in us:
            q=Path(u); s=q.read_bytes().decode("latin1"); q.write_bytes(re.sub(rf"\b{n}\b",g,s).encode("latin1"))
