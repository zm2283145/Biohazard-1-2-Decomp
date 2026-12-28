import re,subprocess; from pathlib import Path
st={}
for l in open("config/SLPM_656.92/functions.tsv"):
    c=l.rstrip("\n").split("\t")
    if len(c)>3 and re.fullmatch("[0-9A-F]{8}",c[1]): st.setdefault((c[0],int(c[1],16)),c[3])
T={p:p.read_bytes().decode("latin1") for r in("src","include","libraries") for p in Path(r).rglob("*.[ch]")}
for f in sorted(Path("config/SLPM_656.92").glob("*shared.symbol_addrs.txt")):
    mod=f.name.split(".")[0].replace("shared","main"); on=set(re.findall(r"(?m)^(\w+) =",subprocess.run(["git","show",f"ee310235:{f}"],capture_output=True,text=True).stdout))
    for m in re.finditer(r"(?m)^(\w+) = 0x([0-9A-Fa-f]+);",f.read_text()):
        t=st.get((mod,int(m[2],16)))
        if m[1] not in on and t and t!=m[1]: print(f.name,m[1],m[2],"is",t,[str(p) for p,s in T.items() if re.search(rf"\b{m[1]}\b",s)][:4])
