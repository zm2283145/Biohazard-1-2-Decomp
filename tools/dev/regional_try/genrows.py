"""genrows.py VERSION SOURCE...: from the draft tree, find where each function of a regional source sits on the disc and print
the rows its address list needs. Needs the compilers link in the draft."""
import sys,os,re,json,struct,subprocess,collections
from pathlib import Path
DR=Path("../sdata/draft").resolve(); os.chdir(DR); sys.path.insert(0,str(DR/"tools"))
import region_only as ro, build, mwo_sections, csv
from outbreak_regions import VERSIONS, loaded_sections
ro.OUT=DR/"build/regional_gen"
ver=sys.argv[1]; retail=loaded_sections(ver); rows=ro.listed(ver); known={r["name"]:r["address"] for r in rows if not r["name"].startswith(".")}
objs=json.load(open(f"config/progress/{ver}.objects.json"))["modules"]; on={}; oa=collections.defaultdict(set)
for m,g in objs.items():
    for x in g["matches"]: on.setdefault(x["name"],{})[m]=x["address"]
starts=collections.defaultdict(dict)
for r in csv.DictReader(open(f"config/progress/{ver}.functions.csv")): starts[r["module"]][int(r["address"],16)]=(int(r["size"]),r["status"])
out=[];new={}
for src in sys.argv[2:]:
    o=ro.compile_source(ver,src); secs=dict(mwo_sections.sections(o)); rel=collections.defaultdict(list); sec=None
    st={}; names=[x for x,_ in mwo_sections.sections(o)]; idx={}
    for l in subprocess.run([build.CROSS+"readelf","-SW",str(o)],capture_output=True,text=True).stdout.splitlines():
        if q:=re.match(r"\s*\[\s*(\d+)\] (\S+)",l): idx[q[1]]=q[2]
    for l in subprocess.run([build.CROSS+"readelf","-sW",str(o)],capture_output=True,text=True).stdout.splitlines():
        p=l.split()
        if len(p)>=8 and p[0][:-1].isdigit(): st[p[7]]=p
    for l in subprocess.run([build.CROSS+"readelf","-rW",str(o)],capture_output=True,text=True).stdout.splitlines():
        if q:=re.match(r"Relocation section '\.rel(\S+)'",l): sec=q[1]
        elif re.match(r"^[0-9a-f]{8} ",l): c=l.split(); rel[sec].append((int(c[0],16),c[2],c[4]))
    for s in secs:
        if not s.startswith(".text."): continue
        b=mwo_sections.section_bytes(o,s); w=list(struct.unpack(f"<{len(b)//4}I",b))
        while w and w[-1]==0: w.pop()
        mask=[0xffffffff]*len(w)
        for a,k,n in rel[s]: mask[a//4]=0xFC000000 if k=="R_MIPS_26" else 0xffff0000
        hits=[]
        for m,g in starts.items():
            if m not in retail: continue
            base,text,data=retail[m]
            for a,(z,status) in g.items():
                if z<len(w)*4: continue
                t=struct.unpack_from(f"<{len(w)}I",text,a-base)
                if all((x^y)&k==0 for x,y,k in zip(w,t,mask)) and not any(text[a-base+len(w)*4:a-base+z]): hits.append((m,a,status))
        fn=s[6:]
        if len(hits)!=1: print("#",src,fn,"fits",len(hits),[(m,hex(a),q) for m,a,q in hits]); 
        if not hits:
            for mm,x in on.get(fn,{}).items(): print("# counted already",fn,mm,hex(x)); out.append((mm,x,fn,src))
            continue
        free=[h for h in hits if h[2]=="original"] or hits
        want="single" if "offline" in src else "netaq" if "/online/" in src else "demo"; free=[h for h in free if h[0]==want] or free
        m,a,status=free[0]
        if fn in known and known[fn]!=a: print("# CONFLICT listed",fn,hex(known[fn]),hex(a))
        for mm,x in on.get(fn,{}).items():
            if x!=a: print("# CONFLICT object",fn,mm,hex(x),hex(a))
        if fn not in known: out.append((m,a,fn,src))
        elif not any(r["name"]==fn and r["source"] for r in rows): print("# label only so far:",fn)
        base,text,data=retail[m]; hi={}
        T=lambda i: struct.unpack_from("<I",text,a-base+i*4)[0]
        for at,k,n in rel[s]:
            i=at//4; x=T(i); y=w[i]
            if k=="R_MIPS_26": v=((x&0x3ffffff)<<2)-((y&0x3ffffff)<<2)
            elif k=="R_MIPS_HI16": hi.setdefault(n,[]).append((x&0xffff,y&0xffff)); continue
            elif k=="R_MIPS_LO16":
                if not hi.get(n): print("# no hi",fn,n); continue
                h=hi[n][-1]; f=lambda q:(q^0x8000)-0x8000
                v=((h[0]<<16)+f(x&0xffff))-((h[1]<<16)+f(y&0xffff))
            else: print("# reloc",k,fn,n); continue
            if n in st and st[n][6] in idx and not idx[st[n][6]].startswith(".text"):
                v-=int(st[n][1],16); n=idx[st[n][6]]
            if (e:=new.get((n,src if n.startswith(".") else ""))) and e[0]!=v: print("# CONFLICT two",n,hex(e[0]),hex(v),"in",fn,"+%x"%at)
            new.setdefault((n,src if n.startswith(".") else ""),(v,m))
for (n,src),(v,m) in new.items():
    if any(x[2]==n for x in out): 
        if [x[1] for x in out if x[2]==n]!=[v]: print("# CONFLICT fn",n,hex(v))
        continue
    if n in known:
        if known[n]!=v: print("# CONFLICT listed",n,hex(known[n]),hex(v))
        continue
    if not src and n in on:
        if v not in on[n].values(): print("# CONFLICT object",n,{k:hex(z) for k,z in on[n].items()},hex(v))
        if m in on[n] or "main" in on[n]: continue
    inside=lambda q: q in retail and retail[q][0]<=v<retail[q][0]+len(retail[q][1])+len(retail[q][2])
    mod=m if inside(m) or v>=retail[m][0] else next((q for q in ("main","submain","single") if inside(q)),"main")
    out.append((mod,v,n,src))
for m,a,n,s in sorted(out): print(f"{m},0x{a:X},{n},{s}")