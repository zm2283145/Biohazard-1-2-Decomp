/* FILE 2 ONLY | engine > pictures and textures > texture_f2.c */
/* File 2: releasing a texture handle without waiting for the DMA queue, as in texture_f1.c.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/texture.c. The donor named the function for
   palettes; the bytes here use the texture table (flTexture, gTexCount), so it is the texture release.
   MH1's symbol table calls it flReleaseTextureHandle_NOWAITDMA. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Mem_Free flPS2ReleaseSystemMemory
#define Tex_Evict flPS2DeleteVramList
#define gTexRecs flTexture
#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "capcom/gs_setup.h"
#include "capcom/mem_util.h"
#include "capcom/packet_tim2.h"

/* flReleaseTextureHandle_NOWAITDMA: palettes, release keep.
   Frees texture handle handle like flReleaseTextureHandle, but without ending the DMA first: takes it out of VRAM,
   releases its pixels and clears its slot. Returns 1, or 0 for a handle that is not in use.
   File 2 only. */
// src: MH2 0x0017C000
s32 flReleaseTextureHandle_NOWAITDMA(u32 handle) {
    TexRec *texRec = &gTexRecs[handle - 1];

    if (handle == 0) {
        return 0;
    }
    if (handle > TEX_MAX) {
        return 0;
    }
    if (texRec->used == 0) {
        return 0;
    }
    Tex_Evict(texRec);
    if (texRec->mem != 0) {
        Mem_Free(texRec->mem);
    }
    flMemset(texRec, 0, sizeof(TexRec));
    gTexCount--;
    return 1;
}
