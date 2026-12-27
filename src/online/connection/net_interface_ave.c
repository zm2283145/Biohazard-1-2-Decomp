// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | online > connection > net_interface_ave.c */
/* The network interface layer over the AVE wrapper: errors, TCP, DNS, PPP, modem, Ethernet, routes, DHCP and
   device changes (AVE reporting a new device record; Capcom's Dg calls).
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_if.c. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/ave.h"
#include "capcom/net_tcp.h"
#include "capcom/net_sockets.h"

extern char PppAtScript0[256];

#ifdef VERSION_F1_US
/* A device record as the US and PAL builds' wrapper gives it: 0x30C bytes, the device's id first. */
typedef struct UsNetDevice {
    s32 deviceId;
    u8 unk4[0x308];
} UsNetDevice;

extern UsNetDevice gUsNetDevices[4];    /* US File 1: 0x343C90 */
#endif
extern char gUsEmptyChat[];             /* the modem script of the US and PAL builds: no text */

extern char PppAtScript1[256];

extern u8 Initialized_flags[NET_STARTED_COUNT];

extern s32 Inet_interface_problem_status;

extern s32 Inet_interface_problem_disable;

extern s32 Inet_interface_status;

extern s32 Inet_device_change_num;

extern u8 Inet_device_change_flag;

char _ConexScriptBase[256] =
    "send \"ATZ\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT&F;+GCI=00;-STE=0\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"ATE0M0L0W2X3&C1&D2%E0S10=50\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT%C3\\\\N3\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT+MS=V34,0,14400,33600,14400,33600\\r\"\n"
    "wait \"OK\\r\\n\",3\n";

char _SuntacScriptBase[256] =
    "send \"ATZ&F\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT*Y162K=8181\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"ATE0M0X3&C1&D2%E0S10=50\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT\\\\N3\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT&H3&G17\\r\"\n"
    "wait \"OK\\r\\n\",3\n";

const char gModemChatDefault[33] =
    "send \"error!\\r\"\n"
    "wait \"OK\\r\\n\",3\n";

char *strcat(char *dst, char *src);

s32 sprintf(char *dst, const char *fmt, ...);

s32 CpInetTerminate(void);

/*
 * CpInetTerminate: network layer, terminate.
 * Clears the pending network event, the connection state
 * and the error-check switch, then forgets the AVE wrapper's RPC binding
 * (Ave_SifUnBindRpc). Returns 0.
 * Both games.
 */
// src: MH2 0x003075C0
s32 CpInetTerminate(void) {
    Inet_device_change_flag = 0;
    Inet_device_change_num = 0;
    Inet_interface_status = NET_IF_DOWN;
    Inet_interface_problem_disable = 0;
    Ave_SifUnBindRpc();
    return 0;
}

/*
 * Passes an AVE result code through unchanged; the CpInet calls return their AVE
 * result through it.
 * Both games.
 */
// src: MH2 0x00307640
s32 common_error(s32 result) {
    return result;
}

/*
 * Returns nonzero when the AVE wrapper has no RPC call in flight
 * (Ave_SifCallRpcEnd), taken as an s16.
 * Both games.
 */
// src: MH2 0x00307650
// src: MH1-SYM 0x002352F0
s32 CpInetTcpNbCallEnd(void) {
    return (s16)Ave_SifCallRpcEnd();
}

/*
 * CpInetInterfaceProblemEnable: network layer, interface problem enable.
 * Turns CpInetInterfaceProblem's checks on (enable nonzero) or off. Returns 1 when the
 * checks are now off, else 0.
 * Both games.
 */
// src: MH2 0x003076B0
// src: MH1 0x00235350
s32 CpInetInterfaceProblemEnable(s32 enable) {
    return Inet_interface_problem_disable = !enable;
}

#ifdef VERSION_F2_PAL
#define NET_IF_ERR_NO_LINK 3    /* the network device gives no status, or says it has no link */
#endif

/*
 * CpInetInterfaceProblem: network layer, interface problem.
 * Checks the connection and returns its problem code (0 for none, else NET_IF_ERR_*). Does
 * nothing once a problem is set, while the checks are off (CpInetInterfaceProblemEnable) or while
 * the AVE wrapper is busy. devType is the device type (NET_DEV_*). For
 * Ethernet: NET_IF_ERR_QUERY when useDhcp is set and CpInetDhcpTimer
 * fails, NET_IF_ERR_LINK_LOST when a device change is waiting
 * (CpInetDevChanged). For a modem or other PPP device:
 * NET_IF_ERR_QUERY when CpInetPppGetStatus fails, NET_IF_ERR_LINK_LOST when
 * the PPP phase is not NET_PPP_PHASE_UP. The main loop calls it every 32
 * frames while connected.
 * Both games.
 */
// src: MH2 0x003076D0
// src: MH1 0x00235370
s32 CpInetInterfaceProblem(s32 devType, s32 useDhcp) {
    NetConnInfo info;
    s32 change;
#ifdef VERSION_F2_PAL
    s32 linked;
#endif

    if (Inet_interface_problem_status != 0) {
        return Inet_interface_problem_status;
    }
    if (Inet_interface_problem_disable != 0) {
        return Inet_interface_problem_status;
    }
    if (CpInetTcpNbCallEnd() == 0) {
        return Inet_interface_problem_status;
    }
    switch (devType) {
    case NET_DEV_ETHERNET:
        if (useDhcp != 0 && CpInetDhcpTimer() < 0) {
            Inet_interface_problem_status = NET_IF_ERR_QUERY;
            break;
        }
#ifdef VERSION_F2_PAL
        if (CpInetNdgGetStatus(&linked) < 0) {
            Inet_interface_problem_status = NET_IF_ERR_NO_LINK;
            break;
        }
        if (linked == 0) {
            Inet_interface_problem_status = NET_IF_ERR_NO_LINK;
            break;
        }
#endif
        switch (CpInetDevChanged(&change)) {
        case 0:
            break;
        case 1:
            Inet_interface_problem_status = NET_IF_ERR_LINK_LOST;
            break;
        }
        break;
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        if (CpInetPppGetStatus(&info) < 0) {
            Inet_interface_problem_status = NET_IF_ERR_QUERY;
        } else if (info.phase != NET_PPP_PHASE_UP) {
            Inet_interface_problem_status = NET_IF_ERR_LINK_LOST;
        }
        break;
    }
    return Inet_interface_problem_status;
}

#ifdef VERSION_F2_PAL
/* Forgets the problem when it was a missing link, and returns the problem that is left. */
s32 clear_missing_link_problem(void) {
    switch (Inet_interface_problem_status) {
    case NET_IF_ERR_NO_LINK:
        Inet_interface_problem_status = 0;
        break;
    }
    return Inet_interface_problem_status;
}
#endif

/*
 * CpInetTcpTerminate: network layer, TCP terminate.
 * Takes the AVE interface down, clears its started flag, marks the interface down
 * (NET_IF_DOWN) and forgets any connection problem. Returns Ave_TcpTerminate's result.
 * Both games.
 */
// src: MH2 0x00307910
// src: MH1 0x002359D0
s16 CpInetTcpTerminate(void) {
    s16 result = Ave_TcpTerminate();

    Initialized_flags[NET_STARTED_IF] = 0;
    Inet_interface_status = NET_IF_DOWN;
    Inet_interface_problem_status = 0;
    return result;
}

/*
 * CpInetTcpSend: network layer, TCP send.
 * Sends len bytes of data on sock. Returns a negative AVE error, or the
 * count sent, with AVE's 0 taken as all len bytes sent.
 * Both games.
 */
// src: MH2 0x00307C10
// src: MH1 0x00235880
s32 CpInetTcpSend(s32 sock, void *data, s16 len) {
    /* match: the caller reads the result as 16 bits (the cast), though Ave_TcpSend hands back a full word. */
    s32 result = common_error((s16)Ave_TcpSend(sock, data, len));

    if (result < 0) {
        return result;
    }
    if (result == 0) {
        result = len;
    }
    return result;
}

/*
 * CpInetDnsInitialize: network layer, DNS initialize.
 * Starts the resolver with the domain name and two DNS servers
 * (Ave_DnsInit) and marks DNS started. Returns AVE's result, with
 * AVE_ERR_RPC and -1 both made NET_DNS_ERROR.
 * Both games.
 */
// src: MH2 0x00307D00
// src: MH1 0x00235A10
s32 CpInetDnsInitialize(char *domain, s32 primaryDns, s32 secondaryDns) {
    s32 result = Ave_DnsInit(domain, primaryDns, secondaryDns);

    switch (result) {
#ifndef VERSION_F1_US   /* those builds' calls never give it */
    case AVE_ERR_RPC:
#endif
    case -1:
        result = NET_DNS_ERROR;
        break;
    }
    Initialized_flags[NET_STARTED_DNS] = 1;
    return result;
}

/*
 * CpInetDnsDispose: network layer, DNS dispose.
 * Stops the resolver and clears its started flag. Returns AVE's result,
 * with AVE_ERR_RPC and -1 both made NET_DNS_ERROR.
 * Both games.
 */
// src: MH2 0x00307D60
// src: MH1 0x00235A70
s32 CpInetDnsDispose(void) {
    s32 result = Ave_DnsDisp();

    switch (result) {
#ifndef VERSION_F1_US
    case AVE_ERR_RPC:
#endif
    case -1:
        result = NET_DNS_ERROR;
        break;
    }
    Initialized_flags[NET_STARTED_DNS] = 0;
    return result;
}

/*
 * CpInetDnsLookUp: network layer, DNS look up.
 * Asks for lookup id's answer; on success the address is in *addr.
 * Returns 1 with the address, NET_DNS_PENDING (-3, AVE's -2) while
 * waiting, NET_DNS_FAILED (-2, AVE's -6) or NET_DNS_ERROR (-1, AVE_ERR_RPC
 * or -1); any other AVE value is returned as it is.
 * Both games.
 */
// src: MH2 0x00307E60
// src: MH1 0x00235B70
s32 CpInetDnsLookUp(s16 id, s32 *addr) {
    s32 result = Ave_DnsLookUp(id, addr);

    switch (result) {
#ifndef VERSION_F1_US
    case AVE_ERR_RPC:
        result = NET_DNS_ERROR;
        break;
#endif
    case -1:
        result = NET_DNS_ERROR;
        break;
    case -6:
        result = NET_DNS_FAILED;
        break;
    case AVE_DNS_PENDING:
        result = NET_DNS_PENDING;
        break;
    }
    return result;
}

/*
 * CpInetPppGetDns: network layer, dial-up connection (PPP) get DNS.
 * Reads the PPP link's details (Ave_PppStatus) into out[0-5]: the
 * local address, a second address-sized word, the two DNS servers and
 * two more words. Returns AVE's result; out is untouched on an error.
 * Both games.
 */
// src: MH2 0x00307F40
// src: MH1 0x00235C50
s32 CpInetPppGetDns(s32 *out) {
    AveInfo info;
    AveInfoSub *sub;
    s16 result;

    result = Ave_PppStatus(&info);
    if (result < 0) {
        return result;
    }
    out[0] = info.localAddr;
    out[1] = info.unk0;
    sub = &info.sub;
    out[2] = sub->primaryDns;
    out[3] = sub->secondaryDns;
    out[4] = sub->unk8;
    out[5] = sub->unkC;
    return result;
}

#if defined(VERSION_F1_US) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
/* CpInetPppGetATScript: network layer, dial-up connection (PPP) get at script.
   The US and PAL builds have no modem scripts: both are the same empty text. */
s32 CpInetPppGetATScript(s32 devType, s32 driver, s32 unused2, s32 unused3, char **chats) {
    chats[0] = gUsEmptyChat;
    chats[1] = gUsEmptyChat;
    return 0;
}
#else
/*
 * CpInetPppGetATScript: network layer, dial-up connection (PPP) get at script.
 * Gives the modem chat scripts for a device: the first and second
 * scripts (the second is always empty). For a modem (NET_DEV_MODEM) the
 * first holds the script for its driver: the Conexant one for both Conexant
 * modems, the Suntac one for NET_MODEM_OSTMDM, a third for any other. Ethernet gets
 * two empty scripts; NET_DEV_PPP_OTHER leaves out untouched. unused2 and
 * unused3 are not read. Returns 0.
 * Both games.
 */
// src: MH2 0x00307FC0
// src: MH1 0x00235CD0
s32 CpInetPppGetATScript(s32 devType, s32 driver, s32 unused2, s32 unused3, char **chats) {
    switch (devType) {
    case NET_DEV_MODEM:
        PppAtScript0[0] = 0;
        switch (driver) {
        case NET_MODEM_CXTMDM:
        case NET_MODEM_CXTMDM_B:
            strcat(PppAtScript0, _ConexScriptBase);
            break;
        case NET_MODEM_OSTMDM:
            strcat(PppAtScript0, _SuntacScriptBase);
            break;
        default:
            sprintf(PppAtScript0, gModemChatDefault);
            break;
        }
        PppAtScript1[0] = 0;
        chats[0] = PppAtScript0;
        chats[1] = PppAtScript1;
        break;
    case NET_DEV_PPP_OTHER:
        break;
    case NET_DEV_ETHERNET:
        PppAtScript0[0] = 0;
        PppAtScript1[0] = 0;
        chats[0] = PppAtScript0;
        chats[1] = PppAtScript1;
        break;
    }
    return 0;
}
#endif

/*
 * CpInetPppIfDown: network layer, dial-up connection (PPP) if down.
 * Clears the connected flag and marks the interface closed (NET_IF_CLOSED).
 * Returns 0.
 * Both games.
 */
// src: MH2 0x00308430
// src: MH1 0x00236140
s32 CpInetPppIfDown(s32 unused0) {
    Initialized_flags[NET_STARTED_CONNECTED] = 0;
    Inet_interface_status = NET_IF_CLOSED;
    return 0;
}

/*
 * CpInetNdgStart: network layer, Ethernet (NDG) start.
 * Starts the Ethernet link in link mode phyMode and marks the
 * interface connecting (NET_IF_CONNECTING). Returns AVE's result.
 * Both games.
 */
// src: MH2 0x00308730
// src: MH1 0x00236440
s32 CpInetNdgStart(s32 phyMode) {
    s16 result = Ave_NdgStart(phyMode);

    Inet_interface_status = NET_IF_CONNECTING;
    return result;
}

/*
 * CpInetNdgIfDown: network layer, Ethernet (NDG) if down.
 * Clears the interface's address (Ave_Ifdown), clears the
 * connected flag and marks the interface closed (NET_IF_CLOSED). Returns 0.
 * Both games.
 */
// src: MH2 0x003087D0
// src: MH1 0x002364E0
s32 CpInetNdgIfDown(s32 unused0) {
    Ave_Ifdown();
    Initialized_flags[NET_STARTED_CONNECTED] = 0;
    Inet_interface_status = NET_IF_CLOSED;
    return 0;
}

/*
 * CpInetRouteAdd: network layer, route add.
 * Adds a route to dest through gateway (the Ethernet steps pass 0 and
 * the gateway DHCP gave) and marks the route set. Returns AVE's result, or -1 on
 * an error (the flag then stays as it was).
 * Both games.
 */
// src: MH2 0x003088B0
// src: MH1 0x002365C0
s32 CpInetRouteAdd(s32 dest, s32 gateway) {
    s16 result = Ave_RouteAdd(dest, gateway);

    if (result < 0) {
        return -1;
    }
    Initialized_flags[NET_STARTED_ROUTE] = 1;
    return result;
}

/*
 * Deletes the route to dest through gateway and clears the route flag.
 * Returns AVE's result, or -1 on an error (the flag then stays as it
 * was).
 * Both games.
 */
// src: MH2 0x00308900
// src: MH1 0x00236610
s32 CpInetRouteDel(s32 dest, s32 gateway) {
    s16 result = Ave_RouteDel(dest, gateway);

    if (result < 0) {
        return -1;
    }
    Initialized_flags[NET_STARTED_ROUTE] = 0;
    return result;
}

/* CpInetDhcpDispose: network layer, automatic network address (DHCP) dispose.
   Stops AVE's DHCP client and clears its started flag. Returns 0.
   Both games. */
// src: MH2 0x00308970
// src: MH1 0x00236680
s32 CpInetDhcpDispose(void) {
    Ave_DhcpDisp();
    Initialized_flags[NET_STARTED_DHCP] = 0;
    return 0;
}

/*
 * CpInetDhcpTimer: network layer, automatic network address (DHCP) timer.
 * Returns AVE's DHCP state: negative on a failure, 3 once an address is
 * bound (seen: the LAN steps wait for 3).
 * Both games.
 */
// src: MH2 0x003089D0
// src: MH1-SYM 0x002366E0
s32 CpInetDhcpTimer(void) {
    return Ave_DhcpTimer();
}

/*
 * Checks for a device change (AVE has a new device record). A change read from
 * AVE is kept until CpInetDevGetStatus takes it, and returned again meanwhile.
 * Returns 1 with AVE's record count in *out, 0 when there is none, or AVE's
 * other result.
 * Both games.
 */
// src: MH2 0x00308AC0
// src: MH1 0x002367D0
s32 CpInetDevChanged(s32 *out) {
    s32 result;

    if (Inet_device_change_flag != 0) {
        *out = Inet_device_change_num;
        return 1;
    }
    result = Ave_DgGetDeviceInfoNum(out);
    if (result != 0) {
        Inet_device_change_flag = 1;
        Inet_device_change_num = *out;
    }
    return result;
}

#ifdef VERSION_F1_US
/* The US and PAL builds read every device's record (up to four) and give the id of record number query. */
s32 CpInetDevGetStatus(s32 query, s32 *deviceId) {
    s16 result;

    Inet_device_change_flag = 0;
    Inet_device_change_num = 0;
    result = Ave_DgGetDeviceInfo(gUsNetDevices, 4);
    *deviceId = gUsNetDevices[query].deviceId;
    return result;
}
#else
/*
 * Forgets the kept device change and reads AVE's device record (Ave_DgGetDeviceInfo):
 * the device's id into *deviceId; the other two words are dropped. query is passed to
 * AVE (seen: 0). Returns AVE's result (positive when a record was read).
 * Both games.
 */
// src: MH2 0x00308B30
// src: MH1 0x00236840
s32 CpInetDevGetStatus(s32 query, s32 *deviceId) {
    s32 unk4;
    s32 unk8;

    Inet_device_change_flag = 0;
    Inet_device_change_num = 0;
    return Ave_DgGetDeviceInfo(query, deviceId, &unk4, &unk8);
}
#endif

/* Takes the socket layer's lock (a semaphore).
   Both games. */
// src: MH2 0x00308BA0
// src: MH1-SYM 0x002368C0
void wait_http_static_sema(void) {
    WaitSema(Inet_http_static_sema);
}

/* Releases the socket layer's lock.
   Both games. */
// src: MH2 0x00308BB0
// src: MH1-SYM 0x002368D0
void signal_http_static_sema(void) {
    SignalSema(Inet_http_static_sema);
}

/* CpInetInterfaceGetStatus: network layer, interface get status.
   Returns the network interface status.
   Both games. */
s32 CpInetInterfaceGetStatus(void) {
    return Inet_interface_status;
}

/* CpInetGetStatus: network layer, get status.
   Returns the network interface's problem code (0 when there is none); CpInetInterfaceGetStatus gives its status.
   Both games. */
// src: MH1 0x002354B0
s32 CpInetGetStatus(void) {
    return Inet_interface_problem_status;
}
