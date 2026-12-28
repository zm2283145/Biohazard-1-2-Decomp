import sys
fn,vf,name,p=sys.argv[1:5]; s=open(p).read(); w=open(vf).read()
z=w[w.index("=== %s\n"%name):].split("\n")[1]
i=s.index(fn); e=s.index("\n}\n",i)+1; x=s[i:e]
def f(a,b):
    global x
    assert x.count(a)==1,(x.count(a),a[:60]); x=x.replace(a,b)
def r(a,b):
    global s
    raise SystemExit("file scope edit")
eval("["+z.replace("; f(",", f(")+"]"); open(p,"w").write(s[:i]+x+s[e:])