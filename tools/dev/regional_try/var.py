"""var.py REG SRC FUNC=ADDR FILE: FILE holds variants, separated by lines '=== name'; each is python: s = edit(s). Prints the score of each."""
import sys,re,os
av=sys.argv[1:]; sys.argv=["modt.py",os.environ.get("MOD","demo")]; sys.path.insert(0,"../sdata")
import modt as T, concurrent.futures as cf, difflib
reg,src,fa,vf=av[:4]; fn,ad=fa.split("="); ad=int(ad,16); v=T.K[reg]; _,un=T.opened(v); t=un[ad]; S=(T.DR/src).read_text(); d=(T.DR/src).parent
def run(z):
    n,(name,body)=z; g={"s":S,"re":re}
    def r(a,b,k=1):
        assert g["s"].count(a)>=1,a; g["s"]=g["s"].replace(a,b,k)
    m=re.search(r"^[A-Za-z_][^\n;=]*\b"+re.escape(fn)+r"\([^;{]*\)\s*\{\n",S,re.M)
    def f(a,b):
        i=re.search(r"^[A-Za-z_][^\n;=]*\b"+re.escape(fn)+r"\([^;{]*\)\s*\{\n",g["s"],re.M).start(); e=g["s"].index("\n}\n",i); x=g["s"][i:e]; assert a in x,a; g["s"]=g["s"][:i]+x.replace(a,b)+g["s"][e:]
    g.update(r=r,f=f)
    try: exec(body,g)
    except AssertionError as e: return name,"no text: %s"%e,""
    p=d/f"zv_{os.getpid()}_{n}.c"; p.write_text(g["s"])
    try: _,o,e=T.comp(str(p.relative_to(T.DR)),v)
    finally: p.unlink()
    if o is None: return name,"error "+e[:300],""
    c,rel=o[fn]; q=T.diff(c,rel,t)
    x=T.text(c,rel,0,{}); y=T.text(t,None,ad,{}); D=[]
    for tag,a,b,k,l in difflib.SequenceMatcher(None,[i[0] for i in x],[i[0] for i in y],False).get_opcodes():
        if tag!="equal": D+=["- "+i[0]+"  "+i[1] for i in x[a:b]]+["+ "+i[0]+"  "+i[1] for i in y[k:l]]
    return name,q if q is not None else f"size {len(c)*4} for {len(t)*4}","\n".join(D[:int(os.environ.get("SHOW","0"))])
P=re.split(r"^=== (.*)\n",open(vf).read(),flags=re.M)[1:]
with cf.ThreadPoolExecutor(8) as ex:
    for n,q,D in ex.map(run,enumerate(zip(P[::2],P[1::2]))): print(n,":",q); D and print(D)