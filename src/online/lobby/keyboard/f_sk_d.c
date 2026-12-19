// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | online > lobby > keyboard > f_sk_d.c */
/* The on-screen keyboard's second key box: it marks the key that stands for the palette shown.
   The keyboard's drawing itself, func_00554E60, is not yet in C (docs/unfinished).
   Name: Capcom's, from Monster Hunter's symbol list. */
#define lpSKey D_0023C050
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"

extern u8 palette_set_tbl[];           /* each palette's key: its column, then its row */


/* disp_keybase2: draw key base 2.
   Draws a box round the key that stands for the palette shown, unless the key cursor is on that key already.
   Both games. */
void disp_keybase2(s16 y, s32 color, f32 x) {
    SkQuad q;
    SoftKeyboard *kbd;
    u8 col = palette_set_tbl[lpSKey->mode * 2];
    u8 row = palette_set_tbl[lpSKey->mode * 2 + 1];
    KbdKeyPos *key;
    s8 idx;
    s32 colBase;

    if (lpSKey->skbActive == 1 && lpSKey->offGrid == 0 && col == lpSKey->col && row == lpSKey->row) {
        return;
    }
    kbd = lpSKey;
    /* match: the column base in its own local keeps the original's register use */
    colBase = col * 4;
    idx = *(s8 *)((u8 *)kbd->layout->grid + (colBase + row));
    key = kbd->layout->cursors + idx;
    q.color = color;
    q.x0 = (s32)(x + key->x * kbd->keyScale);
    q.x1 = (s32)(x + kbd->keyScale * (key->x + key_size_tbl[key->kind].width));
    q.y0 = y + key->y;
    q.y1 = y + key->y + key_size_tbl[key->kind].height;
    emit_scaled_browser_solid_rectangle_packet_with_caller_depth(&q, -0x1C);
}
