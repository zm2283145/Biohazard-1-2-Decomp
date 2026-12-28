"""dedupe.py [--write]: by address, against the last commit: data-file tables a code file now covers are cut, tables nothing covers any more are reported.
Needs own_<elf>.pickle made from the last commit's build (own2.py)."""
import sys,re,collections,subprocess,bisect
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools"); W="--write" in sys.argv; sys.argv=["x"]
from decide import decide; from cparse import items; from pathlib import Path; from secs import known; import folders,build,strip as S
rd=lambda p:Path(p).read_text(errors="surrogateescape"); cut=collections.defaultdict(dict); N=collections.Counter()
srcs=[p for p in subprocess.run("git ls-files -co --exclude-standard src libraries",shell=True,capture_output=True,text=True).stdout.split() if p.endswith(".c") and Path(p).exists()]
I={}
for p in srcs:
    L=items(rd(p)); I[p]=[(n,G) for (k,n,t),G in zip(L,S.games_at(L)) if k=="def"]
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    D=decide(e)[1]; df={r["source"] for r in D.values() if r["datafile"]}; old=collections.defaultdict(list)
    for (m,n),r in D.items():
        if r["addr"]: old[m].append((r["addr"],r["size"],n,r))
    K={}
    def addr(m,p,n):
        if (m,n) in D and D[m,n]["addr"]: return D[m,n]["addr"]
        if m not in K: K[m]=known(g,m)
        return build.resolve_data_sym(n,K[m],folders.owner(p)==folders.BOTH,g)
    have=collections.defaultdict(dict)
    for p in srcs:
        if g not in ({"f1","f2"} if folders.owner(p)==folders.BOTH else {folders.owner(p)}): continue
        m=folders.program_of(p)
        for n,G in I[p]:
            if g in G:
                a=addr(m,p,n)
                if isinstance(a,int): have[m].setdefault(a,[]).append((n,p))
    for m,H in have.items():
        for a,L in sorted(H.items()):
            code=[x for x in L if x[1] not in df]; data=[x for x in L if x[1] in df]
            if code and data:
                for n,p in data: cut[p].setdefault(n,set()).add(g); N[g,"doubled"]+=1; print("double",g,hex(a),n,p.split("/")[-1],"<>",code[0][0],code[0][1].split("/")[-1])
    for m,L in old.items():
        H=have.get(m,{}); st=sorted(H)
        for a,z,n,r in L:
            if a in H or r["source"].endswith(".vu") or r["sec"].startswith(".rodata") or not r["datafile"]: continue
            i=bisect.bisect_right(st,a)-1
            print("LOST",g,m,hex(a),n,z,r["source"].split("/")[-1],"| before it:",H[st[i]] if i>=0 else None); N[g,"lost bytes"]+=z
if W:
    for p,g in cut.items():
        t,pr=S.strip(p,g)
        if t is None: Path(p).unlink(); print("deleted",p)
        else: Path(p).write_text(t,errors="surrogateescape")
        if pr: print("problem",p,pr)
print(N)
