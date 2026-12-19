/* BOTH GAMES | engine > models and animation > model_draw.c */
/* Setting up a model for drawing: its VU1 program, packet memory, part packets and textures.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/model_draw.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Mem_Copy flMemcpy
#define DmaTag_End flPS2DmaAddEndTag
#define Model_ReadHeader flPS2GetMLCLAY
#define Model_Setup flPS2CreateClay

#include "capcom/common_9.h"
#include "capcom/syswork.h"
#include "capcom/model_2.h"
#include "capcom/texture.h"
#include "capcom/hw_regs.h"
#include "capcom/gs_setup.h"
#include "capcom/gs_tex_regs.h"
#include "capcom/packet_tim2.h"
#include "capcom/vu1_packets.h"
#pragma optimization_level 4

void *Mem_GetAddr(void *handle);

void Mem_Copy(void *dst, void *src, u32 n);

extern ModelMat gRsMaterials[];

void Model_CollectTextures(ModelEntry *e, s32 unused);

extern s32 flClayNum;

void flPS2GetClaySize(MeshDesc *hdr, ModelEntry *entry, s32 unused);
void flPS2ConvClayData(MeshDesc *mesh, ModelEntry *entry);
void flPS2SetMaterialData(u8 *part, u32 *dst, s32 prog, s32 mat);
extern s32 gModelPktSteps[8];

/*
 * Sets up model entry from its mesh hdr: picks the VU1 program, sizes and allocates its
 * data, builds the VIF and part packets and collects the textures. Returns 1, or 0 when no
 * program fits. Counts the models (flClayNum).
 * Both games.
 */
// src: MH2 0x002E88E0
// src: MH1 0x0016B060
s32 Model_Setup(ModelEntry *entry, MeshDesc *hdr) {
    Vu1_SelectProgram(entry, hdr);
    if (entry->prog != -1) {
        flPS2GetClaySize(hdr, entry, 0);
        flPS2ConvClayData(hdr, entry);
        Model_CollectTextures(entry, 0);
        Model_BuildPartPackets(entry, entry->partCount, entry->progInfo->pktKind,
                               entry->pktOfs + (s32)Mem_GetAddr(entry->data), entry->mat);
    } else {
        return 0;
    }
    flClayNum++;
    return 1;
}

/*
 * Rebuilds the mesh hdr from model entry's copy of the file: its 36-byte
 * header, with strips and verts pointed into the copy (the strips at +0x30, the vertices
 * after them, 16-aligned).
 * Both games.
 */
// src: MH2 0x002E89A0
// src: MH1 0x0016B110
void Model_ReadHeader(ModelEntry *entry, MeshDesc *hdr) {
    MeshDesc *base;
    u8 *data;

    data = Mem_GetAddr(entry->file);
    base = (MeshDesc *)data;
    data += 48;
    Mem_Copy(hdr, base, 36);
    hdr->strips = (u16 *)data;
    data += (base->stripsSize + 15) & ~0xF;
    hdr->verts = data;
}

/* The DMA packets of the n parts mat[] of model e (flPS2SetMaterialData, a step of gModelPktSteps[prog]
 * bytes each) from dst, closed by an END tag.
 * Both games. */
// src: MH2 0x002EA030
void Model_BuildPartPackets(ModelEntry *entry, s32 n, s32 prog, s32 dst, u8 *mat) {
    s32 i;
    s32 step;
    s32 *parts;
    u8 *base;

    step = gModelPktSteps[prog];
    base = entry->dataAddr;
    parts = (s32 *)(base + entry->chainTblOfs);
    for (i = 0; i < n; i++) {
        flPS2SetMaterialData(base + parts[mat[i]], (u32 *)dst, prog, mat[i]);
        dst += step;
    }
    DmaTag_End((u128 *)dst, 1, 1, 0);
    ((u32 *)dst)[2] = 0;
    ((u32 *)dst)[3] = 0;
    ((u32 *)dst)[4] = 0;
    ((u32 *)dst)[5] = 0;
    ((u32 *)dst)[6] = 0;
    ((u32 *)dst)[7] = 0;
}

/* The textures of e: partTex[i] = the texture of part i's material, tex[] the distinct ones.
   Both games. */
// src: MH2 0x002EAC30
void Model_CollectTextures(ModelEntry *entry, s32 unused) {
    s32 i;
    s32 j;
    ModelMat *material;

    entry->texCount = 0;
    for (i = 0; i < entry->partCount; i++) {
        material = &gRsMaterials[entry->mat[i]];
        entry->partTex[i] = 0;
        if (material->tex != 0) {
            entry->partTex[i] = material->tex;
            for (j = 0; j < entry->texCount; j++) {
                if (entry->tex[j] == material->tex) {
                    goto next;
                }
            }
            entry->tex[entry->texCount++] = material->tex;
        }
    next:;
    }
}
