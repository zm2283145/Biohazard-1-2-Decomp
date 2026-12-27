// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > cpinet_tcp_and_ppp.c */
/* CpInet: starting the TCP stack for an interface kind, PPP, socket options and the PPP and socket states.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet08.c. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"

extern s32 Inet_interface_status[4];

extern s8 Initialized_flags[16];


s16 Ave_GetOpt(s16 sock, s16 option, s16 len, void *dst);

s16 Ave_SetOpt(s16 sock, s16 option, s16 len, void *src);

void CpInetTcpDelayCloseReset(void);

int common_error(int);

s16 Ave_PppInit(void);
s16 Ave_TcpStat(s16 sock, u16 *state, u16 *sendSpace, u16 *recvLen);



#ifdef VERSION_F1_US
/* CpInetTcpInitialize: network layer, TCP initialize.
   The US and PAL builds' wrapper takes no interface pair, so the device type and driver are not read. */
int CpInetTcpInitialize(int devType, int driver) {
    s16 r = Ave_TcpInitialize();

    Initialized_flags[NET_STARTED_IF] = 1;
    Inet_interface_status[0] = NET_IF_UP;
    return r;
}
#else
/* CpInetTcpInitialize: network layer, TCP initialize.
   Brings the network interface up for the device in use: its type (NET_DEV_*) and driver pick the pair passed to
   Ave_TcpInitialize. Returns the AVE result; a type other than the three would return an unset value (the
   original's own gap; not checked whether any caller can pass one).
   Both games. */
// src: MH1 0x002354C0
int CpInetTcpInitialize(int devType, int driver) {
    int r;

    switch (devType) {
    case NET_DEV_PPP_OTHER:
    case NET_DEV_MODEM:
        switch (driver) {
        case NET_MODEM_CXTMDM_B:
            r = (s16)Ave_TcpInitialize(0, 1);
            break;
        default:
            r = (s16)Ave_TcpInitialize(0, 4);
            break;
        }
        break;
    case NET_DEV_ETHERNET:
        switch (driver) {
        case NET_DRV_AN986:
        case NET_DRV_LANEGG:
            r = (s16)Ave_TcpInitialize(1, 5);
            break;
        default:
            r = (s16)Ave_TcpInitialize(0, 2);
            break;
        }
        break;
    }
    Initialized_flags[NET_STARTED_IF] = 1;
    Inet_interface_status[0] = NET_IF_UP;
    CpInetTcpDelayCloseReset();
    return r;
}
#endif

/* CpInetPppInitialize: network layer, dial-up connection (PPP) initialize.
   Starts the PPP module and sets its initialised flag.
   Both games. */
// src: MH1 0x00235BF0
s16 CpInetPppInitialize(void) {
    s16 r = Ave_PppInit();

    Initialized_flags[NET_STARTED_PPP] = 1;
    return r;
}

/* CpInetTcpGetOption: network layer, TCP get option.
   Reads a TCP socket's two options into buf; returns the first error.
   Both games. */
// src: MH1 0x00235600
int CpInetTcpGetOption(int sock, s32 *buf) {
    int r;

    r = common_error((s16)Ave_GetOpt(sock, 0x2008, 4, buf));
    /* match: the empty branch gives the original's early out (here and below); "if (r < 0)" compiles differently. */
    if (r >= 0) {
    } else {
        return r;
    }
    return common_error((s16)Ave_GetOpt(sock, 0x2001, 4, buf + 1));
}

/* CpInetTcpSetOption: network layer, TCP set option.
   Sets a TCP socket's options from buf; returns the first error.
   Both games. */
// src: MH1 0x00235690
int CpInetTcpSetOption(int sock, s32 *buf) {
    int r;

    r = common_error((s16)Ave_SetOpt(sock, 0x2008, 4, buf));
    if (r >= 0) {
    } else {
        return r;
    }
    return common_error((s16)Ave_SetOpt(sock, 0x2001, 4, buf + 1));
}

/* CpInetTcpGetStatus: network layer, TCP get status.
   Asks the IOP for a socket's state and maps its code (-1, 0..10) to the game's 0..11.
   Both games. */
// src: MH1 0x00235720
int CpInetTcpGetStatus(int sock, s16 *st) {
    int r;

    r = common_error((s16)Ave_TcpStat((s16)sock, (u16 *)st, (u16 *)(st + 2), (u16 *)(st + 3)));
    if (r >= 0) {
    } else {
        return r;
    }
    switch (*st) {
    case 0:
        *st = 0;
        break;
    case 1:
        *st = 1;
        break;
    case 2:
        *st = 2;
        break;
    case 3:
        *st = 3;
        break;
    case 4:
        *st = 4;
        break;
    case 5:
        *st = 5;
        break;
    case 6:
        *st = 6;
        break;
    default:
        *st = 7;
        break;
    case 8:
        *st = 8;
        break;
    case 9:
        *st = 9;
        break;
    case 10:
        *st = 10;
        break;
    case -1:
        *st = 11;
        break;
    }
    return r;
}

/* CpInetPppGetStatus: network layer, dial-up connection (PPP) get status.
   Reads the IOP's PPP status into o and maps its phase (0..9) and detail (0..13) codes to the game's numbering.
   Both games. */
// src: MH1 0x00236160
s32 CpInetPppGetStatus(NetConnInfo *o) {
    AveInfo st;
    int r;

    r = (s16)Ave_PppStatus(&st);
    if (r >= 0) {
    } else {
        return r;
    }
    o->unk4 = st.unk0;
    o->localAddr = st.localAddr;
    switch (st.phase) {
    case 0:
        o->phase = 0;
        break;
    case 1:
        o->phase = 1;
        break;
    case 2:
        o->phase = 2;
        break;
    case 3:
        o->phase = 3;
        break;
    case 4:
        o->phase = 4;
        break;
    case 5:
        o->phase = 5;
        break;
    case 6:
        o->phase = 6;
        break;
    case 7:
        o->phase = 7;
        break;
    default:
        o->phase = 8;
        break;
    case 9:
        o->phase = 9;
        break;
    }
    o->speed = st.speed;
    o->unkE = st.unk10;
    switch (st.error) {
    case 0:
        o->error = 0;
        break;
    case 1:
        o->error = 1;
        break;
    case 2:
        o->error = 2;
        break;
    case 3:
        o->error = 3;
        break;
    case 4:
        o->error = 4;
        break;
    case 5:
        o->error = 5;
        break;
    case 6:
        o->error = 6;
        break;
    case 7:
        o->error = 7;
        break;
    case 8:
        o->error = 8;
        break;
    case 9:
        o->error = 9;
        break;
    case 10:
        o->error = 10;
        break;
    default:
        o->error = 11;
        break;
    case 12:
        o->error = 12;
        break;
    case 13:
        o->error = 13;
        break;
    }
    return r;
}
