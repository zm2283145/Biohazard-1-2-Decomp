/* BOTH GAMES | online > connection > online_library_start_stop.c */
/* Online library start and stop, and the message buffer's set-up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg01.c. */

#include "capcom/types_4.h"
#include "cngnet.h"

extern CNGLIB cng_net_lib_w;

void CnInetNetworkAveTcpEnvSet(s8 v);

int CnInetNetworkAveTcpPoll();

void CngNet_MSG_Clear(CNGMSG *m);

/* CnInetNetworkCleanup_online: in-game network, network cleanup online.
   Switches the online network library off and sets its status to 5.
   Both games. */
// src: MH1 0x0022C6A0
void CnInetNetworkCleanup_online(void) {
    if (cng_net_lib_w.on != 0) {
        cng_net_lib_w.on = 0;
        cng_net_lib_w.state = 5;
        CnInetNetworkAveTcpEnvSet(5);
    }
}

/* CnInetNetworkStatusCheck: in-game network, network status check.
   Polls the network library's status; returns -1 when it is off.
   Both games. */
// src: MH1 0x0022C6E0
int CnInetNetworkStatusCheck(void) {
    if (cng_net_lib_w.on == 0) {
        return -1;
    }
    cng_net_lib_w.state = CnInetNetworkAveTcpPoll();
    return cng_net_lib_w.state;
}

/* CngNet_MSG_Init: in-game network library, message set up.
   Sets up a message over a buffer of the given size and empties it.
   Both games. */
// src: MH1 0x0022C730
void CngNet_MSG_Init(CNGMSG *m, u8 *buf, int cap) {
    m->base = buf;
    m->cap = cap;
    CngNet_MSG_Clear(m);
}

/* CngNet_MSG_Clear: in-game network library, message clear.
   Empties a message: both the read and write positions go to zero.
   Both games. */
// src: MH1 0x0022C740
void CngNet_MSG_Clear(CNGMSG *m) {
    m->wr = 0;
    m->rd = 0;
    m->x00 = 0;
}

/* CngNet_MSG_GetReadSize: in-game network library, message get read size.
   Returns how many unread bytes a message holds.
   Both games. */
// src: MH1 0x0022C750
int CngNet_MSG_GetReadSize(CNGMSG *m) {
    return m->wr - m->rd;
}
