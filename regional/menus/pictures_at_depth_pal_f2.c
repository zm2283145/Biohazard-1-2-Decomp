// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* PAL FILE 2 | regional > menus > pictures_at_depth_pal_f2.c */
/* The menu pictures at a depth of their own, for the option screens whose PAL pictures lie over each other. */
#include "common.h"
#include "system.h"
#include "ps2mem.h"
#include "sprite2d.h"

typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;             /* 0xC */
/* A picture: its texture and its place in it. */
typedef struct {
    s32 tex;            /* 0x0 */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;             /* 0xC */
/* A box in one colour. */
typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[1];
} Box2D;
typedef struct {
    u8 unk0[0x28];
    s32 tex[1];         /* 0x28 */
} MenuWork;
extern s32 gScreenWidth;
extern MenuFont gMenuFonts[];
extern MenuWork *D_0023BE40;
extern u32 gDepthPicturePacket[];

void draw_filled_rectangle(Rect2D *r, s32 z);
u32 convert_color_to_half_intensity(u32 color, s32 plain);
void set_blend_mode(s32 a, s32 b);

/* draw_picture's packet at depth z, with the drawing area's offset as it is set. */
void draw_picture_at_depth(Sprite2D *s, s32 z) {
    u64 *p;     /* match: PAL steps through the packet's words */
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        /* match: the statements in this order give the original registers */
        ox = flPs2State.offsetX * 16;
        oy = flPs2State.offsetY * 16;
        sx = gScreenWidth / 640.0f;
        x = 16.0f * (s->x * sx);
        y = s->y * 16;
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox;
        y += oy;
        flPS2_Mem_move16_16A((u128 *)gDepthPicturePacket, (u128 *)PS2_SPR(0x70000000), 3);
        p = (u64 *)PS2_SPR(0x70000018);
        p[0] = 0x535310;
        p++;
        p++;
        c = convert_color_to_half_intensity(s->color, 0);
        p[0] = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        p[1] = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        p[1] = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

/* func_0054BFF0 with the depth its pictures and boxes are drawn at. */
void draw_menu_pictures_at_depth(MenuText *t, s32 n, u32 color, s32 depth) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;

    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 1);
    for (i = 0; i < n; i++, t++) {
        if (t->kind == 0) {
            f = &gMenuFonts[t->id];
            sp = &s;
            if (t->id == 0x3B) {
                continue;
            }
            tex = D_0023BE40->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            set_blend_mode(4, 5);
            if (t->w != f->w && t->id < 3 && t->id > 5 && t->id < 0x17 && t->id > 0x1D) {
                flSetRenderState(0x63, 0);
            } else {
                flSetRenderState(0x63, 0x10000);
            }
            flSetRenderState(0x6C, 1);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            draw_picture_at_depth(sp, depth);
        } else {
            b.r[0] = t->x;
            b.r[1] = t->y;
            b.r[2] = b.r[0] + t->w;
            b.r[3] = b.r[1] + t->h;
            b.c[0] = color;
            draw_filled_rectangle((Rect2D *)&b, depth);
        }
    }
}
