/* FILE 2 ONLY | menus > title screen > scene_f2.c */
/* File 2's demo copy of a lighting mode of GAME.BIN's (publish_scene_secondary_color_adjusted). */
#include "common.h"
#include "scene.h"

void flSetRenderState(s32 cmd, u32 arg);

/* Adds a value to a colour component and clamps the result to 0 to 255.
   File 2 only. */
static inline s16 clamp_color(s16 c, s16 add) {
    s16 v;

    v = c + add;
    return v < 0 ? 0 : v > 0xFF ? 0xFF : v;
}

/* As GAME's publish_scene_secondary_color_adjusted (mode 2), with all three lights always handed over unmoved.
   File 2 only. */
void publish_secondary_scene_color(void) {
    s16 r;
    s16 g;
    s16 b;
    s16 a;

    r = clamp_color(D_00305FA0.color2[0], D_00305FA0.offset2[0]);
    g = clamp_color(D_00305FA0.color2[1], D_00305FA0.offset2[1]);
    b = clamp_color(D_00305FA0.color2[2], D_00305FA0.offset2[2]);
    a = clamp_color(D_00305FA0.color2[3], D_00305FA0.offset2[3]);
    flSetRenderState(0xE, b | (g << 8 | (a << 24 | r << 16)));
    flSetRenderState(0x5A, (u32)&D_00305FA0.b[0]);
    flSetRenderState(0x5B, (u32)&D_00305FA0.b[1]);
    flSetRenderState(0x5C, (u32)&D_00305FA0.b[2]);
}
