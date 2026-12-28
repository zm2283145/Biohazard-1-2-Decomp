"""dnasdup.py [--write]: netdnas data-file tables that a linked library object now supplies itself"""
import re,subprocess,glob,sys; sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools")
from pathlib import Path
import strip as S
for g,E in (("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    addr={m[1]:int(m[2],16) for m in re.finditer(r"(?m)^= (\S+) (0x\w+)",Path(f"config/{E}/netdnas.lib.txt").read_text())}
    lib=[]; tab=[]
    for o in glob.glob(f"build/{E}/netdnas/c/*.o"):
        r=subprocess.run(["mips-linux-gnu-objdump","-h",o],capture_output=True,text=True).stdout
        for n,s in re.findall(r"(?m)^\s*\d+ \.data\.(\S+)\s+([0-9a-f]{8})",r):
            if n.startswith("lib__"):
                a=addr.get(n[5:])
                if a is None: print("no address",n,o.split("/")[-1])
                else: lib.append((a,int(s,16),n))
            elif re.search(r"D_[0-9A-F]{8}$",n) and "sony_dnas" in o: tab.append((int(n[-8:],16),int(s,16),n,o.split("/")[-1][:-2]))
    lib.sort(); drop={}
    for a,s,n,o in sorted(tab):
        cov=[l for l in lib if l[0]<a+s and l[0]+l[1]>a]
        if not cov: continue
        lo=min(l[0] for l in cov); hi=max(l[0]+l[1] for l in cov); full=lo<=a and hi>=a+s
        print(g,"covered" if full else "PART",n,hex(a),s,[(l[2],hex(l[0]),l[1]) for l in cov])
        if full: drop.setdefault(o,[]).append(n)
    if "--write" in sys.argv:
        for o,N in drop.items():
            p=next(str(x) for x in Path("libraries/sony/dnas").glob("*.c") if str(x).replace("/","_")==o)
            t,prob=S.strip(p,{n:{g} for n in N}); Path(p).write_text(t,errors="surrogateescape"); print(p,len(N),prob)
