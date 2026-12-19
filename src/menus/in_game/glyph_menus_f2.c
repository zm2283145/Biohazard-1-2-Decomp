/* FILE 2 ONLY | menus > in game > glyph_menus_f2.c */
/* The glyph tables of two small menus: update_three_digit_menu_glyphs and update_code_menu_glyphs each write, for every
   entry, a mark that shows the one under the cursor and the glyph of its digit. */

#include "common.h"
#include "thing.h"

extern u8 *D_00755928[];
extern u8 D_24A3D4[2];

/* The code menu's work: which digit is selected, and the digits. */
typedef struct {
    u8 unk0[0x12];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14 */
} CodeMenu;

extern u8 *D_0070E2A4[];
extern u8 D_24A618[2];
extern u8 D_24A61C[2];

/* Writes the mark (selected or not) and the glyph of the digit into each of the three entries of the menu's table.
   File 2 only. */
void update_three_digit_menu_glyphs(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;

    tbl = D_00755928[0];
    for (i = 0; i < 3; i++) {
        mark = 0x37;
        if (i == t->timer3) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        base = (u16)(D_24A3D4[0] << 8) | D_24A3D4[1];
        g = base + ((u8 *)t + i * 2)[0x14];
        e[0xA] = g >> 8;
        e[0xB] = g;
    }
}

/* Writes the mark (selected or not) and the glyph of the digit into each of the four entries of the code menu's
   table.
   File 2 only. */
void update_code_menu_glyphs(CodeMenu *m) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    for (i = 0; i < 4; i++) {
        mark = 0x37;
        if (i == m->cursor) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = m->digit[i];
        if (v < 10) {
            base = (u16)(D_24A618[0] << 8) | D_24A618[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A61C[0] << 8) | D_24A61C[1];
            g = base + (u8)(v - 10);
        }
        /* match: the casts mask the 16-bit sum again for each store, as the original does. */
        e[0xA] = (u16)g >> 8;
        e[0xB] = (u16)g;
    }
}
