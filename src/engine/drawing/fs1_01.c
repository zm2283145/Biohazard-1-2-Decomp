/* BOTH GAMES | engine > drawing > fs1_01.c */
/* Switching the texture filter mode through the render state.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/font/fs1_01.c. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#include "options.h"

extern u32 filter_mode_265[2];

void flSetRenderState(int, u32);

/* Sets the texture filter mode, applying it only when it changes. */
// src: MH1 0x00161500
void SetFilterMode(int mode) {
    if (D_00306590.filter != mode) {
        D_00306590.filter = mode;
        flSetRenderState(0x63, filter_mode_265[mode]);
    }
}
