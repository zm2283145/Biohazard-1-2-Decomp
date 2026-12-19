/* BOTH GAMES | online > connection > online_library_start.c */
/* Starting the online library.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg06.c. */

#include "capcom/types_4.h"
#include "cngnet.h"

extern CNGLIB cng_net_lib_w;

void CnInetNetworkAveTcpEnvSet(s8 v);

/* CnInetNetworkInitialize_online: in-game network, network initialize online.
   Switches the online network library on and sets its status to 2.
   Both games. */
// src: MH1 0x0022C670
void CnInetNetworkInitialize_online(void) {
    cng_net_lib_w.x02 = 1;
    cng_net_lib_w.on = 1;
    cng_net_lib_w.state = 2;
    cng_net_lib_w.x08 = -1;
    CnInetNetworkAveTcpEnvSet(2);
}
