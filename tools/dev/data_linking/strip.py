"""strip.py [--dry]: after move.py, take the moved tables out of the data-only files."""
import sys,re,os,json,collections,functools
from multiprocessing import Pool
sys.path.insert(0,"../linkdata"); sys.path.insert(0,os.path.join(os.getcwd(),"tools"))
from pathlib import Path
from cparse import items,split_head
import folders
def rd(p): return Path(p).read_text(errors="surrogateescape")
def nocom(t): return re.sub(r"(?s)/\*.*?\*/|//[^\n]*","",t)
def nostr(t): return re.sub(r'"(?:[^"\\\n]|\\.)*"',"",nocom(t))
@functools.lru_cache(None)
def words(t): return frozenset(re.findall(r"[A-Za-z_]\w*",nostr(t)))
FILEC=r"/\* (FILE \d|BOTH|[A-Z0-9]+\.BIN)"
def games_at(L):
    """games each item is compiled for, from the VERSION_F2 conditionals"""
    st=[]; out=[]
    for k,n,t in L:
        if k=="pp":
            d=" ".join(t.split())
            if re.match(r"# ?ifdef VERSION_F2\b|# ?if defined\(VERSION_F2\)$",d): st.append({"f2"})
            elif re.match(r"# ?ifndef VERSION_F2\b|# ?ifdef VERSION_F1\b",d): st.append({"f1"})
            elif re.match(r"# ?if",d): st.append({"f1","f2"})
            elif re.match(r"# ?else",d) and st: st[-1]={"f1","f2"}-st[-1] if len(st[-1])==1 else st[-1]
            elif re.match(r"# ?endif",d) and st: st.pop()
        g={"f1","f2"}
        for x in st: g&=x
        out.append(g)
    return out
def decl_of(t):
    ty,n,dims,at=split_head(t)
    if not n:
        h=nocom(t).split("=")[0].strip(); return "extern "+h+";"
    return f"extern {ty}{'' if ty.endswith('*') else ' '}{n}{re.sub(r'^\[[^\]]*\]','[]',dims)};"
def fold(L):
    """drops conditionals with nothing in them and doubled blank lines"""
    while True:
        S=[i for i,x in enumerate(L) if x and x[0]!="blank"]; hit=False
        for a,b in zip(S,S[1:]):
            da,db=" ".join(L[a][2].split()),L[b][2].split()[0] if L[b][2].split() else ""
            if L[a][0]=="pp" and L[b][0]=="pp":
                if re.match(r"# ?if",da) and db.startswith("#endif"): L[a]=L[b]=None; hit=True; break
                if re.match(r"# ?else",da) and db.startswith("#endif"): L[a]=None; hit=True; break
                m=re.match(r"# ?(ifdef|ifndef) (\w+)$",da)
                if m and db.startswith("#else"): L[a]=("pp","",f"#{'ifndef' if m[1]=='ifdef' else 'ifdef'} {m[2]}\n"); L[b]=None; hit=True; break
        L=[x for x in L if x]
        if not hit: break
    out=[]
    for x in L:
        if x[0]=="blank" and (not out or out[-1][0]=="blank" or re.match(r"# ?(if|else)",out[-1][2])): continue
        if x[0]=="pp" and re.match(r"# ?(endif|else)",x[2]):
            while out and out[-1][0]=="blank": out.pop()
        out.append(x)
    while out and out[-1][0]=="blank": out.pop()
    return out
def _aliases():
    """File 2's own name of a table -> the shared name (#define A B in the headers)"""
    import subprocess
    r=subprocess.run(["grep","-rhE",r"^#define D_[0-9A-F]{8} D_[0-9A-F]{8}( |$)","include"],capture_output=True,text=True).stdout
    return dict(re.findall(r"(?m)^#define (\w+) (\w+)",r))
ALIAS=_aliases()
def strip(path,gone):
    """gone: {name: set(games)}; returns (new text or None, problems)"""
    L=items(rd(path)); G=games_at(L); prob=[]; ext={}; own=folders.owner(path); allg={"f1","f2"} if own==folders.BOTH else {own}
    keep=[];
    for (k,n,t),g in zip(L,G):
        g=g&allg
        if k=="def" and n not in gone and ALIAS.get(n) in gone: gone={**gone,n:gone[ALIAS[n]]}
        if k=="def" and n in gone:
            if g<=gone[n]:
                while keep and keep[-1][0]=="comment" and not keep[-1][2].startswith("//") and not re.match(FILEC,keep[-1][2]) and not (len([x for x in keep if x[0]!="blank"])<=2): keep.pop()
                ext[n]=(decl_of(t),g); continue
            if g&gone[n]:                       # one game's copy moved
                left=g-gone[n]; keep+=[("pp","","#ifdef VERSION_F2\n" if left=={"f2"} else "#ifndef VERSION_F2\n"),(k,n,t),("pp","","#endif\n")]; ext[n]=(decl_of(t),gone[n]); continue
        keep.append((k,n,t))
    if not any(k=="def" or k=="func" and "{" in t for k,n,t in keep):
        if any(k=="other" and "typedef" not in t and "extern" not in t and not re.search(r"\)\s*;",t) and not re.match(r"\s*(struct|union|enum)\b",t) for k,n,t in keep): prob.append("leftover: "+str([t for k,n,t in keep if k=="other"][:2]))
        else: return None,prob
    used=collections.Counter(); anyw=collections.Counter()
    for k,n,t in keep:
        if k in("def","func","other"): used.update(words(t))
        if k not in("comment","blank"): anyw.update(words(t))
    def uses(name): return used[name]>0
    def others(name): return anyw[name]>1
    have={n for k,n,t in keep if k=="extern"}
    add=[(d,g) for n,(d,g) in ext.items() if uses(n) and n not in have]
    if add:
        i=next((i for i,x in enumerate(keep) if x[0] in("def","func")),len(keep))
        while i and keep[i-1][0]=="comment" and not re.match(FILEC,keep[i-1][2]): i-=1
        # stay outside a conditional
        d=0; at=i
        for j in range(i-1,-1,-1):
            t=keep[j][2]
            if keep[j][0]=="pp":
                if re.match(r"#\s*endif",t): d+=1
                elif re.match(r"#\s*if",t):
                    if d==0: at=j
                    else: d-=1
        block=[]
        for gs in ({"f1","f2"},{"f2"},{"f1"}):
            E=[("extern","",e+"\n") for e,g in add if (g if allg=={"f1","f2"} else {"f1","f2"})==gs]
            if E and gs=={"f1","f2"}: block+=E
            elif E: block+=[("pp","",f"#if{'' if 'f2' in gs else 'n'}def VERSION_F2\n"),*E,("pp","","#endif\n")]
        keep[at:at]=block+[("blank","","\n")]
    # declarations nothing needs any more
    ch=True
    while ch:
        ch=False
        for i,(k,n,t) in enumerate(keep):
            if k=="extern" and n and not uses(n): keep[i]=None; ch=True
            elif k=="extern" and not n:
                m=re.search(r"(\w+)\s*(?:\[[^\]]*\])*\s*;",nocom(t)) or re.search(r"(\w+)\s*\(",nocom(t))
                if m and not uses(m[1]) and "," not in nocom(t): keep[i]=None; ch=True
            elif k=="other" and "typedef" in t:
                m=re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)?;\s*$",nocom(t).strip()) or re.search(r"\(\s*\*\s*(\w+)",nocom(t))
                if m and not others(m[1]): keep[i]=None; ch=True
            elif k in("func","other") and "{" not in t and "typedef" not in t:
                m=re.search(r"(\w+)\s*\(",nocom(t))
                if m and not others(m[1]): keep[i]=None; ch=True
            if keep[i] is None:
                if k in("def","func","other"): used.subtract(words(t))
                anyw.subtract(words(t))
                j=i-1
                while j>=0 and keep[j] and keep[j][0]=="comment" and not re.match(FILEC,keep[j][2]) and j>1: keep[j]=None; j-=1
        keep=[x for x in keep if x]
    out="".join(x[2] for x in fold(keep))
    return re.sub(r"\n{3,}","\n\n",out).rstrip("\n")+"\n",prob
def one(a):
    try: return a[0],strip(*a)
    except Exception as e: return a[0],(False,[f"{type(e).__name__} {e}"])
def main():
    M=json.load(open("../linkdata/moved.json")); gone=collections.defaultdict(lambda:collections.defaultdict(set)); dry="--dry" in sys.argv
    for src,x in M.items():
        for g,L in x["want"].items():
            for n,mod,df in L:
                if n in x["ok"]: gone[df][n].add(g)
    dele=[]; cut=0
    with Pool(8) as p: done=dict(p.imap_unordered(one,[(d,{n:set(g) for n,g in N.items()}) for d,N in gone.items() if Path(d).exists()]))
    for df,N in sorted(gone.items()):
        if not Path(df).exists(): print("missing",df); continue
        t,prob=done[df]
        if t is False: print("FAIL",df,prob); continue
        for p in prob: print("PROBLEM",df,p)
        if t is None:
            dele.append(df)
            if not dry: Path(df).unlink()
        else:
            cut+=1
            if not dry: Path(df).write_text(t,errors="surrogateescape")
    print("deleted",len(dele),"cut",cut); print(*dele,sep="\n")
if __name__=="__main__": main()
