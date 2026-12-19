/* BOTH GAMES | engine > drawing > flps2_screen_coords.c */
/* Capcom's flPS2 screen-coordinate helpers: keeping a UV inside a texture, and screen y to GS y (the screen's y offset
   taken off, then halved in field mode, where each field holds every other line). The file keeps Monster Hunter's
   donor file name in the credit below, flr05.c.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/flr05.c. */
#include "system.h"

/* Keeps u and v inside texture t.
   Both games. */
// src: MH1 0x00179B80
void flPS2CheckUV(FlTexture *t, u16 *u, u16 *v) {
    if (t->w < *u) {
        *u = t->w;
    }
    if (t->h < *v) {
        *v = t->h;
    }
}

/* Converts a screen y coordinate to the display's line, halving it for interlaced fields.
   Both games. */
// src: MH1 0x00179BE0
int flPS2ConvScreenY(int y) {
    /* the low half of the screen's y offset */
    y = (s16)(y - *(s16 *)&flPs2State.unk3B0);
    if (flPs2State.field == 0) {
        y = (s16)(y >> 1);
    }
    return y;
}

/* Converts a floating-point screen y coordinate to the display's line, halving it for interlaced fields.
   Both games. */
// src: MH1 0x00179C40
f32 flPS2ConvScreenFY(f32 y) {
    y = y - (f32)flPs2State.unk3B0;
    if (flPs2State.field == 0) {
        y = y * 0.5f;
    }
    return y;
}
