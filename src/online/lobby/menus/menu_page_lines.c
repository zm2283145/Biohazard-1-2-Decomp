/* BOTH GAMES | online > lobby > menus > menu_page_lines.c */
/* NETWK.BIN: the fixed text lines of the online menu pages. */
#include "common.h"

/* One line's place and look. */
typedef struct {
    s16 x;                          /* -1: centred */
    s16 y;
    s16 size;
    s16 color;
} NetPageRow;

extern NetPageRow *D_005E6700[];    /* per page: the lines' places */
extern char **D_005E67F0[];         /* per page: the lines' text */
extern s32 D_005E6740[];            /* per page: how many lines */
extern u32 D_005E6AA0[];            /* the text colours */
extern s8 D_0035EEEE[];
extern s8 gDefaultLoginId[];

s32 ncm_center_x(u8 *s, s32 width);
void set_font_glyph_sizes(s32 width, s32 height);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void set_second_font_clut(s32);
void set_second_font_color(u32);
void draw_formatted_default_font_text(char *);

#ifdef NON_MATCHING /* right length, 31 of 177 words differ: three registers in the row loads */
/* Draws a page's lines. On page 1 the lines of options the player does not have are greyed.
   Both games. */
void draw_menu_page_lines(u32 page) {
    NetPageRow *row;
    char *text;
    s32 i;
    s16 x;
    s16 y;
    s16 size;
    s16 color;

    switch (page) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        for (i = 0; i < D_005E6740[page]; i++) {
            row = &D_005E6700[page][i];
            x = row->x;
            y = row->y;
            size = row->size;
            color = row->color;
            text = D_005E67F0[page][i];
            if (x == -1) {
                x = ncm_center_x(text, (s16)size);
            }
            set_font_glyph_sizes((s16)size, (s16)size - 2);
            set_active_font_cursor_xy_second_entry((s16)x, (s16)y + 1);
            set_second_font_clut(0);
            if ((s16)color > 4) {
                color = 4;
            }
            set_second_font_color(D_005E6AA0[(s16)color]);
            draw_formatted_default_font_text(text);
        }
        break;
    case 1:
        for (i = 0; i < D_005E6740[page]; i++) {
            row = &D_005E6700[page][i];
            x = row->x;
            y = row->y;
            size = row->size;
            color = row->color;
            if (i == 1) {
                if (D_0035EEEE[0] == 0) {
                    color = 4;
                }
            } else if (i == 2) {
                if (gDefaultLoginId[0] == 0) {
                    color = 4;
                }
            }
            text = D_005E67F0[page][i];
            if (x == -1) {
                x = ncm_center_x(text, (s16)size);
            }
            set_font_glyph_sizes((s16)size, (s16)size - 2);
            set_active_font_cursor_xy_second_entry((s16)x, (s16)y + 1);
            set_second_font_clut(0);
            if ((s16)color > 4) {
                color = 4;
            }
            set_second_font_color(D_005E6AA0[(s16)color]);
            draw_formatted_default_font_text(text);
        }
        break;
    }
}
#endif
