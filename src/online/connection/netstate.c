/* BOTH GAMES | online > connection > netstate.c */
/* Network connection state. */
#include "common.h"
#include "capcom/net_state.h"

extern s32 Inet_interface_status[];    /* NET_IF_* */

/* Tells whether the network interface is connected (NET_IF_CONNECTED). */
// src: MH1 0x00235330
s32 CpInetTcpConnected(void) {
    return Inet_interface_status[0] == NET_IF_CONNECTED;
}
