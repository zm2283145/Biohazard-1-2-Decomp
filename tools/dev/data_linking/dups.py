"""dups.py [--write]: addresses with two names in a File 2 list; keeps one name (run in a clone)"""
import re,glob,collections,subprocess,sys
sys.path.insert(0,"tools"); from pathlib import Path; import folders
W="--write" in sys.argv
src=[p for r in("src","libraries","include","regional") for p in Path(r).rglob("*") if p.is_file() and p.suffix in(".c",".h",".inc")]
T={p:p.read_bytes().decode("latin1") for p in src}; words=collections.defaultdict(set)
for p,s in T.items():
    for w in set(re.findall(r"\b(?:f2_)?[A-Za-z_]\w*",s)): words[w].add(p)
for f in sorted(glob.glob("config/*/*symbol_addrs.txt")):
    L=open(f).read().split("\n"); at=collections.defaultdict(list); val={}
    for l in L:
        if m:=re.match(r"(\w+) = 0x([0-9A-Fa-f]+);",l): at[int(m[2],16)].append(m[1])
    for a,N in at.items():
        if len(N)<2: continue
        print(f.split("/")[-1],hex(a))
        for n in N: print("    ",n,"def" if any(re.search(rf"(?m)^[A-Za-z][^;(]*\b{n}\b[^;(]*=",T[p]) for p in words[n]) else "",[(str(p),folders.owner(str(p)) if str(p).startswith(("src","lib")) else "") for p in words[n]][:5])
