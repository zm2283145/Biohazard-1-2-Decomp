"""perm.py REG SRC FUNC=ADDR [-t SECONDS] [-e "old=>new"]...: search declaration orders of one function in the draft tree for
the one whose code fits the disc. Scratch only. Prints the best order; every zero is also compiled for Japan and compared
with the unchanged source's Japanese code."""
import sys,re,random,time,os,itertools
sys.argv,av=["modt.py","demo"],sys.argv[1:]
MOD=os.environ.get("MOD","demo"); sys.argv[1]=MOD
sys.path.insert(0,"../sdata")
import modt as T, concurrent.futures as cf
from pathlib import Path
reg,src,fa=av[:3]; fn,ad=fa.split("="); ad=int(ad,16)
lim=float(av[av.index("-t")+1]) if "-t" in av else 120
v=T.K[reg]; _,un=T.opened(v); t=un[ad]
S=(T.DR/src).read_text()
for a in [av[i+1] for i,x in enumerate(av) if x=="-e"]:
    o,n=a.split("=>"); o=o.replace("\\n","\n"); n=n.replace("\\n","\n"); assert S.count(o)>=1,o; S=S.replace(o,n)
m=re.search(r"^[A-Za-z_][^\n;=]*\b"+re.escape(fn)+r"\([^;{]*\)\s*\{\n",S,re.M); i=m.end()
rest=S[i:]; fe=rest.index("\n}\n"); L=rest.split("\n"); nl=rest[:fe].count("\n")+1
DR=re.compile(r"^ +(?!return\\b|goto\\b|break\\b|case\\b|else\\b)(const |struct |unsigned )*[A-Za-z_]\\w*( \\**|\\** )\\**\\w+(\\[[^\\]]*\\])*( = [^;]*)?;( *//.*| */\\*.*\\*/)?$".replace("\\\\","\\"))
decl=[j for j in range(nl) if DR.match(L[j]) and re.match(r"^ +(const |struct |unsigned )*[A-Za-z_]\w*\s*\**\s*\**\w+",L[j]) and (len(re.findall(r"[A-Za-z_]\w*",L[j].split("=")[0].split("[")[0].split("/*")[0]))>=2)]
grp=[]
for j in decl:
    if grp and grp[-1][-1]==j-1: grp[-1].append(j)
    else: grp.append([j])
slots=[j for g in grp for j in g]; gof={}; k=0
for g in grp:
    for _ in g: gof[k]=len(grp) and grp.index(g); k+=1
decl=[L[j] for j in slots]; head=S[:i]
def body(order):
    M=list(L)
    for q,j in enumerate(slots): M[j]=decl[order[q]]
    return "\n".join(M)
JP="SLPM_656.92" if v in(T.K["US2"],T.K["PAL2"]) else "SLPM_654.28"
d=(T.DR/src).parent; n=itertools.count()
def code(order,ver,extra=None):
    f=d/f"zz_{os.getpid()}_{next(n)}.c"; f.write_text(head+body(order))
    try: return T.comp(str(f.relative_to(T.DR)),ver)
    finally: f.unlink()
def score(order):
    s,o,e=code(order,v)
    if o is None: return 10**6
    c,rel=o[fn]
    if len(c)==len(t): return T.diff(c,rel,t)
    return 1000+abs(len(c)-len(t))*10
if not decl: sys.exit("no declarations")
base=tuple(range(len(decl))); best=base; b=score(base); print(fn,len(decl),"declarations, start",b,flush=True); seen={base:b}; end=time.time()+lim; zero=[]
if b==0: zero.append(base)
random.seed(1)
big=[g for g in range(len(grp)) if len(grp[g])>1]; off=[sum(len(x) for x in grp[:g]) for g in range(len(grp))]
def near(o):
    o=list(o); g=random.choices(big,[len(grp[x]) for x in big])[0]; q=o[off[g]:off[g]+len(grp[g])]
    if random.random()<.5: a,c=random.sample(range(len(q)),2); q[a],q[c]=q[c],q[a]
    else: x=q.pop(random.randrange(len(q))); q.insert(random.randrange(len(q)+1),x)
    o[off[g]:off[g]+len(q)]=q; return tuple(o)
pool=[(b,base)]
with cf.ThreadPoolExecutor(8) as ex:
    while time.time()<end and not zero and len(decl)>1:
        batch=set(); tr=0
        while len(batch)<16 and tr<400:
            tr+=1; o=random.choice(pool[:4])[1]
            for _ in range(random.choice((1,1,1,2,3))): o=near(o)
            if o not in seen: batch.add(o)
        if not batch: break
        for o,s in zip(batch,ex.map(score,batch)):
            seen[o]=s; pool.append((s,o))
            if s==0: zero.append(o)
        pool.sort(key=lambda z:z[0]); pool=pool[:12]
JV={"SLPM_656.92":["-DVERSION_F2"],"SLPM_654.28":["-DVERSION_F1"]}[JP]
def jcode(order):
    keep=T.ro.VERSIONS.get(JP),T.ro.DEFINES
    g=JP=="SLPM_656.92" and "f2" or "f1"
    f=d/f"zz_{os.getpid()}_{next(n)}.c"; f.write_text(head+body(order)); r=str(f.relative_to(T.DR))
    cc,fl=T.build.compiler_for(T.DR/src,g); a=Path("/tmp/modt")/("j"+f.name+".o"); cd=(T.HERE/"tools/compilers").resolve()
    x=T.build.run_mwcc(cd,cc,cd/cc/"mwccps2.exe",fl,JV,a,r,dict(os.environ,MWCIncludes=".")); f.unlink()
    if x.returncode: print(x.stdout+x.stderr); return None
    q=Path(str(a)+"2"); T.mwo_sections.rename(a,q); T.mwo_sections.rename_to_symbols(q); return T.mwo_sections.section_bytes(q,".text."+fn)
same=None
if zero:
    j0=jcode(base); same=None; stop=time.time()+float(os.environ.get("MORE","25"))
    for o in zero:
        if jcode(o)==j0: same=o; break
    with cf.ThreadPoolExecutor(8) as ex:
        while same is None and time.time()<stop and len(decl)>1:
            batch=set(); tr=0
            while len(batch)<16 and tr<400:
                tr+=1; o=random.choice(zero+[base])
                for _ in range(random.choice((1,1,2,3))): o=near(o)
                if o not in seen: batch.add(o)
            if not batch: break
            for o,q in zip(batch,ex.map(score,batch)):
                seen[o]=q
                if q==0:
                    zero.append(o)
                    if jcode(o)==j0: same=o; break
b,best=(0,same or zero[0]) if zero else pool[0]
print("Japan unchanged" if same else "Japan differs" if zero else "")
if zero and "-w" in av:
    tag={"US2":"VERSION_F2_US","PAL2":"VERSION_F2_PAL","PAL1":"VERSION_F1_PAL","US1a":"VERSION_F1_US","US1b":"VERSION_F1_US_200"}[reg]
    M=list(L)
    for g in reversed(range(len(grp))):
        lo,hi=grp[g][0],grp[g][-1]+1; new=[decl[best[off[g]+q]] for q in range(len(grp[g]))]; old=L[lo:hi]
        if new==old: continue
        if not same: new=[f"#ifdef {tag}   /* match: this build's registers need this order of the locals */",*new,"#else",*old,"#endif"]
        M[lo:hi]=new
    if best!=base or "-e" in av: (T.DR/src).write_text(head+"\n".join(M)); print("written")
print("tried",len(seen),"best",b); print("\n".join("%d %s"%(gof[q],decl[j]) for q,j in enumerate(best)))