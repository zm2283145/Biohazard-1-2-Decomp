/* BOTH GAMES | online > connection > connect_disconnect_step.c */
/* Network connection steps: the disconnect step of the connect protocol.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev16.c. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"

extern NetMsgState InetSys;



extern NetDevice *CurDevice;
extern s8 MyEtherInitMode;
extern s32 MyGateway, MyIPAddr;
extern s32 D_0023BC08[2];
extern NetConnInfo PppStatusv;
extern u8 ConnWork[0x2C];
extern s32 D_0031E814[];
int CpInetTcpClose(int *sock);
s16 CpInetPppFinish(s32 unused);
s16 CpInetNdgFinish(void);
s16 CpInetPppCleanup(void);
s16 CpInetNdgCleanup(void);
void InetDbgPrint(int level, int id, int flags, char *format, ...);
void *memset(void *dst, int c, unsigned int n);
int InetDisconnectAll(s8 *step, s16 *timer);

char D_00234E40[32] = "TCP&PPP DISCONNECTING...\n";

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

int InetDisconnectAll(s8 *step, s16 *timer) {
    s32 ret;

    InetDbgPrint(1, 0x1A, 1, D_00234E40 /* "TCP&PPP DISCONNECTING...\n" */);
    switch (*step) {
    case 0:
        if (CpInetInterfaceGetStatus() == 0) {
            *step = 20;
            *timer = 0;
        } else if (CpInetInterfaceGetStatus() == 3) {
            *step = *step + 1;
            *timer = 0;
            return 0;
        } else {
            *step = 2;
            *timer = 0;
        }
        return 0;
    case 1:
        CpInetTcpClose(D_0031E814);
        memset(ConnWork, 0, sizeof(ConnWork));
        D_0031E814[0] = -1;
        *step = *step + 1;
        *timer = 0;
        return 0;
    case 2:
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        if (CpInetInterfaceGetStatus() == 2) {
            *step = 6;
        } else {
            *step = *step + 1;
        }
        return 0;
    case 3:
        CpInetDnsDispose();
        if (CurDevice->type == 1) {
            switch (MyEtherInitMode) {
            case 0:
                CpInetRouteDel(0, MyGateway);
                CpInetNdgIfDown(0);
                *step = 6;
                break;
            case 1:
                CpInetRouteDel(0, MyGateway);
                CpInetNdgIfDown(0);
                *step = *step + 1;
                break;
            case 2:
                CpInetPppIfDown(0);
                *step = 6;
                break;
            }
        } else {
            CpInetPppIfDown(0);
            *step = 6;
        }
        return 0;
    case 4:
        D_0023BC08[0] = MyIPAddr;
        D_0023BC08[1] = 0;
        if (CpInetDhcpReleaseNb(D_0023BC08, 5) != 0) {
            CpInetDhcpDispose();
            *step = *step + 2;
        } else {
            *step = *step + 1;
            *timer = 300;
        }
        return 0;
    case 5:
        switch (CpInetDhcpTimer()) {
        default:
            if (0 < (*timer)--) {
                break;
            }
            *timer = 0;
            /* fall through */
        case 0:
        case -2:
        case -1:
            CpInetDhcpDispose();
            *step = *step + 1;
            *timer = 0;
            break;
        }
        return 0;
    case 6:
        switch (CurDevice->type) {
        case 2:
        case 3:
            CpInetPppFinish(0);
            *timer = 300;
            *step = *step + 1;
            break;
        case 1:
            switch (MyEtherInitMode) {
            case 2:
                CpInetPppFinish(0);
                *timer = 300;
                *step = *step + 1;
                break;
            case 1:
            case 0:
                CpInetNdgFinish();
                *timer = 30;
                *step = *step + 2;
                break;
            }
            break;
        }
        return 0;
    case 7:
        (*timer)--;
        if (*timer <= -1) {
            *step = *step + 1;
            *timer = 0;
        } else if (*timer % 30 == 0) {
            ret = CpInetPppGetStatus(&PppStatusv);
            if (PppStatusv.phase == 0 || ret < 0) {
                *step = *step + 1;
                *timer = 0;
            }
        }
        return 0;
    case 8:
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        switch (CurDevice->type) {
        case 2:
        case 3:
            CpInetPppCleanup();
            break;
        case 1:
            switch (MyEtherInitMode) {
            case 2:
                CpInetPppCleanup();
                break;
            case 1:
            case 0:
                CpInetNdgCleanup();
                break;
            }
            break;
        }
        *step = *step + 1;
        *timer = 20;
        return 0;
    case 9:
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        CpInetTcpTerminate();
        *step = *step + 1;
        *timer = 20;
        return 0;
    case 10:
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        *step = 20;
        *timer = 0;
        return 0;
    case 20:
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        *step = 0;
        *timer = 0;
        return 1;
    }
    return 0;
}
