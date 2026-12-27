/* UTF-8 text in a font with one bit for each pixel (list encoding 2), which only US File 1 v2.00 and the PAL games use. */
#include "common.h"
#include "drawlist.h"
#include "options.h"

s32 utf82unicode(const u8 **str);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half);
s32 disabled_feature_query_zero(s32 id);
void *memcpy(void *dst, const void *src, u32 n);

/* Tells whether a glyph number is below the draw list's glyph count.
   match: static, so draw_unicode_text keeps the glyph number in a1 across the call. */
static s32 is_glyph_in_range(DrawList *dl, u32 glyph) {
    return glyph < dl->glyphCount;
}

/* Expands glyph g into this frame's upload buffer, from one bit for each pixel to four (0 or 3), and returns it. */
#ifdef VERSION_F2_PAL
/* The glyphs come after a 0x100 byte header and unk90 tables of 0x200 bytes. A font that is not packed is used as it is. */
u8 *expand_unicode_glyph(DrawList *dl, s32 glyph) {
    u8 *src = (u8 *)((s32)dl->font + 0x100 + (dl->unk90 << 9) + glyph * dl->glyphBytes);
    u8 *dst;
    u32 y;
    s32 x;
    s32 width;
    s32 rest;
    u8 *start;
    u32 b;
    u32 left;
    u32 right;

    if (dl->packed == 0 && dl->unk14 == 1) {
        return src;
    }
    dst = dl->glyphBuf[dl->cur] + dl->uploadBytes * dl->count;
    if (dl->packed == 0) {
        memcpy(dst, src, dl->glyphBytes);
        return dst;
    }
    start = dst;
    width = (u32)dl->glyphSize >> 3;
    rest = dl->glyphSize & 7;
    for (y = 0; y < dl->glyphSize; y++) {
        for (x = 0; x < width; x++) {
            b = *src++;
            left = (b & 0x80) >> 7;
            right = (b & 0x40) >> 2;
            left |= left << 1;
            right |= right << 1;
            dst[0] = left | right;
            left = (b & 0x20) >> 5;
            left |= left << 1;
            right = b & 0x10;
            right |= right << 1;
            dst[1] = left | right;
            dst = (u8 *)((s32)dst + 2);   /* match: dst += 2 folds into the next stores */
            left = (b & 8) >> 3;
            left |= left << 1;
            right = (b & 4) << 2;
            right |= (b & 4) << 3;
            dst[0] = left | right;
            left = (b & 2) >> 1;
            b &= 1;
            left |= left << 1;
            right = b << 4;
            b <<= 5;
            right |= b;
            dst[1] = left | right;
            dst += 2;
        }
        if (rest != 0) {
            b = *src++;
            left = (b & 0x80) >> 7;
            right = (b & 0x40) >> 2;
            left |= left << 1;
            right |= right << 1;
            dst[0] = left | right;
            left = (b & 0x20) >> 5;
            left |= left << 1;
            right = b & 0x10;
            right |= right << 1;
            dst[1] = left | right;
            dst += 2;
        }
    }
    return start;
}
#else
u8 *expand_unicode_glyph(DrawList *dl, s32 g) {
    u32 lo;
    s32 row;
    u32 b;
    s32 i;
    u8 *start;
    u32 hi;
    s32 bytes;
    s32 rest;
    u8 *src;
    u8 *font;
    u8 *dst;

    font = dl->font + 0x100;
    font = (u8 *)((u16 (*)[0x100])font)[dl->unk90];
    src = font + g * dl->glyphBytes;
    dst = dl->glyphBuf[dl->cur] + dl->uploadBytes * dl->count;
    start = dst;
    bytes = (u32)dl->glyphSize >> 3;
    rest = dl->glyphSize & 7;
    for (row = 0; row < (u32)dl->glyphSize; row++) {
        for (i = 0; i < bytes; i++) {
            b = *src++;
            lo = (b & 0x80) >> 7;
            lo |= lo << 1;
            hi = (b & 0x40) >> 2;
            hi |= hi << 1;
            dst[0] = lo | hi;
            lo = (b & 0x20) >> 5;
            lo |= lo << 1;
            hi = b & 0x10;
            hi |= hi << 1;
            dst[1] = lo | hi;
            lo = (b & 8) >> 3;
            lo |= lo << 1;
            hi = (b & 4) << 2;
            hi |= hi << 1;
            dst[2] = lo | hi;
            lo = (b & 2) >> 1;
            lo |= lo << 1;
            hi = (b & 1) << 4;
            hi |= hi << 1;
            dst[3] = lo | hi;
            dst += 4;
        }
        if (rest != 0) {
            b = *src++;
            lo = (b & 0x80) >> 7;
            lo |= lo << 1;
            hi = (b & 0x40) >> 2;
            hi |= hi << 1;
            dst[0] = lo | hi;
            lo = (b & 0x20) >> 5;
            lo |= lo << 1;
            hi = b & 0x10;
            hi |= hi << 1;
            dst[1] = lo | hi;
            dst += 2;
        }
    }
    return start;
}
#endif

#ifdef VERSION_F2_PAL
/* The picture of a character the font leaves out: none. */
u8 *get_next_glyph_buffer(DrawList *dl) {
    return NULL;
}
#else
/* The upload buffer of the next glyph, left as it is. */
u8 *get_next_glyph_buffer(DrawList *dl) {
    return dl->glyphBuf[dl->cur] + dl->uploadBytes * dl->count;
}
#endif

/* Draws UTF-8 text at the list's position, with a shadow unless that is turned off. A glyph number below the glyph
   count is drawn half as wide. */
void draw_unicode_text(DrawList *dl, const u8 *s) {
    s32 x0;
    u8 *glyph;
    s32 g;
    u32 scol;
    s32 half;
    u32 *p;
    u32 c;
    s32 sx;
    s32 sy;
    s32 sz;

    x0 = dl->x;
    p = dl->ptr;
    for (;;) {
        c = utf82unicode(&s);
        if (c == 0) {
            break;
        }
        if (c == ' ') {
            half = 1;
            goto advance;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if (dl->unicode == 0) {
            if (c < 0x10) {
                half = 0;
                glyph = get_next_glyph_buffer(dl);
                goto draw;
            }
            if (c < 0x80) {
                half = 1;
                glyph = get_next_glyph_buffer(dl);
                goto draw;
            }
        }
        g = lookup_font_codepoint(dl, c);
        half = is_glyph_in_range(dl, g);
        if ((u32)g >= (u32)dl->glyphs) {
            goto advance;
        }
        if (dl->count >= dl->maxGlyphs) {
            break;
        }
        glyph = expand_unicode_glyph(dl, g);
draw:
        if (dl->noShadow == 0 && gOptions.online != 3 && disabled_feature_query_zero(0x50) == 0) {
            sx = dl->x;
            scol = dl->color;
            sy = dl->y;
            sz = dl->z;
            dl->color = scol & 0xFF000000;
            dl->x += 2;
            dl->y += 2;
            dl->z--;
            p = append_font_texture_glyph_packet(dl, p, glyph, half);
            dl->color = scol;
            dl->x = sx;
            dl->y = sy;
            dl->z = sz;
            if (++dl->count >= dl->maxGlyphs) {
                break;
            }
        }
        p = append_font_texture_glyph_packet(dl, p, glyph, half);
        dl->count++;
advance:
        dl->x += (u32)dl->size >> half;
    }
    dl->ptr = p;
}
