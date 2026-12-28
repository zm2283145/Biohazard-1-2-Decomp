"""modt.py MODULE [-s SRC_SUBSTRING] [-r US1a,US1b..] [-v NAME[@REG]] [-n MIN]: compile every source of a small program from the
draft tree for the regional discs and list each open function with what fits it or comes nearest. Scratch only."""
import sys,os,re,csv,json,struct,subprocess,collections,difflib,pickle,argparse
import concurrent.futures as cf
sys.path[:0]=["tools"]
import rabbitizer as R
import region_only as ro, build, mwo_sections, region_objects
from region_functions import function_starts
from pathlib import Path
p=argparse.ArgumentParser(); p.add_argument("mod"); p.add_argument("-s",default=""); p.add_argument("-r",default=""); p.add_argument("-v",action="append",default=[]); p.add_argument("-n",type=int,default=0); p.add_argument("-x",default=""); p.add_argument("-c",type=int,default=2); p.add_argument("-j",type=int,default=6)
A=p.parse_args(); M=A.mod
HERE=Path.cwd(); DR=(HERE/"../sdata/draft").resolve(); build.ROOT=DR
K=dict(US1a="SLUS_207.65_v1.01",US1b="SLUS_207.65_v2.00",PAL1="SLES_515.89",US2="SLUS_209.84",PAL2="SLES_533.19")
regs=[k for k in K if (not A.r or k in A.r.split(",")) and M in ro.VERSIONS[K[k]]["sizes"]]
def trim(ws):
    ws=list(ws)
    while ws and ws[-1]==0: ws.pop()
    return ws
def opened(v):
    doc=json.load(open(f"config/progress/{v}.objects.json"))["modules"].get(M,{"matches":[]})["matches"]
    done={x["address"] for x in doc}; names={}
    for m in ("main","submain","single",M):
        for x in json.load(open(f"config/progress/{v}.objects.json"))["modules"].get(m,{"matches":[]})["matches"]: names[x["address"]]=x["name"]
    for r in ro.listed(v):
        if not r["name"].startswith(".") and r["module"] in("main","submain","single",M):
            names[r["address"]]=r["name"]
            if r["source"] and r["module"]==M: done.add(r["address"])
    base,text,data=ro.loaded_sections(v)[M]; un={}
    for r in csv.DictReader(open(f"config/progress/{v}.functions.csv",newline="")):
        a=int(r["address"],16)
        if r["module"]==M and a not in done and r["status"]=="original": un[a]=trim(struct.unpack(f"<{int(r['size'])//4}I",text[a-base:a-base+int(r["size"])]))
    return names,un
def comp(src,v):
    spec=ro.VERSIONS[v]; game=spec["game"]; cc,fl=build.compiler_for(DR/src,game)
    if v=="SLES_533.19" and cc=="mwcps2-3.0b38-030307": cc="mwcps2-3.0b52-030722"
    fl=re.sub(r"-sdatathreshold\s+\S+","",fl)+" -sdatathreshold 0"
    df=[f"-DVERSION_{game.upper()}"]+list(ro.DEFINES[game,spec["region"]])+A.x.split()
    if v.endswith("v2.00"): df.append("-DVERSION_F1_US_200")
    t=Path("/tmp/modt")/v; t.mkdir(parents=True,exist_ok=True); s=src.replace("/","_"); r=t/(s+".r.o"); o=t/(s+".o"); cd=(HERE/"tools/compilers").resolve()
    x=build.run_mwcc(cd,cc,cd/cc/"mwccps2.exe",fl,df,r,src,dict(os.environ,MWCIncludes="."))
    if x.returncode: return src,None,(x.stdout+x.stderr)[:500]
    mwo_sections.rename(r,o); mwo_sections.rename_to_symbols(o); rel={}; sec=None
    for l in subprocess.run([build.CROSS+"readelf","-rW",str(o)],capture_output=True,text=True).stdout.splitlines():
        if q:=re.match(r"Relocation section '\.rel(\S+)'",l): sec=q[1]
        elif re.match(r"^[0-9a-f]{8} ",l): c=l.split(); rel.setdefault(sec,{})[int(c[0],16)//4]=(c[2],c[4] if len(c)>4 else "",c[6] if len(c)>6 else "")
    out={}
    for s,_ in mwo_sections.sections(o):
        if s.startswith(".text."): b=mwo_sections.section_bytes(o,s); out[s[6:]]=(trim(struct.unpack(f"<{len(b)//4}I",b)),rel.get(s,{}))
    return src,out,""
def diff(c,rel,t):
    if len(c)!=len(t): return None
    e=0
    for j,(x,y) in enumerate(zip(c,t)):
        if j in rel: m=0xFC000000 if rel[j][0]=="R_MIPS_26" else 0xFFFF0000; x&=m; y&=m
        e+=x!=y
    return e
key=lambda ws:[(w>>26,w&63 if w>>26==0 else 0) for w in ws]
def text(ws,rel,a,names):
    out=[]; hi={}
    for i,w in enumerate(ws):
        op=w>>26; t=re.sub(r"\s+"," ",R.Instruction(w,vram=a+4*i,category=R.InstrCategory.R5900).disassemble()); z=(rel or {}).get(i)
        if op in(2,3): out.append(("jal" if op==3 else "j",z[1] if z else names.get((w&0x3ffffff)<<2,"?%x"%((w&0x3ffffff)<<2)))); continue
        if op in(1,4,5,6,7,20,21,22,23): out.append((re.sub(r"\. \+ 4 \+ \((-?0x\w+) << 2\)","OFF",t),t[-14:])); continue
        rs=w>>21&31; rt=w>>16&31; lo=w&0xffff
        if z: out.append((re.sub(r"-?0x\w+(\(|$)",lambda m:("HI" if op==15 else "LO")+m[1],t),z[1]+"+"+z[2]+("+%x"%lo if lo else ""))); continue
        if op==15 and 0x10<=lo<=0xff: hi[rt]=lo<<16; out.append((re.sub(r"0x\w+$","HI",t),"%x"%lo)); continue
        if rs in hi and rs!=29 and (op==9 or op>=32):
            x=hi[rs]+((lo^0x8000)-0x8000); out.append((re.sub(r"-?0x\w+(\(|$)",lambda m:"LO"+m[1],t),names.get(x,"%x"%x)))
            if rt==rs: hi.pop(rs)
            continue
        out.append((t,""))
    return out
if __name__=="__main__":
    srcs=set()
    for jp in ("SLPM_654.28","SLPM_656.92"):
        g="f1" if jp[-2:]=="28" else "f2"
        for r in csv.DictReader(open(f"config/progress/{jp}.csv",newline="")):
            if r["module"]==M and r["source"] and (DR/r["source"]).exists(): srcs.add((g,r["source"]))
    for k in regs:
        v=K[k]; g=ro.VERSIONS[v]["game"]; names,un=opened(v); fns={}; err=0
        L=[A.s] if A.s.startswith("regional/") else sorted(s for x,s in srcs if x==g and A.s in s)
        with cf.ThreadPoolExecutor(A.j) as ex:
            for s,o,e in ex.map(lambda s:comp(s,v),L):
                if o is None: err+=1; print("!!",k,s,e.replace("\n"," | ")[:300]); continue
                for n,x in o.items(): fns[n]=(*x,s)
        have=set(names.values()); print(f"== {k} {M}: {len(un)} open, {len(L)} sources, {err} errors"); fit=0
        for a,t in sorted(un.items(),key=lambda z:-len(z[1])):
            if len(t)*4<A.n: continue
            h=[n for n,(c,rel,s) in fns.items() if diff(c,rel,t)==0]
            if h: fit+=1; print(f"  FIT  {a:x} {len(t)*4} {h[:3]} {'(credited elsewhere)' if h[0] in have else ''}"); best=h[0]
            else:
                kt=key(t); sc=[]
                for n,(c,rel,s) in fns.items():
                    if n in have or not c or not .4<len(c)/max(1,len(t))<2.5: continue
                    q=difflib.SequenceMatcher(None,key(c),kt,False)
                    if q.quick_ratio()>.5: sc.append((q.ratio(),n,s,len(c)*4))
                sc.sort(reverse=True); best=sc[0][1] if sc else None
                print(f"  open {a:x} {len(t)*4} "+"; ".join(f"{n} {z} {r:.2f} {s.split('/')[-1]}" for r,n,s,z in sc[:2]))
            for q in A.v:
                n,_,w=q.partition("@"); n,_,ad=n.partition("=")
                if (w and w!=k) or n not in fns or (int(ad,16)!=a if ad else best!=n): continue
                x=text(*fns[n][:2],0,names); y=text(t,None,a,names); print(f"#### {n} {k} {a:x}")
                for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,[z[0] for z in x],[z[0] for z in y],False).get_opcodes():
                    if tag=="equal":
                        z=[f"  {p[0]}  # {p[1]} | {q[1]}" if p[1]!=q[1] else f"  {p[0]}" for p,q in zip(x[i1:i2],y[j1:j2])]; c=A.c; print("\n".join(z if len(z)<=2*c+1 else z[:c]+["  ..."]+z[-c:]))
                    else: print("\n".join([f"- {p[0]}"+(f"  # {p[1]}" if p[1] else "") for p in x[i1:i2]]+[f"+ {p[0]}"+(f"  # {p[1]}" if p[1] else "") for p in y[j1:j2]]))
        print(f"  {fit} fit")