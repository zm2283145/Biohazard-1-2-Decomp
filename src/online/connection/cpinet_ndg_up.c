/* BOTH GAMES | online > connection > cpinet_ndg_up.c */
/* CpInet: marks the Ethernet (NDG) interface as up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet05.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"

extern s32 Inet_interface_status[4];

extern s32 Inet_interface_problem_status[4];

extern s8 Initialized_flags[16];

/* CpInetNdgIfUp: network layer, Ethernet (NDG) if up.
   Marks the Ethernet (NDG) interface as up, with no problem. Returns 0.
   Both games. */
// src: MH1 0x002364B0 (CpInetNdgIfUp: same body and the same place, between CpInetNdgPolling and CpInetNdgIfDown)
int CpInetNdgIfUp(void) {
    Inet_interface_problem_status[0] = 0;
    Inet_interface_status[0] = NET_IF_CONNECTED;
    Initialized_flags[NET_STARTED_CONNECTED] = 1;
    return 0;
}
