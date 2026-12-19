/* BOTH GAMES | engine > models and animation > mesh_packets.c */
/* Mesh packets. */
#include "system.h"
#include "ps2mem.h"

#include "capcom/model_2.h"

/* Bits of a vertex layout: what each vertex in the packets has. */
#define VTX_POSITION 0x1
#define VTX_NORMAL 0x2
#define VTX_COLOUR 0x4
#define VTX_UV 0x8
#define VTX_BONES 0x10
#define VTX_WEIGHTS 0x20

#define CLAY_MAX 640                /* clays in gClays */
#define CLAY_MATERIALS_MAX 0x20     /* materials one clay can use */
#define MESH_COPY_HEADER 0x30       /* where the strips start in a clay's copy of its mesh */
#define ALIGN16(n) (((n) + 0xF) & ~0xF)

#define DMA_TAG_ID 0x70000000
#define DMA_TAG_QWC 0xFFFF
#define DMA_CNT 0x10000000
#define DMA_NEXT 0x20000000
#define DMA_RET 0x60000000
#define DMA_TRANSFER_MAX 0x100000   /* bytes one DMA tag can send */

/* GS registers (the addresses in A+D writes). */
#define GS_TEX0_1 0x06
#define GS_TEX0_2 0x07
#define GS_CLAMP_1 0x08
#define GS_CLAMP_2 0x09
#define GS_TEX1_1 0x14
#define GS_TEX1_2 0x15
#define GS_MIPTBP1_1 0x34
#define GS_MIPTBP1_2 0x35
#define GS_MIPTBP2_1 0x36
#define GS_MIPTBP2_2 0x37
#define GS_TEXA 0x3B

/* Kinds of material block (Vu1ProgInfo.pktKind), by what the VU1 program needs. */
enum {
    MAT_TEXTURE_COLOURS,    /* texture, colour and ambient colour */
    MAT_COLOURS,            /* no texture */
    MAT_TEXTURE_SHINE,      /* texture, colours and a highlight */
    MAT_TEXTURE,            /* texture only */
    MAT_NOTHING,            /* neither */
    MAT_TWO_TEXTURES        /* two textures and a colour */
};

/* A texture's registers in a material block. */
typedef struct {
    GsReg texa;
    GsReg tex1;
    GsReg tex0;
    GsReg clamp;
    GsReg mip1;
    GsReg mip2;
} TexRegs;

/* The second texture's, which shares the first's TEXA. */
typedef struct {
    GsReg tex1;
    GsReg tex0;
    GsReg clamp;
    GsReg mip1;
    GsReg mip2;
} TexRegs2;

/* The start of every material block; the colours follow. */
typedef struct {
    u128 dmaTag;
    u128 unpack;
    u128 zero;
    u64 gifTag;
    u32 gifRegs;
    u32 pad;
    TexRegs tex;        /* 0x40 */
    union {             /* 0xA0 */
        TexRegs2 tex2;  /* MAT_TWO_TEXTURES */
        f32 colours[6][4];
    } more;
} MaterialBlock;

#define TEX_REGS(r) &(r).texa, &(r).tex1, &(r).tex0, &(r).clamp, &(r).mip1, &(r).mip2
#define TEX_REGS2(r) &(r).tex1, &(r).tex0, &(r).clamp, &(r).mip1, &(r).mip2

extern ModelEntry *gClays;
extern s32 flClayNum;
extern u32 flSystemRenderState;
extern u32 flSystemRenderOperation;
extern s32 flTextureStage[2];
extern s32 gModelPktSteps[];            /* bytes of each kind of material block */
extern s32 gVu1ProgLayouts[][2];        /* {bytes per vertex, VTX_ bits} */
extern s32 gVu1GifInfos[][3];           /* {GS PRIM, GIF REGS, registers per vertex} */
extern ModelMat gRsMaterials[];
extern f32 flPS2FrameTexScaleY;
extern f32 flPS2FrameTexScaleX;
extern char gMeshSizeMismatchMsg[];

void flPS2DmaTerminate(void);
void flCompact(void);
void flPS2GetMLCLAY(ModelEntry *entry, MeshDesc *mesh);
s32 flPS2CreateClay(ModelEntry *entry, MeshDesc *mesh);
void Model_CollectTextures(ModelEntry *entry, s32 unused);
s32 flLogOut(const char *fmt, ...);
u128 *flPS2DmaAddCntTag(u128 *p, s32 qwc, s32 irq, s32 unused);
u128 *flPS2DmaAddNextTag(u128 *p, s32 qwc, u128 *next, s32 irq);
u128 *flPS2DmaAddRetTag(u128 *p, s32 qwc, s32 irq, s32 unused);
u128 *flPS2DmaAddCallTag(u128 *p, s32 qwc, u32 addr, s32 irq);
u128 *flPS2VIF1CodeAddMscnt(u128 *p);
u32 *flPS2VIF1CodeAddUnpackr(u128 *p, s32 qwc, s32 addr);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
s32 flPS2ReloadTexture(s32 n, s32 *handles);
void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
s32 Gs_BuildTexRegisters(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags);
f32 flPS2HalfColorSub(u32 c, s32 unit);
void flPS2SetMaterialData_sub_mult(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1,
                                   GsReg *mip2, s32 tex2, GsReg *tex1b, GsReg *tex0b, GsReg *clampb, GsReg *mip1b,
                                   GsReg *mip2b);
void flPS2SetMaterialData_sub(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1, GsReg *mip2);
void flPS2ClayRetouchMaterialTag(void);
void flPS2ClayRetouchMaterialTag_sub(ModelEntry *entry);
s32 flReleaseClayHandle(u32 n);

/* Close the open batch: its UNPACK and header ({kind, size} and the GIF tag for n vertices), then
   an MSCNT. */
#define END_BATCH()                                                                                 \
    {                                                                                               \
        u32 *h_ = flPS2VIF1CodeAddUnpackr((u128 *)unpack, size >> 4, 0);                                      \
        u32 qw_;                                                                                    \
        switch (type) {                                                                             \
        case 0:                                                                                     \
            h_[0] = 1;                                                                              \
            break;                                                                                  \
        case 1:                                                                                     \
            h_[0] = 2;                                                                              \
            break;                                                                                  \
        }                                                                                           \
        qw_ = stride * (n + 2);                                                                     \
        h_[1] = (qw_ >> 4) + 1;                                                                     \
        *(u64 *)&h_[2] = 0;                                                                         \
        *(u64 *)&h_[4] = nreg | ((s64)n | (0x8000 | ((u64)0x4000 << 32)) | prim);                   \
        h_[6] = regs;                                                                               \
        h_[7] = 0;                                                                                  \
        q = (u8 *)flPS2VIF1CodeAddMscnt((u128 *)q);                                                         \
    }

/* Close the chain for material idx at q: the material's first chain ends in a RET; a later one is
   linked from the end of the ones before (their RET made a NEXT). */
#define END_CHAIN(idx)                                                                              \
    {                                                                                               \
        u32 *t_ = (u32 *)first[idx];                                                                \
        if ((u8 *)t_ == chain) {                                                                    \
            flPS2DmaAddRetTag((u128 *)chain, ((u32)(q - chain) >> 4) - 1, 0, 0);                        \
            starts[idx] = chain - base;                                                             \
        } else {                                                                                    \
            do {                                                                                    \
                u32 tag_ = *t_;                                                                     \
                switch (tag_ & DMA_TAG_ID) {                                                        \
                case DMA_CNT:                                                                       \
                case DMA_NEXT:                                                                      \
                    t_ = (u32 *)((u8 *)t_ + ((tag_ & DMA_TAG_QWC) + 1) * 16);                            \
                    break;                                                                          \
                case DMA_RET:                                                                       \
                    flPS2DmaAddNextTag((u128 *)t_, tag_ & DMA_TAG_QWC, (u128 *)chain, 0);                     \
                    t_ = NULL;                                                                      \
                    break;                                                                          \
                }                                                                                   \
            } while (t_ != NULL);                                                                   \
            flPS2DmaAddRetTag((u128 *)chain, ((u32)(q - chain) >> 4) - 1, 0, 0);                        \
        }                                                                                           \
    }

/* A colour channel as the VU program wants it. */
#define CHANNEL(c, raw) ((raw) ? (f32)(u32)(c) : flPS2HalfColorSub((c), 1))

/* Starts a material block: nothing for the first two quadwords, then a GIF tag for n register writes. */
#define AD_HEADER(p, n)                                                                             \
    {                                                                                               \
        (p)->zero = U128_ZERO;                                                                      \
        (p)->gifTag = (n) | 0x8000 | ((u64)0x10000000 << 32);                                       \
        (p)->gifRegs = 0xE;                                                                         \
        (p)->pad = 0;                                                                               \
    }

/* A register write of 0. */
#define AD_ZERO(r, reg)                                                                             \
    {                                                                                               \
        (r).data = 0;                                                                               \
        (r).addr = (reg);                                                                           \
    }

/* A material's colour, its alpha in the GS's scale (128 is opaque). */
#define COLOURS(q, rgb, alpha)                                                                      \
    {                                                                                               \
        (q)[0] = (rgb)[0];                                                                          \
        (q)[1] = (rgb)[1];                                                                          \
        (q)[2] = (rgb)[2];                                                                          \
        (q)[3] = 128.0f * (alpha);                                                                  \
    }

#define COLOURS4(q, v)                                                                              \
    {                                                                                               \
        (q)[0] = (v)[0];                                                                            \
        (q)[1] = (v)[1];                                                                            \
        (q)[2] = (v)[2];                                                                            \
        (q)[3] = (v)[3];                                                                            \
    }

/* match: reading a size through this loads it before the copy's other arguments, as the original does.
   Both games. */
static inline u32 U32Val(u32 v) {
    return v;
}

/* flCreateClayHandle: Capcom's low-level library, create clay handle.
   Makes a clay from a mesh and returns its handle (its number, from 1), or 0 when its packets couldn't be built.
   Unless flags has MODEL_NO_COPY it keeps a copy of the mesh, so the packets can be built again.
   Both games. */
s32 flCreateClayHandle(MeshDesc *mesh, u32 flags) {
    u32 i;
    ModelEntry *entry;
    u8 *copy;

    for (i = 0; i < CLAY_MAX; i++) {
        if (gClays[i].used == 0) {
            break;
        }
    }
    entry = &gClays[i];
    flMemset(entry, 0, sizeof(ModelEntry));
    entry->used = mesh->flags;
    entry->vtxFormat = mesh->format;
    entry->flags = flags;
    entry->radius = 0;
    entry->boneMask = 0;
    if (!(flags & MODEL_NO_COPY)) {
        entry->size = MESH_COPY_HEADER;
        entry->size += ALIGN16(mesh->stripsSize);
        entry->size += ALIGN16(mesh->vertsSize);
        entry->file = (void *)flPS2GetSystemMemoryHandle(entry->size, 3);
        copy = (u8 *)flPS2GetSystemBuffAdrs((s32)entry->file);
        flMemcpy((s8 *)copy, (s8 *)mesh, sizeof(MeshDesc));
        copy += MESH_COPY_HEADER;
        flMemcpy((s8 *)copy, (s8 *)mesh->strips, U32Val(mesh->stripsSize));
        copy += ALIGN16(mesh->stripsSize);
        flMemcpy((s8 *)copy, (s8 *)mesh->verts, U32Val(mesh->vertsSize));
    }
    entry->renderFlags = flSystemRenderState;
    if (flPS2CreateClay(entry, mesh) == 0) {
        flReleaseClayHandle(i + 1);
        return 0;
    }
    return i + 1;
}

/* flPS2GetClaySize: Capcom's PS2 hardware code, get clay size.
   The mesh's primitives batched for the group's VU1 program: the counts, the materials used and the
   packet memory (its size and layout) for them.
   Both games. */
#ifdef NON_MATCHING /* not matching: register use or instruction order differ; same calls, offsets and constants */
void flPS2GetClaySize(MeshDesc *mesh, ModelEntry *g, s32 unused) {
    s8 used[CLAY_MATERIALS_MAX];
    u32 limit;
    s32 type;
    s32 cur;
    s32 count;
    u16 *p;
    s32 lastIdx;
    s32 idx;
    s32 n;
    Vu1ProgInfo *vp = g->progInfo;
    s32 chunk;
    s32 total;
    s32 lastType;
    u32 flags;
    u16 len;
    s32 vsize;
    s32 i;

    total = 0;
    chunk = 0;
    flMemset(used, 0, sizeof(used));
    p = mesh->strips;
    count = mesh->count;
    lastIdx = -1;
    idx = 0;
    lastType = -1;
    type = 0;
    cur = 0;
    n = 0;
    g->stripVtxCount = 0;
    g->triCount = 0;
    g->matRunCount = 0;
    limit = vp->bufSize + 0x20;
    for (i = 0; i < count; i++) {
        len = *p & MESH_STRIP_LEN;
        g->stripVtxCount += len;
        g->triCount += len - 2;
        flags = mesh->flags;
        p++;
        if (flags & MESH_STRIP_MAT) {
            idx = *p++;
        }
        if (flags & MESH_STRIP_SKIN) {
            type = *p++;
        }
        if (flags & MESH_INDEXED) {
            p += len;
        }
        if (lastIdx != idx) {
            if (n != 0) {
                chunk += cur;
                n = 0;
                total += chunk;
            }
            lastIdx = idx;
            used[idx] = 1;
            lastType = type;
            g->matRunCount++;
            chunk = 0x30;
            cur = 0x20;
        } else if (lastType != type) {
            if (n != 0) {
                chunk += cur;
                n = 0;
                if (chunk + limit >= DMA_TRANSFER_MAX) {
                    total += chunk;
                    chunk = 0x10;
                }
            }
            lastType = type;
            chunk += 0x20;
            cur = 0x20;
        }
        if (len > 0) {
            vsize = gVu1ProgLayouts[vp->layout][0];
            do {
                if ((u32)(cur + vsize) >= vp->bufSize) {
                    chunk += cur;
                    if (chunk + limit >= DMA_TRANSFER_MAX) {
                        total += chunk;
                        chunk = 0x10;
                    }
                    chunk += 0x20;
                    cur = 0x20;
                    n = 0;
                }
                len--;
                n++;
                cur += vsize;
            } while (len != 0);
        }
    }
    chunk += cur;
    total += chunk;
    g->vifSize = total;
    g->partCount = 0;
    for (i = 0; i < CLAY_MATERIALS_MAX; i++) {
        if (used[i]) {
            g->mat[g->partCount++] = i;
        }
    }
    g->chainTblSize = ALIGN16(g->partCount * 4);
    g->pktSize = ALIGN16(gModelPktSteps[vp->pktKind] * g->partCount);
    g->pktSize += 0x20;
    g->chainTblOfs = ALIGN16(g->vifSize);
    g->pktOfs = g->chainTblOfs + ALIGN16(g->chainTblSize);
    g->data = (void *)flPS2GetSystemMemoryHandle(ALIGN16(total) + ALIGN16(g->chainTblSize) + ALIGN16(g->pktSize), 3);
    g->dataAddr = (u8 *)flPS2GetSystemBuffAdrs((s32)g->data);
}
#endif

/* Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to
   vp->bufSize bytes of vertices, then MSCNT), each vertex as the VU program wants it (position with
   the ADC bit on a strip's first two, normal with an alternating sign, colour, UV, matrices and
   weights).
   Both games. */
#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void flPS2ConvClayData(MeshDesc *mesh, ModelEntry *g) {
    s32 bone[4];
    s32 weight[4];
    u8 *first[32];
    Vu1ProgInfo *vp = g->progInfo;
    u32 has = gVu1ProgLayouts[vp->layout][1];
    u8 *base;
    u32 *starts;
    u8 *q;
    u8 *chain = NULL;
    u8 *unpack = NULL;
    MeshVtxCol *v0 = NULL;
    MeshVtxTex *v1 = NULL;
    MeshVtxSkin *v2 = NULL;
    u16 *p;
    u32 primBits;
    u64 prim;
    u64 nreg;
    u32 regs;
    s32 stride;
    u32 limit;
    s32 lastIdx;
    s32 idx;
    s32 type;
    s32 newType;
    s32 n;
    u32 size;
    s32 vsize;
    s32 sign;
    s32 count;
    s32 i;
    s32 k;
    s32 b;
    u32 len;
    u32 c;

    for (i = 0; i < 4; i++) {
        bone[i] = 0;
        weight[i] = 0;
    }
    for (i = 31; i >= 0; i--) {
        first[i] = NULL;
    }
    primBits = gVu1GifInfos[vp->gifInfo][0];
    regs = gVu1GifInfos[vp->gifInfo][1];
    nreg = gVu1GifInfos[vp->gifInfo][2];
    if ((g->renderFlags & 0x18000) == 0x8000) {
        primBits |= 0x20;
    }
    base = (u8 *)flPS2GetSystemBuffAdrs((s32)g->data);
    q = base;
    prim = (u64)primBits << 47;
    n = 0;
    p = mesh->strips;
    lastIdx = -1;
    count = mesh->count;
    idx = 0;
    newType = 0;
    type = -1;
    stride = nreg * 16;
    limit = vp->bufSize + 0x20;
    starts = (u32 *)(base + g->chainTblOfs);
    nreg <<= 60;
    size = 0;
    for (i = 0; i < count; i++) {
        len = *p++;
        sign = 0;
        if (mesh->flags & MESH_STRIP_MAT) {
            idx = *p++;
        }
        if (mesh->flags & MESH_STRIP_SKIN) {
            newType = *p++;
        }
        if (lastIdx != idx) {
            if (n != 0) {
                END_BATCH();
                END_CHAIN(lastIdx);
                n = 0;
            }
            lastIdx = idx;
            type = newType;
            chain = q;
            if (first[idx] == NULL) {
                first[idx] = q;
            }
            unpack = q + 0x10;
            size = 0x20;
            q += 0x40;
        } else if (type != newType) {
            if (n != 0) {
                END_BATCH();
                n = 0;
                if (limit + (u32)(q - chain) >= DMA_TRANSFER_MAX) {
                    flPS2DmaAddCntTag((u128 *)chain, ((u32)(q - chain) >> 4) - 1, 0, 0);
                    chain = q;
                    q += 0x10;
                    n = 0;
                }
            }
            unpack = q;
            q += 0x30;
            type = newType;
            size = 0x20;
        }
        len &= MESH_STRIP_LEN;
        for (k = 0; (u32)k < len; k++) {
            vsize = gVu1ProgLayouts[vp->layout][0];
            if (size + vsize >= vp->bufSize) {
                END_BATCH();
                unpack = q;
                if (limit + (u32)(q - chain) >= DMA_TRANSFER_MAX) {
                    flPS2DmaAddCntTag((u128 *)chain, ((u32)(q - chain) >> 4) - 1, 0, 0);
                    chain = q;
                    q += 0x10;
                    unpack = q;
                }
                size = 0x20;
                q += 0x30;
                n = 0;
            }
            size += vsize;
            n++;
            switch (mesh->format) {
            case MESH_FORMAT_COLOR:
                if (mesh->flags & MESH_INDEXED) {
                    v0 = (MeshVtxCol *)mesh->verts + *p++;
                } else {
                    v0++;
                }
                if (has & VTX_POSITION) {
                    ((f32 *)q)[0] = v0->pos[0];
                    ((f32 *)q)[1] = v0->pos[1];
                    ((f32 *)q)[2] = v0->pos[2];
                    ((u32 *)q)[3] = k < 2 ? 0x8000 : 0;
                    q += 0x10;
                }
                if (has & VTX_NORMAL) {
                    ((f32 *)q)[0] = v0->nrm[0];
                    ((f32 *)q)[1] = v0->nrm[1];
                    ((f32 *)q)[2] = v0->nrm[2];
                    ((u32 *)q)[3] = sign == 0 ? 0x3F800000 : 0xBF800000;
                    q += 0x10;
                }
                if (has & VTX_COLOUR) {
                    c = v0->col;
                    ((f32 *)q)[0] = CHANNEL((c >> 16) & 0xFF, !(g->renderFlags & 0xF00));
                    ((f32 *)q)[1] = CHANNEL((c >> 8) & 0xFF, !(g->renderFlags & 0xF00));
                    ((f32 *)q)[2] = CHANNEL(c & 0xFF, !(g->renderFlags & 0xF00));
                    ((f32 *)q)[3] = flPS2HalfColorSub((c >> 24) & 0xFF, 0);
                    q += 0x10;
                }
                break;
            case MESH_FORMAT_COLOR | MESH_FORMAT_UV:
                if (mesh->flags & MESH_INDEXED) {
                    v1 = (MeshVtxTex *)mesh->verts + *p++;
                } else {
                    v1++;
                }
                if (has & VTX_POSITION) {
                    ((f32 *)q)[0] = v1->pos[0];
                    ((f32 *)q)[1] = v1->pos[1];
                    ((f32 *)q)[2] = v1->pos[2];
                    ((u32 *)q)[3] = k < 2 ? 0x8000 : 0;
                    q += 0x10;
                }
                if (has & VTX_NORMAL) {
                    ((f32 *)q)[0] = v1->nrm[0];
                    ((f32 *)q)[1] = v1->nrm[1];
                    ((f32 *)q)[2] = v1->nrm[2];
                    ((u32 *)q)[3] = sign == 0 ? 0x3F800000 : 0xBF800000;
                    q += 0x10;
                }
                if (has & VTX_COLOUR) {
                    c = v1->col;
                    ((f32 *)q)[0] = flPS2HalfColorSub((c >> 16) & 0xFF, (g->renderFlags & 0xF00) != 0);
                    ((f32 *)q)[1] = flPS2HalfColorSub((c >> 8) & 0xFF, (g->renderFlags & 0xF00) != 0);
                    ((f32 *)q)[2] = flPS2HalfColorSub(c & 0xFF, (g->renderFlags & 0xF00) != 0);
                    ((f32 *)q)[3] = flPS2HalfColorSub((c >> 24) & 0xFF, 0);
                    q += 0x10;
                }
                if (has & VTX_UV) {
                    ((f32 *)q)[0] = v1->uv[0];
                    ((f32 *)q)[1] = v1->uv[1];
                    ((u32 *)q)[2] = 0x3F800000;
                    ((u32 *)q)[3] = 0;
                    if (g->flags & MODEL_SCALE_UV) {
                        ((f32 *)q)[0] *= flPS2FrameTexScaleX;
                        ((f32 *)q)[1] *= flPS2FrameTexScaleY;
                    }
                    q += 0x10;
                }
                break;
            case MESH_FORMAT_COLOR | MESH_FORMAT_UV | MESH_FORMAT_SKIN:
                if (mesh->flags & MESH_INDEXED) {
                    v2 = (MeshVtxSkin *)mesh->verts + *p++;
                } else {
                    v2++;
                }
                if (has & VTX_POSITION) {
                    ((f32 *)q)[0] = v2->pos[0];
                    ((f32 *)q)[1] = v2->pos[1];
                    ((f32 *)q)[2] = v2->pos[2];
                    ((u32 *)q)[3] = k < 2 ? 0x8000 : 0;
                    q += 0x10;
                }
                if (has & VTX_NORMAL) {
                    ((f32 *)q)[0] = v2->nrm[0];
                    ((f32 *)q)[1] = v2->nrm[1];
                    ((f32 *)q)[2] = v2->nrm[2];
                    ((u32 *)q)[3] = sign == 0 ? 0x3F800000 : 0xBF800000;
                    q += 0x10;
                }
                if (has & VTX_COLOUR) {
                    c = v2->col;
                    ((f32 *)q)[0] = flPS2HalfColorSub((c >> 16) & 0xFF, (g->renderFlags & 0xF00) != 0);
                    ((f32 *)q)[1] = flPS2HalfColorSub((c >> 8) & 0xFF, (g->renderFlags & 0xF00) != 0);
                    ((f32 *)q)[2] = flPS2HalfColorSub(c & 0xFF, (g->renderFlags & 0xF00) != 0);
                    ((f32 *)q)[3] = flPS2HalfColorSub((c >> 24) & 0xFF, 0);
                    q += 0x10;
                }
                if (has & VTX_UV) {
                    ((f32 *)q)[0] = v2->uv[0];
                    ((f32 *)q)[1] = v2->uv[1];
                    ((u32 *)q)[2] = 0x3F800000;
                    ((u32 *)q)[3] = 0;
                    if (g->flags & MODEL_SCALE_UV) {
                        ((f32 *)q)[0] *= flPS2FrameTexScaleX;
                        ((f32 *)q)[1] *= flPS2FrameTexScaleY;
                    }
                    q += 0x10;
                }
                if ((has & VTX_BONES) && (has & VTX_WEIGHTS)) {
                    u32 *mq = (u32 *)q;
                    f32 *wq = (f32 *)((u128 *)q + 1);   /* the next quadword: the weights */

                    c = v2->bones;
                    bone[0] = (c >> 24) & 0xFF;
                    bone[1] = (c >> 16) & 0xFF;
                    bone[2] = (c >> 8) & 0xFF;
                    bone[3] = c & 0xFF;
                    c = v2->weights;
                    weight[0] = (c >> 24) & 0xFF;
                    weight[1] = (c >> 16) & 0xFF;
                    weight[2] = (c >> 8) & 0xFF;
                    weight[3] = c & 0xFF;
                    ((u128 *)q)[0] = U128_ZERO;
                    ((u128 *)q)[1] = U128_ZERO;
                    q += 0x20;
                    switch (type) {
                    case MESH_SKIN_ONE_BONE:
                        mq[0] = (s32)(vp->bones->base + bone[0]);
                        g->boneMask |= 1 << bone[0];
                        mq[1] = (s32)(vp->bones->base + vp->bones->off) + bone[0] * vp->bones->size;
                        ((u32 *)wq)[0] = 0x42C80000; /* 100.0f */
                        break;
                    case MESH_SKIN_FOUR_BONES:
                        for (b = 0; b < 4; b++) {
                            mq[b] = (s32)(vp->bones->base + bone[b]);
                            g->boneMask |= 1 << bone[b];
                            wq[b] = weight[b] / 255.0f;
                        }
                        break;
                    }
                }
                break;
            }
            sign ^= 1;
        }
    }
    if (n != 0) {
        END_BATCH();
    }
    END_CHAIN(lastIdx);
    if (g->vifSize != q - base) {
        flLogOut(gMeshSizeMismatchMsg, base, q, g->vifSize);
    }
}
#endif

/* A colour byte for the VU programs: unit 0: PS2 scale (0x80 is full; 0xFF gives 128.0), else
   0-1. */
// src: MH1 0x0016C690
/* Converts one colour component to the range a lit program wants: a half-intensity value in units of 1 (0xFF gives
   128), or a fraction of 255 clamped to 0..1.
   Both games. */
f32 flPS2HalfColorSub(u32 c, s32 unit) {
    f32 f = 0.0f;

    if (unit == 0) {
        if (c == 0xFF) {
            f = 128.0f;
        } else if (c != 0) {
            c >>= 1;
            if (c == 0) {
                c = 1;
            }
            f = c;
        }
    } else {
        f = c / 255.0f;
        if (f > 1.0f) {
            f = 1.0f;
        }
        if (f < 0.0f) {
            f = 0.0f;
        }
    }
    return f;
}

/* flPS2SetMaterialData: Capcom's PS2 hardware code, set material data.
   A material's part of the group's packet: a DMA call of its chain (chain) after the material's
   registers and colours for the VU program (by matKind), ending in an MSCNT.
   Both games. */
#ifdef NON_MATCHING /* not matching: register use or instruction order differ; same calls, offsets and constants */
void flPS2SetMaterialData(u8 *chain, u32 *dst, s32 kind, s32 mat) {
    MaterialBlock *p = (MaterialBlock *)dst;
    ModelMat *m = &gRsMaterials[mat];
    s32 power;
    s32 shift;
    s32 exact;

    switch (kind) {
    case MAT_TEXTURE_COLOURS:
        flPS2DmaAddCallTag(&p->dmaTag, 0xC, (u32)chain, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xA, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        COLOURS(p->more.colours[0], m->rgb, m->alpha);
        COLOURS4(p->more.colours[1], m->ambient);
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[2]);
        break;
    case MAT_COLOURS:
        flPS2DmaAddCallTag(&p->dmaTag, 0xC, (u32)chain, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xA, 0);
        AD_HEADER(p, 6);
        AD_ZERO(p->tex.texa, GS_TEXA);
        AD_ZERO(p->tex.tex1, GS_TEX1_1);
        AD_ZERO(p->tex.tex0, GS_TEX0_1);
        AD_ZERO(p->tex.clamp, GS_CLAMP_1);
        AD_ZERO(p->tex.mip1, GS_MIPTBP1_1);
        AD_ZERO(p->tex.mip2, GS_MIPTBP2_1);
        COLOURS(p->more.colours[0], m->rgb, m->alpha);
        COLOURS4(p->more.colours[1], m->ambient);
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[2]);
        break;
    case MAT_TEXTURE_SHINE:
        flPS2DmaAddCallTag(&p->dmaTag, 0xE, (u32)chain, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xC, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        COLOURS(p->more.colours[0], m->rgb, m->alpha);
        COLOURS4(p->more.colours[1], m->ambient);
        COLOURS4(p->more.colours[2], m->specular);
        power = m->size;
        switch (power) {
        default:
            shift = power - 1;
            exact = 0;
            break;
        case 0:
        case 1:
        case 2:
            shift = 1;
            exact = 1;
            break;
        case 4:
            shift = 2;
            exact = 1;
            break;
        case 8:
            shift = 3;
            exact = 1;
            break;
        case 0x10:
            shift = 4;
            exact = 1;
            break;
        case 0x20:
            shift = 5;
            exact = 1;
            break;
        case 0x40:
            shift = 6;
            exact = 1;
            break;
        case 0x80:
            shift = 7;
            exact = 1;
            break;
        case 0x100:
            shift = 8;
            exact = 1;
            break;
        }
        ((s32 *)p->more.colours[3])[0] = shift;
        ((s32 *)p->more.colours[3])[1] = exact;
        ((s32 *)p->more.colours[3])[2] = 0;
        ((s32 *)p->more.colours[3])[3] = 0;
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[4]);
        break;
    case MAT_TEXTURE:
        flPS2DmaAddCallTag(&p->dmaTag, 0xA, (u32)chain, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 8, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[0]);
        break;
    case MAT_NOTHING:
        flPS2DmaAddCallTag(&p->dmaTag, 0xB, (u32)chain, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 9, 0);
        AD_HEADER(p, 6);
        AD_ZERO(p->tex.texa, GS_TEXA);
        AD_ZERO(p->tex.tex1, GS_TEX1_1);
        AD_ZERO(p->tex.tex0, GS_TEX0_1);
        AD_ZERO(p->tex.clamp, GS_CLAMP_1);
        AD_ZERO(p->tex.mip1, GS_MIPTBP1_1);
        AD_ZERO(p->tex.mip2, GS_MIPTBP2_1);
        *(u128 *)p->more.colours[0] = U128_ZERO;
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[1]);
        break;
    case MAT_TWO_TEXTURES:
        flPS2DmaAddCallTag(&p->dmaTag, 0x10, (u32)chain, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xE, 0);
        AD_HEADER(p, 0xB);
        flPS2SetMaterialData_sub_mult(m->tex, TEX_REGS(p->tex), flTextureStage[1], TEX_REGS2(p->more.tex2));
        COLOURS(p->more.colours[5], m->rgb, m->alpha);
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[6]);
        break;
    }
}
#endif

// src: MH1 0x0016CEC0
/* Writes the registers of count textures into the material blocks at pkt, one texture to a block.
   Both games. */
void flPS2RetouchMaterialTexData(s32 count, u32 kind, u32 pkt, s32 *tex) {
    s32 size = gModelPktSteps[kind];
    s32 i;

    switch (kind) {
    case MAT_TEXTURE_COLOURS:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(((MaterialBlock *)pkt)->tex));
            pkt += size;
            tex++;
        }
        return;
    case MAT_COLOURS:
        break;
    case MAT_TEXTURE_SHINE:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(((MaterialBlock *)pkt)->tex));
            pkt += size;
            tex++;
        }
        break;
    case MAT_TEXTURE:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub(*tex, TEX_REGS(((MaterialBlock *)pkt)->tex));
            pkt += size;
            tex++;
        }
        break;
    case MAT_NOTHING:
        break;
    case MAT_TWO_TEXTURES:
        for (i = 0; i < count; i++) {
            flPS2SetMaterialData_sub_mult(*tex, TEX_REGS(((MaterialBlock *)pkt)->tex), flTextureStage[1],
                                          TEX_REGS2(((MaterialBlock *)pkt)->more.tex2));
            pkt += size;
            tex++;
        }
        break;
    }
}

// src: MH1 0x0016D0A0
/* Writes one texture's GS registers into a material block, or zeros when it has none.
   Both games. */
void flPS2SetMaterialData_sub(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1, GsReg *mip2) {
    if (tex != 0) {
        Gs_BuildTexRegisters(tex, &texa->data, &tex1->data, &tex0->data, &clamp->data, &mip1->data, &mip2->data,
                                flSystemRenderOperation);
        texa->addr = GS_TEXA;
        tex1->addr = GS_TEX1_1;
        tex0->addr = GS_TEX0_1;
        clamp->addr = GS_CLAMP_1;
        mip1->addr = GS_MIPTBP1_1;
        mip2->addr = GS_MIPTBP2_1;
    } else {
        texa->data = 0;
        texa->addr = GS_TEXA;
        tex1->data = 0;
        tex1->addr = GS_TEX1_1;
        tex0->data = 0;
        tex0->addr = GS_TEX0_1;
        clamp->data = 0;
        clamp->addr = GS_CLAMP_1;
        mip1->data = 0;
        mip1->addr = GS_MIPTBP1_1;
        mip2->data = 0;
        mip2->addr = GS_MIPTBP2_1;
    }
}

// src: MH1 0x0016D190
/* Writes the GS registers of two textures into a material block: the first for drawing context 1, the second for
   context 2.
   @bug: with a second texture, its mipmap addresses go to context 1's registers (0x34, 0x36) instead of context 2's
   (0x35, 0x37), so they replace the first texture's.
   Both games. */
void flPS2SetMaterialData_sub_mult(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1,
                                   GsReg *mip2, s32 tex2, GsReg *tex1b, GsReg *tex0b, GsReg *clampb, GsReg *mip1b,
                                   GsReg *mip2b) {
    if (tex != 0) {
        Gs_BuildTexRegisters(tex, &texa->data, &tex1->data, &tex0->data, &clamp->data, &mip1->data, &mip2->data,
                                flSystemRenderOperation);
        texa->addr = GS_TEXA;
        tex1->addr = GS_TEX1_1;
        tex0->addr = GS_TEX0_1;
        clamp->addr = GS_CLAMP_1;
        mip1->addr = GS_MIPTBP1_1;
        mip2->addr = GS_MIPTBP2_1;
    } else {
        texa->data = 0;
        texa->addr = GS_TEXA;
        tex1->data = 0;
        tex1->addr = GS_TEX1_1;
        tex0->data = 0;
        tex0->addr = GS_TEX0_1;
        clamp->data = 0;
        clamp->addr = GS_CLAMP_1;
        mip1->data = 0;
        mip1->addr = GS_MIPTBP1_1;
        mip2->data = 0;
        mip2->addr = GS_MIPTBP2_1;
    }
    if (tex2 != 0) {
        Gs_BuildTexRegisters(tex2, &texa->data, &tex1b->data, &tex0b->data, &clampb->data, &mip1b->data,
                                &mip2b->data,
                                flSystemRenderOperation);
        texa->addr = GS_TEXA;
        tex1b->addr = GS_TEX1_2;
        tex0b->addr = GS_TEX0_2;
        clampb->addr = GS_CLAMP_2;
        mip1b->addr = GS_MIPTBP1_1;
        mip2b->addr = GS_MIPTBP2_1;
    } else {
        texa->data = 0;
        texa->addr = GS_TEXA;
        tex1b->data = 0;
        tex1b->addr = GS_TEX1_2;
        tex0b->data = 0;
        tex0b->addr = GS_TEX0_2;
        clampb->data = 0;
        clampb->addr = GS_CLAMP_2;
        mip1b->data = 0;
        mip1b->addr = GS_MIPTBP1_2;
        mip2b->data = 0;
        mip2b->addr = GS_MIPTBP2_2;
    }
}

/* flPS2ClayRetouchMaterialTag: Capcom's PS2 hardware code, clay retouch material tag.
   Repairs the DMA links of every clay after the engine has moved its memory.
   Both games. */
void flPS2ClayRetouchMaterialTag(void) {
    s32 i;

    for (i = 0; i < CLAY_MAX; i++) {
        ModelEntry *entry = &gClays[i];

        if (entry->used != 0 && entry->data != NULL) {
            flPS2ClayRetouchMaterialTag_sub(entry);
        }
    }
}

/* Moves a group's chains after its memory moved: each NEXT tag's address follows the new base.
   Both games. */
#ifdef NON_MATCHING   /* not matching: register use or instruction order differ; same calls, offsets and constants */
void flPS2ClayRetouchMaterialTag_sub(ModelEntry *g) {
    u32 old = (u32)g->dataAddr;
    u32 i;
    u32 *start;
    u32 base = flPS2GetSystemBuffAdrs((s32)g->data);
    u32 t;
    u32 chain;
    u8 *head;
    u32 *tag;

    g->dataAddr = (u8 *)base;
    start = (u32 *)(base + g->chainTblOfs);
    head = (u8 *)(base + g->pktOfs);
    for (i = 0; i < g->partCount; i++) {
        chain = base + *start;
        ((u32 *)head)[1] = chain;
        tag = (u32 *)chain;
        head += (*(u16 *)head + 1) * 16;
        do {
            t = *tag;
            switch (t & DMA_TAG_ID) {
            case DMA_CNT:
                tag = (u32 *)((u8 *)tag + ((t & DMA_TAG_QWC) + 1) * 16);
                break;
            case DMA_NEXT:
                t = tag[1] - old;
                t += base;
                tag[1] = t;
                tag = (u32 *)t;
                break;
            case DMA_RET:
                chain = 0;
                break;
            }
        } while (chain != 0);
        start++;
    }
}
#endif

/* Draws packet group n (1-based): its matrices (rebuilt when the drawing flags changed, copied
   or rebuilt when the group keeps none), its textures, then its VU1 program's packets, queued
   for DMA (the program itself first when it changed). */
/* flExecuteClay: Capcom's low-level library, execute clay.
   13 words differ: in the last else branch the move of the temp buffer into s1 is not placed in the delay slot of the
   Model_CollectTextures call; the DMA tag constant 0x50000001 is built in a0 instead of v1, which shifts 3 later
   instruction slots
   Both games. */
#ifdef NON_MATCHING
s32 flExecuteClay(u32 n, s32 unused) {
    MeshDesc mesh;
    ModelEntry *g = &gClays[n - 1];
    u32 buf;
    u32 base = (u32)g->dataAddr;
    u32 out;
    u32 end;
    u32 *q;
    Vu1ProgInfo *vp;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    if (!(g->flags & MODEL_NO_COPY)) {
        if (g->renderFlags != flSystemRenderState) {
            flPS2DmaTerminate();
            g->renderFlags = flSystemRenderState;
            if (g->data != NULL) {
                flPS2ReleaseSystemMemory((s32)g->data);
            }
            flPS2GetMLCLAY(g, &mesh);
            if (flPS2CreateClay(g, &mesh) == 0) {
                return 0;
            }
            flCompact();
            buf = (u32)g->dataAddr + g->pktOfs;
        } else if (g->flags & MODEL_PREBUILT) {
            buf = base + g->pktOfs;
        } else {
            buf = flPS2GetSystemTmpBuff(g->pktSize, 0x10);
            Model_BuildPartPackets(g, g->partCount, g->progInfo->pktKind, buf, g->mat);
            Model_CollectTextures(g, 0);
        }
        if (g->texCount != 0) {
            flPS2ReloadTexture(g->texCount, g->tex);
            flPS2RetouchMaterialTexData(g->partCount, g->progInfo->pktKind, buf, g->partTex);
        }
    } else if (g->flags & MODEL_PREBUILT) {
        buf = flPS2GetSystemTmpBuff(g->pktSize, 0x10);
        flPS2_Mem_move16_16A((u128 *)(base + g->pktOfs), (u128 *)buf, (u32)g->pktSize >> 4);
        if (g->texCount != 0) {
            flPS2ReloadTexture(g->texCount, g->tex);
            flPS2RetouchMaterialTexData(g->partCount, g->progInfo->pktKind, buf, g->partTex);
        }
    } else {
        buf = flPS2GetSystemTmpBuff(g->pktSize, 0x10);
        Model_CollectTextures(g, 0);
        if (g->texCount != 0) {
            flPS2ReloadTexture(g->texCount, g->tex);
        }
        Model_BuildPartPackets(g, g->partCount, g->progInfo->pktKind, buf, g->mat);
    }
    vp = g->progInfo;
    end = buf + gModelPktSteps[vp->pktKind] * g->partCount;
    flPs2State.unk3F0 = (vp->codeEnd - vp->codeStart) >> 3;
    vp = g->progInfo;
    out = (u32)vp->build(g, (vp->start - vp->codeStart) >> 3, (u8 *)buf);
    if (flPs2State.unk3EC != g->prog) {
        flPs2State.unk3EC = g->prog;
        q = (u32 *)flPS2GetSystemTmpBuff(0x40, 0x10);
        q[0] = 0x50000001;
        q[1] = (u32)g->progInfo->upload;
        ((u64 *)q)[1] = 0;
        q[8] = 0xF0000001;
        q[9] = 0;
        ((u64 *)q)[5] = 0;
        ((u128 *)q)[3] = U128_ZERO;
        ((u128 *)q)[1] = U128_ZERO;
        DmaQueue_AddChain(0, (u32)q & 0x0FFFFFFF, q + 8, &flPs2VIF1Control);
    }
    DmaQueue_AddChain(0, (out & 0x0FFFFFFF) | 0x50000000, (u32 *)end, &flPs2VIF1Control);
    return 1;
}
#endif

/* flReleaseClayHandle: Capcom's low-level library, release clay handle.
   Frees a clay and its memory, once the packets being sent are finished. Returns 0 when the handle holds nothing.
   Both games. */
s32 flReleaseClayHandle(u32 handle) {
    ModelEntry *entry = &gClays[handle - 1];

    if (handle == 0) {
        return 0;
    }
    if (handle > CLAY_MAX) {
        return 0;
    }
    if (entry->used == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    entry->used = 0;
    if (entry->file != NULL) {
        flPS2ReleaseSystemMemory((s32)entry->file);
    }
    if (entry->data != NULL) {
        flPS2ReleaseSystemMemory((s32)entry->data);
    }
    flMemset(entry, 0, sizeof(ModelEntry));
    flClayNum--;
    return 1;
}

/* Gives one of a clay's materials another texture.
   Both games. */
void set_clay_texture(u32 handle, s32 material, s32 tex) {
    ModelEntry *entry;

    if (handle == 0 || handle > CLAY_MAX) {
        return;
    }
    if (material < 0 || material >= CLAY_MATERIALS_MAX) {
        return;
    }
    if (tex == 0) {
        return;
    }
    entry = &gClays[handle - 1];
    if (entry->partTex[material] != tex) {
        entry->partTex[material] = tex;
        entry->tex[material] = tex;
    }
}
