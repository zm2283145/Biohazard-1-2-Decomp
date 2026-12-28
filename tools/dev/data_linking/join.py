"""join.py [--write]: code reaches a data-file table through the name of an earlier one plus an offset: the pieces are one table"""
import sys,re,collections
sys.path.insert(0,"../linkdata"); sys.path.insert(0,"tools")
from decide import decide; from cparse import items; from pathlib import Path; import folders
W="--write" in sys.argv; Z={"u16":2,"s16":2,"u8":1,"s8":1,"char":1}; ok=collections.Counter()
MAN={("f1","main","D_001EF7C0"):0x1F1910}       # File 2's copy of the array was never cut: it runs to adxt_fssvr_enter_cnt
def rd(p): return Path(p).read_text(errors="surrogateescape")
def parse(t):
    m=re.match(r"(\s*(?:/\*.*?\*/\s*)*)((?:const )?)(u32|unsigned int|s32|int|f32|u16|s16|u8|s8) (\w+)(?:\[(\d+)\])?\s*=\s*(\{.*\}|[^{};]+);\s*$",t,re.S)
    if not m or '"' in m[6]: return None
    b=re.sub(r"/\*.*?\*/","",m[6],flags=re.S).strip().strip("{}"); el=[x.strip() for x in re.split(r",(?![^(]*\))",b) if x.strip()]; n=int(m[5] or 1)
    if any(c in b for c in "[]{}"): return None
    return m[3],Z.get(m[3],4),el+["0"]*(n-len(el))
for g,e in(("f1","SLPM_654.28"),("f2","SLPM_656.92")):
    D=decide(e)[1]; J={}
    by=collections.defaultdict(list)
    for (m,n),r in D.items():
        if r["addr"]: by[m].append((r["addr"],r["addr"]+r["size"],n,r))
    for m in by: by[m].sort(key=lambda x:x[:2])
    for l in open(f"../linkdata/byaddr_{e}.txt"):
        x=l.split(); sa=int(x[-1],16); r=D.get((x[1],x[2]))
        if r and r["datafile"] and sa<r["addr"]: k=(x[1],x[4]); J[k]=(sa,max(J.get(k,(0,0))[1],r["addr"]+r["size"]))
    for (gg,m,n),end in MAN.items():
        if gg==g and (m,n) in J: J[m,n]=(J[m,n][0],end)
    J.pop(("main","D_001F29E4"),None)
    for (m,s),(sa,end) in sorted(J.items(),key=lambda x:x[0][1]):
        L=[x for x in by[m] if x[1]>sa and x[0]<end]; T=[]
        why=None
        if L[0][0]>sa or any(not x[3]["datafile"] for x in L): why="a piece is already in a code file"
        elif len({x[3]["source"].split("_f")[-1] for x in L})!=1: why="files"
        elif any(b[0]-a[1]>=16 or b[0]<a[1] for a,b in zip(L,L[1:])): why="gap"
        P=[]
        if not why:
            for x in L:
                I=next((t for k,n,t in items(rd(x[3]["source"])) if k=="def" and n==x[2]),None); q=parse(I) if I else None
                if not q: why="form "+x[2]; break
                P.append(q)
        if not why and len({q[1] for q in P})!=1: why="element sizes "+str([q[0] for q in P])
        if not why and len(L)==1: why="one piece"
        if why: print("no",g,m,s,end-sa,why,[x[2] for x in L][:4]); ok["no",g]+=end-sa; continue
        z=P[0][1]; el=[]; pos=L[0][0]
        for x,q in zip(L,P): el+=["0"]*((x[0]-pos)//z)+q[2]; pos=x[1]
        cut=(sa-L[0][0])//z; head,body=el[:cut],el[cut:]; ty="unsigned int" if P[0][0] in("unsigned int","int") else P[0][0] if len({q[0] for q in P})==1 else {4:"u32",2:"u16",1:"u8"}[z]
        zero=lambda y:re.fullmatch(r"0(x0+)?U?|0\.0f",y)
        def show(name,E):
            if all(map(zero,E)): return f"{ty} {name}[{len(E)}] = {{ 0 }};\n"
            o="";line="   "
            for y in E:
                if len(line)+len(y)+2>118: o+=line+"\n"; line="   "
                line+=" "+y+","
            return f"{ty} {name}[{len(E)}] = {{\n{o}{line}\n}};\n"
        ok["joined",g]+=len(body)*z; print("joined",g,m,s,len(body)*z,"from",[x[2] for x in L],"head",len(head),head[:3])
        if W:
            for i,x in enumerate(L):
                p=x[3]["source"]; T=items(rd(p)); out=""
                for k,n,t in T:
                    if k=="def" and n==x[2]:
                        if i==0: out+=(show(L[0][2],head) if len(head)>1 else f"{ty} {L[0][2]} = {head[0]};\n" if head else "")+("\n" if head else "")+show(s,body)
                        continue
                    if k=="extern" and n in {y[2] for y in L}|{s}: continue
                    out+=t
                Path(p).write_text(re.sub(r"\n{3,}","\n\n",out),errors="surrogateescape")
print(ok)
