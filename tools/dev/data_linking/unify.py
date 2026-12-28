"""unify.py: in shared files, a File 2 table that is the twin of a File 1 table takes File 1's name (listed in File 2's symbol
list), and one copy serves both games. Names left over get a line of their own, f2_ marked where File 1 uses the name."""
import sys,os,json,re,difflib,collections,subprocess
sys.path.insert(0,"../linkdata"); sys.path.insert(0,os.path.join(os.getcwd(),"tools"))
from pathlib import Path
from cparse import items,split_head
from secs import known
import folders,build
ELF2="SLPM_656.92"; NAME=re.compile(r"\b(?:D|func|jtbl)_[0-9A-F]{8}\b")
def rd(p): return Path(p).read_text(errors="surrogateescape")
def wr(p,t): Path(p).write_text(t,errors="surrogateescape")
def lists(mod): return Path(f"config/{ELF2}/{'shared' if mod=='main' else mod+'.shared'}.symbol_addrs.txt")
R=json.load(open("../linkdata/secs.json")); U=collections.defaultdict(set)
for s,g,k,n in R:
    if g=="f2" and k=="unknown": U[s].add(n)
f1all={}
for m in ["main","netwk","nethttp","game","submain","demo","single","netaq"]:
    f1all[m]={n for n in known("f1",m)}
srcs=[p for p in subprocess.run(["git","ls-files","-co","--exclude-standard","src","libraries","include"],capture_output=True,text=True).stdout.split() if p.endswith((".c",".h")) and Path(p).exists()]
texts={p:rd(p) for p in srcs}
where=collections.defaultdict(set)
for p,t in texts.items():
    for n in set(NAME.findall(t)): where[n].add(p)
def owner(p):
    try: return folders.owner(p)
    except Exception: return None
f1used={n for n,P in where.items() if any(owner(p)=="f1" for p in P)}
def chunks(body):
    """[text] of the items with their comments"""
    out=[]; c=""
    for k,n,t in items(body):
        if k=="blank": continue
        c+=t
        if k!="comment": out.append(c); c=""
    if c: out.append(c)
    return out
def key(t): return NAME.sub("@",t)
allmap=collections.defaultdict(dict)        # mod -> {f2 name: f1 name}
BLOCK=re.compile(r"(?m)^#ifdef VERSION_F2\n((?:(?!^#).*\n)*?)#else\n((?:(?!^#).*\n)*?)#endif\n")
stat=collections.Counter()
for src in sorted(U):
    mod=folders.program_of(src); t=texts[src]; K=known("f2",mod); M=allmap[mod]; used=set(M.values())
    unk=lambda n:n in U[src] or build.resolve_data_sym(n,K,True,"f2") is None
    def pair(a,b):
        """map the unknown names of b onto a's"""
        x,y=NAME.findall(a),NAME.findall(b); new={}
        if len(x)!=len(y): return None
        for p,q in zip(x,y):
            if p==q: continue
            if M.get(q,new.get(q))==p: continue
            if q in M or q in new or not unk(q) or p in K or p in used or p in new.values(): return None
            new[q]=p
        return new
    def merge(m):
        B,A=chunks(m[1]),chunks(m[2]); s=difflib.SequenceMatcher(None,[key(x) for x in A],[key(x) for x in B],autojunk=False); out=[]
        def cond(a,b):
            if a and b: out.append("#ifdef VERSION_F2\n"+"\n".join(b)+"#else\n"+"\n".join(a)+"#endif\n")
            elif b: out.append("#ifdef VERSION_F2\n"+"\n".join(b)+"#endif\n")
            elif a: out.append("#ifndef VERSION_F2\n"+"\n".join(a)+"#endif\n")
        pa=[];pb=[]
        for op,i1,i2,j1,j2 in s.get_opcodes():
            if op!="equal": pa+=A[i1:i2]; pb+=B[j1:j2]; continue
            for a,b in zip(A[i1:i2],B[j1:j2]):
                n=pair(a,b)
                if n is None: pa.append(a); pb.append(b); continue
                cond(pa,pb); pa=[];pb=[]; M.update(n); used.update(n.values()); out.append(a); stat["merged"]+=1
        cond(pa,pb)
        ext=all(x.startswith("extern") for x in A+B)
        return ("" if ext else "\n").join(out)
    # definitions first, so that the declarations above them can follow the names
    blocks=list(BLOCK.finditer(t)); rep={}
    for m in sorted(blocks,key=lambda m:m[1].lstrip().startswith("extern")):
        if any(n in U[src] for n in NAME.findall(m[1])) or m[1].lstrip().startswith("extern") and any(unk(n) for n in NAME.findall(m[1])): rep[m.start()]=(m.end(),merge(m))
    for a in sorted(rep,reverse=True): t=t[:a]+rep[a][1]+t[rep[a][0]:]
    texts[src]=t
# leftover names
adds=collections.defaultdict(dict)
for src in sorted(U):
    mod=folders.program_of(src); K=known("f2",mod); M=allmap[mod]
    for n in U[src]-set(M):
        a=int(n.rsplit("_",1)[1],16); new=n
        if n in f1all[mod] or n in f1all["main"] or n in f1used or n in K: new="f2_"+n
        if new!=n: M[n]=new
        adds[mod][new]=a; stat["own name" if new==n else "f2_"]+=1
for mod,M in allmap.items():
    for q,p in M.items(): adds[mod][p]=int(q.rsplit("_",1)[1],16)
# renames: File 2 files, and the File 2 side of shared ones
touched=set()
for mod,M in allmap.items():
    if not M: continue
    rx=re.compile(r"\b("+"|".join(M)+r")\b")
    for p in {p for q in M for p in where[q]}|set(U):
        if owner(p) not in("both",folders.BOTH) or not p.endswith(".c"): continue
        pm=mod if p.startswith("include/") else folders.program_of(p)
        if pm!=mod and mod!="main": continue
        if owner(p)=="f2": n=rx.sub(lambda m:M[m[1]],texts[p])
        else:
            out=[]; st=[]
            for l in texts[p].splitlines(1):
                if re.match(r"#\s*ifdef VERSION_F2\b",l): st.append(1)
                elif re.match(r"#\s*if",l): st.append(0)
                elif re.match(r"#\s*else",l) and st: st[-1]=1 if st[-1]==2 else 0
                elif re.match(r"#\s*endif",l) and st: st.pop()
                out.append(rx.sub(lambda m:M[m[1]],l) if 1 in st else l)
            n="".join(out)
        if n!=texts[p]: texts[p]=n; touched.add(p)
for p in touched|set(U): wr(p,texts[p])
for mod,A in adds.items():
    f=lists(mod); t=f.read_text(); L=t.splitlines();
    have={m[1] for m in re.finditer(r"(?m)^([\w.$]+) = ",t)}
    lines=[f"{n} = 0x{a:08X};"+(" // type:func" if n.startswith(("func_","f2_func_")) else "") for n,a in A.items() if n not in have]
    # the lists run in address order
    pos=[(int(m[1],16),i) for i,l in enumerate(L) if (m:=re.match(r"[\w.$]+ = (0x[0-9A-Fa-f]+);",l))]
    ins=collections.defaultdict(list); import bisect
    P=[a for a,_ in pos]; asc=sum(x<=y for x,y in zip(P,P[1:]))/max(1,len(P)-1)
    for l in sorted(lines,key=lambda l:l.split("= ")[1]):
        a=int(l.split("= ")[1].split(";")[0],16); near=min(pos,key=lambda x:(abs(x[0]-a),x[1])); ins[near[1]+(near[0]<a)].append(l)
    out=[]
    for i,l in enumerate(L): out+=ins.get(i,[])+[l]
    out+=ins.get(len(L),[]); f.write_text("\n".join(out)+"\n"); print(f,len(lines),"names, list in order",round(asc,3))
print(dict(stat),"files",len(touched|set(U)))
