/* US AND PAL FILE 2 | engine > memory cards > save_yes_no_no_shadow.c */
/* The save screens' yes/no choice in text without a shadow. */
#include "common.h"
#include "options.h"
#include "src/engine/memory_cards/save_work.h"

extern char D_00243830[];
extern char D_00243838[];
void set_active_font_packed_rgba(u32 rgba);
void draw_text_no_shadow(char *text);

/* The save screen's yes/no choice drawn without the text's shadow, for mode 4. */
void draw_save_yes_no_choice_no_shadow(char **text, SaveScreenWork *w) {
    if (gOptions.unk3 == 2) {
        draw_text_no_shadow(D_00243830);
    } else {
        draw_text_no_shadow(D_00243838);
    }
    if (w->cursor == 0) {
        set_active_font_packed_rgba(0x80000080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_no_shadow(text[4]);
    set_active_font_packed_rgba(0x80808080);
    draw_text_no_shadow(text[6]);
    if (w->cursor == 1) {
        set_active_font_packed_rgba(0x80000080);
    } else {
        set_active_font_packed_rgba(0x80808080);
    }
    draw_text_no_shadow(text[5]);
}
