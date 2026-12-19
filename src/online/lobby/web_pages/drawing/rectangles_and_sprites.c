/* BOTH GAMES | online > lobby > web pages > drawing > rectangles_and_sprites.c */
/* NETWK.BIN: fills a rectangle, or draws a part of a picture in it.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ar.c. */
#include "capcom/lobby_f.h"
#include "browser_calls.h"
#include "netwk_ver.h"
#include "capcom/sprite.h"

typedef struct BSQUAD {
    s16 x;
    s16 y;
    s16 x2;
    s16 y2;
    s32 color;
} BSQUAD;

s32 Sprite2D_DrawRectScreen();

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

void set_blend_mode(s32 a, s32 b);
s32 Render_ApplyState(u8 cmd, u32 arg);
s32 flReloadTexture(s32 n, s32 *handles);
void Prim_Sprite(Sprite *sprite);

/* Fills the rectangle from x0, y0 to x1, y1.
   Both games. */
// src: MH1 0x005E5E20 (BsDrawRectangle, which MH1 has and Outbreak does not link)
void Prim_DrawRect(f32 x0, f32 y0, f32 x1, f32 y1, u32 color) {
    BSQUAD q;
    BsSetRenderState(1, 0);
    q.x = (s16)x0;
    q.y = (s16)y0;
    q.x2 = (s16)x1;
    q.y2 = (s16)y1;
    q.color = color;
    Sprite2D_DrawRectScreen(&q);
}

/* Draws a part of texture tex (u0, v0 to u1, v1) in the rectangle x0, y0 to x1, y1. File 1 stops one texel before u1
   and v1.
   Both games. */
void Prim_DrawSprite(s32 color, s32 tex, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s16 u1, s16 v1) {
    BSSPRITE s;

    set_blend_mode(4, 5);
    Render_ApplyState(0x63, 0x10000);
    Render_ApplyState(0x6C, 0);
    flReloadTexture(1, &tex);
    Render_ApplyState(4, tex);
    s.color = color;
    s.x = x0;
    s.y = y0;
    s.x2 = x1;
    s.y2 = y1;
    s.u1 = BY_GAME(u1 - 1, u1);
    s.v1 = BY_GAME(v1 - 1, v1);
    s.u0 = u0;
    s.v0 = v0;
    Prim_Sprite((Sprite *)&s);
}
