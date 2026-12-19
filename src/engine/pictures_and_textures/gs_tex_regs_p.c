// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | engine > pictures and textures > gs_tex_regs_p.c */
/* Screen coordinates and depth to GS values: Gs_ScreenX (subtracts the scroll), Gs_ScreenXf and Gs_DepthToZ.
   (Not registers: the file's name is the donor's.)
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/gs_tex_regs.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Gs_DepthToZ flPS2ConvScreenFZ
#define Gs_ScreenX flPS2ConvScreenX
#define Gs_ScreenXf flPS2ConvScreenFX

#include "capcom/common_9.h"
#include "capcom/syswork.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/render_state.h"
#include "capcom/hw_regs.h"
#include "capcom/prim.h"
#include "capcom/gs_tex_regs.h"

extern f32 gSysZMax;

extern s32 gSysScrollX;

/* Screen x to GS x: subtracts the scroll (gSysScrollX).
   Both games. */
// src: MH2 0x00186B20
// src: MH1 0x00179BC0
s16 Gs_ScreenX(s16 x) {
    x -= gSysScrollX;
    return x;
}

/* Gs_ScreenX for a float.
   Both games. */
// src: MH2 0x00186B80
// src: MH1 0x00179C20
f32 Gs_ScreenXf(f32 x) {
    x -= gSysScrollX;
    return x;
}

/*
 * Depth z in -1..1 to a GS Z value: (1 - z) / 2 times gSysZMax, so 1 maps
 * to 0 and -1 to gSysZMax.
 * Both games.
 */
// src: MH2 0x00186BE0
// src: MH1 0x00179C80
f32 Gs_DepthToZ(f32 z) {
    z -= 1.0f;
    z *= -0.5f;
    z *= gSysZMax;
    return z;
}
