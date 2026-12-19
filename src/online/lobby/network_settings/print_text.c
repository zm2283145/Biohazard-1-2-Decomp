/* BOTH GAMES | online > lobby > network settings > print_text.c */
/* NETWK.BIN: printing text with the second font entry, for the network settings screens.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/sys/adxs03.c. */
#include "common.h"

void set_second_font_clut(s32 clut);
void set_second_font_color(u32 color);
void set_active_font_cursor_xy_second_entry(s16 x, s16 y);
void draw_formatted_default_font_text(char *s);

/* Draws s at x, y.
   Both games. */
void yn_printf(s32 x, s32 y, char *s) {
    set_active_font_cursor_xy_second_entry(x, y);
    draw_formatted_default_font_text(s);
}

/* Sets the colour of the text printed after it (the second font entry, palette 0).
   Both games. */
void yn_set_pal(u32 color) {
    set_second_font_clut(0);
    set_second_font_color(color);
}
