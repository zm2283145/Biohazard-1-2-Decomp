"""move.py [--only REGEX] [--dry]: move each table into the one source file that uses it."""
import sys,re,os,time,json,struct,collections,functools,shutil,pickle,traceback,argparse,copy
sys.path.insert(0,"../linkdata"); sys.path.insert(0,os.path.join(os.getcwd(),"tools"))
from pathlib import Path
from ctypes_ import *; from cparse import items,split_head; from own2lib import elf; from decide import decide
import build,eegcc,mwo_sections,folders
NOTOWNED=set(json.load(open("../linkdata/notowned.json")))
HOLD=re.compile(r"^src/engine/(starting_up/(main|gameinit|gamestart|options|scenario|iop_modules|power_off|sys)|text/(text|font)|files_and_disc/archive_files|drawing/(gfxstate|sprite2d)|pictures_and_textures/tim2|memory_cards/card_jobs)\.c|^src/online/connection/net_interface_ave\.c")
ELF={"f1":"SLPM_654.28","f2":"SLPM_656.92"}
TMP=Path("/tmp/mv"); TMP.mkdir(exist_ok=True)
def rd(p): return Path(p).read_text(errors="surrogateescape")
@functools.cache
def fitems(p): return items(rd(p))
@functools.cache
def obj(p): return Path(p).read_bytes(),elf(Path(p))
def objpath(g,mod,src): return f"build/{ELF[g]}/{mod}/c/{src.replace('/','_')}.o"
@functools.cache
def addrs(g,mod): return {s[0]:s[1] for s in elf(Path(f"build/{ELF[g]}/{mod}/linked.elf"))[2] if s[0] and s[5]}
@functools.cache
def symkind(g,mod): return {s[0]:s[3] for s in elf(Path(f"build/{ELF[g]}/{mod}/linked.elf"))[2] if s[0] and s[5]}
@functools.cache
def fsources(g):
    import csv
    return {(r["module"],r["name"]):r["source"] for r in csv.DictReader(open(f"build/bytematch/{ELF[g]}.csv"))}
@functools.cache
def rettype(g,mod,f):
    """the plain return type of f, from its definition"""
    src=fsources(g).get((mod,f)) or fsources(g).get(("main",f))
    m=src and re.search(r"(?m)^(?:static\s+)?((?:unsigned |signed )?\w+)\s+"+f+r"\s*\([^;{]*\)\s*\{",rd(src))
    return m[1] if m and m[1] in {"void","s8","u8","s16","u16","s32","u32","int","char","short","f32","float","unsigned int","unsigned char"} else "void"
def macros_for(df,body,text):
    """#defines, enums and includes of the data file that body needs and text lacks"""
    out=[]; code=re.sub(r'"(?:[^"\\]|\\.)*"|/\*.*?\*/',"",body,flags=re.S); ids=set(re.findall(r"[A-Za-z_]\w*",code)); L=fitems(df)
    defs={}; order=[]
    for k,n,t in L:
        if k=="pp" and (m:=re.match(r"\s*#\s*define\s+(\w+)",t)): defs[m[1]]=t; order.append(t)
        if k=="other" and re.match(r"\s*(typedef\s+)?enum\b",t):
            for w in re.findall(r"[A-Za-z_]\w*",t.split("{",1)[-1]): defs[w]=t
            order.append(t)
    need=set(); work=[i for i in ids if i in defs]
    while work:
        i=work.pop()
        if i in need: continue
        need.add(i); work+=[w for w in re.findall(r"[A-Za-z_]\w*",defs[i].split(None,2)[-1]) if w in defs and w!=i]
    use={defs[i] for i in need}
    for t in order:
        if t in use and t not in out and t.strip() not in text: out.append(t)
    inc=[]
    for h in re.findall(r'(?m)^#include\s+"([^"]+)"',rd(df)):
        q=next((x for x in (Path(h),Path("include")/h,Path(df).parent/h) if x.is_file()),None)
        if not q or f'"{h}"' in text: continue
        H=rd(q); miss=[i for i in ids if i not in defs and i.upper()==i and len(i)>2 and i not in text and re.search(r"(?m)^\s*#\s*define\s+"+i+r"\b|^\s*"+i+r"\s*(=[^,;]*)?,?\s*(//.*|/\*.*)?$",H)]
        if miss: inc.append(f'#include "{h}"\n')
    return inc+out
def blob(g,mod,src,name):
    d,(names,S,sy,rel)=obj(objpath(g,mod,src))
    s=next(x for x in sy if x[0]==name and x[5] and x[4]); sec=s[5]; o0=s[1]
    nxt=min([x[1] for x in sy if x[5]==sec and x[1]>o0 and x[3]==1]+[S[sec][5]]); n=s[2] or nxt-o0
    b=d[S[sec][4]+o0:S[sec][4]+o0+n]; r={}; lit={}
    for t,off,si,ty in rel:
        if t==sec and o0<=off<o0+n:
            x=sy[si]; add=struct.unpack_from("<I",d,S[sec][4]+off)[0]; nm=x[0]; sn=x[5]
            if x[3]==3 or nm.startswith("@") or (x[4]==0 and nm):
                base=S[sn][4]+(x[1] if x[3]!=3 else 0)+add; e=d.index(b"\0",base); nm=f"@{sn}:{base}"; lit[nm]=d[base:e]; add=0
            r[off-o0]=(nm,add)
    return b,r,lit
CPPX={}
def insertion(text):
    """offset of the first function (with its comment) outside any #if"""
    pos=0; depth=0; best=None; at=0; run=0
    for k,n,t in items(text):
        i=text.index(t.rstrip("\n"),at) if t.strip() else at
        if k=="comment" and not t.startswith("//"):
            pass
        if k=="func" or k=="other" and re.match(r"[\w \t*\n]+\([\w, ]*\)\s*\n\s*\w[\w *,]*;",re.sub(r"(?s)/\*.*?\*/","",t)):
            return best if best is not None else 0
        if k=="pp":
            w=t.split("#",1)[1].split()[0] if t.split("#",1)[1].split() else ""
            if w.startswith("if"): depth+=1
            elif w=="endif": depth-=1
        at=i+len(t.rstrip("\n"))
        if k!="comment" and depth==0 and k!="blank":
            e=text.find("\n",at); best=len(text) if e<0 else e+1
        elif k=="comment" and best is None and depth==0: best=0
    return best if best is not None else len(text)
NOTE="""/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */
"""
class SymError(ValueError): pass
def textlike(z):
    P=[x for x in z.split(b"\0") if x]
    return bool(P) and sum(map(len,P))/len(P)>=2.5 and all(len(z[:z.index(x)])%4==0 for x in P)
@functools.lru_cache(400)
def env_of(text,src,g,cut=None):
    p=TMP/f"{os.getpid()}.c"; first=text.split("\n",1)[0]; p.write_text((text if cut is None else text[:cut]),errors="surrogateescape")
    e=Env2(p,g,[*(re.findall(r"-I\S+",first) if "cc:" in first else ()),f"-I{Path(src).parent}"]); return e
class Env2(Env):
    def __init__(s,p,g,extra):
        s.gcc=open(p,errors="replace").readline().startswith("// cc: ee-gcc"); s.tag={}; s.td={}; s.var={}; s.fn={}
        out=[]; s.asm={}; s.decl={}
        for k,n,t in items(re.sub(r"(\w+\s*\([\w, ]*\))\s*\n((?:[ \t]*\w[\w *,\[\]]*;[ \t]*\n?)+)\{",r"\1 {",clean(pre(p,g,extra)))):
            if k in("comment","blank","pp"): continue
            if k=="func":
                if re.match(r"\s*(static\s+)?asm\b",t): continue
                t=t[:t.index("{")].rstrip()+";\n" if "{" in t else t
            elif k=="def": t=re.sub(r"\s*=.*","",t,count=1,flags=re.S)+";\n"
            m=re.search(r'(\w+)\s*(?:\[[^\]]*\]|\([^()]*\))*\s*__asm__\s*\(\s*"([^"]*)"\s*\)',t)
            if m: s.asm[m[2]]=m[1]
            t=re.sub(r'\b(__asm__|asm)\s*\((?:[^()"]|"(?:[^"\\]|\\.)*")*\)',"",t)
            if t.strip(" \n;") and t.strip(" \n;")!="extern" and all(t.count(x)==t.count(y) for x,y in ("{}","()","[]")): out.append(" ".join(t.split()).rstrip(";")+";\n")
        for _ in range(60):
            try: s.load(PRE+"".join(out),out); break
            except Exception as x:
                m=re.match(r"(?:\S*?:)?(\d+):",str(x)); s.td={}; s.tag={}; s.var={}; s.fn={}
                if not m: raise
                k=int(m[1])-2
                if not 0<=k<len(out): raise
                out[k]="\n"
        s.lines=out
        for l in out:
            for n in re.findall(r"\b(\w+)\s*[\[(;,)]",l): s.decl.setdefault(n,l)
def same(e,a,b):
    def norm(t):
        t=copy.deepcopy(t); x=t
        while hasattr(x,"type") and not isinstance(x,c_ast.TypeDecl): x=x.type
        if isinstance(x,c_ast.TypeDecl): x.declname=None
        return re.sub(r"\bunsigned int\b","u32",re.sub(r"\bunsigned char\b","u8",GEN.visit(c_ast.Typename(None,[],None,t))))
    return norm(a)==norm(b)
def typed(e,cname,name,t,b,r,lit,known,addr,attr):
    """definition text of `name` as the C type t"""
    r0=e.resolve(t) if not isinstance(t,c_ast.ArrayDecl) else t; t2=copy.deepcopy(t); em=Emit(e,b,dict(r),lit,known,addr); tail=0; dim=None
    if isinstance(t,c_ast.ArrayDecl):
        sz=e.layout(t.type)[0]; el=e.resolve(t.type); ischar=isinstance(el,c_ast.IdentifierType) and e.scalar(el)[0]=="char"
        dim=e.const(t.dim) if t.dim is not None else len(b)//sz
        if dim==0 or dim*sz>len(b): raise ValueError(f"extern larger than table ({dim}*{sz}>{len(b)})")
        tail=dim*sz; open_=False
        if ischar and t.dim is None and not r:
            z=b.rstrip(b"\0")
            if b"\0" not in z and z and len(b)-len(z)-1<8: open_=True; tail=len(z)+1
        v=em.val(t,0,dim)
        if not isinstance(v,str): open_=False; tail=dim*sz
        t2.dim=None if open_ else c_ast.Constant("int",str(dim))
        if any(b[tail:]) or any(o>=tail for o in r) or len(b)-tail>=16:
            if t.dim is None or len(b)%sz: raise ValueError(f"{len(b)-tail} bytes past the extern's type")
            dim=len(b)//sz; v=em.val(t,0,dim); tail=len(b); t2.dim=c_ast.Constant("int",str(dim)); em.names.add("*wide")
    else:
        tail=e.layout(t)[0]; v=em.val(t,0)
        if tail>len(b): raise ValueError("extern larger than table")
    if any(b[tail:]) or any(o>=tail for o in r): raise ValueError(f"{len(b)-tail} bytes past the extern's type")
    if len(b)-tail>=16: raise ValueError("long zero tail")
    x=t2
    while not isinstance(x,c_ast.TypeDecl): x=x.type
    x.declname=cname
    head=GEN.visit(c_ast.Decl(cname,[],[],[],[],t2,None,None)); 
    return f"{head}{' '+attr if attr else ''} = {fmt(v)};\n",em.names
def defitem(src,name):
    t,c=defitem0(src,name)
    if t is not None: return t,c
    from strip import ALIAS
    for a,b in ALIAS.items():
        if b==name:
            t,c=defitem0(src,a)
            if t is not None: return re.sub(r"\b"+a+r"\b",name,t),c
    return None,None
def defitem0(src,name):
    L=fitems(src)
    for i,(k,n,t) in enumerate(L):
        if k=="def" and n==name:
            c=[]; j=i-1
            while j>=0 and L[j][0]=="comment" and not L[j][2].startswith("//"): c.insert(0,L[j][2]); j-=1
            if j<=2 and all(x[0]!="def" for x in L[:i]): c=[x for x in c if not re.match(r"/\* (FILE \d|BOTH|[A-Z0-9]+\.BIN)",x)]
            c=[x for x in c if not re.match(r"/\* (FILE \d|BOTH|Used by [\w, ]+(?:, from[^*]*)?\. \*/)",x)]
            return t,"".join(c)
    return None,None
def headers_of(src): 
    return [h for h in re.findall(r'(?m)^#include\s+"([^"]+)"',rd(src)) if Path(h).is_file() and "table" in h]
def outside_decl(src,name):
    for f in [src,*headers_of(src)]:
        for k,n,t in fitems(f):
            if k=="extern" and n==name: return " ".join(re.sub(r"/\*.*?\*/","",t,flags=re.S).split())
            if k in("other","func") and re.search(r"\b"+name+r"\s*\(",t) and "typedef" not in t and "{" not in t: return " ".join(t.split())
    t,_=defitem(src,name)
    if t:
        ty,n,dims,at=split_head(t)
        if n: return f"extern {ty}{'' if ty.endswith('*') else ' '}{n}{re.sub(r'^\[[^\]]*\]','[]',dims)};"
    return None
def typedefs_for(src,text,have):
    out=[]
    for f in [src,*headers_of(src)]:
        for k,n,t in fitems(f):
            if k=="other" and "typedef" in t:
                m=re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)?;\s*$",re.sub(r"/\*.*?\*/","",t,flags=re.S).strip())
                if m and m[1] not in have and re.search(r"\b"+m[1]+r"\b",text):
                    out+=[x for x in typedefs_for(src,t.replace(m[1],""),have|{m[1]}) if x not in out]+[t]
    return out
def compiled(text,src,g):
    """{function: (bytes, relocations)} and {data symbol: size} of the text built as src"""
    p=Path(src); keep=rd(p); cc,flags=build.compiler_for_text(text,g); o=TMP/f"{os.getpid()}.{g}.o"; o.unlink(missing_ok=True)
    p.write_text(text,errors="surrogateescape")
    try:
        if eegcc.is_eegcc(cc):
            Path(str(o)+".log").unlink(missing_ok=True); d=TMP/f"d{os.getpid()}"; d.mkdir(exist_ok=True); q=d/f"{g}.o"
            bad=eegcc.run_batch([(cc,flags,src,str(q),[f"-DVERSION_{g.upper()}"])])
            if bad: return None,next(iter(bad.values()))[:600]
            o=q
        else:
            raw=TMP/f"{os.getpid()}.{g}.raw.o"; cdir=Path("tools/compilers").resolve(); exe=cdir/cc/"mwccps2.exe"
            r=build.run_mwcc(cdir,cc,exe,flags,[f"-DVERSION_{g.upper()}"],raw,src,dict(os.environ,MWCIncludes="."))
            if r.returncode: return None,(r.stdout+r.stderr)[:900]
            mwo_sections.rename(raw,o)
    finally: p.write_text(keep,errors="surrogateescape")
    mwo_sections.rename_to_symbols(o)
    return shape(o),""
def shape(o):
    d=Path(o).read_bytes(); names,S,sy,rel=elf(Path(o)); F={}
    for i,n in enumerate(names):
        if n.startswith(".text.") and S[i][5]: F[n[6:]]=[d[S[i][4]:S[i][4]+S[i][5]],[]]
    for t,off,si,ty in rel:
        n=names[t]
        if n.startswith(".text."):
            x=sy[si]; sn=x[5]; nm=x[0]
            if x[3]==3 and 0<sn<len(S) and names[sn].count(".")>1 and any(y[0]==names[sn].split(".",2)[2] and y[5]==sn and y[1]==x[1] for y in sy):
                F[n[6:]][1].append((off,ty,names[sn].split(".",2)[2])); continue
            if nm.startswith("@") or (x[3]==3 and 0<sn<len(S)):
                sec=names[sn]
                nm=("lit",sec.split(".")[1],d[S[sn][4]:S[sn][4]+S[sn][5]] if nm.startswith("@") and not any(y[0]==sn for y in rel) else x[1])
            F[n[6:]][1].append((off,ty,nm))
    return F
def differs(a,b):
    a={k:[v[0],list(v[1])] for k,v in a.items()}; b={k:[v[0],list(v[1])] for k,v in b.items()}
    for k in a.keys()&b.keys():
        A,B=a[k],b[k]; da={(o,t):n for o,t,n in A[1]}; db={(o,t):n for o,t,n in B[1]}
        if len(A[0])!=len(B[0]) or da.keys()!=db.keys(): continue
        x,y=bytearray(A[0]),bytearray(B[0])
        for (o,t),n in da.items():
            m=db[o,t]
            if n!=m and "lit" in (n[0] if isinstance(n,tuple) else "",m[0] if isinstance(m,tuple) else "") and "rodata" in (n[1] if isinstance(n,tuple) else "",m[1] if isinstance(m,tuple) else ""):
                db[o,t]=n; x[o:o+2]=y[o:o+2]=b"\0\0"
        A[0],B[0]=bytes(x),bytes(y); A[1]=[(o,t,str(n)) for (o,t),n in da.items()]; B[1]=[(o,t,str(n)) for (o,t),n in db.items()]
    if a.keys()!=b.keys(): return [("functions",sorted(a.keys()^b.keys())[:3])]
    return [k for k in a if a[k][0]!=b[k][0] or sorted(map(str,a[k][1]))!=sorted(map(str,b[k][1]))]
def build_text(src,text,want,place,known_bad=()):
    """want: {game: [(name, mod, datafile)]}; place: {name: top|end}. Returns new text."""
    both=folders.owner(src)==folders.BOTH; G=["f1","f2"] if both else [folders.owner(src)]
    cut=insertion(text); got={}; notes=[]
    for g in G:
        e=env_of(text,src,g,cut); full=env_of(text,src,g); L=want.get(g,[]); names={n for n,_,_ in L}
        for n,mod,df in L:
          try:
            cname=e.asm.get(n,full.asm.get(n,n)); t,com=defitem(df,n)
            if t is None: raise ValueError(f"{n}: no definition text in {df}")
            ext=(e.var.get(cname) or full.var.get(cname) or [None])
            ext=next((x for x in ext if x is not None and isinstance(x,c_ast.ArrayDecl) and x.dim is not None),ext[0])
            ty,_,dims,attr=split_head(t); need=set(); tds=[]
            verb=ext is None
            if not verb and split_head(t)[1]:
                try:
                    de=env_of(rd(df),df,g); verb=same(e,de.var[n][0].type if isinstance(ext,c_ast.ArrayDecl) else de.var[n][0],ext.type if isinstance(ext,c_ast.ArrayDecl) else ext) and isinstance(ext,c_ast.ArrayDecl)==isinstance(de.var[n][0],c_ast.ArrayDecl)
                    if verb and isinstance(ext,c_ast.ArrayDecl) and ext.dim is not None and de.var[n][0].dim is not None and e.const(ext.dim)!=de.const(de.var[n][0].dim): verb=False
                except (KeyError,AttributeError,ValueError): verb=False
            if verb and cname==n and not (place.get('*typed') and '{' in t):
                body=t; b,r,lit=blob(g,mod,df,n); need={x for x,_ in r.values() if not x.startswith("@")}
                w=re.match(r"\s*(?:const\s+)?(?:u32|unsigned int)\s+(\w+)\s*\[\d*\]\s*=",body)
                z=b.rstrip(b"\0")
                wc=re.match(r"\s*(?:const\s+)?char\s+(\w+)\s*\[\d*\]\s*=\s*\{\s*\d",body)
                if (w and ext is None or wc) and len(z)>2 and not lit and all(c==0 or c in(9,10,13) or 32<=c<127 for c in z) and textlike(z):
                    body=f"{'const ' if re.match(r'\s*const',body) else ''}char {n}[{len(b)}] = {cstr(z)};\n"; need=set()
                elif w and not ({"u32"} & (set(e.td)|set(full.td))): body=re.sub(r"\bu32\b","unsigned int",body)
                tds=macros_for(df,body,text)+typedefs_for(df,re.sub(r'"(?:[^"\\]|\\.)*"',"",t),set(e.td)|set(full.td))
            else:
                b,r,lit=blob(g,mod,df,n); known=set(e.var)|set(e.fn)
                body,need=typed(full,cname,n,ext if ext is not None else de.var[n][0],b,r,lit,known,addrs(g,mod),attr)
            wide="*wide" in need; need=need-{"*wide"}
            if wide: text=re.sub(r"(?m)^(extern\b[^;,{}()\n]*\b"+cname+r")\s*\[\s*\w+\s*\]",r"\1[]",text)
            got[g,n]=dict(body=com+body,need=need,tds=tds,df=df,cname=cname,e=e,full=full)
          except Exception as x: raise SymError(n,f"{type(x).__name__} {x}")
    order=[]; seen=set()
    allnames=list(dict.fromkeys(n for g in G for n,_,_ in sorted(want.get(g,[]),key=lambda x:addrs(g,x[1]).get(x[0],0))))
    def visit(n,stack=()):
        if n in seen or n in stack: return
        for g in G:
            for m in sorted(got.get((g,n),{}).get("need",())):
                if m in allnames: visit(m,(*stack,n))
        if n not in seen: seen.add(n); order.append(n)
    for n in allnames: visit(n)
    def cond(parts):
        """[(f1 text|None, f2 text|None)] -> text"""
        out=[]; i=0
        while i<len(parts):
            a,b=parts[i]
            if not both: out.append((a or b)); i+=1; continue
            if a==b: out.append(a); i+=1; continue
            A=[];B=[]
            while i<len(parts) and parts[i][0]!=parts[i][1]:
                A+=[parts[i][0]] if parts[i][0] else []; B+=[parts[i][1]] if parts[i][1] else []; i+=1
            if A and B: out.append("#ifdef VERSION_F2\n"+"\n".join(B)+"#else\n"+"\n".join(A)+"#endif\n")
            elif B: out.append("#ifdef VERSION_F2\n"+"\n".join(B)+"#endif\n")
            else: out.append("#ifndef VERSION_F2\n"+"\n".join(A)+"#endif\n")
        return out
    res={}
    for where in ("top","end"):
        N=[n for n in order if place.get(n,"top")==where]
        if not N: res[where]=""; continue
        decl=collections.OrderedDict(); tds=collections.OrderedDict()
        for g in G:
            done=set()
            for n in N:
                x=got.get((g,n))
                if not x: continue
                for t in x["tds"]: tds.setdefault(t,{})[g]=1
                env=x["e"] if where=="top" else x["full"]
                for m in sorted(x["need"]):
                    c=env.asm.get(m,m)
                    if m in done or c in env.var or c in env.fn: continue
                    if m in x["full"].fn: d=" ".join(x["full"].decl[m].split()); d=re.sub(r"^(asm|inline)\s+","",d)
                    else:
                        d=outside_decl(x["df"],m)
                        if d is None:
                            y=symkind(g,want[g][0][1]).get(m)
                            if y is None: raise SymError(n,f"nothing declares {m}")
                            d=f"{rettype(g,want[g][0][1],m)} {m}();" if y==2 else f"extern unsigned char {m}[];"
                        ids=set(re.findall(r"[A-Za-z_]\w*",re.sub(r"/\*.*?\*/","",d)))-{m,"extern","const","void","unsigned","signed","char","short","int","long","float","double","struct","volatile","static"}
                        if any(i not in x["full"].td for i in ids): d=f"void {m}();" if "(" in d else f"extern unsigned char {m}[];"
                    decl.setdefault(d,{})[g]=1
                done.add(n)
        parts=cond([(t if "f1" in v else None,t if "f2" in v else None) for t,v in tds.items()])
        D=cond([(d+"\n" if "f1" in v else None,d+"\n" if "f2" in v else None) for d,v in sorted(decl.items(),key=lambda kv:(sorted(kv[1]),kv[0]))])
        D="".join(D).replace("\n\nextern","\nextern").replace("\n\nvoid","\nvoid")
        T=cond([(got.get(("f1",n),{}).get("body"),got.get(("f2",n),{}).get("body")) for n in N])
        T="\n".join(T)
        for m in re.finditer(r"extern ([\w ]+?) (\**)(\w+)\[\];",D): T=re.sub(r"\("+re.escape(m[1])+r" "+re.escape(m[2])+r"\*\)"+m[3]+r"\b",m[3],T)
        if where=="end" and place.get("*note"): T=NOTE+"\n"+T
        res[where]="\n".join([*parts,*([D] if D else []),T])
    res={k:v.replace("= \n","=\n") for k,v in res.items()}; new=text
    if res["end"]: new=new.rstrip("\n")+"\n\n"+res["end"]
    if res["top"]:
        head,rest=new[:cut],new[cut:]
        for n in order:                                  # the table replaces its extern
            if place.get(n,"top")!="top" or any((g,n) not in got for g in G): continue
            head=re.sub(r"(?m)^extern\b[^;,{}()\n]*\b"+re.escape(got[G[0],n]["cname"])+r"\s*(?:\[[^\]\n]*\]\s*)*;[ \t]*\n","",head,count=1) if order_ok(head,n,res["top"],res["top"]) else head
        new=head.rstrip("\n")+"\n\n"+res["top"].rstrip("\n")+"\n\n"+rest.lstrip("\n")
    if gccflag(new): 
        l,r=new.split("\n",1); new=l+" -fdata-sections\n"+r
    return new
def order_ok(head,n,block,_):
    """the extern can go only when nothing before the table needs it"""
    i=re.search(r"\b"+re.escape(n)+r"\b(?=[^;\n]*=)",block); first=re.search(r"\b"+re.escape(n)+r"\b",block)
    return bool(i and first and first.start()>=block.rfind("\n",0,i.start())) and len(re.findall(r"\b"+re.escape(n)+r"\b",head))==1
def gccflag(t): l=t.split("\n",1)[0]; return l.startswith("// cc: ee-gcc") and "-fdata-sections" not in l
def cft(text,g):
    m=re.match(r"\s*//\s*cc:\s*(\S+)\s*(.*)$",text.split("\n",1)[0])
    if m: return m[1],m[2]
    c=build.VERSIONS[g]["compiler"]; return c["cc"],c["flags"]
build.compiler_for_text=cft
BUD=int(os.environ.get("BUD",70))
def process(a):
    src,want=a; orig=rd(src); both=folders.owner(src)==folders.BOTH; G=["f1","f2"] if both else [folders.owner(src)]
    log=[]; base={}
    try:
        for g in G:
            bt=orig
            if gccflag(bt): l_,r_=bt.split("\n",1); bt=l_+" -fdata-sections\n"+r_
            s,err=compiled(bt,src,g)
            if s is None: return src,{},["baseline: "+err]
            base[g]=s
        t0=time.time(); users=collections.defaultdict(set)
        for g in G:
            for f,(_,R) in base[g].items():
                for _,_,m in R:
                    if isinstance(m,str): users[f].add(m)
        names=list(dict.fromkeys(n for L in want.values() for n,_,_ in L)); place={n:"top" for n in names}; t=None; ok={}
        def sub(S): return {g:[x for x in L if x[0] in S] for g,L in want.items()}
        def attempt(place):
            try: t=build_text(src,orig,sub(place),place)
            except SymError as x: return None,"sym",x.args
            except Exception as x: return None,"other",traceback.format_exc()[-500:]
            for g in G:
                s,err=compiled(t,src,g)
                if s is None: return None,"compile",err
                if d:=differs(base[g],s): return None,"code",(d,g)
            return t,"",""
        def down(n,why):
            if place.get(n)=="top":
                place[n]="end"
                if why.startswith("changes"): place["*note"]="x"
            elif n in place: del place[n]; log.append(f"{n}: {why}")
        for _ in range(60):
            if not [n for n in place if n[0]!="*"] or time.time()-t0>BUD: break
            t,kind,x=attempt(place)
            if t: break
            if kind=="sym": place.pop(x[0],None); log.append(f"{x[0]}: {x[1]}"); continue
            if kind=="code":
                hit={n for f in x[0] if isinstance(f,str) for n in users[f] if n in place}
                if hit:
                    for n in hit: down(n,"changes "+str(x[0][:3]))
                    continue
            if kind=="compile":
                if "illegal implicit conversion" in x and not place.get("*typed"): place["*typed"]="x"; continue
                ids=[w for w in re.findall(r"[A-Za-z_]\w+",x) if w in place]
                if ids: down(ids[0],"compile "+x[:300]); continue
            log.append(f"stuck {kind}: {x}"); break
        if not t and place and time.time()-t0<BUD:
            cur={}; tt=None
            def grow(chunk):
                nonlocal cur,tt
                if time.time()-t0>BUD*2: return
                for pl in ("top","end"):
                    trial={**cur,**{n:pl for n in chunk}}; t2,k2,e2=attempt(trial)
                    if t2: cur,tt=trial,t2; return
                if len(chunk)==1: log.append(f"{chunk[0]}: {k2} {e2}"); return
                h=len(chunk)//2; grow(chunk[:h]); grow(chunk[h:])
            note=place.pop("*note",None); ty=place.pop("*typed",None); cur={"*typed":"x"} if ty else {}; grow(list(place)); place,t=cur,tt
        if t: ok={n:v for n,v in place.items() if n[0]!="*"}
        if ok: Path(src).write_text(t,errors="surrogateescape")
        return src,ok,log
    except Exception as x: 
        Path(src).write_text(orig,errors="surrogateescape"); return src,{},["crash "+traceback.format_exc()[-700:]]
def main():
    ap=argparse.ArgumentParser(); ap.add_argument("--only",default="."); ap.add_argument("--jobs",type=int,default=8); ap.add_argument("--held",action="store_true"); a=ap.parse_args()
    W=collections.defaultdict(lambda:collections.defaultdict(list)); D={}; sizes={}
    extra=json.loads(Path("../linkdata/owners.json").read_text()) if Path("../linkdata/owners.json").exists() else {}
    for g in ELF:
        P,res=decide(ELF[g]); D[g]=res
        for (mod,n),r in res.items():
            o=r.get("owner") or extra.get(f"{g}:{mod}:{n}")
            if f"{g}:{mod}:{n}" in NOTOWNED: continue
            if not r["datafile"] or not o or r["source"].endswith(".vu") or (HOLD.search(o) and not a.held) or not re.search(a.only,o): continue
            if folders.program_of(o)!=mod or not o.endswith(".c"): continue
            W[o][g].append((n,mod,r["source"])); sizes[g,n]=r["size"]
    from multiprocessing import Pool
    T0=time.time(); out={}; jobs=[(s,{g:L for g,L in w.items()}) for s,w in W.items()]; jobs.sort(key=lambda j:-sum(map(len,j[1].values())))
    want=sum(sizes[g,n] for s,w in jobs for g in w for n,_,_ in w[g]); done=0
    with Pool(a.jobs,maxtasksperchild=20) as p:
        for src,ok,log in p.imap_unordered(process,jobs):
            print(f"{time.time()-T0:.0f}s {src} {len(ok)}/{len({n for L in W[src].values() for n,_,_ in L})}",file=sys.stderr,flush=True)
            w=dict(W[src]); out[src]=dict(ok=ok,log=log,want=w); done+=sum(sizes[g,n] for g in w for n,_,_ in w[g] if n in ok)
    Path("../linkdata/moved.json").write_text(json.dumps(out,indent=1))
    print("files",len(jobs),"bytes wanted",want,"moved",done)
    for s,x in out.items():
        n=len({y[0] for L in x["want"].values() for y in L})
        if len(x["ok"])<n: print(s,f"{len(x['ok'])}/{n}",*[l.replace("\n"," ")[:330] for l in x["log"][:3]],sep="\n    ")
if __name__=="__main__": main()
