// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8C10_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8C10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BB2D0 delegate_libmc2_single_cluster_read_through_bulk_cache
#define func_002BB2E8 delegate_libmc2_buffered_single_cluster_write
typedef struct { unsigned char b[8]; } MCDate;
typedef struct { char b[32]; } MCName;
typedef struct {
    unsigned short mode, pad;
    int size;
    MCDate created;
    int cl, index;
    MCDate modified;
    int f20;
    char pad24[0x1c];
    MCName name;
    char rest[0x1a0];
} MCEnt;
extern MCEnt D_00269180[];
extern char D_00223430[];
extern int strcmp(const char*,const char*);
extern int func_002BB2D0(int,void*,int,int);
extern int func_002BB2E8(int,void*,int,int);
extern int _sceMcFatGetNextClust(int,int,int*);
extern int _sceMcFatWriteFatData(int,int,int,int*);
extern int _sceMcFatGetFreeClust(int,int*);
extern int _GetEntryByPos(int,MCEnt*,int,int);
extern int _SetEntryByPos(int,MCEnt*,int,int);

/* Puts an entry into the first unused place among a directory's skip entries, or after them, where it raises the
   directory's entry count. Returns the place, or -1. */
// src: SYPHON src/lib/func_002B8C10.c _CreateEntry
int _CreateEntry(int dev, MCEnt *entry, int cl, int skip, int *err) {
    MCEnt buf;
    MCEnt parent;
    int root = cl == 0;
    int count = 0;
    int i;
    int old;
    int r;
    int pcl;
    MCEnt *p;
    parent.cl = -1;
    for (;;) {
        if (!func_002BB2D0(dev,D_00269180,cl,1)) { *err=0x8101006f; return -1; }
        for (i=0,p=D_00269180;i<2;i++,p++,count++) {
            if (p->mode & 1) {
                if (!strcmp(p->name.b,D_00223430)) parent=*p;
            }
            if (!(p->mode & 0x8000) || skip==0) {
                *p=*entry;
                if (!func_002BB2E8(dev,D_00269180,cl,1)) { *err=0x8101006f; return -1; }
                if (skip) { *err=0; goto success; }
                pcl = parent.cl;
                if (pcl == -1) { *err = 0x81019002; return -1; }
                goto update;
            }
            skip -= skip>0;
        }
        if (!root && count>=20) { *err=0x81010017; return -1; }
        old=cl;
        cl=_sceMcFatGetNextClust(dev,old,err);
        if (*err) return -1;
        if (cl == -1) {
            cl=_sceMcFatGetFreeClust(dev,err);
            if (*err) return -1;
            _sceMcFatWriteFatData(dev,old,cl|0x80000000,err);
            if (*err) return -1;
            _sceMcFatWriteFatData(dev,cl,-1,err);
            if (*err) return -1;
            p=D_00269180;
            *p=*entry;
            p[1].mode=0;
            if (!func_002BB2E8(dev,D_00269180,cl,1)) { *err=0x8101006f; return -1; }
            /* @bug: the error code is returned as a place, and *err stays 0. */
            if (parent.cl == -1) return 0x81019002;
            pcl = parent.cl;
        update:
            r = _GetEntryByPos(dev, &buf, pcl, parent.index);
            if (r) goto fail;
            buf.size++;
            r = _SetEntryByPos(dev, &buf, parent.cl, parent.index);
            if (r == 0) { *err = 0; goto success; }
        fail:
            *err = r;
            return -1;
        success:
            return count;
        }
        cl = cl & 0x7fffffff;
    }
}
