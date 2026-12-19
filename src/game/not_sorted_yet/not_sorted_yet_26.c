// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_26.c */
/* GAME.BIN: the screen position adjustment. Monster Hunter 2's display code compiles to the same bytes.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/display_util.c. */

#define Display_SetOffset flAdjustScreen
#include "capcom/common_9.h"

extern s32 gSysDispAdjX;
extern s32 gSysDispAdjY;

/* Moves the picture by (x, y).
   Both games. */
// src: MH2 0x00186D10
// src: MH1 0x00179DB0
void Display_SetOffset(s32 x, s32 y) {
    gSysDispAdjX = x;
    gSysDispAdjY = y;
}
