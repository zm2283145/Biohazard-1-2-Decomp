/* FILE 2 ONLY | engine > text > textwidth_f2.c */
/* File 2 only: how wide a string is on screen, counted in half-width cells of the main draw list, for UTF-8 text. */
#include "drawlist.h"

s32 strlen(const char *s);
s32 utf82unicode(const u8 **str);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
s32 is_glyph_in_range(DrawList *dl, u32 glyph);

/* Returns how many cells wide s is: its length unless the font is UTF-8; then 2 for a control character, 1 for
   ASCII (when the font does not map all of Unicode), else 1 when the glyph number is below the glyph count and 2
   when it is not. File 2 only.
   File 2 only. */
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
