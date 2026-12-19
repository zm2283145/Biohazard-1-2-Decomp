/* BOTH GAMES | online > connection > connection_setup.c */
/* Network connection set-up: clearing the connection work, handing the lobby's socket to the game session, and
   starting the DNS resolver.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/boot/boot02.c. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"

extern NetMsgState InetSys;
extern u8 InetGame[0x14];
extern u8 InetBuf[0x1000];
extern NetConnInfo PppStatusv;   /* the PPP status read when the session starts */
/* +4: the session's socket (-1: none); the lobby code reaches the same word through a symbol of its own */
extern u8 ConnWork[0x2C];
extern NetDevice *CurDevice;
extern s32 MyDns1;          /* the first DNS server set by hand (0: none) */
extern s32 MyDns2;          /* the second */
extern char MyDomain[0x100];  /* the domain name */
extern s8 MyEtherInitMode;           /* how the Ethernet address is got: 1 DHCP, 2 PPPoE, 0 fixed */
extern s32 D_0023BC08[2];       /* the DNS servers DHCP gave */
#ifdef VERSION_F2
extern u8 D_0032CE82[];         /* InetGame + 2 */
#endif

void *memset(void *, int, int);
int atoi(const char *);
int CpInetTcpGetOption(int, s32 *);
int CpInetTcpSetOption(int, s32 *);
int CpInetPppGetDns();
s32 CpInetDhcpGetDns(char *domain, s32 *dnsServers);
int CpInetDnsInitialize();
s32 InetDnsCacheInitialize(void);
void CpInetHttpResolvCacheInitialize();

/* Clears the network connection state and marks the socket as unset.
   Both games. */
// src: MH1 0x0022FE70
void InetConnectInitialize(void) {
    memset(&InetSys, 0, 16);   /* the first 16 of its 18 bytes */
    memset(InetGame, 0, 20);
    memset(InetBuf, 0, 4096);
    memset(&PppStatusv, 0, sizeof(PppStatusv));
    memset(ConnWork, 0, 44);
    *(s32 *)(ConnWork + 4) = -1;
}

/* Stores the lobby's socket for the online session and sets its TCP options. Option 0x2008 is set to 1 and 0x2001 to
   0, over what it has just read; what the two options do is not known.
   Both games. */
// src: MH1 0x0022FF00
void LobbyToMcsInitSocket(s32 sock) {
    s32 opt[2];

    *(s32 *)(ConnWork + 4) = sock;
    CpInetTcpGetOption(*(s32 *)(ConnWork + 4), opt);
    opt[0] = 1;
    opt[1] = 0;
    CpInetTcpSetOption(*(s32 *)(ConnWork + 4), opt);
}

/* What the game keeps after InetGame's first two bytes (the number of players, our player number): two bytes and
   seven halfwords, all cleared here, then the line speed in hundreds of bps. */
#ifdef VERSION_F2
#define GAME_COUNTS D_0032CE82
#else
#define GAME_COUNTS (InetGame + 2)
#endif

/* Starts the online session after the lobby: stores the number of players and our player number, the line speed
   (from PPP for modem devices, else 99900 bps) in hundreds, and clears the session's counts. File 1 also calls atoi
   on name from its sixth character and does not use the result.
   Both games. */
// src: MH1 0x0022FF50
void LobbyToMcsInit(s8 num, s8 me, char *name) {
    PppStatusv.speed = 99900;
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        CpInetPppGetStatus(&PppStatusv);
        break;
    default:
        break;
    }
    InetGame[0] = num;
    InetGame[1] = me;
    GAME_COUNTS[0] = 0;
    GAME_COUNTS[1] = 0;
    *(s16 *)(GAME_COUNTS + 2) = 0;
    *(s16 *)(GAME_COUNTS + 4) = 0;
    *(s16 *)(GAME_COUNTS + 6) = 0;
    *(s16 *)(GAME_COUNTS + 8) = 0;
    *(s16 *)(GAME_COUNTS + 10) = 0;
    *(s16 *)(GAME_COUNTS + 12) = 0;
    *(s16 *)(GAME_COUNTS + 14) = 0;
    *(s16 *)(GAME_COUNTS + 16) = PppStatusv.speed / 100;
#ifndef VERSION_F2
    atoi(name + 5);
#endif
}

/* Empties both host-name caches and starts the DNS resolver with the servers set by hand, or else the ones PPP or
   DHCP gave.
   Both games. */
// src: MH1 0x00237DC0
void InetDnsSetAll(void) {
    s32 out[6];
    s32 gotFirst;
    s32 gotSecond;
    s32 first;
    s32 second;

    gotFirst = 0;
    gotSecond = 0;
    if (CurDevice != 0) {
        if (MyDns1 == 0 || MyDns2 == 0) {
            switch (CurDevice->type) {
            case NET_DEV_MODEM:
                CpInetPppGetDns(out);
                gotFirst = out[2];
                gotSecond = out[3];
                break;
            case NET_DEV_ETHERNET:
                switch (MyEtherInitMode) {
                case 2:
                    CpInetPppGetDns(out);
                    gotFirst = out[2];
                    gotSecond = out[3];
                    break;
                case 0:
                    break;
                case 1:
                    CpInetDhcpGetDns(MyDomain, D_0023BC08);
                    gotFirst = D_0023BC08[0];
                    gotSecond = D_0023BC08[1];
                    break;
                }
                break;
            }
        }
        first = MyDns1 != 0 ? MyDns1 : gotFirst;
        second = MyDns2 != 0 ? MyDns2 : gotSecond;
        CpInetDnsInitialize(MyDomain, first, second);
        InetDnsCacheInitialize();
        CpInetHttpResolvCacheInitialize();
    }
}

/* Returns 1. A leftover with the same 8-byte body in Monster Hunter: its two callers wait here for 2, 3 or 4,
   but the online library always starts past that step (CnInetNetworkInitialize_online jumps to step 2 and
   CngSessionStart_online to state 3), so neither wait is ever reached.
   Both games. */
// src: MH1 0x00230060 (same size)
s32 InetConnectStart(void) {
    return 1;
}
