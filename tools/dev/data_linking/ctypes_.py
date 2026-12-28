"""ctypes_.py: type environment of a C file for one game (pycparser on its declarations), and initializers from bytes."""
import re,struct,subprocess,sys,copy
sys.path.insert(0,"../linkdata/pyc"); sys.path.insert(0,"../linkdata")
from pycparser import c_parser,c_ast,c_generator
from cparse import items
GEN=c_generator.CGenerator()
def pre(text_or_path,g,extra=()):
    r=subprocess.run(["cpp","-P","-nostdinc","-undef","-Iinclude","-I.","-idirafter","../linkdata/inc",f"-DVERSION_{g.upper()}",*extra,text_or_path],capture_output=True,text=True,errors="surrogateescape")
    if "fatal" in r.stderr: raise ValueError("cpp "+r.stderr[-200:])
    return r.stdout
def clean(s):
    s=re.sub(r"__attribute__\s*\(\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)\)","",s)
    return re.sub(r"\b(__inline__|__inline|__extension__|__volatile__|inline|__signed__)\b","",s)
def decls(src,g):
    first=open(src,errors="replace").readline()
    out=[]
    for k,n,t in items(clean(pre(src,g,re.findall(r"-I\S+",first) if "cc:" in first else ()))):
        if k in("comment","blank","pp"): continue
        if k=="func":
            if re.match(r"\s*(static\s+)?asm\b",t): continue
            t=t[:t.index("{")].rstrip()+";\n" if "{" in t else t
        elif k=="def": t=re.sub(r"\s*=.*","",t,count=1,flags=re.S)+";\n"
        out.append(t)
    return out
PRE="typedef int __builtin_va_list; typedef int va_list; typedef unsigned int size_t; typedef int wchar_t;\n"
class Env:
    def __init__(s,src,g):
        s.gcc=open(src,errors="replace").readline().startswith("// cc: ee-gcc"); L=decls(src,g)
        s.tag={}; s.td={}; s.var={}; s.fn={}; s.text=L
        s.load(PRE+"".join(L),L)
    def load(s,text,L):
        text=re.sub(r"\b(unsigned |signed )?__int128\b|\b(unsigned )?int\s+__int128","__q",text); text="typedef struct { unsigned int w[4]; } __q;"+text
        for td in ("size_t","va_list","wchar_t"):
            if re.search(r"typedef[^;]*\b"+td+r"\s*;",text[len(PRE)+44:]): text=text.replace(re.search(r"typedef \S+ ?\S* "+td+";",PRE)[0],"",1)
        ast=c_parser.CParser().parse(text)
        for x in ast.ext:
            s.tags(x)
            if isinstance(x,c_ast.Typedef): s.td[x.name]=x.type
            elif isinstance(x,c_ast.Decl) and x.name:
                if isinstance(x.type,c_ast.FuncDecl): s.fn[x.name]=x
                else: s.var.setdefault(x.name,[]).append(x.type)
    def tags(s,n):
        if isinstance(n,(c_ast.Struct,c_ast.Union)) and n.name and n.decls: s.tag[n.name]=n
        for _,c in n.children(): s.tags(c)
    def resolve(s,t):
        while True:
            if isinstance(t,c_ast.TypeDecl): t=t.type; continue
            if isinstance(t,c_ast.IdentifierType) and len(t.names)==1 and t.names[0] in s.td: t=s.td[t.names[0]]; continue
            if isinstance(t,(c_ast.Struct,c_ast.Union)) and not t.decls:
                if t.name not in s.tag: raise ValueError("opaque "+str(t.name))
                t=s.tag[t.name]; continue
            return t
    def const(s,e):
        if isinstance(e,c_ast.Constant): return int(e.value.rstrip("uUlL"),0)
        if isinstance(e,c_ast.BinaryOp):
            a,b=s.const(e.left),s.const(e.right); return {"+":a+b,"-":a-b,"*":a*b,"/":a//b if b else 0,"<<":a<<b if b<64 else 0}[e.op]
        if isinstance(e,c_ast.UnaryOp) and e.op=="sizeof": return s.layout(e.expr.type)[0]
        raise ValueError("const")
    def scalar(s,t):
        n=" ".join(sorted(t.names)); u="unsigned" in n
        if "char" in n: return ("char" if n=="char" else "uchar" if u else "schar",1)
        if "short" in n: return ("int",2,u)
        if "float" in n: return ("float",4)
        if "double" in n: return ("double",8)
        if n.count("long")>=2 or ("long" in n and s.gcc): return ("int",8,u)
        if n in("void","_Bool"): raise ValueError(n)
        return ("int",4,u)
    def layout(s,t):
        """(size, align)"""
        t=s.resolve(t)
        if isinstance(t,c_ast.PtrDecl): return 4,4
        if isinstance(t,c_ast.ArrayDecl):
            a,al=s.layout(t.type)
            if t.dim is None: raise ValueError("open array")
            return a*s.const(t.dim),al
        if isinstance(t,c_ast.IdentifierType): n=s.scalar(t)[1]; return n,n
        if isinstance(t,c_ast.Enum): return 4,4
        if isinstance(t,(c_ast.Struct,c_ast.Union)):
            off=0; al=1
            for o,sz,a,f in s.fields(t): off=max(off,o+sz); al=max(al,a)
            return (off+al-1)//al*al,al
        raise ValueError(type(t).__name__)
    def fields(s,t):
        off=0; out=[]
        for f in t.decls:
            if f.bitsize is not None: raise ValueError("bitfield")
            sz,a=s.layout(f.type)
            if isinstance(t,c_ast.Union): out.append((0,sz,a,f)); continue
            off=(off+a-1)//a*a; out.append((off,sz,a,f)); off+=sz
        return out
def ftext(b):
    v=struct.unpack("<f",b)[0]
    if v!=v or v in(float("inf"),float("-inf")): raise ValueError("nan")
    for p in range(1,18):
        r=f"{v:.{p}g}"
        if struct.pack("<f",float(r))==b: break
    else: raise ValueError("float")
    if "e" in r:
        q=f"{v:.12f}".rstrip("0"); 
        if struct.pack("<f",float(q))==b: r=q if not q.endswith(".") else q+"0"
        else: r=repr(float(r))
    if "." not in r and "e" not in r: r+=".0"
    if r.startswith("-0.0") and float(r)==0: return "-0.0f"
    return r+"f"
def cstr(b):
    if b"\0" in b: return cstr0(b)
    o='"'; last=False
    for c in b:
        if c in(34,92): o+="\\"+chr(c); last=False
        elif c==10: o+="\\n"; last=False
        elif 32<=c<127:
            o+=("" if not(last and 48<=c<=57) else '" "')+chr(c); last=False
        else: o+=f"\\{c:03o}"; last=False
    return o+'"'
def cstr0(z):
    """text with NULs inside: one literal for each string"""
    out=[]
    for m in re.finditer(rb"[^\0]+\0*|^\0+",z):
        x=m[0].rstrip(b"\0"); k=len(m[0])-len(x); out.append(cstr(x)[:-1]+"\\0"*k+'"')
    return "\n    "+"\n    ".join(out)
class Emit:
    """val(type,off) -> nested lists of text"""
    def __init__(s,env,b,rel,lit,named,addr):
        s.e=env; s.b=b; s.rel=rel; s.lit=lit; s.names=set(); s.known=named; s.addr=addr
    def val(s,t,o,dim=None):
        e=s.e; r=e.resolve(t)
        if isinstance(r,c_ast.ArrayDecl):
            n=dim if dim is not None else e.const(r.dim); el=e.resolve(r.type); sz=e.layout(r.type)[0]
            if isinstance(el,c_ast.IdentifierType) and e.scalar(el)[0]=="char" and not any(o<=x<o+n for x in s.rel):
                raw=s.b[o:o+n]; z=raw.rstrip(b"\0")
                S=[x for x in z.split(b"\0") if x]
                if b"\0" in z and all(c==0 or 127>c>=32 or c in(9,10,13,27) for c in z) and len([x for x in S if len(x)>2])*2>len(S): return cstr0(z)
                if b"\0" not in z and (len(z)<n or n==0) and (z or n>1) and all(c>=32 or c in(9,10,13,27) for c in z): return cstr(z)
            return [s.val(r.type,o+i*sz) for i in range(n)]
        if isinstance(r,c_ast.Struct):
            out=[]; at=0
            for fo,sz,_,f in e.fields(r):
                if any(s.b[o+at:o+fo]): raise ValueError("nonzero padding")
                out.append(s.val(f.type,o+fo)); at=fo+sz
            if any(s.b[o+at:o+e.layout(r)[0]]): raise ValueError("nonzero padding")
            return out
        if isinstance(r,c_ast.Union): 
            fo,sz,_,f=e.fields(r)[0]
            if any(s.b[o+sz:o+e.layout(r)[0]]): raise ValueError("union tail")
            return [s.val(f.type,o)]
        if isinstance(r,c_ast.PtrDecl):
            v=struct.unpack_from("<I",s.b,o)[0]; fnp=isinstance(e.resolve(r.type) if not isinstance(r.type,c_ast.FuncDecl) else r.type,c_ast.FuncDecl)
            if o in s.rel:
                nm,add=s.rel[o]
                if nm in s.lit: return cstr(s.lit[nm]) if s.ischar(r.type) else "("+s.tt(r)+")"+cstr(s.lit[nm])
                s.names.add(nm); known=nm in s.known
                if add: return f"({s.tt(r)})(({'u8' if 'u8' in e.td else 'unsigned char'} *){nm} + {add:#x})"
                if fnp:
                    fd=r.type if isinstance(r.type,c_ast.FuncDecl) else e.resolve(r.type)
                    f=e.fn.get(nm)
                    if fd.args is None and (f is None or GEN.visit(s.bare(f.type.type))==GEN.visit(s.bare(fd.type))): return nm
                    return f"({s.tt(r)}){nm}"
                vt=e.var.get(nm,[None])[0]
                if isinstance(vt,c_ast.ArrayDecl) and GEN.visit(s.bare(vt.type))==GEN.visit(s.bare(r.type)): return nm
                return f"({s.tt(r)}){nm}"
            return "NULL" if v==0 and not e.gcc else "0" if v==0 else f"({s.tt(r)}){v:#x}"
        sc=("int",4,True) if isinstance(r,c_ast.Enum) else e.scalar(r); n=sc[1]
        if o in s.rel and n==4 and sc[0]=="int":
            nm,add=s.rel[o]; s.names.add(nm)
            if nm in s.lit: raise ValueError("literal in integer")
            ty=("u32" if "u32" in e.td else "unsigned int") if sc[2] else ("s32" if "s32" in e.td else "int")
            return f"({ty}){nm}"+(f" + {add:#x}" if add else "")
        for x in range(o-3,o+n):
            if x in s.rel:                      # a number the word form took for an address
                nm,add=s.rel[x]; a=s.addr.get(nm)
                if a is None: raise ValueError("pointer in narrow field")
                w=struct.pack("<I",a+add); s.b=s.b[:x]+w+s.b[x+4:]; del s.rel[x]; s.bogus=True
        raw=s.b[o:o+n]
        if sc[0]=="float": return ftext(raw)
        if sc[0]=="double": return repr(struct.unpack("<d",raw)[0])
        if sc[0] in("char","schar"): v=raw[0]-256*(raw[0]>127); return str(v)
        if sc[0]=="uchar": return str(raw[0]) if raw[0]<10 else f"0x{raw[0]:02X}"
        v=int.from_bytes(raw,"little",signed=not sc[2])
        return str(v) if abs(v)<4096 or not sc[2] and abs(v)<100000 else (f"0x{v:X}" if v>=0 else str(v))
    def bare(s,t):
        t=copy.deepcopy(t); x=t
        while not isinstance(x,c_ast.TypeDecl) and hasattr(x,"type"): x=x.type
        if isinstance(x,c_ast.TypeDecl): x.declname=None
        return t
    def ischar(s,t):
        t=s.e.resolve(t); return isinstance(t,c_ast.IdentifierType) and s.e.scalar(t)[0]=="char"
    def tt(s,ptr):
        return GEN.visit(c_ast.Typename(None,[],None,s.bare(ptr))).replace("* ","*")
def fmt(v,ind=4,width=116):
    """nested value -> lines"""
    def one(x): return x if isinstance(x,str) else "{ "+", ".join(map(one,x))+" }"
    def lines(x,ind):
        t=one(x)
        if isinstance(x,str): return [" "*ind+t+","]
        if ind+len(t)<=width: return [" "*ind+t+","]
        return [" "*ind+"{",*body(x,ind+4)," "*ind+"},"]
    def body(L,ind):
        if L and all(isinstance(x,str) for x in L):
            out=[]; cur=" "*ind
            for x in L:
                if len(cur)+len(x)+2>width+3 and cur.strip(): out.append(cur.rstrip()); cur=" "*ind
                cur+=x+", "
            return out+[cur.rstrip()]
        return [l for x in L for l in lines(x,ind)]
    return v if isinstance(v,str) else None if v is None else "{\n"+"\n".join(body(v,ind))+"\n}"
