"""gvar.py VERSION SRC FUNC=ADDR FILE: var.py for ee-gcc or mwcc regional sources of the main program, from the draft tree."""
import sys,os,re,struct,subprocess,difflib
from pathlib import Path
DR=Path("../sdata/draft").resolve(); av=sys.argv[1:]
HERE=Path.cwd(); sys.argv=["modt.py","main"]; sys.path[:0]=["../sdata","tools"]
import modt as T, region_only as ro, build
ver,src,fa,vf=av; fn,ad=fa.split("="); ad=int(ad,16); base,text,data=ro.loaded_sections(ver)["main"]
S=(DR/src).read_text(); W=[l.split(",") for l in open(f"config/progress/{ver}.functions.csv")]
size=[int(r[2]) for r in W if r[0]=="main" and int(r[1],16)==ad][0]
t=T.trim(struct.unpack(f"<{size//4}I",text[ad-base:ad-base+size]))
names={r["address"]:r["name"] for r in ro.listed(ver) if r["module"]=="main"}
ro.ROOT=DR; build.ROOT=DR; ro.OUT=Path("/tmp/gvar"); os.chdir(DR)
import eegcc
for a in ("ROOT",):
    if hasattr(eegcc,a): setattr(eegcc,a,DR)
def func(s,h=None): return re.search(r"^[A-Za-z_][^\n;=]*\b"+re.escape(fn)+r"\([^;{]*\)\s*\{\n",s,re.M).start()
P=re.split(r"^=== (.*)\n",open(HERE/vf).read(),flags=re.M)[1:]
for n,(name,body) in enumerate(zip(P[::2],P[1::2])):
    g={"s":S}
    def r(a,b,k=1):
        assert a in g["s"],a; g["s"]=g["s"].replace(a,b,k)
    def f(a,b):
        i=func(g["s"]); e=g["s"].index("\n}\n",i); x=g["s"][i:e]; assert a in x,a; g["s"]=g["s"][:i]+x.replace(a,b)+g["s"][e:]
    try: exec(body,dict(r=r,f=f))
    except AssertionError as e: print(name,": no text",str(e)[:80]); continue
    p=(DR/src).parent/f"zv_g{os.getpid()}_{n}.c"; p.write_text(g["s"])
    try: o=ro.compile_source(ver,str(p.relative_to(DR)))
    except SystemExit as e: print(name,": error",str(e)[-300:]); continue
    finally: p.unlink()
    d=subprocess.run([build.CROSS+"objdump","-drz","-j",".text."+fn,str(o)],capture_output=True,text=True).stdout
    c=[];rel={}
    for l in d.splitlines():
        if m:=re.match(r"\s*([0-9a-f]+):\t([0-9a-f]{8}) ",l): c.append(int(m[2],16))
        elif m:=re.match(r"\s+([0-9a-f]+): (R_MIPS\S+)\s+(\S+)",l): rel[int(m[1],16)//4]=(m[2],m[3],"")
    if not c: print(name,": no code",d[:200]); continue
    c=T.trim(c); rl={k:v for k,v in rel.items() if v[0]!="R_MIPS_GPREL16"}; q=T.diff([x&(0xffff0000 if k in rel and rel[k][0]!="R_MIPS_26" else ~0) for k,x in enumerate(c)],rl,[x&(0xffff0000 if k in rel and rel[k][0]!="R_MIPS_26" else ~0) for k,x in enumerate(t)])
    print(name,":",q if q is not None else f"size {len(c)*4} for {len(t)*4}")
    x=T.text(c,rel,0,{}); y=T.text(t,None,ad,names); D=[]
    for tag,a,b,k,l in difflib.SequenceMatcher(None,[i[0] for i in x],[i[0] for i in y],False).get_opcodes():
        if tag!="equal": D+=["- "+i[0]+"  "+i[1] for i in x[a:b]]+["+ "+i[0]+"  "+i[1] for i in y[k:l]]
        elif os.environ.get("ALL"): D+=["  "+i[0]+"  "+i[1] for i in y[k:l]]
    if (z:=int(os.environ.get("SHOW","0"))) and D: print("\n".join(D[:z]))