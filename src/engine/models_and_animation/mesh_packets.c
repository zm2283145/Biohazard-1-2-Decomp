// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > models and animation > mesh_packets.c */
/* Mesh packets: a model ("clay") from its mesh file to the screen. A clay is set up once (its VU1 program chosen,
   packet memory sized and filled, textures collected), repaired when the engine moves its memory, and drawn by
   queueing its packets for DMA. Monster Hunter 2's model_draw.c is the same file; several functions are ported
   from that decomp (mh2-decomp, CC0), as their src: lines say. */
#include "system.h"
#include "ps2mem.h"

#include "capcom/model_2.h"
#include "gamedecl.h"

#include "common.h"
#include "system.h"

void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
void flPS2_Mem_move64(u128 *src, u128 *dst, s32 count);
void flReleaseFrame(u32 *mark);
u32 fmsAllocMemory(LinearHeap *heap, u32 size, s32 fromTop);
void flPS2_Clear_Mem16_16A(u128 *dst, s32 count); /* asm: clear 16-byte units */
s32 flPS2DmaTerminate(void);


#include "common.h"
#include "fltex.h"
#include "tim2.h"

void decode_effect_movie_picture(void);
u32 flCreateTextureFromBMP_mem(u8 *bmp, u32 flag);
void flFCVSetBaseAddress(void *p);
s32 flPS2DeleteAllVramList(void);
s32 flPS2DeleteVramList(FlTexture *t);
u128 * flPS2DmaAddCallTag(u128 *p, s32 qwc, u32 addr, s32 irq, s32 unused);
u128 * flPS2DmaAddCntTag(u128 *p, s32 qwc, s32 irq, s32 unused);
u128 * flPS2DmaAddNextTag(u128 *p, s32 qwc, u128 *next, s32 irq, s32 unused);
u128 * flPS2DmaAddRetTag(u128 *p, s32 qwc, s32 irq, s32 unused);
s16 flPS2GetTextureBuffWidth(s16 width);
s16 flPS2GetTextureVramBlock(FlTexture *t);
s32 flPS2ReloadTexture(s32 n, s32 *handles);
u128 * flPS2VIF1CodeAddDirectHL(u128 *p, s32 n);
u128 * flPS2VIF1CodeAddMscnt(u128 *p);
u32 * flPS2VIF1CodeAddUnpackr(u128 *p, s32 qwc, s32 addr);
s32 flReleasePaletteHandle_NOWAITDMA(u32 pal);
s32 flRetrieveTextureInfo(PixFormat *fmt, s32 handle);
void load_effect_movie(s32 id);
void release_effect_movie(void);
void release_vram_block(u32 addr);
extern s32 gTexCount; /* textures registered */
extern s32 gPalCount; /* palettes registered */
s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
s32 flPS2Conv4_8_32(s32 w, s32 h, u8 *src, u8 *dst, s32 is8bit);
void flPS2VramTrans(FlTexture *t);
s32 flPS2DmaTerminate(void);
extern void *gMotionData;
extern char gTextureBitDepthMsg[]; /* "Not supported texture bit depth @flPS2ConvertTextureFromContext" */
extern u8 gPaletteEntryOrder[32]; /* a 256-colour palette's entry order in GS memory (CSM1) */
extern char D_00223AF0[]; /* the report when the picture is not "BM" */
extern char D_00223B30[]; /* the report when it is not 24-bit */
extern char gEffectMovieFileFmt[];


#include "common.h"
#include "capcom/model_2.h"
#include "system.h"

extern s32 flClayNum;
extern u32 flSystemRenderState;
extern s32 gVu1ProgLayouts[][2]; /* {bytes per vertex, VTX_ bits} */
extern s32 gVu1GifInfos[][3]; /* {GS PRIM, GIF REGS, registers per vertex} */
extern f32 flPS2FrameTexScaleY;
extern f32 flPS2FrameTexScaleX;
void flPS2GetMLCLAY(ModelEntry *entry, MeshDesc *mesh);
s32 flPS2CreateClay(ModelEntry *entry, MeshDesc *mesh);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
s32 Gs_BuildTexRegisters(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags);


#pragma optimization_level 4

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
extern u32 flSystemRenderOperation;
extern s32 flTextureStage[2];
extern s32 gModelPktSteps[];            /* bytes of each kind of material block */
extern ModelMat gRsMaterials[];

s32 flLogOut(const char *fmt, ...);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
f32 flPS2HalfColorSub(u32 c, s32 unit);
void flPS2SetMaterialData_sub_mult(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1,
                                   GsReg *mip2, s32 tex2, GsReg *tex1b, GsReg *tex0b, GsReg *clampb, GsReg *mip1b,
                                   GsReg *mip2b);
void flPS2SetMaterialData_sub(s32 tex, GsReg *texa, GsReg *tex1, GsReg *tex0, GsReg *clamp, GsReg *mip1, GsReg *mip2);
void flPS2ClayRetouchMaterialTag(void);
void flPS2ClayRetouchMaterialTag_sub(ModelEntry *entry);
s32 flReleaseClayHandle(u32 n);
/* match: static, and defined above flExecuteClay: only then does the compiler order the last branch of
   flExecuteClay as the original does (it keeps the buffer in the callee's delay slot). */
static void Model_CollectTextures(ModelEntry *entry, s32 unused);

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

s32 gModelPktSteps[8] = {
    208, 208, 240, 176, 192, 272, 0, 0,
};

s32 gVu1ProgLayouts[12][2] = {
    { 48, 11 },
    { 64, 15 },
    { 32, 3 },
    { 48, 7 },
    { 32, 9 },
    { 48, 13 },
    { 16, 1 },
    { 32, 5 },
    { 80, 59 },
    { 96, 63 },
    { 64, 57 },
    { 80, 61 },
};

s32 gVu1GifInfos[2][3] = {
    { 92, 1042, 3 },
    { 76, 65, 2 },
};

char gMeshSizeMismatchMsg[48] = "A = %x B = %x, %x @flPS2ConvClayData";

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
        if (gClays[i].desc == 0) {
            break;
        }
    }
    entry = &gClays[i];
    flMemset(entry, 0, sizeof(ModelEntry));
    entry->desc = mesh->flags;
    entry->ver_desc = mesh->format;
    entry->flag = flags;
    entry->radius = 0;
    entry->matrix_use_flag = 0;
    if (!(flags & MODEL_NO_COPY)) {
        entry->mlclay_data_size = MESH_COPY_HEADER;
        entry->mlclay_data_size += ALIGN16(mesh->stripsSize);
        entry->mlclay_data_size += ALIGN16(mesh->vertsSize);
        entry->mlclay_handle = (void *)flPS2GetSystemMemoryHandle(entry->mlclay_data_size, 3);
        copy = (u8 *)flPS2GetSystemBuffAdrs((s32)entry->mlclay_handle);
        flMemcpy((s8 *)copy, (s8 *)mesh, sizeof(MeshDesc));
        copy += MESH_COPY_HEADER;
        flMemcpy((s8 *)copy, (s8 *)mesh->strips, U32Val(mesh->stripsSize));
        copy += ALIGN16(mesh->stripsSize);
        flMemcpy((s8 *)copy, (s8 *)mesh->verts, U32Val(mesh->vertsSize));
    }
    entry->render_state = flSystemRenderState;
    if (flPS2CreateClay(entry, mesh) == 0) {
        flReleaseClayHandle(i + 1);
        return 0;
    }
    return i + 1;
}

/* flPS2CreateClay: Capcom's PS2 hardware code, create clay.
   Sets a clay up from its mesh: picks the VU1 program, sizes and allocates its data, builds the VIF and part
   packets and collects the textures. Returns 1, or 0 when no program fits. Counts the clays (flClayNum).
   Both games. */
// src: MH2 0x002E88E0
// src: MH1 0x0016B060
s32 flPS2CreateClay(ModelEntry *entry, MeshDesc *hdr) {
    Vu1_SelectProgram(entry, hdr);
    if (entry->micro_code_no != -1) {
        flPS2GetClaySize(hdr, entry, 0);
        flPS2ConvClayData(hdr, entry);
        Model_CollectTextures(entry, 0);
        Model_BuildPartPackets(entry, entry->material_list_num, entry->shader_ptr->pktKind,
                               entry->send_data_offset + flPS2GetSystemBuffAdrs((s32)entry->model_handle),
                               entry->material_list);
    } else {
        return 0;
    }
    flClayNum++;
    return 1;
}

/* flPS2GetMLCLAY: Capcom's PS2 hardware code, get the clay's mesh.
   Rebuilds the mesh description from the clay's copy of the file: its 36-byte header, with strips and verts
   pointed into the copy (the strips at +0x30, the vertices after them, 16-aligned).
   Both games. */
// src: MH2 0x002E89A0
// src: MH1 0x0016B110
void flPS2GetMLCLAY(ModelEntry *entry, MeshDesc *hdr) {
    MeshDesc *base;
    u8 *data;

    data = (u8 *)flPS2GetSystemBuffAdrs((s32)entry->mlclay_handle);
    base = (MeshDesc *)data;
    data += 48;
    flMemcpy(hdr, base, 36);
    hdr->strips = (u16 *)data;
    data += (base->stripsSize + 15) & ~0xF;
    hdr->verts = data;
}

/* flPS2GetClaySize: Capcom's PS2 hardware code, get clay size.
   The mesh's primitives batched for the group's VU1 program: the counts, the materials used and the
   packet memory (its size and layout) for them.
   Ported from Monster Hunter 2's decomp (mh2-decomp, CC0): Model_SetupEntry.
   Both games. */
// src: MH2 0x002E8A10
void flPS2GetClaySize(MeshDesc *mesh, ModelEntry *g, s32 unused) {
    s8 used[CLAY_MATERIALS_MAX];
    s32 i;
    s32 total;
    s32 chunk;
    Vu1ProgInfo *vp;
    u16 len;
    s32 cur;
    s32 vsize;
    s32 limit;
    s32 lastIdx;
    s32 idx;
    s32 n;
    u32 flags;
    s32 lastType;
    s32 type;
    s32 count;
    u16 *p;
    s32 size;

    total = 0;
    vp = g->shader_ptr;
    chunk = 0;
    flMemset(used, 0, sizeof(used));
    p = mesh->strips;
    count = mesh->count;
    lastIdx = -1;
    idx = 0;
    lastType = lastIdx;
    type = 0;
    cur = 0;
    n = 0;
    g->all_vert_num = 0;
    g->all_poly_num = 0;
    g->all_material_num = 0;
    limit = vp->bufSize + 0x20;
    for (i = 0; i < count; i++) {
        len = *p & MESH_STRIP_LEN;
        g->all_vert_num += len;
        g->all_poly_num += len - 2;
        flags = mesh->flags;
        p++;
        if (flags & MESH_STRIP_MAT) {
            idx = *p;
            p++;
        }
        if (flags & MESH_STRIP_SKIN) {
            type = *p;
            p++;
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
            used[idx] = 1;
            lastIdx = idx;
            lastType = type;
            chunk = 0x30;
            cur = 0x20;
            g->all_material_num++;
        } else if (lastType != type) {
            if (n != 0) {
                chunk += cur;
                if ((u32)(chunk + limit) >= DMA_TRANSFER_MAX) {
                    total += chunk;
                    chunk = 0x10;
                }
                n = 0;
            }
            lastType = type;
            chunk += 0x20;
            cur = 0x20;
        }
        if (len > 0) {
            vsize = gVu1ProgLayouts[vp->layout][0];
            do {
                if ((u32)(cur + vsize) >= (u32)vp->bufSize) {
                    chunk += cur;
                    if ((u32)(chunk + limit) >= DMA_TRANSFER_MAX) {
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
    g->model_size = total;
    g->material_list_num = 0;
    for (i = 0; i < CLAY_MATERIALS_MAX; i++) {
        if (used[i] != 0) {
            g->material_list[g->material_list_num++] = i;
        }
    }
    g->vertex_tag_size = ALIGN16(g->material_list_num * 4);
    g->send_data_size = ALIGN16(g->material_list_num * gModelPktSteps[vp->pktKind]);
    g->send_data_size += 0x20;
    g->vertex_tag_offset = ALIGN16(g->model_size);
    g->send_data_offset = g->vertex_tag_offset + ALIGN16(g->vertex_tag_size);
    size = ALIGN16(total);
    size += ALIGN16(g->vertex_tag_size);
    size += ALIGN16(g->send_data_size);
    g->model_handle = (void *)flPS2GetSystemMemoryHandle(size, 3);
    g->model_data_adrs = (u8 *)flPS2GetSystemBuffAdrs((s32)g->model_handle);
}

/* Monster Hunter 2's Model_BuildVifPackets (mh2-decomp src/sub_main/model_draw.c, CC0; the same function, by the same
   debug string) on this game's names (big-noc), with the file at 3.0b38.
   match: the declarations are in the frame's slot order (the first declared gets the highest stack slot: j and base,
   the spilled counters, then info, bits and the arrays, whose initialisers keep their place in the code), and the
   set-up clears in the original's order (curA, then lastB = lastA, then curB). */
/* A GIF tag for nloop vertices: EOP, PRE, the program's PRIM and NREG registers per vertex. */
#define GIF_TAG(nloop, prim, nreg)                                                                                    \
    ((u64)(nloop) | ((u64)1 << 15) | ((u64)1 << 46) | ((u64)(prim) << 47) | ((u64)(nreg) << 60))
/* Build the group's packets: per material, a DMA chain of batches (UNPACK of a header and up to
   vp->bufSize bytes of vertices, then MSCNT), each vertex as the VU program wants it (position with
   the ADC bit on a strip's first two, normal with an alternating sign, colour, UV, matrices and
   weights).
   Both games. */
void flPS2ConvClayData(MeshDesc *mesh, ModelEntry *entry) {
    s32 j;
    u32 base;
    u32 unpackPos;
    s32 lastA;
    s32 i;
    s32 curA;
    s32 lastB;
    s32 curB;
    u32 step;
    u32 vtxBytes;
    s32 count;
    u32 raw;
    s32 *offs;
    u32 prim;
    u32 regs;
    u32 nreg;
    Vu1ProgInfo *info = entry->shader_ptr;
    u32 *walk;
    s32 bits = gVu1ProgLayouts[info->layout][1];
    s32 boneIdx[4] = {0};
    s32 boneWt[4] = {0};
    u32 starts[32];
    s32 toggle;
    u32 *w;
    u32 limit;
    s32 k;
    u32 out;
    u32 tag;
    s32 cnt;
    u16 *stream;
    MeshVtxTex *texVtx;
    f32 *weightOut;
    u32 *lastQw;
    MeshVtxCol *colVtx;
    MeshVtxSkin *skinVtx;

    for (i = 0; i < 32; i++) {
        starts[i] = 0;
    }
    prim = gVu1GifInfos[info->gifInfo][0];
    regs = gVu1GifInfos[info->gifInfo][1];
    nreg = gVu1GifInfos[info->gifInfo][2];
    if ((entry->render_state & 0x18000) == 0x8000) {
        prim |= 0x20;
    }
    base = (u32)flPS2GetSystemBuffAdrs((s32)entry->model_handle);
    out = base;
    stream = mesh->strips;
    count = mesh->count;
    limit = info->bufSize + 32;
    lastA = -1;
    curA = 0;
    lastB = lastA;
    curB = 0;
    cnt = 0;
    offs = (s32 *)(base + entry->vertex_tag_offset);
    for (i = 0; i < count; i++) {
        raw = *stream;
        toggle = 0;
        stream++;
        if (mesh->flags & MESH_STRIP_MAT) {
            curA = *stream;
            stream++;
        }
        if (mesh->flags & MESH_STRIP_SKIN) {
            curB = *stream;
            stream++;
        }
        if (lastA != curA) {
            if (cnt != 0) {
                unpackPos = (u32)flPS2VIF1CodeAddUnpackr((u128 *)unpackPos, step >> 4, 0);
                switch (lastB) {
                case 0:
                    ((u32 *)unpackPos)[0] = 1;
                    break;
                case 1:
                    ((u32 *)unpackPos)[0] = 2;
                    break;
                }
                ((u32 *)unpackPos)[1] = ((nreg << 4) * (cnt + 2) >> 4) + 1;
                ((u64 *)unpackPos)[1] = 0;
                ((u64 *)unpackPos)[2] = GIF_TAG(cnt, prim, nreg);
                ((u32 *)unpackPos)[6] = regs;
                ((u32 *)unpackPos)[7] = 0;
                out = (u32)flPS2VIF1CodeAddMscnt((u128 *)out);
                if (tag == starts[lastA]) {
                    flPS2DmaAddRetTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
                    offs[lastA] = tag - base;
                } else {
                    walk = (u32 *)starts[lastA];
                    do {
                        switch (walk[0] & DMA_TAG_ID) {
                        case DMA_CNT:
                        case DMA_NEXT:
                            walk = (u32 *)((u8 *)walk + ((walk[0] & 0xFFFF) + 1) * 16);
                            break;
                        case DMA_RET:
                            flPS2DmaAddNextTag((u128 *)walk, walk[0] & 0xFFFF, (u128 *)tag, 0, 0);
                            walk = NULL;
                            break;
                        }
                    } while (walk != NULL);
                    flPS2DmaAddRetTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
                }
                cnt = 0;
            }
            tag = out;
            lastA = curA;
            lastB = curB;
            if (starts[curA] == 0) {
                starts[curA] = out;
            }
            unpackPos = out + 16;
            out += 64;
            step = 32;
        } else if (lastB != curB) {
            if (cnt != 0) {
                w = (u32 *)flPS2VIF1CodeAddUnpackr((u128 *)unpackPos, step >> 4, 0);
                switch (lastB) {
                case 0:
                    w[0] = 1;
                    break;
                case 1:
                    w[0] = 2;
                    break;
                }
                w[1] = ((nreg << 4) * (cnt + 2) >> 4) + 1;
                ((u64 *)w)[1] = 0;
                ((u64 *)w)[2] = GIF_TAG(cnt, prim, nreg);
                w[6] = regs;
                w[7] = 0;
                out = (u32)flPS2VIF1CodeAddMscnt((u128 *)out);
                if (out - tag + limit >= 0x100000) {
                    flPS2DmaAddCntTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
                    tag = out;
                    out += 16;
                }
                cnt = 0;
            }
            unpackPos = out;
            out += 48;
            lastB = curB;
            step = 32;
        }
        for (j = 0; j < (raw & MESH_STRIP_LEN); j++) {
            vtxBytes = gVu1ProgLayouts[info->layout][0];
            if (step + vtxBytes >= (u32)info->bufSize) {
                w = (u32 *)flPS2VIF1CodeAddUnpackr((u128 *)unpackPos, step >> 4, 0);
                switch (lastB) {
                case 0:
                    w[0] = 1;
                    break;
                case 1:
                    w[0] = 2;
                    break;
                }
                w[1] = ((nreg << 4) * (cnt + 2) >> 4) + 1;
                ((u64 *)w)[1] = 0;
                ((u64 *)w)[2] = GIF_TAG(cnt, prim, nreg);
                w[6] = regs;
                w[7] = 0;
                out = (u32)flPS2VIF1CodeAddMscnt((u128 *)out);
                if (out - tag + limit >= 0x100000) {
                    flPS2DmaAddCntTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
                    tag = out;
                    out += 16;
                }
                unpackPos = out;
                step = 32;
                out += 48;
                cnt = 0;
            }
            step += vtxBytes;
            cnt++;
            switch (mesh->format) {
            case 37:
                if (mesh->flags & MESH_INDEXED) {
                    colVtx = &((MeshVtxCol *)mesh->verts)[*stream];
                    stream++;
                } else {
                    colVtx++;
                }
                if (bits & VTX_POSITION) {
                    ((f32 *)out)[0] = colVtx->pos[0];
                    ((f32 *)out)[1] = colVtx->pos[1];
                    ((f32 *)out)[2] = colVtx->pos[2];
                    if (j < 2) {
                        ((u32 *)out)[3] = 32768;
                    } else {
                        ((u32 *)out)[3] = 0;
                    }
                    out += 16;
                }
                if (bits & VTX_NORMAL) {
                    ((f32 *)out)[0] = colVtx->nrm[0];
                    ((f32 *)out)[1] = colVtx->nrm[1];
                    ((f32 *)out)[2] = colVtx->nrm[2];
                    if (toggle == 0) {
                        ((f32 *)out)[3] = 1.0f;
                    } else {
                        ((f32 *)out)[3] = -1.0f;
                    }
                    out += 16;
                }
                if (bits & VTX_COLOUR) {
                    if (!(entry->render_state & 0xF00)) {
                        ((f32 *)out)[0] = (colVtx->col >> 16) & 0xFF;
                        ((f32 *)out)[1] = (colVtx->col >> 8) & 0xFF;
                        ((f32 *)out)[2] = colVtx->col & 0xFF;
                    } else {
                        ((f32 *)out)[0] = flPS2HalfColorSub((colVtx->col >> 16) & 0xFF, 1);
                        ((f32 *)out)[1] = flPS2HalfColorSub((colVtx->col >> 8) & 0xFF, 1);
                        ((f32 *)out)[2] = flPS2HalfColorSub(colVtx->col & 0xFF, 1);
                    }
                    ((f32 *)out)[3] = flPS2HalfColorSub((colVtx->col >> 24) & 0xFF, 0);
                    out += 16;
                }
                break;
            case 53:
                if (mesh->flags & MESH_INDEXED) {
                    texVtx = &((MeshVtxTex *)mesh->verts)[*stream];
                    stream++;
                } else {
                    texVtx++;
                }
                if (bits & VTX_POSITION) {
                    ((f32 *)out)[0] = texVtx->pos[0];
                    ((f32 *)out)[1] = texVtx->pos[1];
                    ((f32 *)out)[2] = texVtx->pos[2];
                    if (j < 2) {
                        ((u32 *)out)[3] = 32768;
                    } else {
                        ((u32 *)out)[3] = 0;
                    }
                    out += 16;
                }
                if (bits & VTX_NORMAL) {
                    ((f32 *)out)[0] = texVtx->nrm[0];
                    ((f32 *)out)[1] = texVtx->nrm[1];
                    ((f32 *)out)[2] = texVtx->nrm[2];
                    if (toggle == 0) {
                        ((f32 *)out)[3] = 1.0f;
                    } else {
                        ((f32 *)out)[3] = -1.0f;
                    }
                    out += 16;
                }
                if (bits & VTX_COLOUR) {
                    if (!(entry->render_state & 0xF00)) {
                        ((f32 *)out)[0] = flPS2HalfColorSub((texVtx->col >> 16) & 0xFF, 0);
                        ((f32 *)out)[1] = flPS2HalfColorSub((texVtx->col >> 8) & 0xFF, 0);
                        ((f32 *)out)[2] = flPS2HalfColorSub(texVtx->col & 0xFF, 0);
                    } else {
                        ((f32 *)out)[0] = flPS2HalfColorSub((texVtx->col >> 16) & 0xFF, 1);
                        ((f32 *)out)[1] = flPS2HalfColorSub((texVtx->col >> 8) & 0xFF, 1);
                        ((f32 *)out)[2] = flPS2HalfColorSub(texVtx->col & 0xFF, 1);
                    }
                    ((f32 *)out)[3] = flPS2HalfColorSub((texVtx->col >> 24) & 0xFF, 0);
                    out += 16;
                }
                if (bits & VTX_UV) {
                    lastQw = (u32 *)out;
                    ((f32 *)out)[0] = texVtx->uv[0];
                    ((f32 *)out)[1] = texVtx->uv[1];
                    ((f32 *)out)[2] = 1.0f;
                    ((u32 *)out)[3] = 0;
                    out += 16;
                    if (entry->flag & MODEL_SCALE_UV) {
                        ((f32 *)lastQw)[0] = ((f32 *)lastQw)[0] * flPS2FrameTexScaleX;
                        ((f32 *)lastQw)[1] = ((f32 *)lastQw)[1] * flPS2FrameTexScaleY;
                    }
                }
                break;
            case 309:
                if (mesh->flags & MESH_INDEXED) {
                    skinVtx = &((MeshVtxSkin *)mesh->verts)[*stream];
                    stream++;
                } else {
                    skinVtx++;
                }
                if (bits & VTX_POSITION) {
                    ((f32 *)out)[0] = skinVtx->pos[0];
                    ((f32 *)out)[1] = skinVtx->pos[1];
                    ((f32 *)out)[2] = skinVtx->pos[2];
                    if (j < 2) {
                        ((u32 *)out)[3] = 32768;
                    } else {
                        ((u32 *)out)[3] = 0;
                    }
                    out += 16;
                }
                if (bits & VTX_NORMAL) {
                    ((f32 *)out)[0] = skinVtx->nrm[0];
                    ((f32 *)out)[1] = skinVtx->nrm[1];
                    ((f32 *)out)[2] = skinVtx->nrm[2];
                    if (toggle == 0) {
                        ((f32 *)out)[3] = 1.0f;
                    } else {
                        ((f32 *)out)[3] = -1.0f;
                    }
                    out += 16;
                }
                if (bits & VTX_COLOUR) {
                    if (!(entry->render_state & 0xF00)) {
                        ((f32 *)out)[0] = flPS2HalfColorSub((skinVtx->col >> 16) & 0xFF, 0);
                        ((f32 *)out)[1] = flPS2HalfColorSub((skinVtx->col >> 8) & 0xFF, 0);
                        ((f32 *)out)[2] = flPS2HalfColorSub(skinVtx->col & 0xFF, 0);
                    } else {
                        ((f32 *)out)[0] = flPS2HalfColorSub((skinVtx->col >> 16) & 0xFF, 1);
                        ((f32 *)out)[1] = flPS2HalfColorSub((skinVtx->col >> 8) & 0xFF, 1);
                        ((f32 *)out)[2] = flPS2HalfColorSub(skinVtx->col & 0xFF, 1);
                    }
                    ((f32 *)out)[3] = flPS2HalfColorSub((skinVtx->col >> 24) & 0xFF, 0);
                    out += 16;
                }
                if (bits & VTX_UV) {
                    lastQw = (u32 *)out;
                    ((f32 *)out)[0] = skinVtx->uv[0];
                    ((f32 *)out)[1] = skinVtx->uv[1];
                    ((f32 *)out)[2] = 1.0f;
                    ((u32 *)out)[3] = 0;
                    out += 16;
                    if (entry->flag & MODEL_SCALE_UV) {
                        ((f32 *)lastQw)[0] = ((f32 *)lastQw)[0] * flPS2FrameTexScaleX;
                        ((f32 *)lastQw)[1] = ((f32 *)lastQw)[1] * flPS2FrameTexScaleY;
                    }
                }
                if ((bits & VTX_BONES) && (bits & VTX_WEIGHTS)) {
                    lastQw = (u32 *)out;
                    weightOut = (f32 *)(out + 16);
                    out += 32;
                    boneIdx[0] = (skinVtx->bones >> 24) & 0xFF;
                    boneIdx[1] = (skinVtx->bones >> 16) & 0xFF;
                    boneIdx[2] = (skinVtx->bones >> 8) & 0xFF;
                    boneIdx[3] = skinVtx->bones & 0xFF;
                    boneWt[0] = (skinVtx->weights >> 24) & 0xFF;
                    boneWt[1] = (skinVtx->weights >> 16) & 0xFF;
                    boneWt[2] = (skinVtx->weights >> 8) & 0xFF;
                    boneWt[3] = skinVtx->weights & 0xFF;
                    *(u128 *)lastQw = 0;
                    *(u128 *)weightOut = 0;
                    switch (lastB) {
                    case 0:
                        lastQw[0] = (u32)&(info->bones)->base[boneIdx[0]];
                        entry->matrix_use_flag |= 1 << boneIdx[0];
                        lastQw[1] = (u32)&(info->bones)->base[(info->bones)->off] + boneIdx[0] * (info->bones)->size;
                        weightOut[0] = 100.0f;
                        break;
                    case 1:
                        for (k = 0; k < 4; k++) {
                            lastQw[k] = (u32)&(info->bones)->base[boneIdx[k]];
                            entry->matrix_use_flag |= 1 << boneIdx[k];
                            weightOut[k] = boneWt[k] / 255.0f;
                        }
                        break;
                    }
                }
                break;
            }
            toggle ^= 1;
        }
    }
    if (cnt != 0) {
        w = (u32 *)flPS2VIF1CodeAddUnpackr((u128 *)unpackPos, step >> 4, 0);
        switch (lastB) {
        case 0:
            w[0] = 1;
            break;
        case 1:
            w[0] = 2;
            break;
        }
        w[1] = ((nreg << 4) * (cnt + 2) >> 4) + 1;
        ((u64 *)w)[1] = 0;
        ((u64 *)w)[2] = GIF_TAG(cnt, prim, nreg);
        w[6] = regs;
        w[7] = 0;
        out = (u32)flPS2VIF1CodeAddMscnt((u128 *)out);
    }
    if (tag == starts[lastA]) {
        flPS2DmaAddRetTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
        offs[lastA] = tag - base;
    } else {
        walk = (u32 *)starts[lastA];
        do {
            switch (walk[0] & DMA_TAG_ID) {
            case DMA_CNT:
            case DMA_NEXT:
                walk = (u32 *)((u8 *)walk + ((walk[0] & 0xFFFF) + 1) * 16);
                break;
            case DMA_RET:
                flPS2DmaAddNextTag((u128 *)walk, walk[0] & 0xFFFF, (u128 *)tag, 0, 0);
                walk = NULL;
                break;
            }
        } while (walk != NULL);
        flPS2DmaAddRetTag((u128 *)tag, ((out - tag) >> 4) - 1, 0, 0);
    }
    if (entry->model_size != out - base) {
        flLogOut(gMeshSizeMismatchMsg, base, out, entry->model_size);
    }
}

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

/* Writes the DMA packets of the n parts mat[] of a clay from dst (flPS2SetMaterialData, a step of
   gModelPktSteps[prog] bytes each), closed by an END tag.
   Both games. */
// src: MH2 0x002EA030
void Model_BuildPartPackets(ModelEntry *entry, s32 n, s32 prog, s32 dst, u8 *mat) {
    s32 i;
    s32 step;
    s32 *parts;
    u8 *base;

    step = gModelPktSteps[prog];
    base = entry->model_data_adrs;
    parts = (s32 *)(base + entry->vertex_tag_offset);
    for (i = 0; i < n; i++) {
        flPS2SetMaterialData(base + parts[mat[i]], (u32 *)dst, prog, mat[i]);
        dst += step;
    }
    flPS2DmaAddEndTag((u128 *)dst, 1, 1, 0);
    ((u32 *)dst)[2] = 0;
    ((u32 *)dst)[3] = 0;
    ((u32 *)dst)[4] = 0;
    ((u32 *)dst)[5] = 0;
    ((u32 *)dst)[6] = 0;
    ((u32 *)dst)[7] = 0;
}

/* flPS2SetMaterialData: Capcom's PS2 hardware code, set material data.
   A material's part of the group's packet: a DMA call of its chain (chain) after the material's
   registers and colours for the VU program (by matKind), ending in an MSCNT.
   Ported from Monster Hunter 2's decomp (mh2-decomp, CC0): Model_BuildPartPacket.
   Both games. */
// src: MH2 0x002EA130
void flPS2SetMaterialData(u8 *chain, u32 *dst, s32 kind, s32 mat) {
    ModelMat *m = &gRsMaterials[mat];
    MaterialBlock *p;
    s32 shift;
    s32 exact;

    switch (kind) {
    case MAT_TEXTURE_COLOURS:
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xC, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xA, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        COLOURS(p->more.colours[0], m->rgb, m->alpha);
        COLOURS4(p->more.colours[1], m->ambient);
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[2]);
        break;
    case MAT_COLOURS:
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xC, (u32)chain, 0, 0);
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
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xE, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xC, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        COLOURS(p->more.colours[0], m->rgb, m->alpha);
        COLOURS4(p->more.colours[1], m->ambient);
        COLOURS4(p->more.colours[2], m->specular);
        switch (m->size) {
        case 0:
        case 1:
        case 2:
            exact = shift = 1;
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
        default:
            shift = m->size - 1;
            exact = 0;
            break;
        }
        ((s32 *)p->more.colours[3])[0] = shift;
        ((s32 *)p->more.colours[3])[1] = exact;
        ((s32 *)p->more.colours[3])[2] = 0;
        ((s32 *)p->more.colours[3])[3] = 0;
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[4]);
        break;
    case MAT_TEXTURE:
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xA, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 8, 0);
        AD_HEADER(p, 6);
        flPS2SetMaterialData_sub(m->tex, TEX_REGS(p->tex));
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[0]);
        break;
    case MAT_NOTHING:
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0xB, (u32)chain, 0, 0);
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
        p = (MaterialBlock *)dst;
        flPS2DmaAddCallTag(&p->dmaTag, 0x10, (u32)chain, 0, 0);
        flPS2VIF1CodeAddUnpackr(&p->unpack, 0xE, 0);
        AD_HEADER(p, 0xB);
        flPS2SetMaterialData_sub_mult(m->tex, TEX_REGS(p->tex), flTextureStage[1], TEX_REGS2(p->more.tex2));
        COLOURS(p->more.colours[5], m->rgb, m->alpha);
        flPS2VIF1CodeAddMscnt((u128 *)p->more.colours[6]);
        break;
    }
}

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

/* Collects a clay's textures: partTex[i] = the texture of part i's material, tex[] the distinct ones.
   Both games. */
// src: MH2 0x002EAC30
static void Model_CollectTextures(ModelEntry *entry, s32 unused) {
    s32 i;
    s32 j;
    ModelMat *material;

    entry->texture_reload_num = 0;
    for (i = 0; i < entry->material_list_num; i++) {
        material = &gRsMaterials[entry->material_list[i]];
        entry->material_tex_list[i] = 0;
        if (material->tex != 0) {
            entry->material_tex_list[i] = material->tex;
            for (j = 0; j < entry->texture_reload_num; j++) {
                if (entry->texture_list[j] == material->tex) {
                    goto next;
                }
            }
            entry->texture_list[entry->texture_reload_num++] = material->tex;
        }
    next:;
    }
}

/* flPS2ClayRetouchMaterialTag: Capcom's PS2 hardware code, clay retouch material tag.
   Repairs the DMA links of every clay after the engine has moved its memory.
   Both games. */
void flPS2ClayRetouchMaterialTag(void) {
    s32 i;

    for (i = 0; i < CLAY_MAX; i++) {
        ModelEntry *entry = &gClays[i];

        if (entry->desc != 0 && entry->model_handle != NULL) {
            flPS2ClayRetouchMaterialTag_sub(entry);
        }
    }
}

/* Moves a group's chains after its memory moved: each NEXT tag's address follows the new base.
   Both games. */
void flPS2ClayRetouchMaterialTag_sub(ModelEntry *g) {
    u32 old = (u32)g->model_data_adrs;
    u32 i;
    u32 *start;
    u32 base = flPS2GetSystemBuffAdrs((s32)g->model_handle);
    u32 next;
    u8 *head;
    u32 chain;
    u32 t;
    u32 *tag;

    g->model_data_adrs = (u8 *)base;
    start = (u32 *)(base + g->vertex_tag_offset);
    head = (u8 *)(base + g->send_data_offset);
    for (i = 0; i < g->material_list_num; i++) {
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
                next = tag[1] - old;
                next += base;
                tag[1] = next;
                tag = (u32 *)next;
                break;
            case DMA_RET:
                chain = 0;
                break;
            }
        } while (chain != 0);
        start++;
    }
}

/* Draws packet group n (1-based): its matrices (rebuilt when the drawing flags changed, copied
   or rebuilt when the group keeps none), its textures, then its VU1 program's packets, queued
   for DMA (the program itself first when it changed). */
/* flExecuteClay: Capcom's low-level library, execute clay.
   Ported from Monster Hunter 2's decomp (mh2-decomp, CC0): Model_Draw.
   Both games. */
s32 flExecuteClay(u32 n, s32 unused) {
    ModelEntry *g = &gClays[n - 1];
    MeshDesc mesh;
    u8 *top;
    u32 *q;
    u32 *last;
    u8 *end;
    u8 *buf;
    u8 *base = g->model_data_adrs;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    if (!(g->flag & MODEL_NO_COPY)) {
        if (g->render_state != flSystemRenderState) {
            flPS2DmaTerminate();
            g->render_state = flSystemRenderState;
            if (g->model_handle != NULL) {
                flPS2ReleaseSystemMemory((s32)g->model_handle);
            }
            flPS2GetMLCLAY(g, &mesh);
            if (flPS2CreateClay(g, &mesh) == 0) {
                return 0;
            }
            flCompact();
            buf = g->model_data_adrs + g->send_data_offset;
        } else if (g->flag & MODEL_PREBUILT) {
            buf = base + g->send_data_offset;
        } else {
            buf = (u8 *)flPS2GetSystemTmpBuff(g->send_data_size, 0x10);
            Model_BuildPartPackets(g, g->material_list_num, g->shader_ptr->pktKind, (s32)buf, g->material_list);
            Model_CollectTextures(g, 0);
        }
        if (g->texture_reload_num != 0) {
            flPS2ReloadTexture(g->texture_reload_num, g->texture_list);
            flPS2RetouchMaterialTexData(g->material_list_num, g->shader_ptr->pktKind, (u32)buf, g->material_tex_list);
        }
    } else if (g->flag & MODEL_PREBUILT) {
        buf = (u8 *)flPS2GetSystemTmpBuff(g->send_data_size, 0x10);
        flPS2_Mem_move16_16A((u128 *)(base + g->send_data_offset), (u128 *)buf, (u32)g->send_data_size >> 4);
        if (g->texture_reload_num != 0) {
            flPS2ReloadTexture(g->texture_reload_num, g->texture_list);
            flPS2RetouchMaterialTexData(g->material_list_num, g->shader_ptr->pktKind, (u32)buf, g->material_tex_list);
        }
    } else {
        buf = (u8 *)flPS2GetSystemTmpBuff(g->send_data_size, 0x10);
        Model_CollectTextures(g, 0);
        if (g->texture_reload_num != 0) {
            flPS2ReloadTexture(g->texture_reload_num, g->texture_list);
        }
        Model_BuildPartPackets(g, g->material_list_num, g->shader_ptr->pktKind, (s32)buf, g->material_list);
    }
    end = buf + g->material_list_num * gModelPktSteps[g->shader_ptr->pktKind];
    flPs2State.unk3F0 = (u32)(g->shader_ptr->codeEnd - g->shader_ptr->codeStart) >> 3;
    top = g->shader_ptr->build(g, (u32)(g->shader_ptr->start - g->shader_ptr->codeStart) >> 3, buf);
    if (flPs2State.unk3EC != g->micro_code_no) {
        flPs2State.unk3EC = g->micro_code_no;
        q = (u32 *)flPS2GetSystemTmpBuff(0x40, 0x10);
        q[0] = 0x50000001;
        q[1] = (u32)g->shader_ptr->upload;
        *(u64 *)&q[2] = 0;
        last = q + 8;
        last[0] = 0xF0000001;
        last[1] = 0;
        *(u64 *)&last[2] = 0;
        *(u128 *)&q[12] = U128_ZERO;
        *(u128 *)&q[4] = U128_ZERO;
        DmaQueue_AddChain(0, (u32)q & 0x0FFFFFFF, last, &flPs2VIF1Control);
    }
    DmaQueue_AddChain(0, ((u32)top & 0x0FFFFFFF) | 0x50000000, (u32 *)end, &flPs2VIF1Control);
    return 1;
}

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
    if (entry->desc == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    entry->desc = 0;
    if (entry->mlclay_handle != NULL) {
        flPS2ReleaseSystemMemory((s32)entry->mlclay_handle);
    }
    if (entry->model_handle != NULL) {
        flPS2ReleaseSystemMemory((s32)entry->model_handle);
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
    if (entry->material_tex_list[material] != tex) {
        entry->material_tex_list[material] = tex;
        entry->texture_list[material] = tex;
    }
}
