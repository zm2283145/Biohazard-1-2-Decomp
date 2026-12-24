// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | online > lobby > menus > select_pictures_f1.c */
/* NETWK.BIN, File 1: a copy of DEMO.BIN's draw_select_pictures (menus/title_screen/title.c), drawing through the
   lobby's own sprite calls. */
#include "common.h"
#include "demoui.h"

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;
    s16 u0, v0, u1, v1, u2, v2;
} Tri2D;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} Rect2D;

/* The screen work whose pictures are drawn: only its texture handles are read. */
typedef struct {
    u8 unk0[0x3C];
    s32 tex[1];         /* 0x3C: texture handles, by element page */
} PictureOwner;

void begin_render_pass_once(void);
void flSetRenderState(s32 cmd, u32 arg);
void set_blend_mode(s32 a, s32 b);
s32 flReloadTexture(s32 n, s32 *handles);
void Sprite_DrawScaledAlt(Sprite2D *s, s32 z);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
s32 Sprite2D_DrawRectScreen(Rect2D *r);
s32 Sprite2D_DrawTexTriScreen(Tri2D *t);

/* The same code as DEMO.BIN's draw_select_pictures: draws n elements' pictures, the blend mode by kind (b), mirrored
   (c) or drawn as two triangles (d); an element with no texture is a plain rectangle.
   File 1 only. */
void NetSelect_DrawPictures(PictureOwner *s, UiElem *e, s32 n) {
    Sprite2D sp;
    Tri2D tri;
    Rect2D r;
    s32 tex;
    s32 i;

    begin_render_pass_once();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->visible == 0) {
            continue;
        }
        tex = s->tex[e->page];
        switch (e->b) {
        case 0:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            set_blend_mode(4, 5);
            break;
        case 1:
            flSetRenderState(0x63, 0);
            flSetRenderState(0x6C, 0);
            set_blend_mode(4, 1);
            break;
        case 2:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x5E, 0x12);
            break;
        case 3:
        case 4:
            flSetRenderState(0x6C, 1);
            flSetRenderState(0x63, 0x10000);
            set_blend_mode(4, 5);
            break;
        }
        if (tex != 0) {
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            sp.color = e->color;
            sp.x = e->bx;
            sp.y = e->by;
            sp.w = e->bw;
            sp.h = e->bh;
            if (sp.x < 0x280 && sp.x + sp.w > 0 && sp.y < 0x1E0 && sp.y + sp.h > 0) {
                if (e->c == 1) {
                    sp.u1 = e->u0;
                    sp.u0 = sp.u1 + e->u1 - 1;
                    sp.v0 = e->v0;
                    sp.v1 = sp.v0 + e->v1 - 1;
                } else {
                    sp.u0 = e->u0;
                    sp.v0 = e->v0;
                    sp.u1 = sp.u0 + e->u1 - 1;
                    sp.v1 = sp.v0 + e->v1 - 1;
                }
                if (e->d == 0) {
                    switch (e->b) {
                    case 2:
                        Sprite_DrawScaledAlt(&sp, -0x18);
                        break;
                    case 3:
                        Sprite_DrawScaledAlt(&sp, -0x20);
                        break;
                    case 4:
                        Sprite_DrawScaledAlt(&sp, -0x10);
                        break;
                    default:
                        Sprite2D_DrawTexRectScreen(&sp);
                        break;
                    }
                } else {
                    tri.color = sp.color;
                    tri.x0 = sp.x;
                    tri.y0 = sp.y;
                    tri.u0 = sp.u0;
                    tri.v0 = sp.v1;
                    tri.x1 = sp.x + sp.w;
                    tri.y1 = sp.y;
                    tri.u1 = sp.u1;
                    tri.v1 = sp.v1;
                    tri.x2 = sp.x;
                    tri.y2 = sp.y + sp.h;
                    tri.u2 = sp.u0;
                    tri.v2 = sp.v0;
                    Sprite2D_DrawTexTriScreen(&tri);
                    tri.x0 = sp.x + sp.w;
                    tri.y0 = sp.y + sp.h;
                    tri.u0 = sp.u1;
                    tri.v0 = sp.v0;
                    Sprite2D_DrawTexTriScreen(&tri);
                }
            }
        } else {
            r.x0 = e->bx;
            r.y0 = e->by;
            r.x1 = r.x0 + e->bw;
            r.y1 = r.y0 + e->bh;
            r.color = e->color;
            Sprite2D_DrawRectScreen(&r);
        }
    }
}
