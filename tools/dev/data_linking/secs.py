"""secs.py: compile every changed owner file for its games and report unplaceable sections and unknown names."""
import sys,os,json,re
sys.path.insert(0,"../linkdata"); sys.path.insert(0,os.path.join(os.getcwd(),"tools"))
sys.argv=[sys.argv[0]]
from pathlib import Path
from multiprocessing import Pool
import move,build,mwo_sections,folders
from own2lib import elf
def known(g,mod):
    try: return dict(build.symbol_lists(f"{g}.{mod}"))
    except FileNotFoundError: return {}
def before(src):
    import subprocess
    return set(re.findall(r"\w+",subprocess.run(["git","show","HEAD:"+src],capture_output=True).stdout.decode("latin1")))
def one(src):
    out=[]; both=folders.owner(src)==folders.BOTH; mod=folders.program_of(src)
    for g in (["f1","f2"] if both else [folders.owner(src)]):
        s,err=move.compiled(move.rd(src),src,g)
        if s is None: out.append((src,g,"compile",err[:300])); continue
        import eegcc
        cc,_=build.compiler_for_text(move.rd(src),g)
        o=move.TMP/f"d{os.getpid()}"/f"{g}.o" if eegcc.is_eegcc(cc) else move.TMP/f"{os.getpid()}.{g}.o"
        names,S,sy,rel=elf(Path(o)); K=known(g,mod)
        for i,n in enumerate(names):
            if n.startswith((".sbss.",".bss.")) and S[i][5]: out.append((src,g,"bss",n.split(".",2)[2]))
            if n.startswith((".data.",".rodata.",".sdata.")) and S[i][5] and S[i][1]!=8:
                y=n.split(".",2)[2]
                if "." in y or f".text.{y}" in names: continue
                if build.resolve_data_sym(y,K,both,g) is None: out.append((src,g,"unknown",y))
        old=before(src)
        for x in sy:
            if x[0] in old: continue
            if x[5]==0 and re.fullmatch(r"(D|func|jtbl)_[0-9A-F]{8}",x[0]) and build.resolve_data_sym(x[0],K,both,g) is None: out.append((src,g,"unknown",x[0]))
    return out
if __name__=="__main__":
    M=json.load(open("../linkdata/moved.json")); F=[s for s,x in M.items() if x["ok"]]
    with Pool(11) as p: R=[r for L in p.imap_unordered(one,F,chunksize=4) for r in L]
    json.dump(R,open("../linkdata/secs.json","w"))
    import collections; print(collections.Counter((r[1],r[2]) for r in R))
    for r in R:
        if r[2]!="unknown": print(*r)
