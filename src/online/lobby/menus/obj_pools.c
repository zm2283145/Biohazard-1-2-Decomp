/* BOTH GAMES | online > lobby > menus > obj_pools.c */
/* NETWK.BIN: a frame of the network front end.
 *
 * The code is the same as Monster Hunter 2's Obj_FreeAll (mh2-decomp, CC0): src/sub_main/obj_pools.c, which frees
 * object pools; here the function frees nothing and runs the keyboard and the lobby, so it is named for that. */
#include "common.h"

void kbdExecServer_flag_clear(void);
void kbdExecServer(void);
s32 Lobby_RunFrame(void);

/* The front end task's frame once it is set up: clears D_0064AFCB, reads the USB keyboard and runs the lobby.
   Both games. */
// src: MH2 0x00363D50 (Obj_FreeAll)
void Obj_FreeAll(void) {
    kbdExecServer_flag_clear();
    kbdExecServer();
    Lobby_RunFrame();
}
