// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libnetcnfif > copy in netwk > sce_callback.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027D078.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
extern int (*D_006BB844)(void *, void *, int, int, int *);
extern int (*D_006BB848)(int, void *, void *, int *, int, int);
extern int (*D_006BB84C)(int);

static inline void *offset(void *base,int off) { return (char*)base+off; }
static inline int callC(void *a,void *b,int c,int d,int *e) { if(D_006BB844) return D_006BB844(a,b,c,d,e+1); return -1; }
static inline int callD(int a,void *b,void *c,int *d,int e,int f) { if(D_006BB848) return D_006BB848(a,b,c,d+1,e,f); return -1; }
static inline int callE(int a) { if(D_006BB84C) return D_006BB84C(a); return -1; }

// src: SYPHON src/lib/func_0027D078.c sce_callback
int *sce_callback(unsigned int fno, int *buf) {
    int r = -1;
    switch (fno) {
    case 0xC:
        r = callC((char *)buf + 0x10, offset(buf,buf[2]+0x10), buf[0], buf[1], buf);
        break;
    case 0xD:
        r = callD(buf[0], (char *)buf + 0x14, offset(buf,buf[1]+0x14), buf, buf[3], buf[4]);
        break;
    case 0xE:
        r = callE(buf[0]);
        break;
    }
    buf[0] = r;
    return buf;
}

