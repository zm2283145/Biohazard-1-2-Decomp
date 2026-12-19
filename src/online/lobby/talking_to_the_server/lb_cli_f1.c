/* FILE 1 ONLY | online > lobby > talking to the server > lb_cli_f1.c */
/* NETWK.BIN: File 1's own callback that keeps the status of a room the server has told about.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
 * LICENSES/borrowed-mh1.txt): src/lobby/f/lb_cli.c. */
#include "capcom/g_alias.h"
#include "capcom/lbsys_g.h"
#include "capcom/lobby_b.h"

extern char PlazaInfo[];

/* Stores the status byte of the room the server has just told about in that room's PlazaInfo entry.
   File 1 only. */
// src: MH1-SYM 0x005C1530
void CallBack_Event_RoomStatus(void) {
    u16 sp1E;

    cnetGet_Room_LastRecvNumber(&sp1E);
    cnLBS_Read_PlazaName(sp1E, (u8 *)&PlazaInfo + ((sp1E - 1) * 0x15C) + 0xE);
}
