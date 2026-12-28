"""gccnames.py: names File 2's side of a changed shared library file defines or uses at its own address get a list line"""
import sys,re,subprocess; sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools")
from pathlib import Path
from cparse import items; from strip import games_at; from secs import known; import folders,build
ch=[p for p in subprocess.run(["git","diff","--name-only"],capture_output=True,text=True).stdout.split() if p.startswith("libraries") and p.endswith(".c") and Path(p).exists() and folders.owner(p)==folders.BOTH]
for p in ch:
    t=Path(p).read_text(errors="surrogateescape")
    if not t.startswith("// cc:"): continue
    mod=folders.program_of(p); f=Path("config/SLPM_656.92/"+("" if mod=="main" else mod+".")+"shared.symbol_addrs.txt"); K=known("f2",mod); L=items(t); one=set(); two=set()
    for (k,n,x),G in zip(L,games_at(L)):
        N=set(re.findall(r"\bD_[0-9A-F]{8}\b",re.sub(r"(?m)^#define \w+","",x)))
        if G=={"f2"}: two|=N
        elif "f1" in G: one|=N
    s=f.read_text(); have=set(re.findall(r"(?m)^(\w+) = ",s)); vals={int(a,16):n for n,a in re.findall(r"(?m)^(\w+) = 0x([0-9A-Fa-f]+)",s)}
    for n in sorted(two-have):
        if build.resolve_data_sym(n,K,True,"f2") is not None: continue
        a=int(n[2:],16)
        if a in vals: print("SECOND NAME",p,n,vals[a]); continue
        if n in one: print("BOTH GAMES USE",p,n)
        s=s.rstrip("\n")+f"\n{n} = 0x{a:08X};\n"; print("added",p,n)
    f.write_text(s)
