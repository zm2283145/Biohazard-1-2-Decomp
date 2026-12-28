// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* PAL FILE 1 | regional > menus > title_caption_f1.c */
#include "common.h"

char **func_1B5D60(void);
s32 measure_text_width(const char *s);
void set_active_font_draw_order(s32 order);
void set_active_font_palette_index(s32 i);
void set_font_square_size(s32 size);
void set_active_font_packed_rgba(u32 color);
void set_active_font_cursor_xy(s32 x, s32 y);
void func_1B5090(const char *s);

/* Draws the line of text under the main menu in the language set, in the middle of the screen.
   PAL File 1 only. */
void draw_menu_caption(void) {
    char **text = func_1B5D60();
    s32 width = measure_text_width(text[0]);

    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    set_font_square_size(0x12);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy((0x280 - width * 9) / 2, 0x190);
    func_1B5090(text[0]);
}
