/* BOTH GAMES | online > lobby > friends and mail > lb_bz05.c */
/* NETWK.BIN: the friend list as loaded from the save data.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/b/lb_bz05.c, Capcom's file name there.
   MH1's name CNFile stands for the address name until its users in other parts take the name. */
#include "capcom/lobby_f.h"
#include "netwk_ver.h"


extern char CNFile[];           /* the friend list in the save data (50 friends) */
extern char Friend_data[];
extern char tmp_friend_data[];

/* Copies the friend list from the save data into the lobby's list and into a second copy to edit.
   Both games. */
// src: MH1 0x005B25B0
void cpn_GetCNData(void) {
    memcpy(Friend_data, CNFile, NET_FRIENDS_SIZE);
    memcpy(tmp_friend_data, CNFile, NET_FRIENDS_SIZE);
}
