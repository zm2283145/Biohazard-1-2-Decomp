/* BOTH GAMES | online > lobby > menus > obj_pools.c */
/* NETWK.BIN: a frame of the network front end.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/obj_pools.c. The names are
 * MH2's, where they belong to its object pools. */
#include "common.h"

void kbdExecServer_flag_clear(void);
void kbdExecServer(void);
s32 Lobby_RunFrame(void);

/* The front end task's frame once it is set up: clears D_0064AFCB, reads the USB keyboard and runs the lobby. */
// src: MH2 0x00363D50
void Obj_FreeAll(void) {
    kbdExecServer_flag_clear();
    kbdExecServer();
    Lobby_RunFrame();
}
