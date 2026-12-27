/* PAL FILE 1 ONLY | regional > menus > item_screen_pal.c */
/* Pieces of the item screen that SLES_515.89 has and the Japanese File 1 does not.

   The PAL disc of File 1 was built from later code than the Japanese one. File 2 has every function here
   (src/menus/inventory_map_and_files/item_screen_f2.c), under the names used here. */

#include "common.h"

extern u8 gYesNoPick[];             /* which answer is picked: 0 is Yes */
extern u8 gYesNoSeparator[];        /* the text between the two answers */

void set_active_font_draw_order(s32 z);
void set_font_square_size(s32 size);
void set_active_font_palette_index(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void func_1B5090(u8 *text);
u8 **func_1C1DA0(void);
u8 *get_plain_yes_no_label_unchecked(s32 n);

/* Draws a two-line question with Yes and No, the picked answer in red.
   PAL File 1 only (File 2 has the same function). */
void draw_yes_no_question(void) {
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x96, 0xB8);
    func_1B5090(func_1C1DA0()[0]);
    set_active_font_cursor_xy(0x96, 0xCC);
    func_1B5090(func_1C1DA0()[1]);
    if (gYesNoPick[0] == 0) {
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(gYesNoSeparator);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
    } else {
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        func_1B5090(gYesNoSeparator);
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
    }
}
