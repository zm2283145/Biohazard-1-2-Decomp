import struct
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
