/* FILE 2 ONLY | engine > pictures and textures > texture_f2.c */
/* File 2: releasing a palette handle without waiting for the DMA queue, as File 1's texture_mh2.c.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/texture.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Mem_Free flPS2ReleaseSystemMemory
#define Tex_Evict flPS2DeleteVramList
#define gPalCount gTexCount
#define gPalRecs flTexture
#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "capcom/gs_setup.h"
#include "capcom/mem_util.h"
#include "capcom/packet_tim2.h"

/* As flReleasePaletteHandle, without flushing the DMA queue first. */
// src: MH2 0x0017C000
s32 Pal_ReleaseKeep(u32 handle) {
    TexRec *palRec = &gPalRecs[handle - 1];

    if (handle == 0) {
        return 0;
    }
    if (handle > TEX_MAX) {
        return 0;
    }
    if (palRec->used == 0) {
        return 0;
    }
    Tex_Evict(palRec);
    if (palRec->mem != 0) {
        Mem_Free(palRec->mem);
    }
    flMemset(palRec, 0, sizeof(TexRec));
    gPalCount--;
    return 1;
}
