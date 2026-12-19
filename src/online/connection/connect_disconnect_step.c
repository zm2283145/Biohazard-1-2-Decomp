/* BOTH GAMES | online > connection > connect_disconnect_step.c */
/* Network connection steps: the disconnect step of the connect protocol.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev16.c. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"

extern NetMsgState InetSys;

int InetDisconnectAll();

/* Disconnects, a step a call; returns NET_STEP_STOPPED and goes back to the first protocol step when done, 0 before.
   Both games. */
// src: MH1 0x002399A0
int prot_02(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err) {
    InetSys.progress[1] = (InetSys.progress[1] < InetSys.progress[0]) ? InetSys.progress[1] + 1 : InetSys.progress[0];
    switch (*step) {
    case 0:
        *step = *step + 1;
        *discStep = 0;
        *timer = 0;
        return 0;
    case 1:
        if (InetDisconnectAll(discStep, timer) != 0) {
            *handler = 0;
            *step = 0;
            *discStep = 0;
            *timer = 0;
            *cancelHold = 0;
            *retries = 0;
            *retries2 = 0;
            return NET_STEP_STOPPED;
        }
        return 0;
    default:
        return 0;
    }
}
