/* BOTH GAMES | online > lobby > web pages > drawing > rectangles_and_sprites.c */
/* NETWK.BIN: fills a rectangle, or draws a part of a picture in it.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ar.c. */
#include "capcom/lobby_f.h"
#include "netwk_ver.h"

typedef struct BSQUAD {
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 color;
} BSQUAD;

int BsSetRenderState();
void net_flps0004();

#ifdef VERSION_F2
#define func_00574550 func_00575600     /* File 2's sprite call keeps its own address name */
#endif

typedef struct BSSPRITE {
    s16 x;              /* 0x00 */
    s16 y;
    s16 x2;
    s16 y2;
    s32 color;          /* 0x08 */
    s16 u0;             /* 0x0C: the corners in the texture */
    s16 v0;
    s16 u1;
    s16 v1;
    u8 unk14[0xC];
} BSSPRITE;

void publish_combined_render_mode(s32 a, s32 b);
void func_00195970(s32 state, s32 value);
void admit_texture_palette_residency(s32 stage, s32 *tex);
void func_00574550(BSSPRITE *s);

/* Fills the rectangle from x0, y0 to x1, y1. */
// src: MH1 0x005B46E0 (the code of BsDrawRectangle)
void Prim_DrawRect(f32 x0, f32 y0, f32 x1, f32 y1, u32 color) {
    BSQUAD q;
    BsSetRenderState(1, 0);
    q.x = (s16)x0;
    q.y = (s16)y0;
    q.x2 = (s16)x1;
    q.y2 = (s16)y1;
    q.color = color;
    net_flps0004(&q);
}

/* Draws a part of texture tex (u0, v0 to u1, v1) in the rectangle x0, y0 to x1, y1. File 1 stops one texel before u1
   and v1. */
void Prim_DrawSprite(s32 color, s32 tex, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s16 u1, s16 v1) {
    BSSPRITE s;

    publish_combined_render_mode(4, 5);
    func_00195970(0x63, 0x10000);
    func_00195970(0x6C, 0);
    admit_texture_palette_residency(1, &tex);
    func_00195970(4, tex);
    s.color = color;
    s.x = x0;
    s.y = y0;
    s.x2 = x1;
    s.y2 = y1;
    s.u1 = BY_GAME(u1 - 1, u1);
    s.v1 = BY_GAME(v1 - 1, v1);
    s.u0 = u0;
    s.v0 = v0;
    func_00574550(&s);
}
