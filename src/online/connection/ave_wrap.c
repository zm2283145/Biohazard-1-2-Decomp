// cc: mwcps2-3.0b52-030722 -O3,p -str readonly
/* BOTH GAMES | online > connection > ave_wrap.c */
/* The wrapper around the AVE TCP IOP module: one RPC function per call.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/ave_wrap.c. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/ave.h"
#include "capcom/libkernl_2.h"

extern SifClientData Ave_wrap_sif;

extern AveWrapBuf SifRpcWork;

void *memset(void *p, s32 c, u32 n);

void *memcpy(void *dst, void *src, u32 n);

char *strcpy(char *dst, char *src);

void *strncpy(void *dst, const void *src, u32 n);

/* Forgets the RPC binding by clearing Ave_wrap_sif. Returns 0.
   Both games. */
// src: MH2 0x00305F30
// src: MH1 0x00233BE0
s32 Ave_SifUnBindRpc(void) {
    memset(&Ave_wrap_sif, 0, sizeof(SifClientData));
    return 0;
}

/* Ave_SifCallRpcEnd: AVE TCP network module, processor link (SIF) call remote call (RPC) end.
   Returns 1 when no call to the wrapper is in progress, 0 while one is.
   Both games. */
// src: MH2 0x00306160
// src: MH1 0x00233DA0
s32 Ave_SifCallRpcEnd(void) {
    return (s16)!sceSifCheckStatRpc(&Ave_wrap_sif);
}

#ifdef VERSION_F1_US
/* The US and PAL builds have an earlier form of this wrapper (see AVE_US_CALL in ave.h): what is sent and what comes
   back are two buffers, every function reads the result from the reply itself, and none stops at an error before
   copying the reply out. Ave_SetOpt and Ave_GetOpt are not in those builds; Ave_TcpOpen is with the rest of the
   library's TCP calls in regional/network. */

/* Ave_TcpInitialize: AVE TCP network module, TCP initialize. */
s16 Ave_TcpInitialize(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_TCP_INITIALIZE, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_TcpTerminate: AVE TCP network module, TCP terminate.
   Takes the network interface down (AVE_FN_TCP_TERMINATE). Returns the wrapper result. This is the US and PAL
   form. */
s16 Ave_TcpTerminate(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_TCP_TERMINATE, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Gives the interface its address, netmask and broadcast address (AVE_FN_IFCONFIG). Returns the wrapper result.
   This is the US and PAL form. */
s16 Ave_Ifconfig(s32 address, s32 netmask, s32 broadcast) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->ifAddr.address = address;
    payload->ifAddr.netmask = netmask;
    payload->ifAddr.broadcast = broadcast;
    AVE_US_CALL(AVE_FN_IFCONFIG, 44, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Removes the address of the interface (AVE_FN_IFDOWN). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_Ifdown(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_IFDOWN, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_TcpAbort: AVE TCP network module, TCP abort.
   Aborts TCP connection sock (AVE_FN_TCP_ABORT). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_TcpAbort(s16 sock) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.tcpIo.sock = sock;
    AVE_US_CALL(AVE_FN_TCP_ABORT, 34, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_TcpDelete: AVE TCP network module, TCP delete.
   Frees the handle of TCP connection sock (AVE_FN_TCP_DELETE). Returns the wrapper result. This is the US and PAL
   form. */
s16 Ave_TcpDelete(s16 sock) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.tcpIo.sock = sock;
    AVE_US_CALL(AVE_FN_TCP_DELETE, 34, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_RouteAdd: AVE TCP network module, route add.
   Adds a route to dest through gateway (AVE_FN_ROUTE_ADD; seen: dest 0, the default route). Returns the wrapper
   result. This is the US and PAL form. */
s16 Ave_RouteAdd(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    AVE_US_CALL(AVE_FN_ROUTE_ADD, 40, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Removes the route Ave_RouteAdd made (AVE_FN_ROUTE_DEL). Returns the wrapper result. This is the US and PAL
   form. */
s16 Ave_RouteDel(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    AVE_US_CALL(AVE_FN_ROUTE_DEL, 40, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppInit: AVE TCP network module, dial-up connection (PPP) set up.
   Starts the PPP layer of the wrapper (AVE_FN_PPP_INIT). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_PppInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_PPP_INIT, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppDisp: AVE TCP network module, draw dial-up connection (PPP).
   Stops the PPP layer of the wrapper (AVE_FN_PPP_DISP). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_PppDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_PPP_DISP, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppStart: AVE TCP network module, dial-up connection (PPP) start.
   Starts the dial-up connection. Here the caller passes each setting by itself: the two flags, the five texts
   (0x100 bytes each in what is sent) and the three argument words. */
s16 Ave_PppStart(s16 alwaysOne, s16 authFlag, char *confText, char *authName, char *authKey, char *authText,
                 char *chat0, s16 isPppoe, s32 phyMode, s16 lineMode) {
    AveUsConfigArgs *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.arg[0] = isPppoe;
    SifRpcSend.arg[1] = phyMode;
    SifRpcSend.arg[2] = lineMode;
    payload = (AveUsConfigArgs *)&SifRpcSend.data;
    payload->alwaysOne = alwaysOne;
    payload->authFlag = authFlag;
    strcpy(payload->text[0], confText);
    strcpy(payload->text[1], authName);
    strcpy(payload->text[2], authKey);
    strcpy(payload->text[3], authText);
    strcpy(payload->text[4], chat0);
    AVE_US_CALL(AVE_FN_PPP_START, 1316, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppFinish: AVE TCP network module, dial-up connection (PPP) finish.
   Hangs up the PPP connection (AVE_FN_PPP_FINISH). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_PppFinish(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_PPP_FINISH, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppSetOption: AVE TCP network module, dial-up connection (PPP) set option.
   Sets PPP option number option to the len bytes at src (AVE_FN_PPP_SET_OPTION; at most 256 bytes fit; seen:
   option 1 with a 4-byte value). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_PppSetOption(s16 option, s16 len, void *src) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->pppOpt.option = option;
    payload->pppOpt.len = len;
    memcpy(payload->pppOpt.data, src, len);
    AVE_US_CALL(AVE_FN_PPP_SET_OPTION, 292, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgInit: AVE TCP network module, Ethernet (NDG) set up.
   Starts the Ethernet layer of the wrapper (AVE_FN_NDG_INIT). Returns the wrapper result. This is the US and PAL
   form. */
s16 Ave_NdgInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_NDG_INIT, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgDisp: AVE TCP network module, draw Ethernet (NDG).
   Stops the Ethernet layer of the wrapper (AVE_FN_NDG_DISP). Returns the wrapper result. This is the US and PAL
   form. */
s16 Ave_NdgDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_NDG_DISP, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgStart: AVE TCP network module, Ethernet (NDG) start.
   Starts the Ethernet link in mode phyMode (sent in the first argument word; AVE_FN_NDG_START). Returns the
   wrapper result. This is the US and PAL form. */
s16 Ave_NdgStart(s32 phyMode) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.arg[0] = phyMode;
    AVE_US_CALL(AVE_FN_NDG_START, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgPolling: AVE TCP network module, Ethernet (NDG) polling.
   Asks whether the Ethernet link is up (AVE_FN_NDG_POLLING). Returns the wrapper result: nonzero once the link is
   up (seen: the connect steps wait for nonzero). This is the US and PAL form. */
s16 Ave_NdgPolling(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_NDG_POLLING, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgFinish: AVE TCP network module, Ethernet (NDG) finish.
   Stops the Ethernet link (AVE_FN_NDG_FINISH). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_NdgFinish(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_NDG_FINISH, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpInit: AVE TCP network module, automatic network address (DHCP) set up.
   Starts the DHCP client of the wrapper (AVE_FN_DHCP_INIT). Returns the wrapper result. This is the US and PAL
   form. */
s16 Ave_DhcpInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_INIT, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpDisp: AVE TCP network module, draw automatic network address (DHCP).
   Stops the DHCP client of the wrapper (AVE_FN_DHCP_DISP). Returns the wrapper result. This is the US and PAL
   form. */
s16 Ave_DhcpDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_DISP, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpTimer: AVE TCP network module, automatic network address (DHCP) timer.
   Returns the state of the DHCP client (AVE_FN_DHCP_TIMER); seen: the connect steps take 3 as address obtained
   and negative as failed. This is the US and PAL form. */
s16 Ave_DhcpTimer(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_TIMER, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Gives the leased address back (AVE_FN_DHCP_RELEASE_NB); dhcpArg is sent as given (seen: 5). Returns the wrapper
   result. This is the US and PAL form. */
s16 Ave_DhcpReleaseNb(s32 address, s32 dhcpArg) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->dhcp.address = address;
    payload->dhcp.dhcpArg = dhcpArg;
    AVE_US_CALL(AVE_FN_DHCP_RELEASE_NB, 40, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsDisp: AVE TCP network module, draw DNS.
   Stops the resolver (AVE_FN_DNS_DISP). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_DnsDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DNS_DISP, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsGetTicket: AVE TCP network module, DNS get ticket.
   Starts looking up host name name (copied with at most 511 characters and always terminated;
   AVE_FN_DNS_GET_TICKET). Returns the wrapper result: the id of the request for Ave_DnsLookUp and
   Ave_DnsReleaseTicket, or negative on error. This is the US and PAL form. */
s16 Ave_DnsGetTicket(char *name) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    strncpy(payload->dnsName, name, 0x200);
    payload->dnsName[0x1FF] = 0;
    AVE_US_CALL(AVE_FN_DNS_GET_TICKET, 544, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsReleaseTicket: AVE TCP network module, DNS release ticket.
   Frees DNS request id (AVE_FN_DNS_RELEASE_TICKET). Returns the wrapper result. This is the US and PAL form. */
s16 Ave_DnsReleaseTicket(s16 id) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.dnsLookUp.id = id;
    AVE_US_CALL(AVE_FN_DNS_RELEASE_TICKET, 34, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsLookUp: AVE TCP network module, DNS look up.
   Asks for the answer to DNS request id (AVE_FN_DNS_LOOK_UP); when the result is not negative stores the address
   found in *addr. Returns the wrapper result (seen: CpInetDnsLookUp tells -6 and -2 apart from other errors).
   This is the US and PAL form. */
s16 Ave_DnsLookUp(s16 id, s32 *addr) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.dnsLookUp.id = id;
    AVE_US_CALL(AVE_FN_DNS_LOOK_UP, 40, 40);
    *addr = SifRpcRecv.data.dnsLookUp.addr;
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Copies the records of the network devices to dst: the result is their count, and each record is 0x30C bytes.
   Returns -1 when count is over 4 or the call fails. */
s16 Ave_DgGetDeviceInfo(void *dst, s32 count) {
    AvePayload *payload;
    s32 n;

    Ave_SifCallRpcSemaWait();
    if (count > 4) {
        return -1;
    }
    SifRpcSend.data.devInfo.deviceId = count;
    AVE_US_CALL(AVE_FN_DG_GET_DEVICE_INFO, 3156, 3156);
    n = SifRpcRecv.result.len;
    payload = &SifRpcRecv.data;
    if (n < 0) {
        return -1;
    }
    memcpy(dst, &payload->raw[4], n * 0x30C);
    Ave_SifCallRpcSemaSignal();
    return n;
}

/* Tells the AVE module to use the device with this id, the one Ave_DgGetDeviceInfo read
   (AVE_FN_DG_SELECT_DEVICE). Returns the wrapper result, 0 on success. This is the US and PAL form. */
s16 Ave_DgSelectDevice(s32 deviceId) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.arg[0] = deviceId;
    AVE_US_CALL(AVE_FN_DG_SELECT_DEVICE, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}
#else
/*
 * Ave_TcpInitialize: AVE TCP network module, TCP initialize.
 * Brings the network interface up: sends ifFlag and ifKind in the first
 * two argument words of the buffer (AVE_FN_TCP_INITIALIZE). CpInetTcpInitialize picks the
 * pair from the device type and driver (seen: ifFlag is 1 only for the
 * AN986 and LANEGG Ethernet drivers). Returns the wrapper result.
 * Both games.
 */
// src: MH2 0x003061B0
// src: MH1 0x00233DF0
s16 Ave_TcpInitialize(s32 ifFlag, s32 ifKind) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = ifFlag;
    SifRpcWork.arg[1] = ifKind;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_INITIALIZE, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_TcpTerminate: AVE TCP network module, TCP terminate.
 * Takes the network interface down (AVE_FN_TCP_TERMINATE). Returns the
 * wrapper result.
 * Both games.
 */
// src: MH2 0x00306210
// src: MH1 0x00233E50
s16 Ave_TcpTerminate(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_TCP_TERMINATE, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Gives the interface its address, netmask and broadcast address
 * (AVE_FN_IFCONFIG). Returns the wrapper result.
 * Both games.
 */
// src: MH2 0x00306250
// src: MH1 0x00233E90
s16 Ave_Ifconfig(s32 address, s32 netmask, s32 broadcast) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->ifAddr.address = address;
    payload->ifAddr.netmask = netmask;
    payload->ifAddr.broadcast = broadcast;
    callResult = Ave_SifCallRpc(AVE_FN_IFCONFIG, 44, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Removes the address of the interface (AVE_FN_IFDOWN).
 * Returns the wrapper result.
 * Both games.
 */
// src: MH2 0x003062C0
// src: MH1 0x00233F00
s16 Ave_Ifdown(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_IFDOWN, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Sets option number option of TCP connection sock to the len bytes at
 * src (AVE_FN_SET_OPT; at most 256 bytes fit). Returns the
 * wrapper result.
 * Both games.
 */
// src: MH2 0x00306300
// src: MH1 0x00233F40
s16 Ave_SetOpt(s16 sock, s16 option, s16 len, void *src) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpOpt.sock = sock;
    payload->tcpOpt.option = option;
    payload->tcpOpt.len = len;
    memcpy(payload->tcpOpt.data, src, len);
    callResult = Ave_SifCallRpc(AVE_FN_SET_OPT, 294, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_TcpOpen: AVE TCP network module, TCP open.
 * Opens a TCP connection to address addr, port port (AVE_FN_TCP_OPEN).
 * openArg is sent with them (seen: 0, or NetAddr.openArg). Returns the
 * wrapper result: the handle of the new connection, or negative on
 * error.
 * Both games.
 */
// src: MH2 0x00306460
// src: MH1 0x002340A0
s16 Ave_TcpOpen(s32 addr, u16 port, u16 openArg) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpOpen.addr = addr;
    payload->tcpOpen.port = port;
    payload->tcpOpen.openArg = openArg;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_OPEN, 40, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_TcpAbort: AVE TCP network module, TCP abort.
 * Aborts TCP connection sock (AVE_FN_TCP_ABORT). Returns the wrapper
 * result.
 * Both games.
 */
// src: MH2 0x003064D0
// src: MH1 0x00234160
s16 Ave_TcpAbort(s16 sock) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpIo.sock = sock;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_ABORT, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_TcpDelete: AVE TCP network module, TCP delete.
 * Frees the handle of TCP connection sock (AVE_FN_TCP_DELETE). Returns
 * the wrapper result.
 * Both games.
 */
// src: MH2 0x00306850
// src: MH1 0x002344F0
s16 Ave_TcpDelete(s16 sock) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpIo.sock = sock;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_DELETE, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_RouteAdd: AVE TCP network module, route add.
 * Adds a route to dest through gateway (AVE_FN_ROUTE_ADD; seen: dest 0,
 * the default route). Returns the wrapper result.
 * Both games.
 */
// src: MH2 0x003068A0
// src: MH1 0x00234540
s16 Ave_RouteAdd(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    callResult = Ave_SifCallRpc(AVE_FN_ROUTE_ADD, 40, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Removes the route Ave_RouteAdd made (AVE_FN_ROUTE_DEL). Returns
 * the wrapper result.
 * Both games.
 */
// src: MH2 0x00306900
// src: MH1 0x002345A0
s16 Ave_RouteDel(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    callResult = Ave_SifCallRpc(AVE_FN_ROUTE_DEL, 40, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_PppInit: AVE TCP network module, dial-up connection (PPP) set up.
 * Starts the PPP layer of the wrapper (AVE_FN_PPP_INIT). Returns the
 * wrapper result.
 * Both games.
 */
// src: MH2 0x00306960
// src: MH1 0x00234600
s16 Ave_PppInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_PPP_INIT, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_PppDisp: AVE TCP network module, draw dial-up connection (PPP).
 * Stops the PPP layer of the wrapper (AVE_FN_PPP_DISP). Returns the
 * wrapper result.
 * Both games.
 */
// src: MH2 0x003069A0
// src: MH1 0x00234640
s16 Ave_PppDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_PPP_DISP, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_PppStart: AVE TCP network module, dial-up connection (PPP) start.
 * Dials with the connection settings: phyMode, isPppoe and lineMode go
 * in the three argument words; the payload (AveConfigArgs) gets the two
 * modem chat scripts, the configuration text, the account name and key, the
 * auth text, the auth flag and the five modem options, copied from
 * settings (AVE_FN_PPP_START). Returns the wrapper result.
 * Both games.
 */
// src: MH2 0x003069E0
// src: MH1 0x00234680
s16 Ave_PppStart(AveConfig *settings) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = settings->phyMode;
    payload = &SifRpcWork.data;
    SifRpcWork.arg[1] = settings->isPppoe;
    SifRpcWork.arg[2] = settings->lineMode;
    memset(payload, 0, sizeof(AveConfigArgs));
    payload->pppConfig.unk0 = settings->unk0;
    strcpy(payload->pppConfig.chat0, settings->chat0);
    strcpy(payload->pppConfig.chat1, settings->chat1);
    strcpy(payload->pppConfig.confText, settings->confText);
    strcpy(payload->pppConfig.authName, settings->authName);
    strcpy(payload->pppConfig.authKey, settings->authKey);
    payload->pppConfig.authFlag = settings->authFlag;
    strcpy(payload->pppConfig.authText, settings->authText);
    payload->pppConfig.modemOpt[0] = settings->modemOpt[0];
    payload->pppConfig.modemOpt[1] = settings->modemOpt[1];
    payload->pppConfig.modemOpt[2] = settings->modemOpt[2];
    payload->pppConfig.modemOpt[3] = settings->modemOpt[3];
    payload->pppConfig.modemOpt[4] = settings->modemOpt[4];
    callResult = Ave_SifCallRpc(AVE_FN_PPP_START, 814, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_PppFinish: AVE TCP network module, dial-up connection (PPP) finish.
 * Hangs up the PPP connection (AVE_FN_PPP_FINISH). Returns the
 * wrapper result.
 * Both games.
 */
// src: MH2 0x00306AF0
// src: MH1 0x00234790
s16 Ave_PppFinish(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_PPP_FINISH, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_PppSetOption: AVE TCP network module, dial-up connection (PPP) set option.
 * Sets PPP option number option to the len bytes at src
 * (AVE_FN_PPP_SET_OPTION; at most 256 bytes fit; seen: option 1 with
 * a 4-byte value). Returns the wrapper result.
 * Both games.
 */
// src: MH2 0x00306C80
// src: MH1 0x00234920
s16 Ave_PppSetOption(s16 option, s16 len, void *src) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->pppOpt.option = option;
    payload->pppOpt.len = len;
    memcpy(payload->pppOpt.data, src, len);
    callResult = Ave_SifCallRpc(AVE_FN_PPP_SET_OPTION, 292, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_NdgInit: AVE TCP network module, Ethernet (NDG) set up.
 * Starts the Ethernet layer of the wrapper (AVE_FN_NDG_INIT). Returns
 * the wrapper result.
 * Both games.
 */
// src: MH2 0x00306D00
// src: MH1 0x002349A0
s16 Ave_NdgInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_NDG_INIT, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_NdgDisp: AVE TCP network module, draw Ethernet (NDG).
 * Stops the Ethernet layer of the wrapper (AVE_FN_NDG_DISP). Returns
 * the wrapper result.
 * Both games.
 */
// src: MH2 0x00306D40
// src: MH1 0x002349E0
s16 Ave_NdgDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_NDG_DISP, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_NdgStart: AVE TCP network module, Ethernet (NDG) start.
 * Starts the Ethernet link in mode phyMode (sent in the
 * first argument word; AVE_FN_NDG_START). Returns the wrapper result.
 * Both games.
 */
// src: MH2 0x00306D80
// src: MH1 0x00234A20
s16 Ave_NdgStart(s16 phyMode) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = phyMode;
    callResult = Ave_SifCallRpc(AVE_FN_NDG_START, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_NdgPolling: AVE TCP network module, Ethernet (NDG) polling.
 * Asks whether the Ethernet link is up (AVE_FN_NDG_POLLING). Returns
 * the wrapper result: nonzero once the link is up (seen: the connect
 * steps wait for nonzero).
 * Both games.
 */
// src: MH2 0x00306DE0
// src: MH1 0x00234A80
s16 Ave_NdgPolling(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_NDG_POLLING, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgFinish: AVE TCP network module, Ethernet (NDG) finish.
   Stops the Ethernet link (AVE_FN_NDG_FINISH). Returns the wrapper result.
   Both games. */
// src: MH2 0x00306E20
// src: MH1 0x00234AC0
s16 Ave_NdgFinish(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_NDG_FINISH, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_DhcpInit: AVE TCP network module, automatic network address (DHCP) set up.
 * Starts the DHCP client of the wrapper (AVE_FN_DHCP_INIT). Returns the
 * wrapper result.
 * Both games.
 */
// src: MH2 0x00306E60
// src: MH1 0x00234B00
s16 Ave_DhcpInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_INIT, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_DhcpDisp: AVE TCP network module, draw automatic network address (DHCP).
 * Stops the DHCP client of the wrapper (AVE_FN_DHCP_DISP). Returns the
 * wrapper result.
 * Both games.
 */
// src: MH2 0x00306EA0
// src: MH1 0x00234B40
s16 Ave_DhcpDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_DISP, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_DhcpTimer: AVE TCP network module, automatic network address (DHCP) timer.
 * Returns the state of the DHCP client (AVE_FN_DHCP_TIMER); seen:
 * the connect steps take 3 as address obtained and negative as failed.
 * Both games.
 */
// src: MH2 0x00307110
// src: MH1 0x00234DB0
s16 Ave_DhcpTimer(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_TIMER, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Gives the leased address back (AVE_FN_DHCP_RELEASE_NB); dhcpArg is sent
 * as given (seen: 5). Returns the wrapper result.
 * Both games.
 */
// src: MH2 0x00307150
// src: MH1 0x00234DF0
s16 Ave_DhcpReleaseNb(s32 address, s32 dhcpArg) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->dhcp.address = address;
    payload->dhcp.dhcpArg = dhcpArg;
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_RELEASE_NB, 40, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsDisp: AVE TCP network module, draw DNS.
   Stops the resolver (AVE_FN_DNS_DISP). Returns the wrapper result.
   Both games. */
// src: MH2 0x00307250
// src: MH1 0x00234EF0
s16 Ave_DnsDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DNS_DISP, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_DnsGetTicket: AVE TCP network module, DNS get ticket.
 * Starts looking up host name name (copied with at most 511
 * characters and always terminated; AVE_FN_DNS_GET_TICKET). Returns the
 * wrapper result: the id of the request for Ave_DnsLookUp and
 * Ave_DnsReleaseTicket, or negative on error.
 * Both games.
 */
// src: MH2 0x00307290
// src: MH1 0x00234F30
s16 Ave_DnsGetTicket(char *name) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    strncpy(payload->dnsName, name, sizeof(payload->dnsName));
    payload->dnsName[sizeof(payload->dnsName) - 1] = 0;
    callResult = Ave_SifCallRpc(AVE_FN_DNS_GET_TICKET, 544, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsReleaseTicket: AVE TCP network module, DNS release ticket.
   Frees DNS request id (AVE_FN_DNS_RELEASE_TICKET). Returns the wrapper result.
   Both games. */
// src: MH2 0x003072F0
// src: MH1 0x00234F90
s16 Ave_DnsReleaseTicket(s16 id) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->dnsLookUp.id = id;
    callResult = Ave_SifCallRpc(AVE_FN_DNS_RELEASE_TICKET, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Ave_DnsLookUp: AVE TCP network module, DNS look up.
 * Asks for the answer to DNS request id (AVE_FN_DNS_LOOK_UP); when the
 * result is not negative stores the address found in *addr. Returns the
 * wrapper result (seen: CpInetDnsLookUp tells -6 and -2 apart from other
 * errors).
 * Both games.
 */
// src: MH2 0x00307340
// src: MH1 0x00234FE0
s16 Ave_DnsLookUp(s16 id, s32 *addr) {
    s16 callResult;
    AvePayload *payload;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->dnsLookUp.id = id;
    callResult = Ave_SifCallRpc(AVE_FN_DNS_LOOK_UP, 40, 40);
    if (0 <= callResult) {
        *addr = payload->dnsLookUp.addr;
    }
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Reads device record number selector from the AVE module
 * (AVE_FN_DG_GET_DEVICE_INFO; the game always asks for record 0) and stores
 * its first three words in *deviceId (which _device_check keeps in the
 * device table), *unk4 and *unk8 (unused by the game), whatever the
 * result. Returns the wrapper result, positive when a record was read.
 * Both games.
 */
// src: MH2 0x00307430
// src: MH1 0x002350D0
s16 Ave_DgGetDeviceInfo(s32 selector, s32 *deviceId, s32 *unk4, s32 *unk8) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = selector;
    callResult = Ave_SifCallRpc(AVE_FN_DG_GET_DEVICE_INFO, 32, 812);
    payload = &SifRpcWork.data;
    *deviceId = payload->devInfo.deviceId;
    *unk4 = payload->devInfo.unk4;
    *unk8 = payload->devInfo.unk8;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/*
 * Tells the AVE module to use the device with this id, the one
 * Ave_DgGetDeviceInfo read (AVE_FN_DG_SELECT_DEVICE). Returns the wrapper
 * result, 0 on success.
 * Both games.
 */
// src: MH2 0x003074C0
// src: MH1 0x00235160
s16 Ave_DgSelectDevice(s32 deviceId) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = deviceId;
    callResult = Ave_SifCallRpc(AVE_FN_DG_SELECT_DEVICE, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}
#endif
