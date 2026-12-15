/* BOTH GAMES | online > lobby > chat > lb_mix.c */
/* NETWK.BIN: closing the lobby's chat window.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_mix.c. The function keeps MH1's name, where it
 * belongs to the item mixing menu. */
#include "capcom/common_9.h"

extern s8 D_0062E777[];             /* set while the chat window is shown (func_005A7CE0) */

void Lb_shop_tag_init(void);

/* Closes the chat window and clears its lines. */
// src: MH1 0x00535240
void Lb_mix_init_member(void) {
    D_0062E777[0] = 0;
    Lb_shop_tag_init();
}
