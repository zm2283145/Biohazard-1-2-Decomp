/* BOTH GAMES | online > connection > net_connection.c */
/* The network connection state machine's device check and message handlers.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_connection.c. */

#include "capcom/common_9.h"
#include "capcom/yn.h"                /* NetDevice */
#include "capcom/net_tcp.h"
#include "capcom/arena.h"
#include "capcom/net_connection.h"
/* BOTH GAMES | include > net_connection_decls.h */


extern NetDevice *CurDevice;
extern NetMsgState InetSys;
extern struct NetAuthCfg Ppp_dial_param;
extern NetDialArg Ppp_start_param;
extern NetModemCfg Ppp_serial_param;
extern NetDialCfg Ppp_open_param;
extern s16 Ppp_connection_param[8];
extern NetConnInfo PppStatusv;
extern s8 MyEtherInitMode;
extern u8 NdgNegoMode, PppRecognize;
extern u8 MyDialType;
extern s32 MyIPAddr, MyNetmask, MyGateway;
extern s32 D_0023BC08[2];
extern s32 D_0023BC10; /* prot_01: the Ethernet interface's status word, which must not be 0 */
extern char MyDialOutline[], MyDialNumber[], MyUserName[], MyPassword[];
extern const char D_00234E08[]; /* "": the dial prefix when MyDialOutline is empty */
int CpInetTcpInitialize(int devType, int driver);
int CpInetPppStart(NetDialArg *arg);
s32 CpInetPppGetStatus(NetConnInfo *o);
int _reset_dialtype(void);
int _reset_recognize(void);
int _decide_dialtype(void);
int InetDisconnectAll(s8 *step, s16 *timer);
/* match: prot_00 and prot_01 were built against these declarations, which differ from the functions' own: they test
   the s16 results without sign-extending them, and pass 0 to CpInetPppIfUp and CpInetNdgIfUp. */
int CpInetPppInitialize(void);
s32 CpInetPppIfUp(s32 unused);
int CpInetNdgInitialize(void);
int CpInetNdgPolling(void);
int CpInetNdgIfUp(s32 unused);
int CpInetDhcpInitialize(void);
int CpInetDhcpRequestNb(s32 a, s32 b);
int CpInetDhcpGetGateway(s32 *out);
void *strncpy(void *dst, const void *src, u32 n);
typedef struct HostEntry {
s8 name[256];
s32 addr;
} HostEntry;
extern HostEntry gNetHostCache[8];

s32 InetDnsCacheInitialize(void);
s32 InetDnsGetIPAddress(s8 *state, s16 *timer, u32 *addr, char *name);
void InetDnsSetAll(void);
s32 CpInetDnsReleaseTicket(s16 id);
u32 parse_ipv4_string(char *s);
int CpInetInterfaceGetStatus(void);
extern s16 gNetDnsReq;
extern s32 gNetHostCacheNext;
#include "collection_f2.h"


typedef s32 (*NetMsgFn)(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2,
                        s8 *err);

int strncmp(const char *a, const char *b, u32 n);
extern NetMsgFn gNetMsgHandlers[];

char lit_365_0036CF10[33] = "%03x NETR:%02d %02d %02d  ERR:%d";

/* Empties the cache of the last eight host names InetDnsGetIPAddress looked up. Returns 0.
   Both games. */
// src: MH2 0x0030B0C0
// src: MH1 0x00237B70
s32 InetDnsCacheInitialize(void) {
    memset(gNetHostCache, 0, 2080U);
    gNetHostCacheNext = 0;
    return 0;
}

/* Resolves name to an address, a step a call: a dotted address or one of the last eight looked up at once, else a
   DNS query. *state and *timer are the caller's; 1 with *addr set, 0 while waiting, -1 on failure.
   Both games. */
// src: MH1 0x00237BA0
s32 InetDnsGetIPAddress(s8 *state, s16 *timer, u32 *addr, char *name) {
    s32 ip;
    s32 i;
    HostEntry *e;
    s32 r;

    switch (*state) {
    case 0:
        *addr = parse_ipv4_string(name);
        if (*addr != 0) {
            *state = 0;
            *timer = 0;
            return 1;
        }
        for (i = 0; i < 8; i++) {
            e = &gNetHostCache[i];
            if (strncmp((char *)e->name, name, 0x100) == 0) {
                *state = 0;
                *timer = 0;
                *addr = e->addr;
                return 1;
            }
        }
        gNetDnsReq = CpInetDnsGetTicket(name);
        if (gNetDnsReq == -1) {
            return -1;
        }
        (*state)++;
        *timer = 0;
        break;
    case 1:
        r = CpInetDnsLookUp(gNetDnsReq, &ip);
        switch (r) {
        case -3:
            return 0;
        default:
        case -2:
        case -1:
            CpInetDnsReleaseTicket(gNetDnsReq);
            *state = 0;
            *timer = 0;
            return -1;
        case 1:
            CpInetDnsReleaseTicket(gNetDnsReq);
            *state = 0;
            *timer = 0;
            *addr = ip;
            e = &gNetHostCache[gNetHostCacheNext];
            strncpy((char *)e->name, name, 0x100);
            e->addr = ip;
            gNetHostCacheNext++;
            gNetHostCacheNext = gNetHostCacheNext % 8;
            return 1;
        }
    }
    return 0;
}

/*
 * For an Ethernet device, checks for a device change; if there is one, the interface is down
 * and AVE accepts the new device, its id is stored in the device's status. Returns 0 if all is
 * well (always 0 for other device types), -1 when the record can't be read or the device isn't
 * accepted (status becomes -1) or the check fails.
 * Both games.
 */
// src: MH2 0x0030B530
// src: MH1 0x00237F40
s32 _device_check(void) {
    s32 change[1];
    s32 deviceId[1];
    s32 res;

    if (CurDevice->type != NET_DEV_ETHERNET) {
        return 0;
    }
    res = CpInetDevChanged((s32 *)change);
    switch (res) {
    case 0:
        return 0;
    case 1:
        if ((CpInetDevGetStatus(0, (s32 *)deviceId) > 0) && (CpInetInterfaceGetStatus() == 0) &&
        (CpInetDevSelect(deviceId[0]) == 0)) {
            CurDevice->status = deviceId[0];
            return 0;
        }
        CurDevice->status = -1;
    default:
        return -1;
    }
}

/*
 * Logs (InetDbgPrint, compiled out) and runs the connection handler for *handler
 * (NET_HANDLER_*: prot_00 to prot_02), passing it the connection's step, disconnect step, timer, cancel count, two
 * retry counts and error code. Returns the handler's value (0 busy, NET_STEP_*).
 * Both games.
 */
// src: MH2 0x0030B720
// src: MH1 0x00238110
s32 InetConnectAllCore(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2,
                    s8 *err) {
    InetDbgPrint(1, 27, 1, lit_365_0036CF10, *timer, *handler, *step, *discStep, *err);
    return gNetMsgHandlers[*handler](handler, step, discStep, timer, cancelHold, retries, retries2, err);
}

#define NET_RESET(e)                                                                                                   \
    *err = (e);                                                                                                        \
    *handler = NET_HANDLER_DISCONNECT;                                                                                 \
    *step = 0;                                                                                                         \
    *discStep = 0;                                                                                                     \
    *timer = 0;                                                                                                        \
    *cancelHold = 0;                                                                                                   \
    *retries = 0;                                                                                                      \
    *retries2 = 0

/* One frame of the dial-up (PPP) connection, a modem or PPPoE on an Ethernet adaptor; a static or DHCP Ethernet
   connection is handed to prot_01. Sets up the dial settings, brings TCP and PPP up, dials and follows the PPP phase,
   raising the progress bar. PPP errors 1, 2, 5 and 12 redial (after the retries, the other dial type or the next line
   mode); any other failure, or *cancelHold past NET_CANCEL_AT, puts the error in *err and hands over to prot_02.
   Returns 0 while busy, else NET_STEP_CONNECTED, NET_STEP_STOPPED (no device) or NET_STEP_REDIAL.
   Both games. */
// src: MH2 Net_ConnectPppStep (mh2-decomp net_connection.c, CC0): the same steps
s32 prot_00(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err) {
    char *chat[2];
    s32 opt;

    if (_device_check() < 0) {
        NET_RESET(NET_ERR_NO_DEVICE);
        return 0;
    }
    InetSys.progress[1] = (InetSys.progress[1] < InetSys.progress[0]) ? InetSys.progress[1] + 1 : InetSys.progress[0];
    switch (*step) {
    case 0:
        if (CurDevice == NULL) {
            *err = NET_ERR_NO_DEVICE;
            return NET_STEP_STOPPED;
        }
        InetSys.unkE = 10;
        InetSys.progress[0] = 0;
        InetSys.progress[1] = 0;
        *discStep = 0;
        *timer = 0;
        *cancelHold = 0;
        *retries = 3;
        *retries2 = 2;
        if (CurDevice->type == NET_DEV_ETHERNET) {
            switch (MyEtherInitMode) {
            case NET_LAN_PPPOE:
                *step = 10;
                break;
            case NET_LAN_DHCP:
            case NET_LAN_STATIC:
                *handler = NET_HANDLER_LAN;
                break;
            }
        } else {
            *step = 10;
        }
        return 0;
    case 10:
        CpInetPppGetATScript(CurDevice->type, CurDevice->driver, 0, 2, chat);
        *step = 1;
        Ppp_start_param.cfg = &Ppp_open_param;
        Ppp_open_param.modem = &Ppp_serial_param;
        Ppp_open_param.auth = &Ppp_dial_param;
        Ppp_open_param.lineMode = Ppp_connection_param;
        Ppp_open_param.confText = MyDialNumber;
        Ppp_open_param.authName = MyUserName;
        Ppp_open_param.authKey = MyPassword;
        Ppp_serial_param.opt[0] = 4;
        Ppp_start_param.unk4 = 0;
        Ppp_serial_param.opt[1] = 0;
        Ppp_serial_param.opt[2] = 0;
        Ppp_serial_param.opt[3] = 1;
        Ppp_serial_param.opt[4] = 1;
        Ppp_start_param.isPppoe = MyEtherInitMode == NET_LAN_PPPOE;
        Ppp_start_param.phyMode = NdgNegoMode;
        Ppp_open_param.chat0 = chat[0];
        Ppp_open_param.chat1 = chat[1];
        Ppp_dial_param.flag = MyDialType;
        if (MyDialOutline[0] == 0) {
            Ppp_dial_param.authKind = 0;
            Ppp_dial_param.authText = (char *)D_00234E08;
        } else {
            Ppp_dial_param.authKind = 1;
            Ppp_dial_param.authText = MyDialOutline;
        }
        memset(Ppp_connection_param, 0, 16);
        Ppp_connection_param[0] = PppRecognize;
        return 0;
    case 1:
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        InetSys.progress[0] = 2;
        if (CpInetTcpInitialize(CurDevice->type, CurDevice->driver) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        return 0;
    case 2:
        InetSys.progress[0] = 4;
        if (CpInetPppInitialize() < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        opt = 10;
        CpInetPppSetOption(&opt);
        (*step)++;
        *timer = 0;
        return 0;
    case 3:
        InetSys.progress[0] = 6;
        if (CurDevice->type == NET_DEV_MODEM || CurDevice->type == NET_DEV_PPP_OTHER) {
            CurDevice->status = CpInetPppGetUsbDeviceID();
            if (CurDevice->status < 0) {
                NET_RESET(NET_ERR_NO_DEVICE);
                return 0;
            }
        }
        if (CpInetPppStart(&Ppp_start_param) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        memset(&PppStatusv, 0, 20);
        *step += 2;
        *timer = 59;
        return 0;
    case 4:
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        (*step)++;
        *timer = 29;
        return 0;
    case 5:
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        if (CpInetPppGetStatus(&PppStatusv) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        switch (PppStatusv.phase) {
        case 1:
            InetSys.unkE = 12;
            if (InetSys.progress[0] < 11) {
                InetSys.progress[0] = 11;
            }
            break;
        case 2:
            InetSys.unkE = 60;
            if (InetSys.progress[0] < 12) {
                InetSys.progress[0] = 12;
            }
            break;
        case 3:
            InetSys.unkE = 70;
            if (InetSys.progress[0] < 60) {
                InetSys.progress[0] = 60;
            }
            break;
        case NET_PPP_PHASE_UP:
            InetSys.unkE = 80;
            if (InetSys.progress[0] < 70) {
                InetSys.progress[0] = 70;
            }
            (*step)++;
            break;
        case NET_PPP_PHASE_DOWN:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            switch (PppStatusv.error) {
            case NET_PPP_ERR_FLAG:
                if (_reset_dialtype() == 0) {
                    *step = 99;
                } else {
                    NET_RESET(NET_ERR_PPP_FLAG);
                }
                break;
            case NET_PPP_ERR_BUSY:
                if (--(*retries2) == 0) {
                    NET_RESET(NET_ERR_PPP_LINE);
                } else {
                    *step = 99;
                }
                break;
            case NET_PPP_ERR_RETRY:
                if (--(*retries) == 0) {
                    NET_RESET(NET_ERR_FAILED);
                } else {
                    *step = 99;
                }
                break;
            case NET_PPP_ERR_LINEMODE:
                if (_reset_recognize() == 0) {
                    *step = 99;
                } else {
                    NET_RESET(NET_ERR_FAILED);
                }
                break;
            case 3:
                NET_RESET(NET_ERR_PPP_E3);
                break;
            case 6:
                NET_RESET(NET_ERR_PPP_E6);
                break;
            case 13:
                NET_RESET(NET_ERR_PPP_LINE);
                break;
            default:
                NET_RESET(NET_ERR_FAILED);
                break;
            }
            return 0;
        default:
            NET_RESET(NET_ERR_FAILED);
            break;
        }
        *timer = 29;
        return 0;
    case 6:
        InetSys.unkE = 100;
        InetSys.progress[0] = 100;
        (*step)++;
        _decide_dialtype();
        InetDnsSetAll();
        CpInetPppIfUp(0);
        MyIPAddr = PppStatusv.localAddr;
        return 0;
    case 7:
        if (InetSys.progress[1] == 100) {
            *handler = NET_HANDLER_PPP;
            *step = 0;
            *timer = 0;
            *cancelHold = 0;
            *retries = 0;
            *retries2 = 0;
            return NET_STEP_CONNECTED;
        }
        return 0;
    case 99:
        (*step)++;
        *discStep = 0;
        *timer = 0;
        return 0;
    case 100:
        if (InetDisconnectAll(discStep, timer) != 0) {
            InetSys.progress[0] = 0;
            InetSys.unkE = 10;
            *step = 1;
            *discStep = 0;
            *timer = 90;
            *cancelHold = 0;
            return NET_STEP_REDIAL;
        }
        return 0;
    default:
        return 0;
    }
}

/* One frame of the Ethernet connection, static or DHCP: brings TCP and Ethernet up, sets the address (static) or waits
   for DHCP's lease, adds the default route, starts the resolver and checks the interface's status. No link for 450
   frames, or a failed DHCP, redials up to 3 times. Failures and *cancelHold past NET_CANCEL_AT put the error in *err
   and hand over to prot_02. Returns 0 while busy, NET_STEP_CONNECTED or NET_STEP_REDIAL.
   Both games. */
// src: MH2 Net_ConnectLanStep (mh2-decomp net_connection.c, CC0): the same steps
s32 prot_01(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err) {
    s32 dhcpState;

    if (_device_check() < 0) {
        NET_RESET(NET_ERR_NO_DEVICE);
        return 0;
    }
    InetSys.progress[1] = (InetSys.progress[1] < InetSys.progress[0]) ? InetSys.progress[1] + 1 : InetSys.progress[0];
    switch (*step) {
    case 0:
        (*step)++;
        *discStep = 0;
        *timer = 0;
        *cancelHold = 0;
        *retries = 0;
        *retries2 = 0;
        return 0;
    case 1:
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        InetSys.unkE = 10;
        InetSys.progress[0] = 0;
        (*step)++;
        return 0;
    case 2:
        InetSys.progress[0] = 2;
        if (CpInetTcpInitialize(CurDevice->type, CurDevice->driver) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        return 0;
    case 3:
        InetSys.progress[0] = 6;
        if (CpInetNdgInitialize() < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        switch (MyEtherInitMode) {
        case NET_LAN_DHCP:
            *step = 20;
            break;
        case NET_LAN_STATIC:
            *step = 10;
            break;
        }
        return 0;
    case 10:
        InetSys.unkE = 20;
        if (InetSys.progress[0] < 10) {
            InetSys.progress[0] = 10;
        }
        D_0023BC08[0] = MyIPAddr;
        D_0023BC08[1] = MyNetmask;
        if (CpInetNdgSetConfig(D_0023BC08) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        return 0;
    case 11:
        if (CpInetNdgStart(NdgNegoMode) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        *timer = 0;
        return 0;
    case 12:
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        (*timer)++;
        if (CpInetNdgPolling() != 0) {
            InetSys.unkE = 70;
            if (InetSys.progress[0] < 20) {
                InetSys.progress[0] = 20;
            }
            (*step)++;
            *timer = 150;
            *retries = 0;
            return 0;
        }
        if (*timer > 450) {
            if (*retries >= 3) {
                NET_RESET(NET_ERR_FAILED);
            } else {
                *step = 99;
                (*retries)++;
            }
        }
        return 0;
    case 13:
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        InetSys.unkE = 100;
        if (InetSys.progress[0] < 70) {
            InetSys.progress[0] = 70;
        }
        InetDnsSetAll();
        if (CpInetRouteAdd(0, MyGateway) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        *step = 30;
        return 0;
    case 20:
        InetSys.unkE = 20;
        if (InetSys.progress[0] < 11) {
            InetSys.progress[0] = 11;
        }
        if (CpInetNdgStart(NdgNegoMode) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        *timer = 0;
        return 0;
    case 21:
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        (*timer)++;
        if (CpInetNdgPolling() != 0) {
            InetSys.unkE = 60;
            if (InetSys.progress[0] < 20) {
                InetSys.progress[0] = 20;
            }
            (*step)++;
            *timer = 0;
            return 0;
        }
        if (*timer > 450) {
            if (*retries >= 3) {
                NET_RESET(NET_ERR_FAILED);
            } else {
                *step = 99;
                (*retries)++;
            }
        }
        return 0;
    case 22:
        if (CpInetDhcpInitialize() < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        if (CpInetDhcpRequestNb(0, 5) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        *timer = 0;
        return 0;
    case 23:
        if (*cancelHold > NET_CANCEL_AT) {
            CpInetDhcpDispose();
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        (*timer)++;
        dhcpState = CpInetDhcpTimer();
        if (dhcpState < 0) {
            if (*retries >= 3) {
                CpInetDhcpDispose();
                NET_RESET(NET_ERR_DHCP);
            } else {
                CpInetDhcpDispose();
                *step = 99;
                (*retries)++;
            }
            return 0;
        }
        switch (dhcpState) {
        case 3:
            InetSys.unkE = 70;
            if (InetSys.progress[0] < 60) {
                InetSys.progress[0] = 60;
            }
            CpInetDhcpGetIfInfo(D_0023BC08);
            MyIPAddr = D_0023BC08[0];
            MyNetmask = D_0023BC08[1];
            CpInetNdgSetConfig(D_0023BC08);
            (*step)++;
            *timer = 90;
            break;
        }
        return 0;
    case 24:
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        if (0 < --(*timer)) {
            return 0;
        }
        *timer = 0;
        InetSys.unkE = 100;
        if (InetSys.progress[0] < 70) {
            InetSys.progress[0] = 70;
        }
        InetDnsSetAll();
        if (CpInetDhcpGetGateway(D_0023BC08) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        MyGateway = D_0023BC08[0];
        if (CpInetRouteAdd(0, MyGateway) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        *step = 30;
        return 0;
    case 30:
        CpInetNdgIfUp(0);
        D_0023BC10 = 0;
        if (CpInetNdgGetStatus(&D_0023BC10) < 0 || D_0023BC10 == 0) {
            NET_RESET(NET_ERR_IF_OPT8);
            return 0;
        }
        InetSys.unkE = 100;
        InetSys.progress[0] = 100;
        (*step)++;
        *discStep = 0;
        *timer = 0;
        *cancelHold = 0;
        *retries = 0;
        *retries2 = 0;
        return 0;
    case 31:
        if (InetSys.progress[1] == 100) {
            *handler = NET_HANDLER_PPP;
            *step = 0;
            *timer = 0;
            *cancelHold = 0;
            *retries = 0;
            *retries2 = 0;
            return NET_STEP_CONNECTED;
        }
        return 0;
    case 99:
        (*step)++;
        *discStep = 0;
        *timer = 0;
        return 0;
    case 100:
        if (InetDisconnectAll(discStep, timer) != 0) {
            InetSys.progress[0] = 0;
            InetSys.unkE = 10;
            *step = 1;
            *discStep = 0;
            *timer = 90;
            *cancelHold = 0;
            return NET_STEP_REDIAL;
        }
        return 0;
    default:
        return 0;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

const char D_00234E08[8] = "";

void prot_02();
NetMsgFn gNetMsgHandlers[3] = { (NetMsgFn)prot_00, (NetMsgFn)prot_01, (NetMsgFn)prot_02 };
