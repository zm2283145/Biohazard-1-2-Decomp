/* BOTH GAMES | online > lobby > web pages > drawing > text_colours.c */
/* NETWK.BIN: the colours of the page's text, kept as palettes of the font.
   A page's text colours live in palette slots of the font. Browser_InitTextColors sets up the first;
   Browser_ColorSlot finds or makes the slot for any other colour. */
#include "capcom/types_4.h"
#include "netwk_browser.h"

void func_001B5EF0(s32, s32, u32, u32, u32);
typedef long long s64;

/* Sets up the page's text colour table, starting with white.
   Both games. */
void Browser_InitTextColors(void) {
    D_0023C08C->colors[0].used = 1;
    D_0023C08C->colors[0].color = -1;
    D_0023C08C->colors[0].flag = 0;
    func_001B5EF0(0xD, 0, 0xFF000000, -1, -1);
    D_0023C08C->colors[1].used = 1;
    D_0023C08C->colors[1].color = 0xFF000001;
    D_0023C08C->colors[1].flag = 0;
    func_001B5EF0(0xE, 0, 0xFF000000, 0xFF000001, 0xFF000001);
}

#ifdef NON_MATCHING   /* 4 instructions: the loop test and the body use the two copies of i in swapped registers */
/* The browser's text colour as a palette slot: finds the one already made for color (0 means 1) and flag, else makes
   one in a free slot (2 to 15); 1 if none is free.
   Both games. */
u8 Browser_ColorSlot(s32 color, s32 flag) {
    u8 k;
    u8 i;
    s32 c;

    if (color == 0) {
        color = 1;
    }
    c = color | 0xFF000000;
    for (k = 0; k < 16; k++) {
        if (D_0023C08C->colors[k].color == c && D_0023C08C->colors[k].flag == (u8)flag) {
            return k;
        }
    }
    for (i = 2; (s64)i < 16; i++) {
        if (D_0023C08C->colors[i].used == 0) {
            D_0023C08C->colors[i].used = 1;
            D_0023C08C->colors[i].color = c;
            D_0023C08C->colors[i].flag = flag;
            if (flag != 0) {
                func_001B5EF0(i + 0xD, 0, c, c, c);
            } else {
                func_001B5EF0(i + 0xD, 0, 0xFF000000, c, c);
            }
            return i;
        }
    }
    return 1;
}
#endif
