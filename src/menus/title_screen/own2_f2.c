/* FILE 2 ONLY | menus > title screen > own2_f2.c */
/* DEMO.BIN, File 2 only: two draw callbacks for the picture under key 9, and the 2D code's filled rectangle. */
#include "common.h"
#include "system.h"
#include "ps2mem.h"
#include "sprite2d.h"

extern f32 D_0024B098;
extern f32 D_0024B09C;
s32 D_00568710[8] = { 0, 29360768, -1, 0, 29360640, 0, 0, 0 };

void flSetRenderState(s32 state, u32 value);
s32 flReloadTexture(s32 n, s32 *handles);
void begin_render_pass_once(void);
void set_blend_mode(s32 a, s32 b);
void func_0054E6B0(f32 u, Sprite2D *s);
s32 rescache_lookup_current(s32 id);

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 unk4;
} PageWork;

extern PageWork *D_0023BE40;    /* the demo screen's work (lists_f2.c) */

u32 D_00568900[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00535310U, 0x00000000U,
    0x00000156U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

/* Draws the scrolling menu background (shared by the options, install, shop and records screens): the picture
   loaded under key 9 at the two scroll offsets, which each frame's step moves on and wraps at 512.
   File 2 only. */
void draw_scrolling_menu_background(void) {
    s32 tex;

    tex = rescache_lookup_current(9);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        func_0054E6B0(D_0024B098, (Sprite2D *)D_00568710);
        func_0054E6B0(D_0024B09C, (Sprite2D *)D_00568710);
    }
}

/* The same as draw_scrolling_menu_background, not on page 5 steps 2 and 3.
   File 2 only. */
void draw_scrolling_menu_background_part(void) {
    s32 tex;

    if (D_0023BE40->unk1 == 5) {
        if (D_0023BE40->unk4 == 2 || D_0023BE40->unk4 == 3) {
            return;
        }
    }
    tex = rescache_lookup_current(9);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        func_0054E6B0(D_0024B098, (Sprite2D *)D_00568710);
        func_0054E6B0(D_0024B09C, (Sprite2D *)D_00568710);
    }
}

void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
s32 flPS2psAddQueue(u32 *pkt);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
u32 D_005688C0[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U,
    0x00005510U, 0x00000000U, 0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};        /* the filled rectangle's packet */

/* The packet's next 8 bytes: PAL steps a pointer through them, Japan names each address. */
#ifdef VERSION_F2_PAL
#define PACKET_WORD(at) *p++
#else
#define PACKET_WORD(at) *(u64 *)PS2_SPR(at)
#endif

/* A filled rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's
   width; as func_00548EB0 without a texture.
   File 2 only. */
void draw_filled_rectangle(Rect2D *r, s32 z) {
#ifdef VERSION_F2_PAL
    u64 *p;
#endif
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
        x0 = 16.0f * (r->x0 * sx);
        y0 = r->y0 * 16;
        x1 = 16.0f * (r->x1 * sx);
        y1 = r->y1 * 16;
        if (flPs2State.field == 0) {
            y0 >>= 1;
            y1 >>= 1;
        }
        x0 += ox;
        x1 += ox;
        y0 += oy;
        y1 += oy;
        flPS2_Mem_move16_16A((u128 *)D_005688C0, (u128 *)PS2_SPR(0x70000000), 3);
#ifdef VERSION_F2_PAL
        p = (u64 *)PS2_SPR(0x70000028);
#endif
        c = convert_color_to_half_intensity(r->color, 1);
        PACKET_WORD(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        PACKET_WORD(0x70000030) = ((u64)(u32)z << 32) | ((s64)x0 | ((s64)y0 << 16));
        PACKET_WORD(0x70000038) = ((u64)(u32)z << 32) | ((s64)x1 | ((s64)y1 << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

extern u32 D_00568900[];

void func_0054E6B0(f32 u, Sprite2D *s) {
#ifdef VERSION_F2_PAL
    u64 *p;     /* match: PAL steps through the packet's words */
#endif
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 right;
    f32 sx;
    u32 c;

    if (flPs2State.drawOff == 0) {
        ox = (0x1000 - flPs2State.width) / 2 * 16;
        oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
        sx = flPs2State.width / 640.0f;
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
        flPS2_Mem_move16_16A((u128 *)D_00568900, (u128 *)PS2_SPR(0x70000000), 3);
#ifdef VERSION_F2_PAL
        p = (u64 *)PS2_SPR(0x70000028);
#endif
        c = convert_color_to_half_intensity(s->color, 0);
#ifdef VERSION_F2_PAL
        p[0] = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        p[1] = (s64)((s32)(16.0f * u) + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((s64)(u32)flPs2State.zMax << 32) | ((s64)x | ((s64)y << 16));
        right = 16.0f * (0x1FF + u);
        right += 8;
        p[1] = (s64)right | ((s64)(s->v1 * 16 + 8) << 16);
        p++;
        p++;
        p[0] = ((s64)(u32)flPs2State.zMax << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
#else
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)((s32)(16.0f * u) + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((s64)(u32)flPs2State.zMax << 32) | ((s64)x | ((s64)y << 16));
        /* match: the half texel added in its own statement (in one expression 16.0 and v1 swap registers) */
        right = 16.0f * (511.0f + u);
        right += 8;
        *(u64 *)PS2_SPR(0x70000040) = (s64)right | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((s64)(u32)flPs2State.zMax << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
#endif
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}
