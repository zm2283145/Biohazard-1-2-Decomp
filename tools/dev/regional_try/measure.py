"""measure.py MODE: region_objects.py with one rule changed, against config/progress as committed. Scratch only.
MODE entry: a start is also an address kept as a pointer in the program's data, 16-byte aligned, after a register jump and padding.
MODE names: functions that only the region's own compile has are tried too when a file keeps its Japanese layout.
MODE literal: ../sdata/region_objects_all.py"""
import sys,types,json,re
from pathlib import Path
from collections import defaultdict
mode=sys.argv[1]; T=Path("tools").resolve(); sys.path[:0]=[str(T)]
src=(Path("../sdata/region_objects_all.py") if mode=="literal" else T/"region_objects.py").read_text()
def one(a,b):
    global src
    assert src.count(a)==1,(src.count(a),a); src=src.replace(a,b)
if mode=="entry":
    one("def entry_points(base, text):","def entry_points(base, text, data=b\"\"):")
    one("    starts.update(calls)\n    return starts, sorted(calls)","""    pointers = {p for p, in struct.iter_unpack("<I", data[:len(data) & ~3])}
    for i in range(4, len(words), 4):
        if words[i] and base + i * 4 in pointers and base % 16 == 0:
            j = i - 1
            while j > 1 and words[j] == 0:
                j -= 1
            if 3 <= i - j <= 5 and words[j] & 0xfc1fffff == 8:      # jr of any register, its delay slot, padding
                starts.add(base + i * 4)
    starts.update(calls)
    return starts, sorted(calls)""")
    one("    starts, calls = entry_points(base, text)\n    keys = shape(text)","    starts, calls = entry_points(base, text, data)\n    keys = shape(text)")
if mode=="names": one("                                   (True, cross_game)):","                                   (True, (regional, *cross_game))):")
if mode=="literal":     # the patch lets section_bytes take a section's number too; the tree here is unpatched
    import mwo_sections, struct as _st
    _sb=mwo_sections.section_bytes
    def section_bytes(path,wanted):
        if not isinstance(wanted,int): return _sb(path,wanted)
        d=Path(path).read_bytes(); off,=_st.unpack_from("<I",d,0x20); size,=_st.unpack_from("<H",d,0x2E)
        s=_st.unpack_from("<10I",d,off+wanted*size); return d[s[4]:s[4]+s[5]]
    mwo_sections.section_bytes=section_bytes
O=types.ModuleType("region_objects"); O.__file__=str(T/"region_objects.py"); sys.modules["region_objects"]=O; exec(compile(src,O.__file__,"exec"),O.__dict__)
real=O.OUT; tmp=O.ROOT/("build/rgm_"+mode); tmp.mkdir(exist_ok=True)
for p in real.iterdir():
    if p.name not in O.REGIONS and not (tmp/p.name).exists(): (tmp/p.name).symlink_to(p.resolve())
O.OUT=tmp; from us_gameplay import references,shape
orig=O.relink
def fits(f,base,text,data):
    k0=shape(f.code[:32]); keys=shape(text); r=[]
    for i in range(0,len(text)-len(f.code)+1,4):
        if keys[i:i+32]==k0:
            sy=references(f,text[i:i+len(f.code)])
            if sy is not None and O.rodata_matches(f,base+i,sy,data,base+len(text)): r.append(base+i)
    return r
def relink(directory,functions,base,text,data=b"",*a,**k):
    functions=list(functions); g=orig(directory,functions,base,text,data,*a,**k)
    v,m=directory.parent.name,directory.name
    old={(x["address"],x["name"]) for x in json.load(open(f"config/progress/{v}.objects.json"))["modules"].get(m,{"matches":[]})["matches"]}
    new={(x["address"],x["name"]):x for x in (g or {"matches":[]})["matches"]}; F={(f.name,f.source,len(f.code)):f for f in functions}
    for key in sorted(new.keys()-old):
        x=new[key]; f=F.get((x["name"],x["source"],x["size"])); w=[hex(z) for z in fits(f,base,text,data) if z!=key[0]] if f else "?"
        print(f"GAIN {v} {m} {key[0]:x} {x['size']} {key[1]} {x['source']} also fits: {w or '-'}",flush=True)
    for key in sorted(old-new.keys()): print(f"LOSS {v} {m} {key[0]:x} {key[1]}",flush=True)
    return g
O.relink=relink; O.main(list(O.REGIONS)); print("DONE",mode)