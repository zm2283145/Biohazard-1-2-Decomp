/* BOTH GAMES | engine > drawing > logo.c */
/* The boot logos (full-screen pictures from demo_com.tex, texture ids 1-3) and the "now loading" picture (texture
   id 0). Two functions draw the loading picture: one into the frame being built, one for three frames in a row. */
#include "common.h"
#include "capcom/render_state.h"
#include "sprite2d.h"

extern Sprite2D D_00217340[2];  /* 512 wide (logo 1) and 640 wide (logos 2, 3) */

s32 rescache_lookup_current(s32 id);
void begin_render_pass_once(void);
void flSetRenderState(s32 cmd, u32 arg);
void set_blend_mode(s32 a, s32 b);
s32 flReloadTexture(s32 n, s32 *handles);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);

#ifdef VERSION_F2
#define D_00216880 f2_D_0021BFA0    /* the same sprite sits at another address in File 2, whose list names it so */
s32 flPS2DmaWait(void);
#endif
extern Sprite2D D_00216880;
extern Sprite2D D_002168A0;     /* the same picture and place again */
void Frame_RunSystemFrames(s32 a);

#ifndef VERSION_F2
Sprite2D D_00216880 = { 368, 320, 256, 128, 0xFFFFFFFFU, 0, 0, 255, 127 };
#endif

Sprite2D D_002168A0 = { 368, 320, 256, 128, 0xFFFFFFFFU, 0, 0, 255, 127 };

#ifdef VERSION_F2
Sprite2D f2_D_0021BFA0 = {
    368, 320, 256, 128, 0xFFFFFFFF, 0, 0, 255, 127,
};
#else
Sprite2D D_00217340[2] = {
    { 64, 0, 512, 448, 0xFFFFFFFFU, 0, 0, 512, 448 },
    { 0, 0, 640, 448, 0xFFFFFFFFU, 0, 0, 512, 448 },
};
#endif

/* Draws boot logo 1, 2 or 3 over the screen.
   File 1 only. */
void Logo_Draw(s32 logo) {
    s32 tex;
    s32 wide = logo >= 2;

    tex = rescache_lookup_current(logo);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(&D_00217340[wide]);
    }
}

/* The "now loading" picture (texture 0, a 256x128 sprite at 368,320) drawn for 3 frames.
   Both games. */
void Loading_DrawPictureThrice(void) {
    s32 tex;
    s32 i;

    tex = rescache_lookup_current(0);
    if (tex != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
#endif
        for (i = 0; i < 3; i++) {
            Frame_RunSystemFrames(1);
            set_blend_mode(4, 5);
            flSetRenderState(RS_TEX_FILTER, RF_TEX_NEAREST);
            flSetRenderState(RS_ZWRITE, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            Sprite2D_DrawTexRectScreen(&D_00216880);
        }
    }
}

/* Draws the "now loading" picture (texture 0) into the frame being built.
   Both games. */
void Loading_DrawPicture(void) {
    s32 tex = rescache_lookup_current(0);

    if (tex != 0) {
        set_blend_mode(4, 5);
        flSetRenderState(RS_TEX_FILTER, RF_TEX_NEAREST);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        Sprite2D_DrawTexRectScreen(&D_002168A0);
    }
}
