/* FILE 2 ONLY | engine > text > tagged_text_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   engine/memory_cards/, renamed and pointed at File 2's own callees and data. The declarations and
   notes below are that file's. */
#include "common.h"

void draw_text_no_shadow(char *s);
s32 classify_font_char_span(char *s);
void set_active_font_cursor_xy(s32 x, s32 y);
char *copy_angle_tag_contents(char *s, char *tag);
char *copy_font_char_run(char *s, char *out);
void apply_color_tag_palette(u8 *tag);

/* Draws a line of tagged text ("<Cn>" sets colour n) at (x, y); with max > 0 only its first max characters.
   Returns how many characters were drawn when it stopped early, else 0.
   File 2 only. */
s32 draw_tagged_text_line(s32 x, s32 y, char *s, s32 max) {
    char text[0x8C];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    set_active_font_cursor_xy(x, y);
    while (*s != 0) {
        if ((p = copy_angle_tag_contents(s, text)) == NULL) {
            s = copy_font_char_run(s, text);
            if (max == 0) {
                draw_text_no_shadow(text);
            } else {
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_font_char_span(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    draw_text_no_shadow(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        } else {
            apply_color_tag_palette((u8 *)text);
            s = p;
        }
    }
    return 0;
}
