"""own2.py GAME...: who owns each table of the data-only files. Writes linkdata/own_<elf>.pickle"""
import sys,struct,json,csv,collections,pickle
from pathlib import Path
HERE=Path(__file__).parent
def elf(p):
    d=p.read_bytes()
    shoff,=struct.unpack_from("<I",d,32); n,si=struct.unpack_from("<HH",d,48)
    S=[struct.unpack_from("<10I",d,shoff+40*i) for i in range(n)]
    def s(o,b): e=d.index(b"\0",b+o); return d[b+o:e].decode("latin1")
    names=[s(x[0],S[si][4]) for x in S]; syms=[]; rel=[]
    for x in S:
        if x[1]==2:
            for k in range(x[5]//16):
                nm,val,size,info,oth,shn=struct.unpack_from("<IIIBBH",d,x[4]+16*k)
                syms.append((s(nm,S[x[6]][4]),val,size,info&15,info>>4,shn))
    for x in S:
        if x[1]==9:
            for k in range(x[5]//8):
                off,inf=struct.unpack_from("<II",d,x[4]+8*k)
                rel.append((x[7],off,inf>>8,inf&255))
    return names,S,syms,rel
def run(G):
    B=Path("build")/G; T=json.load(open("build/bytematch/manifest.json"))[G]["tables"]
    rows=list(csv.DictReader(open(f"build/bytematch/{G}.csv")))
    out={}
    codeof=collections.defaultdict(dict)      # mod -> func -> (addr,size,source)
    for r in rows: codeof[r["module"]][r["name"]]=(int(r["address"],16),int(r["size"]),r["source"])
    late=[]; use=collections.defaultdict(set); duse=collections.defaultdict(set); defs={}
    for mod in T:
        if mod in("netdnas","insdnas"): continue
        addr={s[0]:s[1] for s in elf(B/mod/"linked.elf")[2] if s[0] and s[5]}
        codes={v[2] for v in codeof[mod].values() if v[2]}
        dsrc={t["source"] for t in T[mod] if "source" in t and t["source"] not in codes}
        by={s.replace("/","_")+".o":s for s in dsrc|codes}
        for p in (B/mod/"c").glob("*.o"):
            src=by.get(p.name)
            if not src: continue
            names,S,sy,rel=elf(p)
            secsym=collections.defaultdict(list)
            for s in sy:
                if 0<s[5]<len(S) and s[3]!=3 and s[0]:
                    k=names[s[5]].split(".")[1] if names[s[5]].count(".") else ""
                    if k in("data","rodata","sdata"):
                        secsym[s[5]].append((s[1],s[0]))
                        if s[4]: defs[mod,s[0]]=dict(source=src,addr=addr.get(s[0]),size=s[2] or S[s[5]][5],sec=names[s[5]],datafile=src in dsrc)
            d=p.read_bytes(); hi={}
            for sec,off,si,t in rel:
                s=sy[si]
                if s[0] and s[0] in addr and t in(2,5,6,7) and S[sec][1]!=8:
                    w,=struct.unpack_from("<I",d,S[sec][4]+off); lo=(w&0xffff)-((w&0x8000)<<1)
                    if t==5: hi[sec,si]=[w&0xffff]
                    else:
                        A={w} if t==2 else {lo} if t==7 else {(h<<16)+lo for h in hi.get((sec,si),[0])}
                        sn=names[sec]
                        if sn.startswith(".text."): who=("t",mod,src,sn[6:]) if sn[6:] in codeof[mod] and codeof[mod][sn[6:]][2]==src else None
                        elif sn.split(".")[1:2] and sn.split(".")[1] in("data","rodata","sdata"):
                            own=[x for x in secsym.get(sec,[]) if x[0]<=off]; who=("d",mod,src,max(own)[1] if own else sn)
                        else: who=None
                        if who:
                            for a in A: late.append((addr[s[0]]+(a if a<1<<31 else a-(1<<32)),s[0],who,addr[s[0]]))
                nm=s[0]
                if not nm: continue
                sn=names[sec]
                if sn.startswith(".text."):
                    if sn[6:] in codeof[mod] and codeof[mod][sn[6:]][2]==src: use[nm].add((mod,src,sn[6:]))
                elif sn.split(".")[1:2] and sn.split(".")[1] in("data","rodata","sdata"):
                    own=[x for x in secsym.get(sec,[]) if x[0]<=off]
                    duse[nm].add((mod,src,max(own)[1] if own else sn))
    import bisect
    byaddr=collections.defaultdict(list)
    for (m,n),x in defs.items():
        if x["addr"]: byaddr[m].append((x["addr"],x["addr"]+x["size"],n))
    for m in byaddr: byaddr[m].sort()
    extra=collections.Counter(); log=open(HERE/f"byaddr_{G}.txt","w")
    for a,sym,who,sa in late:
        for m in {who[1],"main","game","netwk","submain"}:
            L=byaddr.get(m,[])
            if m!=who[1] and (m!="main" and not (m=="game" and False)): continue
            i=bisect.bisect_right(L,(a,1<<40,""))-1
            if i<0 or a>=L[i][1] or L[i][2]==sym: continue
            if a==L[i][0] and (m,sym) in defs: continue      # one past the end of the table before
            k=(who[1],who[2],who[3]); D=use if who[0]=="t" else duse
            if k not in D[L[i][2]]: D[L[i][2]].add(k); extra[m]+=1; log.write(f"{G} {m} {L[i][2]} {hex(a)} {sym} {who} {hex(sa)}\n")
    print(G,"found by address",dict(extra))
    pickle.dump(dict(defs=defs,use=dict(use),duse=dict(duse),code=dict(codeof),tables=T),open(HERE/f"own_{G}.pickle","wb"))
    print(G,len(defs),"defs",sum(d["datafile"] for d in defs.values()),"in data files",sum(d["size"] for d in defs.values() if d["datafile"]))
from multiprocessing import Pool
Pool(2).map(run,["SLPM_654.28","SLPM_656.92"])
