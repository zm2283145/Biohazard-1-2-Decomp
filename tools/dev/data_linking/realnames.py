"""realnames.py: added func_ names in File 2's shared lists that hide a real name of File 2: use the real name, drop the line.
Added D_ names with a second name at the address in the same list: report."""
import re,subprocess; from pathlib import Path
C="config/SLPM_656.92/"; R={}
for mod in ("game","netwk","submain","demo","single","nethttp","netaq",""):
    own=Path(C+(mod+"." if mod else "")+"symbol_addrs.txt"); sh=Path(C+(mod+"." if mod else "")+"shared.symbol_addrs.txt")
    if not own.exists() or not sh.exists(): continue
    real={int(m[2],16):m[1] for m in re.finditer(r"(?m)^(\w+) = 0x([0-9A-Fa-f]+);",own.read_text())}
    old=set(re.findall(r"(?m)^(\w+) =",subprocess.run(["git","show",f"ee310235:{sh}"],capture_output=True,text=True).stdout))
    drop=set()
    for m in re.finditer(r"(?m)^(func_([0-9A-F]{8})) = 0x([0-9A-Fa-f]+);",sh.read_text()):
        a=int(m[3],16)
        if m[1] not in old and int(m[2],16)==a and a in real: R[m[1]]=real[a]; drop.add(m[1])
    if drop: sh.write_text("".join(l for l in sh.read_text().splitlines(True) if l.split(" ")[0] not in drop))
print(R)
if R:
    rx=re.compile(r"\b("+"|".join(R)+r")\b")
    for r in("src","include"):
        for q in Path(r).rglob("*.[ch]"):
            s=q.read_bytes().decode("latin1"); t=rx.sub(lambda m:R[m[1]],s)
            if s!=t: q.write_bytes(t.encode("latin1")); print(q)
