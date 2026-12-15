/* BOTH GAMES | online > lobby > web pages > drawing > one_line_of_text.c */
/* NETWK.BIN: the browser's one-line text draw. */
#include "common.h"

extern char D_005F35B8[];

void func_001B5F00(s32);
void func_001B5F10(void);
void func_001B5F20(void);
void set_font_glyph_sizes(s32, s32);
void set_second_font_clut(s32);
void set_second_font_color(u32);
void set_active_font_cursor_xy_second_entry(s16, s16);
void draw_formatted_default_font_text(char *);
char *strchr(const char *, int);
int strlen(const char *);

#ifdef NON_MATCHING   /* the color is not kept in its argument register, the early return and the loop differ */
/* Draws one line of text at (x, y) in half the brightness of the 0xRRGGBB color, turning every '%' into a space so that
   it cannot act as a print format. The first and third arguments are not used. */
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
            strlen(text);
            draw_formatted_default_font_text(text);
            func_001B5F20();
        }
    }
}
#endif
