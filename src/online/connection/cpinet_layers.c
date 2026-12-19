/* BOTH GAMES | online > connection > cpinet_layers.c */
/* CpInet: PPP, NDG and DHCP calls, each noting which layer is up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet06.c. */
#include "capcom/types_4.h"
#include "capcom/net_state.h"

extern s32 Inet_interface_status[4];

extern s8 Initialized_flags[16];

extern s8 tcp_delay_close_num[16];

s16 Ave_PppFinish(void);

s16 Ave_PppDisp(void);

s16 Ave_NdgInit(void);

int Ave_NdgPolling();

s16 Ave_NdgFinish(void);

s16 Ave_NdgDisp(void);

s16 Ave_DhcpInit(void);

s32 Ave_DhcpRequestNb(s32 a, s32 b);

/* match: declared returning int here, not s16 (its definition): the original sign-extends the
   result again before returning it. */
int Ave_DhcpGetGateway(s32 *out);

/* CpInetPppFinish: network layer, dial-up connection (PPP) finish.
   Finishes the PPP connection and marks the interface as stopping.
   Both games. */
// src: MH1 0x00236370
s16 CpInetPppFinish(void) {
    s16 r = Ave_PppFinish();

    Inet_interface_status[0] = NET_IF_STOPPING;
    return r;
}

/* CpInetPppCleanup: network layer, dial-up connection (PPP) cleanup.
   Releases the PPP module and clears its started flag.
   Both games. */
// src: MH1 0x002363A0
s16 CpInetPppCleanup(void) {
    s16 r = Ave_PppDisp();

    Initialized_flags[NET_STARTED_PPP] = 0;
    return r;
}

/* CpInetNdgInitialize: network layer, Ethernet (NDG) initialize.
   Starts the Ethernet (NDG) layer and sets its started flag.
   Both games. */
// src: MH1 0x002363D0
s16 CpInetNdgInitialize(void) {
    s16 r = Ave_NdgInit();

    Initialized_flags[NET_STARTED_ETH] = 1;
    return r;
}

/* CpInetNdgPolling: network layer, Ethernet (NDG) polling.
   Asks the Ethernet (NDG) layer whether the link is up.
   Both games. */
// src: MH1 0x00236480
s16 CpInetNdgPolling(void) {
    return Ave_NdgPolling();
}

/* CpInetNdgFinish: network layer, Ethernet (NDG) finish.
   Stops the Ethernet (NDG) link and marks the interface as stopping.
   Both games. */
// src: MH1 0x00236560
s16 CpInetNdgFinish(void) {
    s16 r = Ave_NdgFinish();

    Inet_interface_status[0] = NET_IF_STOPPING;
    return r;
}

/* CpInetNdgCleanup: network layer, Ethernet (NDG) cleanup.
   Releases the Ethernet (NDG) layer and clears its started flag.
   Both games. */
// src: MH1 0x00236590
s16 CpInetNdgCleanup(void) {
    s16 r = Ave_NdgDisp();

    Initialized_flags[NET_STARTED_ETH] = 0;
    return r;
}

/* CpInetDhcpInitialize: network layer, automatic network address (DHCP) initialize.
   Starts the DHCP module and sets its started flag.
   Both games. */
// src: MH1 0x00236650
s16 CpInetDhcpInitialize(void) {
    s16 r = Ave_DhcpInit();

    Initialized_flags[NET_STARTED_DHCP] = 1;
    return r;
}

/* Starts a DHCP request without waiting for the answer; the two values go straight to the AVE call.
   Nothing in either game calls it.
   Both games. */
// src: MH1 0x002366B0
s16 CpInetDhcpRequestNb(s32 a, s32 b) {
    return Ave_DhcpRequestNb(a, b);
}

/* CpInetDhcpGetGateway: network layer, automatic network address (DHCP) get gateway.
   Reads the gateway (router) address that DHCP assigned into *out. Returns the AVE result code,
   negative on failure (*out is then left alone). Nothing in either game calls it.
   Both games. */
// src: MH1 0x00236770
s16 CpInetDhcpGetGateway(s32 *out) {
    return Ave_DhcpGetGateway(out);
}

/* CpInetTcpDelayCloseReset: network layer, TCP delay close reset.
   Resets the count of TCP sockets closing with a delay.
   Both games. */
// src: MH1 0x002368B0
void CpInetTcpDelayCloseReset(void) {
    tcp_delay_close_num[0] = 0;
}
