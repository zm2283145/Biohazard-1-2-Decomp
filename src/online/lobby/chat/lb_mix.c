/* BOTH GAMES | online > lobby > chat > lb_mix.c */
/* NETWK.BIN: closing the lobby's chat window.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_mix.c. The function keeps MH1's name, where it
 * belongs to the item mixing menu. */
#include "capcom/common_9.h"

extern s8 gChatFocus[];             /* set while the chat window is shown (run_chat_line) */

void clear_chat_log(void);

/* Lb_mix_init_member: lobby code from Monster Hunter, mix set up member.
   Closes the chat window and clears its lines.
   Both games. */
// src: MH1 0x00535240
void Lb_mix_init_member(void) {
    gChatFocus[0] = 0;
    clear_chat_log();
}
