/* BOTH GAMES | online > lobby > web pages > drawing > text_colours.c */
/* NETWK.BIN: the colours of the page's text, kept as palettes of the font.
   A page's text colours live in palette slots of the font. Browser_InitTextColors sets up the first;
   Browser_ColorSlot finds or makes the slot for any other colour. */
#include "capcom/types_4.h"
#include "netwk_browser.h"

void Font_SetSlotColours(s32, s32, u32, u32, u32);

/* Sets up the page's text colour table, starting with white.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_InitTextColors(void) {
    gBrowserWork->colors[0].used = 1;
    gBrowserWork->colors[0].color = -1;
    gBrowserWork->colors[0].flag = 0;
    Font_SetSlotColours(0xD, 0, 0xFF000000, -1, -1);
    gBrowserWork->colors[1].used = 1;
    gBrowserWork->colors[1].color = 0xFF000001;
    gBrowserWork->colors[1].flag = 0;
    Font_SetSlotColours(0xE, 0, 0xFF000000, 0xFF000001, 0xFF000001);
}

/* The browser's text colour as a palette slot: finds the one already made for color (0 means 1) and flag, else makes
   one in a free slot (2 to 15); 1 if none is free.
   File 1 JP/US + File 2 only.
   Both games. */
u8 Browser_ColorSlot(s32 color, s32 flag) {
    u8 k;
    u8 i;
    s32 c;
    s32 slot;

    if (color == 0) {
        color = 1;
    }
    c = color | 0xFF000000;
    for (k = 0; k < 16; k++) {
        if (gBrowserWork->colors[k].color == c && gBrowserWork->colors[k].flag == (u8)flag) {
            return k;
        }
    }
    /* match: the slot number is read into an int in the loop test; the palette number below is made from that. */
    for (i = 2; (slot = i) < 16; i++) {
        if (gBrowserWork->colors[i].used == 0) {
            gBrowserWork->colors[i].used = 1;
            gBrowserWork->colors[i].color = c;
            gBrowserWork->colors[i].flag = flag;
            if (flag != 0) {
                Font_SetSlotColours(slot + 0xD, 0, c, c, c);
            } else {
                Font_SetSlotColours(slot + 0xD, 0, 0xFF000000, c, c);
            }
            return i;
        }
    }
    return 1;
}
