// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > models and animation > chunk.c */
/* Model files: a header {flags, count, ?} and count chunks {u8 type, ..., count at 4, size at 8,
   data at 0xC}. Type 0 holds the bone tree's roots, the others bones ({?, ?, child, sibling, ...})
   and so on; type 9 and 10 are tables of sub-chunks. MW only knows a callee's registers when it
   is defined before the caller, so the functions stay in address order. */
#include "common.h"
#include "system.h"
#include "options.h"

typedef struct {
    u8 type;
    u8 unk1[3];
    u32 count;          /* 0x04 */
    u32 size;           /* 0x08: to the next chunk */
    u8 data[0];         /* 0x0C */
} Chunk;

typedef struct {
    u32 flags;          /* 0x00: bit 31: the last chunk isn't counted */
    u32 count;          /* 0x04 */
    u32 unk8;
    Chunk first[0];     /* 0x0C */
} ChunkFile;

#define NEXT_CHUNK(c) ((Chunk *)((u8 *)(c) + (c)->size))

static ChunkFile *GetFileHeadAHI(void *p);
Chunk *GetDataHeadAHI(ChunkFile *f, s32 type);
static void *GetModelDataAHI(ChunkFile *f, u32 n);
static s32 plAHIGetTreeModelNum2(ChunkFile *f, s32 bone);
static void GetTreeModelNum(ChunkFile *f, s32 bone);
extern s32 tree_model_num;

/* --- Motion files (the same chunk layout): a header {u8 kind (1, 2), count, ?, loops, loop time},
   then count motions {?, tracks, size, tracks of {kind << 16 | flags, keys, size, keys}}. Loaded,
   a motion becomes MotionHdr: a table of MotionAnim, each a table of MotionTrack of keys; the
   pointers are kept as offsets from the load address (gMotionLoadBase). --- */

typedef struct {
    u8 kind;            /* 0x00 */
    u8 unk1[3];
    u32 count;          /* 0x04 */
    u32 unk8;
    u32 loops;          /* 0x0C */
    f32 loop;           /* 0x10 */
} MotionFile;

typedef struct {
    u32 type;           /* 0x00: bits 16-23: key kind; bit 31: used; low 9 bits: interpolation */
    s32 count;          /* 0x04 */
    s32 size;           /* 0x08 */
} MotionFileTrack;

typedef struct {
    u8 kind;            /* 0x00: 0x11-0x13, 0x21-0x23 (0x20: none) */
    u8 interp;          /* 0x01 */
    u16 n;              /* 0x02 */
    u32 keys;           /* 0x04 */
} MotionTrack;

typedef struct {
    u16 flags;          /* 0x00: 0x1000, 0x2000: the file's kind */
    u16 n;              /* 0x02 */
    u32 tracks;         /* 0x04 */
} MotionAnim;

typedef struct {
    u16 flags;          /* 0x00: 0x8000 loops */
    s16 n;              /* 0x02 */
    f32 start;          /* 0x04 */
    f32 end;            /* 0x08 */
    f32 loop;           /* 0x0C */
    u32 anims;          /* 0x10 */
    s32 unk14;
    s32 size;           /* 0x18 */
    s32 unk1C;
} MotionHdr;

extern LinearHeap fms;   /* motion load heap */
extern u32 gMotionLoadBase;          /* the motion being loaded */
extern f32 D_00239E08;          /* a big number */
s32 plAANGetModelNum(void *p);
void plFCVSetBaseAddress(u32 base);
f32 plGetFcurveStartTime(MotionTrack *t);
f32 plGetFcurveTime(MotionTrack *t);

s32 plGetMotionSizeFromAAN(MotionFileTrack *m);
void plCreateMotionFromAAN(MotionAnim *a, void *p, s32 n);
f32 plAANGetMotionEndTime(MotionAnim *a);
f32 plAANGetMotionStartTime(MotionAnim *a);
void plCreateMotionFromAANSub_SRT(void *p, MotionAnim *a, MotionFileTrack *m, s32 unused);
void plCreateFcurveDataAAN(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_Linear(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_Hermite(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_Complex(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_LinearShort(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_HermiteShort(MotionFileTrack *t, MotionTrack *k);
void plCreateFcurveDataAAN_ComplexShort(MotionFileTrack *t, MotionTrack *k);

typedef struct {
    s16 id;             /* 0x00 */
    s16 unk2;           /* 0x02 */
    s16 unk4;
    s16 child;          /* 0x06: -1: none */
    s16 sibling;        /* 0x08 */
    s16 unkA;           /* 0x0A */
    u8 unkC[4];
    f32 m[3][4];        /* 0x10 */
} SkelBone;

typedef struct {
    s16 unk0;
    s16 n;              /* 0x02 */
    s32 unk4;           /* 0x04: 0x10 */
    s32 unk8;
    s32 size;           /* 0x0C */
    SkelBone bones[0];  /* 0x10 */
} Skeleton;

typedef struct {
    f32 w[4];
} Qword;

typedef struct {
    s32 type;
    u32 count;          /* 0x04 */
    u32 size;           /* 0x08 */
    u8 data[0];         /* 0x0C */
} WChunk;

typedef struct {
    s32 type;
    u32 count;          /* 0x04 */
    u32 unk8;
    WChunk first[0];    /* 0x0C */
} WChunkFile;

#define WNEXT(c) ((WChunk *)((u8 *)(c) + (c)->size))
WChunk *plAMOGetModelHead(void *p, u32 n);
static WChunk *GetSubDataAMO(WChunkFile *f, s32 type, s32 n);
WChunk *plAMOGetMaterialHead(void *p, u32 n);
WChunk *plAMOGetTextureHead(void *p, u32 n);
static s32 SearchDirectoryAMO(WChunkFile *f, s32 type);
static s32 GetPrimitiveNumAMOModelMesh(WChunkFile *m, u32 n);
static s32 GetMaterialIndexAMOModelMesh(WChunkFile *m, s32 n, s32 k);
static s32 GetAllPrimitiveNumAMOModelMesh(WChunkFile *m);
static s32 GetIndexListDescAMOModelMesh(WChunkFile *m, u32 n);
s32 ModelFile_GetPartList(s16 *out, void *p, u32 n);
static WChunkFile *GetFileHeadAMO(void *p);
s32 plAMOGetMaterialList(void *p, u32 n, s32 *out);
static s32 GetPrimCullTypeAMOModelMesh(WChunkFile *m, s32 n, s32 k);
static s32 GetPrimVertexIndexAMOModelMesh(WChunkFile *m, s32 n, s32 k, s32 j);

/* A mesh converted for drawing (built in work memory: Options.unk4C + 0x200000 / + 0x240000). */
typedef struct {
    u32 flags;          /* 0x00: 0x100000 primitives carry an index, 0x200000 a type, 0x1000 their words */
    s32 count;          /* 0x04: primitives */
    u16 *prims;         /* 0x08: per primitive: length | 0x8000 (flagged) or 0x4000, then the above */
    u32 format;         /* 0x0C */
    struct MeshVertex *verts; /* 0x10 */
    s32 nverts;         /* 0x14 */
    s32 vertSize;       /* 0x18: bytes */
    s32 primSize;       /* 0x1C: bytes */
    s16 nmats;          /* 0x20: how many materials the part's material list holds (not bones) */
} MeshOut;

typedef struct MeshVertex {
    f32 pos[3];         /* 0x00 */
    f32 normal[3];      /* 0x0C */
    u32 color;          /* 0x18: ARGB */
    f32 uv[2];          /* 0x1C */
    u32 bones;          /* 0x24: four bytes, the first in the top byte */
    u32 weights;        /* 0x28: their weights (0-255, adding up to 255) */
} MeshVertex;           /* 0x2C */

static s32 ConvertModelMeshAMO(MeshOut *out, WChunkFile *m);
s32 plAMOCreateClayFromImage(MeshOut *out, void *p, u32 n);
static s32 CheckMaterialChangeAMO(WChunkFile *m);
s32 ConvertModelMeshAMO_NormalModel(MeshOut *out, WChunkFile *m);
s32 ConvertModelMeshAMO_WeightModel(MeshOut *out, WChunkFile *m);
extern s32 D_0023BAC8;          /* the biggest converted mesh part so far (bytes) */
extern u8 *gOptionsWorkMemory;          /* Options.unk4C: work memory */

// src: MH1-SYM 0x0018F0B0
/* GetFileHeadAAN: get file head AAN (motion file).
   Returns the start of a motion (AAN) file, which is its header.
   Both games. */
static Chunk *GetFileHeadAAN(void *p) {
    return p;
}

/* GetModelHeadAAN: get model head AAN (motion file).
   Motion n's chunk.
   Both games. */
MotionFileTrack *GetModelHeadAAN(void *p, s32 n) {
    s32 i;
    u8 *h = (u8 *)GetFileHeadAAN(p);
    u8 *c = h + 0x14;
    MotionFileTrack *t = (MotionFileTrack *)(h + 0x14);

    for (i = 0; i < n; i++) {
        c += t->size;
        t = (MotionFileTrack *)c;
    }
    return t;
}

/* The loop time (0 and 0 when the motions don't loop). */
// src: MH1 0x0018F180
/* Reports whether a motion file loops and, if it does, gives its loop frame.
   Both games. */
s32 plGetLoopInfoAan(void *p, f32 *loop) {
    MotionFile *f = (MotionFile *)GetFileHeadAAN(p);

    s32 r;

    if (f->loops != 0) {
        r = 1;
        *loop = f->loop;
    } else {
        *(s32 *)loop = 0;
        r = 0;
    }
    return r;
}

/* The bytes the loaded motions take. */
// src: MH1 0x0018F1D0
/* plGetMotionSetSizeFromAAN: Capcom's shared library, get motion set size from AAN (motion file).
   Adds up the bytes a motion file's models need once loaded: a header per model plus its tracks.
   Both games. */
s32 plGetMotionSetSizeFromAAN(void *p) {
    MotionFileTrack *m;
    s32 i;
    s32 n = plAANGetModelNum(p);
    s32 size = n * 4 + 0x20;

    for (i = 0; i < n; i++) {
        m = GetModelHeadAAN(p, i);
        size += 8;
        size += m->count * 8;
        size += plGetMotionSizeFromAAN(m);
    }
    return size;
}

/* plCreateMotionSetFromAAN: Capcom's shared library, create motion set from AAN (motion file).
   Load the file's motions to mem (MotionHdr in out).
   Both games. */
s32 plCreateMotionSetFromAAN(MotionHdr *out, u32 mem, void *p) {
    s32 i;
    f32 start;
    f32 loop;
    f32 end;
    MotionHdr *h;
    s32 size = plGetMotionSetSizeFromAAN(p);
    f32 v;
    MotionAnim **a;
    s32 n;

    gMotionLoadBase = mem;
    plFCVSetBaseAddress(mem);
    fmsInitialize(&fms, mem, size, 1);
    h = (MotionHdr *)fmsAllocMemory(&fms, 0x20, 0);
    n = plAANGetModelNum(p);
    h->flags = 0;
    h->n = n;
    h->anims = fmsAllocMemory(&fms, n * 4, 0);
    end = 0.0f;
    h->unk14 = 0;
    h->size = size;
    a = (MotionAnim **)h->anims;
    start = D_00239E08;
    for (i = 0; i < n; i++) {
        *a = (MotionAnim *)fmsAllocMemory(&fms, 8, 0);
        plCreateMotionFromAAN(*a, p, i);
        v = plAANGetMotionEndTime(*a);
        if (v > end) {
            end = v;
        }
        v = plAANGetMotionStartTime(*a);
        if (v < start) {
            start = v;
        }
        a++;
    }
    h->start = start;
    h->end = end;
    if (plGetLoopInfoAan(p, &loop) != 0) {
        h->flags |= 0x8000;
        h->loop = loop;
    } else {
        h->flags &= 0x7FFF;
        *(s32 *)&h->loop = 0;
    }
    for (i = 0; i < n; i++) {
        ((u32 *)h->anims)[i] -= gMotionLoadBase;
    }
    h->anims -= gMotionLoadBase;
    *out = *h;
    out->unk14 = mem;
    return 1;
}

/* plCreateMotionFromAAN: Capcom's shared library, create motion from AAN (motion file).
   Motion n into a.
   Both games. */
void plCreateMotionFromAAN(MotionAnim *a, void *p, s32 n) {
    MotionFileTrack *m;
    MotionFile *f;

    if (plAANGetModelNum(p) < n) {
        return;
    }
    if ((m = GetModelHeadAAN(p, n)) == NULL) {
        return;
    }
    f = (MotionFile *)GetFileHeadAAN(p);
    if (f == NULL) {
        return;
    }
    switch (f->kind) {
    case 1:
        a->flags = 0x1000;
        break;
    case 2:
        a->flags = 0x2000;
        break;
    }
    switch (a->flags & 0xF000) {
    case 0x1000:
    case 0x2000:
        plCreateMotionFromAANSub_SRT(p, a, m, 0);
        break;
    }
}

/* A motion's tracks (unused ones kind 0x20).
   Both games. */
void plCreateMotionFromAANSub_SRT(void *p, MotionAnim *a, MotionFileTrack *m, s32 unused) {
    MotionTrack *tracks;
    MotionFileTrack *t;
    s32 n = m->count;
    u32 type;
    MotionTrack *k;
    s32 i;

    a->n = n;
    tracks = (MotionTrack *)fmsAllocMemory(&fms, n * 8, 0);
    a->tracks = (u32)tracks;
    for (i = 0; i < n; i++) {
        tracks[i].kind = 0x20;
        tracks[i].n = 0;
    }
    t = (MotionFileTrack *)((u8 *)m + 0xC);
    for (i = 0; i < n; i++) {
        type = t->type;
        if (type & 0x80000000) {
            k = &tracks[i];
            plCreateFcurveDataAAN(t, k);
            switch (type & 0x1FF) {
            case 1:
                k->interp = 0;
                break;
            case 2:
                k->interp = 1;
                break;
            case 4:
                k->interp = 2;
                break;
            case 8:
                k->interp = 3;
                break;
            case 0x10:
                k->interp = 4;
                break;
            case 0x20:
                k->interp = 5;
                break;
            case 0x40:
                k->interp = 6;
                break;
            case 0x80:
                k->interp = 7;
                break;
            case 0x100:
                k->interp = 8;
                break;
            }
        }
        t = (MotionFileTrack *)((u8 *)t + t->size);
    }
    a->tracks -= gMotionLoadBase;
}

/* A track's keys, by kind. */
// src: MH1 0x0018F9F0
/* Copies one track's keys out of a motion file, using the copier for the track's key format (linear, hermite or
   complex; 32-bit or 16-bit).
   Both games. */
void plCreateFcurveDataAAN(MotionFileTrack *t, MotionTrack *k) {
    switch ((t->type & 0xFF0000) >> 16) {
    case 0x21:
        plCreateFcurveDataAAN_Linear(t, k);
        break;
    case 0x22:
        plCreateFcurveDataAAN_Hermite(t, k);
        break;
    case 0x23:
        plCreateFcurveDataAAN_Complex(t, k);
        break;
    case 0x11:
        plCreateFcurveDataAAN_LinearShort(t, k);
        break;
    case 0x12:
        plCreateFcurveDataAAN_HermiteShort(t, k);
        break;
    case 0x13:
        plCreateFcurveDataAAN_ComplexShort(t, k);
        break;
    }
}

/* Keys of two floats. */
// src: MH1 0x0018FAC0
/* Copies a track's 32-bit linear keys (time and value) into newly allocated key memory.
   Both games. */
void plCreateFcurveDataAAN_Linear(MotionFileTrack *t, MotionTrack *k) {
    f32 *src = (f32 *)((u8 *)t + 0xC);
    f32 *dst;
    s32 i;

    k->kind = 0x21;
    k->interp = 0;
    k->n = t->count;
    dst = (f32 *)fmsAllocMemory(&fms, k->n * 8, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    }
    k->keys -= gMotionLoadBase;
}

/* Keys of four floats. */
// src: MH1 0x0018FB70
/* Copies a track's 32-bit hermite keys (four floats each) into newly allocated key memory.
   Both games. */
void plCreateFcurveDataAAN_Hermite(MotionFileTrack *t, MotionTrack *k) {
    f32 *src = (f32 *)((u8 *)t + 0xC);
    f32 *dst;
    s32 i;

    k->kind = 0x22;
    k->interp = 0;
    k->n = t->count;
    dst = (f32 *)fmsAllocMemory(&fms, k->n * 16, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    }
    k->keys -= gMotionLoadBase;
}

/* Keys of a word and four floats. */
// src: MH1 0x0018FC30
/* Copies a track's 32-bit complex keys (five words each) into newly allocated key memory.
   Both games. */
void plCreateFcurveDataAAN_Complex(MotionFileTrack *t, MotionTrack *k) {
    f32 *src = (f32 *)((u8 *)t + 0xC);
    f32 *dst;
    s32 i;

    k->kind = 0x23;
    k->interp = 0;
    k->n = t->count;
    dst = (f32 *)fmsAllocMemory(&fms, k->n * 20, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        ((u32 *)dst)[0] = ((u32 *)src)[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        src += 5;
        dst += 5;
    }
    k->keys -= gMotionLoadBase;
}

/* Keys of two halves. */
// src: MH1 0x0018FD00
/* Copies a track's 16-bit linear keys into newly allocated key memory.
   Both games. */
void plCreateFcurveDataAAN_LinearShort(MotionFileTrack *t, MotionTrack *k) {
    u16 *src = (u16 *)((u8 *)t + 0xC);
    u16 *dst;
    s32 i;

    k->kind = 0x11;
    k->interp = 0;
    k->n = t->count;
    dst = (u16 *)fmsAllocMemory(&fms, k->n * 4, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    }
    k->keys -= gMotionLoadBase;
}

/* Keys of four halves. */
// src: MH1 0x0018FDB0
/* Copies a track's 16-bit hermite keys into newly allocated key memory.
   Both games. */
void plCreateFcurveDataAAN_HermiteShort(MotionFileTrack *t, MotionTrack *k) {
    u16 *src = (u16 *)((u8 *)t + 0xC);
    u16 *dst;
    s32 i;

    k->kind = 0x12;
    k->interp = 0;
    k->n = t->count;
    dst = (u16 *)fmsAllocMemory(&fms, k->n * 8, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    }
    k->keys -= gMotionLoadBase;
}

/* Keys of a word and four halves. */
// src: MH1 0x0018FE70
/* Copies a track's 16-bit complex keys into newly allocated key memory.
   Both games. */
void plCreateFcurveDataAAN_ComplexShort(MotionFileTrack *t, MotionTrack *k) {
    u16 *src = (u16 *)((u8 *)t + 0xC);
    u16 *dst;
    s32 i;

    k->kind = 0x13;
    k->interp = 0;
    k->n = t->count;
    dst = (u16 *)fmsAllocMemory(&fms, k->n * 12, 0);
    k->keys = (u32)dst;
    for (i = 0; i < k->n; i++) {
        *(u32 *)dst = *(u32 *)src;
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        src += 6;
        dst += 6;
    }
    k->keys -= gMotionLoadBase;
}

/* The motion's last key time over its tracks. */
// src: MH1 0x0018FF40
/* plAANGetMotionEndTime: Capcom's shared library, AAN (motion file) get motion end time.
   Returns the latest end time among a motion's tracks.
   Both games. */
f32 plAANGetMotionEndTime(MotionAnim *a) {
    f32 t = 0.0f;
    f32 v;
    s32 i;

    for (i = 0; i < (s16)a->n; i++) {
        v = plGetFcurveTime((MotionTrack *)(a->tracks + gMotionLoadBase) + i);
        if (v > t) {
            t = v;
        }
    }
    return t;
}

/* Its first key time. */
// src: MH1 0x0018FFE0
/* plAANGetMotionStartTime: Capcom's shared library, AAN (motion file) get motion start time.
   Returns the earliest start time among a motion's tracks.
   Both games. */
f32 plAANGetMotionStartTime(MotionAnim *a) {
    f32 t = D_00239E08;
    f32 v;
    s32 i;

    for (i = 0; i < (s16)a->n; i++) {
        v = plGetFcurveStartTime((MotionTrack *)(a->tracks + gMotionLoadBase) + i);
        if (v < t) {
            t = v;
        }
    }
    return t;
}

// src: MH1 0x00190080
/* plAANGetModelNum: Capcom's shared library, AAN (motion file) get model count.
   Returns how many models a motion file animates.
   Both games. */
s32 plAANGetModelNum(void *p) {
    return GetFileHeadAAN(p)->count;
}

/* Chunk count. */
// src: MH1 0x001900A0
/* plAHIGetModelNum: Capcom's shared library, AHI (skeleton file) get model count.
   Returns how many models a skeleton (AHI) file holds, not counting its trailing marker chunk.
   Both games. */
s32 plAHIGetModelNum(void *p) {
    ChunkFile *f = GetFileHeadAHI(p);
    s32 n = f->count;

    if (f->flags & 0x80000000) {
        n--;
    }
    return n;
}

/* Root count. */
// src: MH1 0x001900E0
/* plAHIGetTreeNum: Capcom's shared library, AHI (skeleton file) get tree count.
   Returns how many bone trees a skeleton file holds.
   Both games. */
s32 plAHIGetTreeNum(ChunkFile *f) {
    Chunk *c = GetDataHeadAHI(f, 0);

    if (c != NULL) {
        return c->count;
    }
    return 0;
}

/* Root n's bone. */
// src: MH1 0x00190110
/* plAHIGetTreeRootModel: Capcom's shared library, AHI (skeleton file) get tree root model.
   Returns the model number at the root of bone tree n, or -1 when there is none.
   Both games. */
s32 plAHIGetTreeRootModel(ChunkFile *f, u32 n) {
    Chunk *c = GetDataHeadAHI(f, 0);

    if (c != NULL && n < c->count) {
        return ((s32 *)c->data)[n];
    }
    return -1;
}

/* The size of root n's tree. */
// src: MH1 0x00190170
/* plAHIGetTreeModelNum: Capcom's shared library, AHI (skeleton file) get tree model count.
   Counts the models in bone tree n.
   Both games. */
static s32 plAHIGetTreeModelNum(ChunkFile *f, u32 n) {
    return plAHIGetTreeModelNum2(f, plAHIGetTreeRootModel(f, n));
}

// src: MH1 0x001901A0
/* plAHIGetTreeModelNum2: Capcom's shared library, AHI (skeleton file) get tree model count 2.
   Counts the models in the tree below one bone.
   Both games. */
static s32 plAHIGetTreeModelNum2(ChunkFile *f, s32 bone) {
    tree_model_num = 0;
    GetTreeModelNum(f, bone);
    return tree_model_num;
}

// src: MH1 0x001901C0
/* GetTreeModelNum: get tree model count.
   Adds one for this bone, then walks its child and sibling links.
   Both games. */
static void GetTreeModelNum(ChunkFile *f, s32 bone) {
    s32 *b;

    tree_model_num++;
    b = GetModelDataAHI(f, bone);
    if (b[2] != -1) {
        GetTreeModelNum(f, b[2]);
    }
    if (b[3] != -1) {
        GetTreeModelNum(f, b[3]);
    }
}

// src: MH1-SYM 0x00190230
/* GetFileHeadAHI: get file head AHI (skeleton file).
   Returns the start of a skeleton (AHI) file, which is its header.
   Both games. */
static ChunkFile *GetFileHeadAHI(void *p) {
    return p;
}

/* The first chunk of this type. */
// src: MH1-SYM 0x00190240
/* GetDataHeadAHI: get data head AHI (skeleton file).
   Finds the first chunk of the given type in a skeleton file; NULL when there is none.
   Both games. */
Chunk *GetDataHeadAHI(ChunkFile *f, s32 type) {
    u32 i;
    u32 n = GetFileHeadAHI(f)->count;

    f = (ChunkFile *)f->first;
    for (i = 0; i < n; i++) {
        if (((Chunk *)f)->type == type) {
            return (Chunk *)f;
        }
        f = (ChunkFile *)NEXT_CHUNK((Chunk *)f);
    }
    return NULL;
}

/* The n-th chunk that isn't a type 0 one. */
// src: MH1-SYM 0x001902B0
/* GetModelDataHeadAHI: get model data head AHI (skeleton file).
   Finds model chunk n, counting only the chunks whose type is not 0.
   Both games. */
Chunk *GetModelDataHeadAHI(ChunkFile *f, u32 n) {
    u32 k = 0;
    u32 i;
    u32 count = GetFileHeadAHI(f)->count;

    if (n < count) {
        f = (ChunkFile *)f->first;
        for (i = 0; i < count; i++) {
            if (((Chunk *)f)->type != 0) {
                if (k == n) {
                    return (Chunk *)f;
                }
                k++;
            }
            f = (ChunkFile *)NEXT_CHUNK((Chunk *)f);
        }
    }
    return NULL;
}

/* Bone n's data. */
// src: MH1 0x00190340
/* GetModelDataAHI: get model data AHI (skeleton file).
   Returns the data of model chunk n, or NULL.
   Both games. */
static void *GetModelDataAHI(ChunkFile *f, u32 n) {
    Chunk *c = GetModelDataHeadAHI(f, n);

    if (c != NULL) {
        return c->data;
    }
    return NULL;
}

/* The size of root's skeleton (0x10 + 0x40 per bone). */
// src: MH1 0x00190370
/* plGetInitMotionSetSizeFromAHI: Capcom's shared library, get set up motion set size from AHI (skeleton file).
   Returns the bytes the initial pose of one bone tree needs: 0x40 per model plus a 0x10-byte header.
   Both games. */
static s32 plGetInitMotionSetSizeFromAHI(ChunkFile *f, s32 root) {
    if (root >= plAHIGetTreeNum(f)) {
        return 0;
    }
    return (plAHIGetTreeModelNum(f, root) << 6) + 0x10;
}

/* plCreateInitMotionSetFromAHI: Capcom's shared library, create set up motion set from AHI (skeleton file).
   Builds root's skeleton in out; hdr gets out's header with word 2 pointing at out.
   Both games. */
s32 plCreateInitMotionSetFromAHI(Qword *hdr, Skeleton *out, ChunkFile *f, s32 root) {
    s32 *src;
    s32 n;
    s32 first;
    SkelBone *b;
    s32 i;
    s32 k;

    if (root >= plAHIGetTreeNum(f)) {
        return 0;
    }
    out->size = plGetInitMotionSetSizeFromAHI(f, root);
    out->n = n = plAHIGetTreeModelNum(f, root);
    b = out->bones;
    out->unk4 = 0x10;
    out->unk8 = 0;
    for (i = 0; i < n; i++) {
        for (k = 0; k < 4; k++) {
            b[i].m[0][k] = 0;
            b[i].m[1][k] = 0;
            b[i].m[2][k] = 0;
        }
    }
    first = plAHIGetTreeRootModel(f, root);
    for (i = 0; i < n; i++) {
        src = GetModelDataAHI(f, i + first);
        b->id = src[0];
        b->unk2 = src[0x11];
        b->child = src[2];
        b->sibling = src[3];
        if (b->child != -1) {
            b->child -= (s16)first;
        }
        if (b->sibling != -1) {
            b->sibling -= (s16)first;
        }
        b->unkA = src[0x10];
        for (k = 0; k < 4; k++) {
            b->m[0][k] = *(f32 *)((s32)src + (k * 4 + 16));
            b->m[1][k] = *(f32 *)((s32)src + (k * 4 + 32));
            b->m[2][k] = *(f32 *)((s32)src + (k * 4 + 48));
        }
        b++;
    }
    *hdr = *(Qword *)out;
    ((Skeleton **)hdr)[2] = out;
    return 1;
}

/* The second kind of chunk file (meshes): word types. Type 2 is the table of meshes (sub-files),
   5 the strips (count = the strip's length), 6 indices, 7 vertices (12 bytes), 8 normals (12),
   10 uvs (8), 11 colors (16), 12 weights, 0x50000 a part's material list, 0xF0000 its draw states (0x48
   bytes), 0x100000 its matrix list (model_2.h names them MODEL_CHUNK_*). */

// src: MH1 0x00190720
/* plAMOGetModelAttribute: Capcom's shared library, AMO (model file) get model attribute.
   Copies a model's draw states (the 18-word block, 0x48 bytes) out of an AMO file; -1 when the model has none, -2 when
   its version is not 1.
   Both games. */
s32 plAMOGetModelAttribute(u32 *out, void *p, u32 n) {
    WChunk *c = plAMOGetModelHead(p, n);
    u32 *src;

    if (c->type != 4) {
        return -1;
    }
    c = GetSubDataAMO((WChunkFile *)c, 0xF0000, 0);
    if (c == NULL) {
        return -1;
    }
    src = (u32 *)c->data;
    out[0] = src[0];
    if ((out[0] & 0xFFFF0000) != 0x10000) {
        return -2;
    }
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = src[3];
    out[4] = src[4];
    out[5] = src[5];
    out[6] = src[6];
    out[7] = src[7];
    out[8] = src[8];
    out[9] = src[9];
    out[10] = src[10];
    out[11] = src[11];
    out[12] = src[12];
    out[13] = src[13];
    out[14] = src[14];
    out[15] = src[15];
    out[16] = src[16];
    out[17] = src[17];
    return 0;
}

/* Mesh count. */
// src: MH1 0x00190850
/* plAMOGetModelNum: Capcom's shared library, AMO (model file) get model count.
   Returns how many models an AMO file holds.
   Both games. */
s32 plAMOGetModelNum(void *p) {
    WChunkFile *f = GetFileHeadAMO(p);
    WChunk *c;

    if (SearchDirectoryAMO(f, 2) != 0) {
        return 0;
    }
    c = GetSubDataAMO(f, 2, 0);
    if (c == NULL) {
        return 0;
    }
    return c->count;
}

/* Table 9's count. */
// src: MH1 0x00190970
/* plAMOGetMaterialNum: Capcom's shared library, AMO (model file) get material count.
   Returns how many materials an AMO file holds.
   Both games. */
s32 plAMOGetMaterialNum(void *p) {
    WChunkFile *f = GetFileHeadAMO(p);
    WChunk *c;

    if (SearchDirectoryAMO(f, 9) != 0) {
        return 0;
    }
    c = GetSubDataAMO(f, 9, 0);
    if (c == NULL) {
        return 0;
    }
    return c->count;
}

// src: PAL-SERVER 0x0019A110 GUESS (confidence: medium)
/* plAMOGetMaterialData: Capcom's shared library, AMO (model file) get material data.
   Returns the data of material n of an AMO file, or NULL when there is none.
   Both games. */
void *plAMOGetMaterialData(void *p, u32 n) {
    WChunk *c = plAMOGetMaterialHead(p, n);

    if (c == NULL) {
        return NULL;
    }
    return c->data;
}

/* plAMOGetTextureData: Capcom's shared library, AMO (model file) get texture data.
   Returns the pixel data of texture n in a model file, or NULL when it is missing.
   Both games. */
// src: MH1-SYM 0x00190C70
void *plAMOGetTextureData(void *p, u32 n) {
    WChunk *c = plAMOGetTextureHead(p, n);

    if (c == NULL) {
        return NULL;
    }
    return c->data;
}

/* plAMOGetMaterialListNum: Capcom's shared library, AMO (model file) get material list count.
   The number of entries in mesh n's material list (chunk 0x50000); 0 when it has none.
   Both games. */
// src: MH1 0x00190CA0
s32 plAMOGetMaterialListNum(void *p, u32 n) {
    WChunk *c = plAMOGetModelHead(p, n);

    if (c == NULL) {
        return 0;
    }
    c = GetSubDataAMO((WChunkFile *)c, 0x50000, 0);
    if (c == NULL) {
        return 0;
    }
    return c->count;
}

/* GetFileHeadAMO: get file head AMO (model file).
   Returns the file header of a model file (the file itself).
   Both games. */
// src: MH1-SYM 0x00190E20
static WChunkFile *GetFileHeadAMO(void *p) {
    return p;
}

/* 0 when f has a child chunk of the type, else -1.
   Both games. */
// src: MH2 0x002F6FA0
// src: MH1 0x00190E30
static s32 SearchDirectoryAMO(WChunkFile *f, s32 type) {
    WChunk *c = (WChunk *)f;   /* walks the children; shares the parameter's register */
    u32 i = 0;
    u32 count = c->count;

    for (c = c + 1; i < count; i++) {
        if (c->type == type) {
            return 0;
        }
        c = WNEXT(c);
    }
    return -1;
}

/* f's n-th child chunk of the type, or its n-th child of any type for type -1; NULL when there is none.
   Both are static: the callers below keep values in caller-saved registers across the calls (see
   model_file.c).
   Both games. */
// src: MH2 0x002F7000
// src: MH1 0x00190E90
static WChunk *GetSubDataAMO(WChunkFile *f, s32 type, s32 n) {
    s32 i;
    s32 count;
    WChunk *c = (WChunk *)f;   /* walks the children; shares the parameter's register */

    if (type != -1) {
        count = c->count;
        i = 0;
        for (c = c + 1; i < count; i++) {
            if (c->type == type) {
                if (n == 0) {
                    return c;
                }
                n--;
            }
            c = WNEXT(c);
        }
    } else if ((u32)n < c->count) {
        c = c + 1;
        for (i = 0; i < n; i++) {
            c = WNEXT(c);
        }
        return c;
    }
    return NULL;
}

/* GetIndexListNumAMOModelMesh: get index list count AMO (model file) model mesh.
   Strip count (-1: none).
   Both games. */
// src: MH1 0x00190FC0
static s32 GetIndexListNumAMOModelMesh(WChunkFile *m) {
    WChunk *c = GetSubDataAMO(m, 5, 0);

    if (c == NULL) {
        return -1;
    }
    return c->count;
}

/* Strip n's type.
   Both games. */
static s32 GetIndexListDescAMOModelMesh(WChunkFile *m, u32 n) {
    WChunk *c = GetSubDataAMO(m, 5, 0);
    s32 i;

    if (c == NULL) {
        return -1;
    }
    if (c->count <= n) {
        return -1;
    }
    c = c + 1;
    for (i = 0; i < (s32)n; i++) {
        c = WNEXT(c);
    }
    return c->type;
}

/* GetPrimitiveNumAMOModelMesh: get primitive count AMO (model file) model mesh.
   Strip n's count.
   Both games. */
static s32 GetPrimitiveNumAMOModelMesh(WChunkFile *m, u32 n) {
    WChunk *c = GetSubDataAMO(m, 5, 0);
    s32 i;

    if (c == NULL) {
        return -1;
    }
    if (c->count <= n) {
        return -1;
    }
    c = c + 1;
    for (i = 0; i < (s32)n; i++) {
        c = WNEXT(c);
    }
    return c->count;
}

/* GetAllPrimitiveNumAMOModelMesh: get all primitive count AMO (model file) model mesh.
   All strips' counts.
   Both games. */
static s32 GetAllPrimitiveNumAMOModelMesh(WChunkFile *m) {
    u32 n;
    u32 i;
    s32 sum = 0;

    if ((n = GetIndexListNumAMOModelMesh(m)) == -1) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        sum += GetPrimitiveNumAMOModelMesh(m, i);
    }
    return sum;
}

/* GetVertexNumAMOModelMesh: get vertex count AMO (model file) model mesh.
   Vertex count (-1: none).
   Both games. */
// src: MH1 0x00191270
static s32 GetVertexNumAMOModelMesh(WChunkFile *m) {
    WChunk *c = GetSubDataAMO(m, 0x70000, 0);

    if (c == NULL) {
        return -1;
    }
    return c->count;
}

/* GetMaterialIndexAMOModelMesh: get material index AMO (model file) model mesh.
   Strip n's k-th index.
   Both games. */
static s32 GetMaterialIndexAMOModelMesh(WChunkFile *m, s32 n, s32 k) {
    WChunk *c;
    WChunk *d;
    s32 sum = 0;
    s32 i;

    if (GetIndexListNumAMOModelMesh(m) < n) {
        return -1;
    }
    c = GetSubDataAMO(m, 5, 0);
    if (c == NULL) {
        return -1;
    }
    d = c + 1;
    for (i = 0; i < n; i++) {
        sum += d->count;
        d = WNEXT(d);
    }
    sum += k;
    c = GetSubDataAMO(m, 0x60000, 0);
    if (c == NULL) {
        return -1;
    }
    return ((s32 *)c->data)[sum];
}

/* Strip n's k-th primitive's length (each is {flags | length, length words}).
   Both games. */
static s32 GetPrimVertexNumAMOModelMesh(WChunkFile *m, s32 n, s32 k) {
    WChunk *c;
    u32 *p;
    u32 len;
    s32 i;

    if (GetIndexListNumAMOModelMesh(m) < n) {
        return -1;
    }
    c = GetSubDataAMO(m, 5, 0);
    if (c == NULL) {
        return -1;
    }
    p = (u32 *)((WChunkFile *)c)->first;
    for (i = 0; i < n; i++) {
        p = (u32 *)WNEXT((WChunk *)p);
    }
    p = (u32 *)((WChunk *)p)->data;
    for (i = 0; i <= k; i++) {
        len = *p & 0x7FFFFFFF;
        p = (u32 *)((u8 *)p + (len * 4 + 4));
    }
    return len;
}

/* Strip n's k-th primitive's flag (bit 31).
   Both games. */
static s32 GetPrimCullTypeAMOModelMesh(WChunkFile *m, s32 n, s32 k) {
    WChunk *c;
    u32 *p;
    u32 flag;
    s32 i;

    if (GetIndexListNumAMOModelMesh(m) < n) {
        return -1;
    }
    c = GetSubDataAMO(m, 5, 0);
    if (c == NULL) {
        return -1;
    }
    p = (u32 *)((WChunkFile *)c)->first;
    for (i = 0; i < n; i++) {
        p = (u32 *)WNEXT((WChunk *)p);
    }
    p = (u32 *)((WChunk *)p)->data;
    for (i = 0; i <= k; i++) {
        flag = *p & 0x80000000;
        p = (u32 *)((u8 *)p + ((*p & 0x7FFFFFFF) * 4 + 4));
    }
    return flag != 0;
}

/* Strip n's k-th primitive's j-th word.
   Both games. */
static s32 GetPrimVertexIndexAMOModelMesh(WChunkFile *m, s32 n, s32 k, s32 j) {
    WChunk *c;
    u32 *p;
#ifndef VERSION_F2_PAL
    u32 *q;
#endif
    s32 i;

    if (GetIndexListNumAMOModelMesh(m) < n) {
        return -1;
    }
    c = GetSubDataAMO(m, 5, 0);
    if (c == NULL) {
        return -1;
    }
    p = (u32 *)((WChunkFile *)c)->first;
    for (i = 0; i < n; i++) {
        p = (u32 *)WNEXT((WChunk *)p);
    }
    p = (u32 *)((WChunk *)p)->data;
    for (i = 0; i < k; i++) {
        p = (u32 *)((u8 *)p + ((*p & 0x7FFFFFFF) * 4 + 4));
    }
#ifndef VERSION_F2_PAL
    q = p + 1;
#endif
    if (j >= (s32)(*p & 0x7FFFFFFF)) {
        return -1;
    }
#ifdef VERSION_F2_PAL
    return p[j + 1];
#else
    return q[j];
#endif
}

/* GetVertexAMOModelMesh: get vertex AMO (model file) model mesh.
   Vertex n (3 floats).
   Both games. */
static f32 *GetVertexAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0x70000, 0);

    if (c == NULL) {
        return NULL;
    }
    return (f32 *)c->data + n * 3;
}

/* GetNormalAMOModelMesh: get normal AMO (model file) model mesh.
   Normal n.
   Both games. */
static f32 *GetNormalAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0x80000, 0);

    if (c == NULL) {
        return NULL;
    }
    return (f32 *)c->data + n * 3;
}

/* UV n.
   Both games. */
static f32 *GetStAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0xA0000, 0);

    if (c == NULL) {
        return NULL;
    }
    return (f32 *)c->data + n * 2;
}

/* GetVertexColorAMOModelMesh: get vertex color AMO (model file) model mesh.
   Color n.
   Both games. */
static f32 *GetVertexColorAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0xB0000, 0);

    if (c == NULL) {
        return NULL;
    }
    return (f32 *)c->data + n * 4;
}

/* GetWeightNumAMOModelMesh: get weight count AMO (model file) model mesh.
   Vertex n's weight count (each vertex: {count, count * {bone, weight}}).
   Both games. */
static s32 GetWeightNumAMOModelMesh(WChunkFile *m, s32 n) {
    WChunk *c = GetSubDataAMO(m, 0xC0000, 0);
    s32 *p;
    s32 i;
    s32 k;

    if (c == NULL) {
        return -1;
    }
    p = (s32 *)c->data;
    for (i = 0; i < n; i++) {
        k = *p;
        p++;
        p += k * 2;
    }
    return *p;
}

/* GetWeightAMOModelMesh: get weight AMO (model file) model mesh.
   Vertex n's k-th weight ({bone, weight}).
   Both games. */
static s32 *GetWeightAMOModelMesh(WChunkFile *m, s32 n, s32 k) {
    WChunk *c = GetSubDataAMO(m, 0xC0000, 0);
    s32 *p;
    s32 i;
    s32 j;

    if (c == NULL) {
        return NULL;
    }
    p = (s32 *)c->data;
    for (i = 0; i < n; i++) {
        j = *p;
        p++;
        p += j * 2;
    }
    if (k >= *p) {
        return NULL;
    }
    p++;
    p += k * 2;
    return p;
}

/* plAMOCreateClayFromImage: Capcom's shared library, AMO (model file) create clay from image.
   Mesh n of the file, converted (only type 4 meshes; 3, 6, 7, 8 are skipped).
   Both games. */
// src: PAL-SERVER 0x0019AAF0 GUESS (confidence: medium)
s32 plAMOCreateClayFromImage(MeshOut *out, void *p, u32 n) {
    WChunk *c;
    WChunk *m;

    GetFileHeadAMO(p); /* the original passes p on, not the result */
    c = GetSubDataAMO(p, 2, 0);
    if (c == NULL) {
        return 0;
    }
    if (c->count <= n) {
        return 0;
    }
    if ((m = plAMOGetModelHead(p, n)) == NULL) {
        return 0;
    }
    switch (m->type) {
    case 3:
    case 6:
    case 7:
    case 8:
        return 0;
    case 4:
        out->nmats = plAMOGetMaterialListNum(p, n);
        return ConvertModelMeshAMO(out, (WChunkFile *)m);
    }
    return 0;
}

/* ConvertModelMeshAMO: convert model mesh AMO (model file).
   Converts a model mesh to mesh output data, as a plain or a weighted (skinned) model.
   Both games. */
static s32 ConvertModelMeshAMO(MeshOut *out, WChunkFile *m) {
    if (SearchDirectoryAMO(m, 0xC0000) != 0) {
        return ConvertModelMeshAMO_NormalModel(out, m);
    }
    return ConvertModelMeshAMO_WeightModel(out, m);
}

/* CheckMaterialChangeAMO: check material change AMO (model file).
   1 when the strips' indices aren't all the same as strip 0's first.
   Both games. */
static s32 CheckMaterialChangeAMO(WChunkFile *m) {
    s32 i;
    s32 k;
    s32 n;
    s32 count;
    s32 first;

    first = GetMaterialIndexAMOModelMesh(m, 0, 0);
    n = GetIndexListNumAMOModelMesh(m);
    for (i = 0; i < n; i++) {
        count = GetPrimitiveNumAMOModelMesh(m, i);
        for (k = 0; k < count; k++) {
            if (first != GetMaterialIndexAMOModelMesh(m, i, k)) {
                return 1;
            }
        }
    }
    return 0;
}

/* ConvertModelMeshAMO_WeightModel: convert model mesh AMO (model file), weight model.
   Convert a mesh with vertex weights: its primitives to a u16 list, its vertices to MeshVertex
   (colours to bytes, weights to 0-255 over at most 4 bones, the strongest last one taking what the
   rounding left). 0 when a part is too big (over 0x40000 bytes) or there's no work memory.
   Both games. */
#pragma push
#pragma optimization_level 4
/* ConvertModelMeshAMO_WeightModel: convert model mesh AMO (model file), weight model.
   Convert a mesh with vertex weights: its primitives to a u16 list, its vertices to MeshVertex
   (colours to bytes, weights to 0-255 over at most 4 bones, the strongest last one taking what the
   rounding left). 0 when a part is too big (over 0x40000 bytes) or there's no work memory.
   Both games. */
/* match: optimisation level 4 for this function and compiler 3.0b38 for the file (every function of the file
   matches there; at 3.0b52 this one does not). One byte cursor for the strips and the vertices, the skin kind as a
   switch (case 0x30000 first) and the locals in Monster Hunter 2's order (Mesh_BuildSkinned in mh2-decomp's
   src/sub_main/model_file.c, CC0); the work memory read as gOptions.workMemory. */
s32 ConvertModelMeshAMO_WeightModel(MeshOut *out, WChunkFile *m) {
    s32 i;
    s32 k;
    s32 j;
    s32 nprims;
    s32 n;
    u8 *c;
    s32 type;
    s32 total;
    s32 size;
    s32 last;
    s32 len;
    s32 w[4];
    f32 *f;
    s32 *wt;
    s32 bones[4];
    s32 nstrips;

    SearchDirectoryAMO(m, 0xA0000);
    out->flags = 0x221000;
    nstrips = GetIndexListNumAMOModelMesh(m);
    out->count = GetAllPrimitiveNumAMOModelMesh(m);
    if (CheckMaterialChangeAMO(m) == 1) {
        out->flags |= 0x100000;
    }
    total = 0;
    for (i = 0; i < nstrips; i++) {
        nprims = GetPrimitiveNumAMOModelMesh(m, i);
        for (k = 0; k < nprims; k++) {
            total += GetPrimVertexNumAMOModelMesh(m, i, k);
        }
    }
    size = (out->count + total) * 2;
    if (out->flags & 0x100000) {
        size += out->count * 2;
    }
    if (out->flags & 0x200000) {
        size += out->count * 2;
    }
    if (D_0023BAC8 < size) {
        D_0023BAC8 = size;
    }
    if (size > 0x40000) {
        return 0;
    }
    if (gOptions.workMemory == 0) {
        return 0;
    }
    out->prims = (u16 *)(gOptions.workMemory + 0x200000);
    out->primSize = size;
    c = (u8 *)out->prims;
    for (i = 0; i < nstrips; i++) {
        nprims = GetPrimitiveNumAMOModelMesh(m, i);
        type = GetIndexListDescAMOModelMesh(m, i);
        for (k = 0; k < nprims; k++) {
            len = GetPrimVertexNumAMOModelMesh(m, i, k);
            *(u16 *)c = len;
            if (GetPrimCullTypeAMOModelMesh(m, i, k) != 0) {
                *(u16 *)c |= 0x8000;
            } else {
                *(u16 *)c |= 0x4000;
            }
            c += 2;
            if (out->flags & 0x100000) {
                *(u16 *)c = GetMaterialIndexAMOModelMesh(m, i, k);
                c += 2;
            }
            if (out->flags & 0x200000) {
                switch (type) {
                case 0x30000:
                    *(u16 *)c = 0;
                    break;
                case 0x40000:
                    *(u16 *)c = 1;
                    break;
                }
                c += 2;
            }
            if (out->flags & 0x1000) {
                for (j = 0; j < len; j++) {
                    *(u16 *)c = GetPrimVertexIndexAMOModelMesh(m, i, k, j);
                    c += 2;
                }
            }
        }
    }
    out->format = 0x35;
    out->format |= 0x100;
    out->nverts = GetVertexNumAMOModelMesh(m);
    size = out->nverts * sizeof(MeshVertex);
    if (D_0023BAC8 < size) {
        D_0023BAC8 = size;
    }
    if (size > 0x40000) {
        return 0;
    }
    if (gOptions.workMemory == 0) {
        return 0;
    }
    out->verts = (MeshVertex *)(gOptions.workMemory + 0x240000);
    out->vertSize = size;
    c = (u8 *)out->verts;
    for (i = 0; i < out->nverts; i++) {
        f = GetVertexAMOModelMesh(m, i);
        ((MeshVertex *)c)->pos[0] = f[0];
        ((MeshVertex *)c)->pos[1] = f[1];
        ((MeshVertex *)c)->pos[2] = f[2];
        f = GetNormalAMOModelMesh(m, i);
        ((MeshVertex *)c)->normal[0] = f[0];
        ((MeshVertex *)c)->normal[1] = f[1];
        ((MeshVertex *)c)->normal[2] = f[2];
        f = GetStAMOModelMesh(m, i);
        ((MeshVertex *)c)->uv[0] = f[0];
        ((MeshVertex *)c)->uv[1] = f[1];
        f = GetVertexColorAMOModelMesh(m, i);
        ((MeshVertex *)c)->color = ((u32)f[3] << 24) | ((u32)f[0] << 16) | ((u32)f[1] << 8) | (u32)f[2];
        ((MeshVertex *)c)->bones = 0;
        ((MeshVertex *)c)->weights = 0;
        n = GetWeightNumAMOModelMesh(m, i);
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        w[3] = 0;
        last = 0;
        bones[0] = 0;
        bones[1] = 0;
        bones[2] = 0;
        bones[3] = 0;
        for (k = 0; k < n; k++) {
            wt = GetWeightAMOModelMesh(m, i, k);
            w[k] = (s32)(255.0f * *(f32 *)&wt[1] / 100.0f) & 0xFF;
            if (0 < w[k]) {
                last = k;
            }
            bones[k] = *(u8 *)wt;
        }
        w[last] += 255 - w[0] - w[1] - w[2] - w[3];
        for (k = 0; k < n - 1; k++) {
            if (w[k] == 0) {
                w[k] = w[k + 1];
                bones[k] = bones[k + 1];
                w[k + 1] = 0;
            }
        }
        ((MeshVertex *)c)->weights = (w[0] << 24) | (w[1] << 16) | (w[2] << 8) | w[3];
        ((MeshVertex *)c)->bones = (bones[0] << 24) | (bones[1] << 16) | (bones[2] << 8) | bones[3];
        c += sizeof(MeshVertex);
    }
    return 1;
}
#pragma pop

/* ConvertModelMeshAMO_NormalModel: convert model mesh AMO (model file), normal model.
   Convert a mesh without vertex weights: primitives as ConvertModelMeshAMO_WeightModel's (no type), vertices of
   position, normal, colour and (when the mesh has UVs) UV: 0x24 bytes, or 0x1C without UVs (the
   buffer is sized for 0x24 either way).
   Both games. */
s32 ConvertModelMeshAMO_NormalModel(MeshOut *out, WChunkFile *m) {
    s32 vi;
    s32 size;
    s32 nstrips;
    s32 i;
    s32 k;
    u16 *p;
    s32 nprims;
    s32 len;
    s32 total;
    s32 uv;
    s32 j;
    u8 *v;
    f32 *f;

    uv = 0;
    if (SearchDirectoryAMO(m, 0xA0000) == 0) {
        uv = 1;
    }
    out->flags = 0x21000;
    nstrips = GetIndexListNumAMOModelMesh(m);
    out->count = GetAllPrimitiveNumAMOModelMesh(m);
    if (CheckMaterialChangeAMO(m) == 1) {
        out->flags |= 0x100000;
    }
    total = 0;
    for (i = 0; i < nstrips; i++) {
        nprims = GetPrimitiveNumAMOModelMesh(m, i);
        for (k = 0; k < nprims; k++) {
            total += GetPrimVertexNumAMOModelMesh(m, i, k);
        }
    }
    size = (out->count + total) * 2;
    if (out->flags & 0x100000) {
        size += out->count * 2;
    }
    if (D_0023BAC8 < size) {
        D_0023BAC8 = size;
    }
    if (size > 0x40000) {
        return 0;
    }
    if (gOptions.workMemory == 0) {
        return 0;
    }
    out->prims = (u16 *)(gOptions.workMemory + 0x200000);
    out->primSize = size;
    p = out->prims;
    for (i = 0; i < nstrips; i++) {
        nprims = GetPrimitiveNumAMOModelMesh(m, i);
        for (k = 0; k < nprims; k++) {
            len = GetPrimVertexNumAMOModelMesh(m, i, k);
            *p = len;
            if (GetPrimCullTypeAMOModelMesh(m, i, k) != 0) {
                *p |= 0x8000;
            } else {
                *p |= 0x4000;
            }
            p++;
            if (out->flags & 0x100000) {
                *p++ = GetMaterialIndexAMOModelMesh(m, i, k);
            }
            if (out->flags & 0x1000) {
                for (j = 0; j < len; j++) {
                    *p++ = GetPrimVertexIndexAMOModelMesh(m, i, k, j);
                }
            }
        }
    }
    out->format = 0x25;
    if (uv) {
        out->format |= 0x10;
    }
    out->nverts = GetVertexNumAMOModelMesh(m);
    size = out->nverts * 0x24;
    if (D_0023BAC8 < size) {
        D_0023BAC8 = size;
    }
    if (size > 0x40000) {
        return 0;
    }
    if (gOptions.workMemory == 0) {
        return 0;
    }
    out->verts = (MeshVertex *)(gOptions.workMemory + 0x240000);
    out->vertSize = size;
    v = (u8 *)out->verts;
    for (vi = 0; vi < out->nverts; vi++) {
        if (uv) {
            f = GetVertexAMOModelMesh(m, vi);
            ((f32 *)v)[0] = f[0];
            ((f32 *)v)[1] = f[1];
            ((f32 *)v)[2] = f[2];
            f = GetNormalAMOModelMesh(m, vi);
            ((f32 *)v)[3] = f[0];
            ((f32 *)v)[4] = f[1];
            ((f32 *)v)[5] = f[2];
            f = GetStAMOModelMesh(m, vi);
            ((f32 *)v)[7] = f[0];
            ((f32 *)v)[8] = f[1];
            f = GetVertexColorAMOModelMesh(m, vi);
            ((u32 *)v)[6] = ((u32)f[3] << 24) | ((u32)f[0] << 16) | ((u32)f[1] << 8) | (u32)f[2];
            v += 0x24;
        } else {
            f = GetVertexAMOModelMesh(m, vi);
            ((f32 *)v)[0] = f[0];
            ((f32 *)v)[1] = f[1];
            ((f32 *)v)[2] = f[2];
            f = GetNormalAMOModelMesh(m, vi);
            ((f32 *)v)[3] = f[0];
            ((f32 *)v)[4] = f[1];
            ((f32 *)v)[5] = f[2];
            f = GetVertexColorAMOModelMesh(m, vi);
            ((u32 *)v)[6] = ((u32)f[3] << 24) | ((u32)f[0] << 16) | ((u32)f[1] << 8) | (u32)f[2];
            v += 0x1C;
        }
    }
    return 1;
}

#ifdef VERSION_F2
#undef D_00239D44
u32 D_00239D44[6] = {
    0x3C8EFA35U, 0x3FAAAAABU, 0x3A83126FU, 0x3FAAAAABU, 0x3A83126FU, 0x501502F9U,
};
#endif

#ifndef VERSION_F2
f32 D_00239E08 = 10000000000.0f;
#endif
