import re,subprocess,sys; from pathlib import Path
sh=lambda *a: subprocess.run(a,capture_output=True,text=True,errors="surrogateescape").stdout
# 1. put back "#define X X" lines a too wide clean-up removed
for f in sh("git","diff","--name-only").split():
    if not f.endswith((".c",".h")) or not Path(f).exists(): continue
    p=Path(f); old=sh("git","show","HEAD:"+f).split("\n"); new=p.read_text(errors="surrogateescape").split("\n")
    sd=[(i,l) for i,l in enumerate(old) if re.match(r"#define (\w+) \1$",l)]
    gone=[(i,l) for i,l in sd if old.count(l)>new.count(l)]
    if not gone: continue
    for i,l in gone:
        nxt=next((x for x in old[i+1:] if not re.match(r"#define (\w+) \1$",x) and x.strip()),None); prv=next((x for x in reversed(old[:i]) if x.strip()),None)
        c=[k for k,x in enumerate(new) if x==prv]
        k=min(c,key=lambda k:abs(k-i)) if c else None
        if k is None: print("CANNOT",f,l); continue
        new.insert(k+1,l)
    p.write_text("\n".join(new),errors="surrogateescape"); print("restored",f,len(gone),sh("git","diff","--stat",f).split("\n")[0])
# 2. byte lists that are text become text
for f in sh("git","diff","--name-only").split():
    if not f.startswith("src") or not f.endswith(".c") or not Path(f).exists(): continue
    p=Path(f); s=p.read_text(errors="surrogateescape"); old=sh("git","show","HEAD:"+f); n=0
    def txt(m):
        global n
        if m[0] in old: return m[0]
        try: b=bytes(int(x,0) for x in m[3].replace("\n"," ").split(",") if x.strip())
        except ValueError: return m[0]
        z=b.rstrip(b"\0"); P=[x for x in z.split(b"\0") if x]
        if len(z)<4 or len(b)>int(m[2]) or not all(c==0 or 32<=c<127 or c==10 for c in z) or not P or min(map(len,P))<3: return m[0]
        # one literal per string, zeros written out
        out=[]; i=0
        for q in re.finditer(rb"[^\0]+\0*",z):
            t=q[0].rstrip(b"\0"); o=len(q[0])-len(t); out.append('"'+t.decode().replace("\\","\\\\").replace('"','\\"').replace("\n","\\n")+"\\0"*o+'"')
        if z[0]==0: return m[0]
        n+=1; one=f"{m[1]}[{m[2]}] = {out[0]};\n" if len(out)==1 else None
        return one if one and len(one)<=121 else f"{m[1]}[{m[2]}] =\n    "+"\n    ".join(out)+";\n"
    s=re.sub(r"(?m)^((?:u8|unsigned char|char) \w+)\[(\d+)\] = \{([^{}]*)\};\n",txt,s)
    if n: p.write_text(s,errors="surrogateescape"); print("text",f,n)
