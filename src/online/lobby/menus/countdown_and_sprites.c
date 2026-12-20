/* BOTH GAMES | online > lobby > menus > countdown_and_sprites.c */
/* NETWK.BIN: the countdown of the network screens and the browser's textured rectangle (File 1 still links its own
   copies, in cnf_work_f1.c and cnf_work_f2.c). */
#include "capcom/types_4.h"
#include "common.h"
#include "system.h"
#include "ps2mem.h"

typedef struct {
    s16 x, y, w, h;
    s32 color;
    s16 u0, v0, u1, v1;
} NetSprDesc;

extern char *gCountdownDigits;
extern s16 D_0068C5F6[];
void set_second_font_clut(s32, char *);
void set_second_font_color(u32);
void set_font_glyph_sizes(s32, s32);
void set_active_font_draw_order_second_entry(s32);
void set_active_font_cursor_xy_second_entry(s32, s32);
void draw_formatted_default_font_text(char *);
int strlen();
void flPS2_Mem_move16_16A(u128 *src, u128 *dst, s32 n);
s32 flPS2psAddQueue(u32 *pkt);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
u32 gSpritePacket[20] = {
    0x70000004, 0x00000000, 0x00000000, 0x00000000, 0x00008001,
    0x64000000, 0x00535310, 0x00000000, 0x00000156, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};        /* textured sprite packet */
#ifndef VERSION_F2
extern u32 gSpritePacketAlt[];        /* a second one */
#endif

/* Draws the countdown (seconds left, two digits at most) centred on the lower screen.
   Both games. */
void Net_DrawCountdown(void) {
    char buf[8];
    char *p;
    char *d;
    s32 sec;
    s32 tens;
    s32 ones;
    s16 len;

    if (D_0068C5F6[0] > 0) {
        D_0068C5F6[0]--;
    }
    sec = D_0068C5F6[0] / 30;
    tens = sec / 10;
    ones = sec % 10;
    p = buf;
    if (tens > 0) {
        d = gCountdownDigits + tens * 2;
        p[0] = d[0];
        p[1] = d[1];
        p += 2;
    }
    d = gCountdownDigits + ones * 2;
    p[0] = d[0];
    p[1] = d[1];
    p[2] = 0;
    set_second_font_clut(0, p);
    set_second_font_color(0x80808080);
    set_font_glyph_sizes(0x16, 0x14);
    set_active_font_draw_order_second_entry(-0x12);
    len = strlen(buf);
    set_active_font_cursor_xy_second_entry((0x280 - len * 0xB) / 2, 0x160);
    draw_formatted_default_font_text(buf);
    set_active_font_draw_order_second_entry(-2);
}

extern u32 gSpritePacket[];        /* textured sprite packet */
#ifndef VERSION_F2
extern u32 gSpritePacketAlt[];        /* a second one */
#endif
/* A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's
   width, sent with the given packet header.
   Both games. */
static inline void emit_scaled_sprite(NetSprDesc *s, s32 z, u32 *packet) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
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
        flPS2_Mem_move16_16A((u128 *)packet, (u128 *)PS2_SPR(0x70000000), 3);
        *(u64 *)PS2_SPR(0x70000018) = 0x535310;
        c = convert_color_to_half_intensity(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

/* Draws a scaled browser sprite at the depth the caller gives, with the browser's own sprite settings.
   Both games. */
void emit_scaled_browser_textured_sprite_packet_with_caller_depth(NetSprDesc *s, s32 z) {
    emit_scaled_sprite(s, z, gSpritePacket);
}

/* An untextured rectangle from (x0, y0) to (x1, y1) in the colour, x scaled to the screen's width. */
typedef struct {
    s16 x0, y0, x1, y1;
    s32 color;
} NetRectDesc;

extern u32 D_005E6BC0[];        /* the solid rectangle's packet header */

/* Draws a scaled browser rectangle in one colour at the depth the caller gives (0 is the far plane, negative wraps
   to the near end).
   Both games. */
void emit_scaled_browser_solid_rectangle_packet_with_caller_depth(NetRectDesc *r, s32 z) {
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
        flPS2_Mem_move16_16A((u128 *)D_005E6BC0, (u128 *)PS2_SPR(0x70000000), 3);
        c = convert_color_to_half_intensity(r->color, 1);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = ((u64)(u32)z << 32) | ((s64)x0 | ((s64)y0 << 16));
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)z << 32) | ((s64)x1 | ((s64)y1 << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
}

/* A flat triangle in the colour (Prim_Tri; BsDrawTriangle fills it in). */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;
} NetTriDesc;

extern u32 D_005E6C00[];        /* the triangle's packet header */

/* Draws a flat triangle at the far plane (zMax), x scaled to the screen's width; always 1.
   Both games. */
#ifdef NON_MATCHING   /* 2 words: the last packet word is built in a1, the original builds it in v0 */
s32 Prim_Tri(NetTriDesc *t) {
    s32 x0;
    s32 y0;
    s32 ox;
    s32 oy;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    f32 sx;
    u32 c;
    u64 z;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
    flPS2_Mem_move16_16A((u128 *)D_005E6C00, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_color_to_half_intensity(t->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    sx = flPs2State.width / 640.0f;
    x0 = 16.0f * (t->x0 * sx);
    y0 = t->y0 * 16;
    x1 = 16.0f * (t->x1 * sx);
    y1 = t->y1 * 16;
    x2 = 16.0f * (t->x2 * sx);
    y2 = t->y2 * 16;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
        y2 >>= 1;
    }
    x0 += ox;
    y0 += oy;
    x1 += ox;
    y1 += oy;
    x2 += ox;
    y2 += oy;
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000030) = z | ((s64)x0 | ((s64)y0 << 16));
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000038) = z | ((s64)x1 | ((s64)y1 << 16));
    z = (u64)(u32)flPs2State.zMax << 32;
    z |= (s64)x2 | ((s64)y2 << 16);
    *(u64 *)PS2_SPR(0x70000040) = z;
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}
#endif

#ifndef VERSION_F2
/* The same rectangle with the second packet header; only File 1 has this copy.
   File 1 only. */
void Sprite_DrawScaledAlt(NetSprDesc *s, s32 z) {
    emit_scaled_sprite(s, z, gSpritePacketAlt);
}
#endif
