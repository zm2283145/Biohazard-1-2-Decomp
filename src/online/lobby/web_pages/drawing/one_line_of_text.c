/* BOTH GAMES | online > lobby > web pages > drawing > one_line_of_text.c */
/* NETWK.BIN: the browser's one-line text draw, and the textured rectangle the browser draws pictures with. */
#include "capcom/types_4.h"
#include "common.h"
#include "libc/string_3.h"
#include "system.h"
#include "ps2mem.h"
#include "capcom/sprite.h"
#include "netwk_ext_decls.h"
#include "netwk_ext_decls.h"
#include "one_line_of_text_decls.h"

u32 gPrimSpritePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00535310U, 0x00000000U,
    0x00000156U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

/* Draws one line of text at (x, y) in half the brightness of the colour (0xAARRGGBB; the alpha is replaced), at the
   given size. It draws nothing for an empty text, for the one string at D_005F35B8, or for a line that is off the
   screen (y from 448 down or the line's bottom above 0). It also turns every '%' of the text into a space, IN THE
   CALLER'S OWN STRING, so that the text cannot act as a print format: the status bar passes the current page
   address, so an address with a '%' in it is changed in the browser's memory. The first and third arguments are not
   used (the status bar passes 0xE and 0). The status bar passes the colour 0xFF000001, which comes out black.
   @bug: a '%' in the text is overwritten with a space in the caller's string, not in a copy.
   File 1 JP/US + File 2 only.
   Both games. */
void Page_DrawTextLine(u8 unused, u32 color, u8 bold, u8 size, f32 x, f32 y, char *text) {
    char *p;
    s32 r, g, b;

    if (*(u8 *)text == 0 || text == D_005F35B8) {
        return;
    }
    Font_DoNothing();
    Font_SetHalfType(1);
    set_font_glyph_sizes((u8)size, (u8)size);
    set_second_font_clut(0);
    g = (u8)((color & 0xFF00) >> 8);
    b = color & 0xFF;
    r = (u8)((color & 0xFF0000) >> 16);
    color = (u8)(r >> 1) | (((u8)(g >> 1) << 8) | (((u8)(b >> 1) << 16) | 0x80000000));
    set_second_font_color(color);
    if (y + size > 0.0f && y < 448.0f) {
        set_active_font_cursor_xy_second_entry((s16)x, (s16)y);
        for (;;) {
            p = strchr(text, '%');
            if (p == NULL) {
                break;
            }
            *p = ' ';
        }
        strlen(text);     /* the original calls strlen and drops the result */
        draw_formatted_default_font_text(text);
        Font_EndText();
    }
}

/* Draws a part of the current texture (u0, v0 to u1, v1) in the rectangle at (x, y) of size w, h, at the far plane
   (zMax), x scaled to the screen's width; always 1. File 2 stops one texel before u1 here (File 1's caller does it,
   for v1 too).
   File 1 JP/US + File 2 only.
   Both games. */
s32 Prim_Sprite(Sprite *s) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;
    u64 z;

    if (flPs2State.drawOff != 0) {
        return 1;
    }
#ifdef VERSION_F2
    s->u1--;
#endif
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
    flPS2_Mem_move16_16A((u128 *)gPrimSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_color_to_half_intensity(s->color, 0);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16) | ((s64)(s->v0 * 16) << 16);
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000038) = z | ((s64)x | ((s64)y << 16));
    *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16) | ((s64)(s->v1 * 16) << 16);
    z = (u64)(u32)flPs2State.zMax << 32;
    *(u64 *)PS2_SPR(0x70000048) = z | ((s64)(x + w) | ((s64)(y + h) << 16));
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

/* A line of text that is never drawn. */
const char D_005F35B8[] = "";
