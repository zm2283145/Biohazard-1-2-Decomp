"""srcfix.py: a line I added must not come between a // src: comment and the name it is about"""
import re,subprocess; from pathlib import Path
for p in Path("config").glob("*/*symbol_addrs.txt"):
    old=subprocess.run(["git","show",f"ee310235:{p}"],capture_output=True,text=True).stdout.split("\n"); L=p.read_text().split("\n"); on={re.match(r"\w+ =",l)[0] for l in old if re.match(r"\w+ =",l)}; n=0
    want={old[i]:old[i+1] for i in range(len(old)-1) if old[i].startswith("//") and re.match(r"\w+ =",old[i+1])}
    i=0
    while i<len(L)-1:
        if L[i].startswith("//") and re.match(r"\w+ =",L[i+1]) and re.match(r"\w+ =",L[i+1])[0] not in on:
            j=i
            while j>0 and L[j-1].startswith("//"): j-=1
            x=L.pop(i+1); L.insert(j,x); n+=1; i+=1; continue
        i+=1
    if n: p.write_text("\n".join(L)); print(p,n)
