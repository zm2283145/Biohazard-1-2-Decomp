/* BOTH GAMES | online > connection > netdev_dial_type.c */
/* Network devices: takes the dial type from the PPP dial parameter.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev10.c. */
#include "capcom/types_4.h"

extern s8 MyDialType;

extern s16 Ppp_dial_param;

/* Fixes the dial type to the one that worked.
   Both games. */
// src: MH1 0x00238060
int _decide_dialtype(void) {
    MyDialType = Ppp_dial_param;
    return 0;
}
