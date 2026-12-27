/* How wide text is on screen, counted in half-width cells of the main draw list, on US File 1 v2.00 and PAL File 1.
   Japan has only the first function, in File 2 (src/engine/text/textwidth_f2.c). */
#include "drawlist.h"

s32 strlen(const char *s);
s32 strcmp(const char *a, const char *b);
s32 utf82unicode(const u8 **str);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
s32 is_glyph_in_range(DrawList *dl, u32 glyph);

/* Returns how many cells wide s is: its length unless the font is UTF-8; then 2 for a control character, 1 for
   ASCII (when the font does not map all of Unicode), else 1 when the glyph number is below the glyph count and 2
   when it is not. PAL counts a line break as 1. */
s32 measure_text_width(const u8 *s) {
    s32 w;
    DrawList *dl = &gDrawList;
    const u8 *p;
    s32 c;

    if (gDrawList.encoding != 2) {
        return strlen((const char *)s);
    }
    p = s;
    w = 0;
    for (;;) {
        c = utf82unicode(&p);
        if (c == 0) {
            break;
        }
#ifdef VERSION_F1_PAL
        if (c == '\n') {
            w += 1;
            continue;
        }
#endif
        if (dl->unicode == 0) {
            if (c < 0x10) {
                w += 2;
                continue;
            }
            if (c < 0x80) {
                w += 1;
                continue;
            }
        }
        w += is_glyph_in_range(dl, lookup_font_codepoint(dl, c)) == 0 ? 2 : 1;
    }
    return w;
}

#ifdef VERSION_F1_PAL
#define SJIS_LEAD(c) (((c) >= 0x80 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xFF))
extern char D_00231CB8[]; /* "<p >" */
extern char D_00231CC0[]; /* "<c >" */

/* As measure_text_width, but line breaks and the tags <p n> and <c n> take no room. */
s32 measure_tagged_text_width(const u8 *s) {
    char tag[8];
    const u8 *p;
    s32 w;
    s32 t;
    s32 c;
    DrawList *dl = &gDrawList;
    char *digit;
    s32 i;

    if (gDrawList.encoding != 2) {
        return strlen((const char *)s);
    }
    p = s;
    w = 0;
    digit = &tag[2];
    for (;;) {
        c = utf82unicode(&p);
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            continue;
        }
        if (dl->unicode == 0) {
            if (c < 0x10) {
                w += 2;
                continue;
            }
            if (c < 0x80) {
                if (c == '<') {
                    tag[0] = c;
                    for (i = 1; i < 4; i++) {
                        if (p[i - 1] == 0) {
                            break;
                        }
                        t = p[(s32)(i - 1)];
                        if (SJIS_LEAD(c)) {
                            break;
                        }
                        tag[i] = t;
                    }
                    tag[i] = 0;
                    if (*digit != 0) {
                        *digit = ' ';
                    }
                    if (strcmp(tag, D_00231CB8) == 0) {
                        p += 3;
                        continue;
                    }
                    if (strcmp(tag, D_00231CC0) == 0) {
                        p += 3;
                        continue;
                    }
                }
                w++;
                continue;
            }
        } else if (c < 0x80 && c == '<') {
            tag[0] = c;
            for (i = 1; i < 4; i++) {
                if (p[i - 1] == 0) {
                    break;
                }
                tag[i] = p[(s32)(i - 1)];
            }
            tag[i] = 0;
            if (*digit != 0) {
                *digit = ' ';
            }
            if (strcmp(tag, D_00231CB8) == 0) {
                p += 3;
                continue;
            }
            if (strcmp(tag, D_00231CC0) == 0) {
                p += 3;
                continue;
            }
        }
        w += is_glyph_in_range(dl, lookup_font_codepoint(dl, c)) == 0 ? 2 : 1;
    }
    return w;
}
#endif