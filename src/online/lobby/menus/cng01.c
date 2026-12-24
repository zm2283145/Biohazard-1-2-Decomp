/* BOTH GAMES | online > lobby > menus > cng01.c */
/* NETWK.BIN: the modal box's closing mark.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cng01.c. */
#include "capcom/types_4.h"

extern s8 gModalCloseId[];

/* Asks for the modal box with this id to be closed (-1: none).
   Both games. */
// src: MH1 0x0022E010
void request_modal_close_by_id_or_all_marker(s8 id) {
    gModalCloseId[0] = id;
}
