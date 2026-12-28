// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libgraph > sceGsResetGraph.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libgraph/sceGsResetGraph.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libgraph_2.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define GS_CSR (*(volatile unsigned long long *)0x12001000)
#define GS_CSR_RESET 0x200
#define GS_CSR_FLUSH 0x100
#define INTC_VBLANK_START 2

int GsPutIMR(unsigned long long imr);

void SetGsCrt(short interlace, short omode, short ffmode);

extern short gp[4];

// src: DW4 src/sony/libgraph/sceGsResetGraph.c sceGsResetGraph
void sceGsResetGraph(short mode, short inter, short omode, short ffmode)  {
    GsGParam *g;

    switch (mode) {
    case 0:
        g = sceGsGetGParam();
        GS_CSR = GS_CSR_RESET;
        g->inter = inter;
        g->omode = omode;
        g->version = (GS_CSR >> 16) & 0xff;
        GsPutIMR(0xff00);
        g->ffmode = ffmode ? 1 : 0;
        if (g->vsync_set) {
            DisableIntc(INTC_VBLANK_START);
            RemoveIntcHandler(INTC_VBLANK_START, g->vsync_id);
            g->vsync_set = 0;
            g->vsync_id = 0;
        }
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    case 1:
        GS_CSR = GS_CSR_FLUSH;
        break;
    case 5:
        g = sceGsGetGParam();
        g->ffmode = ffmode ? 1 : 0;
        g->inter = inter;
        g->omode = omode;
        g->version = (GS_CSR >> 16) & 0xff;
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    }
}

// src: DW4 src/sony/libgraph/sceGsResetGraph.c sceGsGetGParam
GsGParam *sceGsGetGParam(void)  {
    return (GsGParam *)gp;
}

short gp[4] __attribute__((section(".sdata.gp"))) = { 1, 2, 1, 3 };
