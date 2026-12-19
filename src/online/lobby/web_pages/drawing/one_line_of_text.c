/* BOTH GAMES | online > lobby > web pages > drawing > one_line_of_text.c */
/* NETWK.BIN: the browser's one-line text draw. */
#include "common.h"
#include "libc/string_3.h"

extern char D_005F35B8[];

void func_001B5F00(s32);
void func_001B5F10(void);
void func_001B5F20(void);
void set_font_glyph_sizes(s32, s32);
void set_second_font_clut(s32);
void set_second_font_color(u32);
void set_active_font_cursor_xy_second_entry(s16, s16);
void draw_formatted_default_font_text(char *);

/* Draws one line of text at (x, y) in half the brightness of the colour (0xAARRGGBB; the alpha is replaced), at the
   given size. It draws nothing for an empty text, for the one string at D_005F35B8, or for a line that is off the
   screen (y from 448 down or the line's bottom above 0). It also turns every '%' of the text into a space, IN THE
   CALLER'S OWN STRING, so that the text cannot act as a print format: the status bar passes the current page
   address, so an address with a '%' in it is changed in the browser's memory. The first and third arguments are not
   used (the status bar passes 0xE and 0). The status bar passes the colour 0xFF000001, which comes out black.
   @bug: a '%' in the text is overwritten with a space in the caller's string, not in a copy.
   Draft: the colour is not kept in its argument register, and the early return and the loop differ; the natural form
   was tried.
   Both games. */
#ifdef NON_MATCHING
void Page_DrawTextLine(u8 unused, u32 color, u8 bold, u8 size, f32 x, f32 y, char *text) {
    char *p;
    u8 r, g, b;

    if (*text != 0) {
        if (text == D_005F35B8) {
            return;
        }
        func_001B5F10();
        func_001B5F00(1);
        set_font_glyph_sizes(size, size);
        set_second_font_clut(0);
        g = (color & 0xFF00) >> 8;
        b = (color & 0xFF) >> 1;
        g >>= 1;
        r = (color & 0xFF0000) >> 16;
        r >>= 1;
        color = r | ((g << 8) | ((b << 16) | 0x80000000));
        set_second_font_color(color);
        if (y + (u32)size > 0.0f && y < 448.0f) {
            set_active_font_cursor_xy_second_entry(x, y);
            while ((p = strchr(text, '%')) != NULL) {
                *p = ' ';
            }
            strlen(text);     /* the original calls strlen and drops the result */
            draw_formatted_default_font_text(text);
            func_001B5F20();
        }
    }
}
#endif
