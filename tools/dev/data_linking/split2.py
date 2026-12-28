"""split2.py [--write]: cut a data-file block nothing refers to at its start into the tables code names inside it (inner.json)"""
import re,sys,json,collections
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools"); A=sys.argv[1:]; sys.argv=["x"]
from pathlib import Path
from decide import decide
from cparse import items
from secs import known
import folders,build
E={"f1":"SLPM_654.28","f2":"SLPM_656.92"}; J=json.load(open("../linkdata/inner.json")); N=collections.Counter(); why=collections.Counter()
W={"u16":2,"s16":2,"u8":1,"s8":1}
for g,e in E.items():
    res=decide(e)[1]
    for (m,n),r in res.items():
        x=J.get(f"{g}:{m}:{n}")
        if not x: continue
        p=r["source"]
        if folders.owner(p)==folders.BOTH: why["shared file"]+=r["size"]; continue
        same=set(r["same"])|{s for _,s in r["other"]}
        cuts=[]
        for a,w,P in x["cuts"]:
            if (a-r["addr"])%4: cuts=None; break           # a field of a record
            if set(P)&same: continue                         # the same file also reads the start: one table
            cuts.append((a,w))
        if not cuts: why["one table"]+=r["size"]; continue
        by={}
        for a,w in cuts: by.setdefault(a,[]).append(w)
        t=Path(p).read_text(errors="surrogateescape"); T=items(t); i=next((i for i,(k,q,y) in enumerate(T) if k=="def" and q==n),None)
        h=i is not None and re.match(r"(\s*)((?:const )?)(u32|unsigned int|s32|int|f32|u16|s16) (\w+)\[(\d+)\]\s*=\s*\{(.*)\};\s*$",T[i][2],re.S)
        if not h or "{" in h[6] or '"' in h[6] or "/*" in h[6]: why["form"]+=r["size"]; print("form",g,p.split("/")[-1],n,r["size"]); continue
        sz=W.get(h[3],4); el=[y.strip() for y in re.split(r",(?![^(]*\))",h[6]) if y.strip()]; el+=["0"]*(int(h[5])-len(el))
        assert len(el)*sz==r["size"],(n,len(el)*sz,r["size"])
        defd={q for k,q,_ in T if k=="def"}; pts=[(r["addr"],n)]+[(a,sorted(ws,key=lambda w:(w in defd,w))[0]) for a,ws in sorted(by.items())]
        if any(w in defd for _,w in pts[1:]): why["name taken"]+=r["size"]; print("taken",n,pts); continue
        end=r["addr"]+r["size"]; gcc=t.startswith("// cc: ee-gcc")
        while True:
            bad=None; ends=[a for a,_ in pts[1:]]+[end]
            for k,((a,w),b) in enumerate(zip(pts,ends)):
                L=el[(a-r["addr"])//sz:(b-r["addr"])//sz]; zero=all(re.fullmatch(r"0(x0+)?U?(\.0f?)?|0\.0f?",y) for y in L)
                al=(16 if b-a>=16 else 8) if not gcc else 8 if b-a>4 else 4
                if k and a%al: bad=k; break
                if zero and b-a<=8 and not gcc: bad=k or 1; break
            if bad is None or len(pts)==1: break
            pts.pop(min(bad,len(pts)-1))
        if len(pts)==1: why["compiler says one table"]+=r["size"]; continue
        out=[]
        for (a,w),b in zip(pts,[a for a,_ in pts[1:]]+[r["addr"]+r["size"]]):
            L=el[(a-r["addr"])//sz:(b-r["addr"])//sz]; o="";line="   "
            for y in L:
                if len(line)+len(y)+2>118: o+=line+"\n"; line="   "
                line+=" "+y+","
            out.append(f"{h[2]}{h[3]} {w}[{len(L)}] = {{\n{o}{line}\n}};\n")
        T[i]=(T[i][0],n,h[1]+"\n".join(out)); N[g]+=r["size"]; N[g+" pieces"]+=len(pts)
        if "--write" in A:
            s="".join(y for _,_,y in T)
            for _,w in pts[1:]: s=re.sub(r"(?m)^extern [^;(]*\b"+w+r"\b[^;(]*;\n","",s)
            Path(p).write_text(s,errors="surrogateescape")
print(N,why)
