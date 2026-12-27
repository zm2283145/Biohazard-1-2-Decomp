#ifndef AVE_H
#define AVE_H

#include "capcom/common_9.h"

/*
 * NETWORK: the EE side of the AVE TCP wrapper, an IOP module reached by
 * SIF RPC. Each Ave* function fills the shared AveWrapBuf, sends it as
 * one AVE_FN_* call and reads the reply back from the same buffer.
 */

/*
 * The IOP wrapper's call numbers (Ave_SifCallRpc's first argument), each
 * named for the wrapper function that sends it. Where Capcom's function
 * name is known (Monster Hunter's symbols), the constant uses its words.
 */
#define AVE_FN_IFCONFIG                0x01
#define AVE_FN_IFDOWN                  0x02
#define AVE_FN_SET_OPT                 0x03
#define AVE_FN_GET_OPT                 0x04
#define AVE_FN_TCP_INITIALIZE          0x05
#define AVE_FN_TCP_TERMINATE           0x06
#define AVE_FN_TCP_OPEN                0x07
#define AVE_FN_TCP_CLOSE               0x0B
#define AVE_FN_TCP_ABORT               0x0D
#define AVE_FN_TCP_STAT                0x0F
#define AVE_FN_TCP_SEND                0x10
#define AVE_FN_TCP_RECV                0x13
#define AVE_FN_TCP_DELETE              0x16
#define AVE_FN_ROUTE_ADD               0x1E
#define AVE_FN_ROUTE_DEL               0x1F
#define AVE_FN_PPP_INIT                0x21
#define AVE_FN_PPP_DISP                0x22
#define AVE_FN_PPP_START               0x23
#define AVE_FN_PPP_FINISH              0x24
#define AVE_FN_PPP_STATUS              0x25
#define AVE_FN_PPP_GET_USB_DEVICE_ID   0x26
#define AVE_FN_PPP_SET_OPTION          0x27
#define AVE_FN_NDG_INIT                0x29
#define AVE_FN_NDG_DISP                0x2A
#define AVE_FN_NDG_START               0x2B
#define AVE_FN_NDG_POLLING             0x2C
#define AVE_FN_NDG_FINISH              0x2D
#define AVE_FN_DHCP_INIT               0x2E
#define AVE_FN_DHCP_DISP               0x2F
#define AVE_FN_DHCP_GET_DNS            0x30
#define AVE_FN_DHCP_GET_GATEWAY        0x31
#define AVE_FN_DHCP_REQUEST_NB         0x36
#define AVE_FN_DHCP_GET_IF_INFO        0x37
#define AVE_FN_DHCP_TIMER              0x38
#define AVE_FN_DHCP_RELEASE_NB         0x3A
#define AVE_FN_DNS_INIT                0x3B
#define AVE_FN_DNS_DISP                0x3C
#define AVE_FN_DNS_GET_TICKET          0x3D
#define AVE_FN_DNS_RELEASE_TICKET      0x3E
#define AVE_FN_DNS_LOOK_UP             0x3F
#define AVE_FN_DG_GET_DEVICE_INFO_NUM  0x46
#define AVE_FN_DG_GET_DEVICE_INFO      0x47
#define AVE_FN_DG_SELECT_DEVICE        0x48
#define AVE_FN_DG_GET_OPTION           0x4A

#define AVE_WRAP_RPC_ID 0x01270030  /* the SIF RPC server of the IOP wrapper (Ave_SifBindRpc) */
#define AVE_ERR_RPC (-0x21)         /* the RPC call failed, or a call is still running */
#define AVE_DNS_PENDING (-2)        /* Ave_DnsLookUp: no answer yet */
#define AVE_TCP_STATE_NONE (-1)     /* Ave_TcpStat's state -1 */
#define AVE_TCP_CHUNK_MAX 0x3CA     /* the most bytes one Ave_TcpSend piece or Ave_TcpRecv call carries */

/* The connection settings CpInetPppStart builds and Ave_PppStart sends. */
typedef struct AveConfig {
    u8 unk0;            /* 0x00: always 1 */
    u8 phyMode;         /* 0x01: the Ethernet link mode; sent as arg[0] */
    s16 authFlag;       /* 0x02: the dial settings' flag, 0 or 1; prot_00 swaps it on a redial */
    char *chat0;        /* 0x04: the modem's first chat script */
    char *chat1;        /* 0x08: the modem's second chat script */
    char *confText;     /* 0x0C: a text after the chat scripts, always empty */
    char *authName;     /* 0x10: the account name */
    char *authKey;      /* 0x14: the account's password */
    char *authText;     /* 0x18: the authentication text, emptied unless the kind is 1 */
    s16 modemOpt[5];    /* 0x1C: the five modem options, each mapped to the wrapper's values */
    u8 isPppoe;         /* 0x26: 1 for PPPoE; sent as arg[1] */
    u8 lineMode;        /* 0x27: the line mode, 0 to 3 sent as 0, 1, 2, 4; sent as arg[2] */
} AveConfig;

/* Ave_PppStart's payload: AveConfig with its strings copied in. */
typedef struct AveConfigArgs {
    s16 unk0;               /* 0x000: AveConfig.unk0 */
    s16 authFlag;           /* 0x002 */
    char chat0[0x100];      /* 0x004 */
    char chat1[0x100];      /* 0x104 */
    char confText[0x40];    /* 0x204 */
    char authName[0x40];    /* 0x244 */
    char authKey[0x40];     /* 0x284 */
    char authText[0x40];    /* 0x2C4 */
    s16 modemOpt[5];        /* 0x304 */
} AveConfigArgs;

/* The DNS part of AveInfo. */
typedef struct AveInfoSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;               /* 0x08: copied out by CpInetPppGetDns; nothing reads it */
    s32 unkC;               /* 0x0C: the same */
    s32 primaryDns;         /* 0x10 */
    s32 secondaryDns;       /* 0x14 */
} AveInfoSub;

/* The connection's status, Ave_PppStatus's reply. */
typedef struct AveInfo {
    s32 unk0;               /* 0x00: copied out; nothing reads it */
    s32 localAddr;          /* 0x04: the address the connection was given */
    s16 phase;              /* 0x08: 0-9, 4 = up */
    s16 unkA;
    s32 speed;              /* 0x0C: the link speed (bps) */
    s16 unk10;              /* 0x10: copied out; nothing reads it */
    s16 error;              /* 0x12: why the connection went down, 0-13 */
    AveInfoSub sub;         /* 0x14 */
} AveInfo;

/* The payload of a call (AveWrapBuf.data): one member for each call's layout. */
typedef union AvePayload {
    struct {                /* Ave_Ifconfig, and Ave_DhcpGetIfInfo's reply */
        s32 address;
        s32 netmask;
        s32 broadcast;
    } ifAddr;
    struct {                /* Ave_SetOpt, Ave_GetOpt */
        s16 sock;
        s16 option;
        s16 len;
        u8 data[0x100];
    } tcpOpt;
    struct {                /* Ave_TcpOpen */
        s32 addr;
        u16 port;
        u16 openArg;
    } tcpOpen;
    struct {                /* Ave_TcpStat: the socket, and the reply's fields */
        s16 sock;
        u16 state;
        u16 unk4;
        u16 sendSpace;
        u16 recvLen;
    } tcpStatus;
    struct {                /* Ave_TcpSend, Ave_TcpRecv, and the socket of Ave_TcpAbort and Ave_TcpDelete */
        s16 sock;
        s16 len;
        u8 data[AVE_TCP_CHUNK_MAX];
    } tcpIo;
    struct {                /* Ave_RouteAdd, Ave_RouteDel */
        s32 dest;
        s32 gateway;
    } route;
    AveConfigArgs pppConfig;    /* Ave_PppStart */
    AveInfo pppStatus;          /* Ave_PppStatus's reply */
    s32 usbDeviceId;            /* Ave_PppGetUsbDeviceId's reply */
    struct {                /* Ave_PppSetOption */
        s16 option;
        s16 len;
        u8 data[0x100];
    } pppOpt;
    struct {                /* Ave_DnsInit, and Ave_DhcpGetDns's reply */
        char domain[0x100];
        s32 primaryDns;
        s32 secondaryDns;
    } dns;
    s32 router;                 /* Ave_DhcpGetGateway's reply */
    struct {                /* Ave_DhcpRequestNb, Ave_DhcpReleaseNb */
        s32 address;
        s32 dhcpArg;
    } dhcp;
    struct {                /* Ave_DhcpRequestNb in File 1: the second word sits 16 bytes on */
        s32 address;
        s32 unk4[3];
        s32 dhcpArg;
    } dhcpF1;
    char dnsName[0x200];        /* Ave_DnsGetTicket */
    struct {                /* Ave_DnsReleaseTicket, Ave_DnsLookUp */
        s16 id;
        s16 pad2;
        s32 addr;           /* the reply's address */
    } dnsLookUp;
    struct {                /* Ave_DgGetDeviceInfo's reply: a device record (the game keeps only its id) */
        s32 deviceId;
        s32 unk4;
        s32 unk8;
    } devInfo;
    struct {                /* Ave_DgGetOption */
        s32 option;
        s32 len;
        u8 data[0x100];
    } ifOpt;
    u8 raw[0x3E4];
} AvePayload;

/*
 * The buffer of every call, sent to the wrapper and overwritten by its
 * reply. A call's sizes count the 28 bytes before the payload.
 */
typedef struct AveWrapBuf {
    s32 arg[3];             /* 0x00: the call's argument words */
    u8 unkC[0xC];
    union {
        s32 len;            /* Ave_TcpRecv: the bytes received */
        s16 code;           /* the call's result: negative is an error */
    } result;               /* 0x18 */
    AvePayload data;        /* 0x1C */
} AveWrapBuf;

#ifdef VERSION_F1_US
/*
 * The US and PAL builds talk to an earlier wrapper module. Its call numbers differ from 0x1C on, what is sent
 * (SifRpcSend) and what comes back (SifRpcRecv) are two buffers, and Ave_SifCallRpc takes both and returns
 * sceSifCallRpc's own result: each function reads the wrapper's result from the reply.
 */
#undef AVE_WRAP_RPC_ID
#define AVE_WRAP_RPC_ID 0x01270110
#undef AVE_FN_TCP_ABORT
#define AVE_FN_TCP_ABORT               0x0C
#undef AVE_FN_TCP_DELETE
#define AVE_FN_TCP_DELETE              0x4A
#undef AVE_FN_ROUTE_ADD
#define AVE_FN_ROUTE_ADD               0x1C
#undef AVE_FN_ROUTE_DEL
#define AVE_FN_ROUTE_DEL               0x1D
#undef AVE_FN_PPP_INIT
#define AVE_FN_PPP_INIT                0x1F
#undef AVE_FN_PPP_DISP
#define AVE_FN_PPP_DISP                0x20
#undef AVE_FN_PPP_START
#define AVE_FN_PPP_START               0x21
#undef AVE_FN_PPP_FINISH
#define AVE_FN_PPP_FINISH              0x22
#undef AVE_FN_PPP_STATUS
#define AVE_FN_PPP_STATUS              0x23
#undef AVE_FN_PPP_GET_USB_DEVICE_ID
#define AVE_FN_PPP_GET_USB_DEVICE_ID   0x24
#undef AVE_FN_PPP_SET_OPTION
#define AVE_FN_PPP_SET_OPTION          0x25
#undef AVE_FN_NDG_INIT
#define AVE_FN_NDG_INIT                0x27
#undef AVE_FN_NDG_DISP
#define AVE_FN_NDG_DISP                0x28
#undef AVE_FN_NDG_START
#define AVE_FN_NDG_START               0x29
#undef AVE_FN_NDG_POLLING
#define AVE_FN_NDG_POLLING             0x53
#undef AVE_FN_NDG_FINISH
#define AVE_FN_NDG_FINISH              0x2A
#undef AVE_FN_DHCP_INIT
#define AVE_FN_DHCP_INIT               0x2B
#undef AVE_FN_DHCP_DISP
#define AVE_FN_DHCP_DISP               0x2C
#undef AVE_FN_DHCP_GET_DNS
#define AVE_FN_DHCP_GET_DNS            0x2D
#undef AVE_FN_DHCP_GET_GATEWAY
#define AVE_FN_DHCP_GET_GATEWAY        0x2E
#undef AVE_FN_DHCP_REQUEST_NB
#define AVE_FN_DHCP_REQUEST_NB         0x33
#undef AVE_FN_DHCP_GET_IF_INFO
#define AVE_FN_DHCP_GET_IF_INFO        0x34
#undef AVE_FN_DHCP_TIMER
#define AVE_FN_DHCP_TIMER              0x35
#undef AVE_FN_DHCP_RELEASE_NB
#define AVE_FN_DHCP_RELEASE_NB         0x37
#undef AVE_FN_DNS_INIT
#define AVE_FN_DNS_INIT                0x38
#undef AVE_FN_DNS_DISP
#define AVE_FN_DNS_DISP                0x39
#undef AVE_FN_DNS_GET_TICKET
#define AVE_FN_DNS_GET_TICKET          0x3A
#undef AVE_FN_DNS_RELEASE_TICKET
#define AVE_FN_DNS_RELEASE_TICKET      0x3B
#undef AVE_FN_DNS_LOOK_UP
#define AVE_FN_DNS_LOOK_UP             0x3C
#undef AVE_FN_DG_GET_DEVICE_INFO_NUM
#define AVE_FN_DG_GET_DEVICE_INFO_NUM  0x4D
#undef AVE_FN_DG_GET_DEVICE_INFO
#define AVE_FN_DG_GET_DEVICE_INFO      0x4E
#undef AVE_FN_DG_SELECT_DEVICE
#define AVE_FN_DG_SELECT_DEVICE        0x4F
#undef AVE_FN_DG_GET_OPTION
#define AVE_FN_DG_GET_OPTION           0x50

/* Ave_PppStart's payload in these builds: the two flags and five texts. */
typedef struct AveUsConfigArgs {
    s16 alwaysOne;          /* the one caller passes 1; what it selects is not known */
    s16 authFlag;
    char text[5][0x100];
} AveUsConfigArgs;

extern AveWrapBuf SifRpcSend;   /* US File 1: 0x346900 */
extern AveWrapBuf SifRpcRecv;   /* US File 1: 0x345900 */

int Ave_SifCallRpc(int cmd, void *send, int ssize, void *recv, int rsize);
#define AVE_US_CALL(cmd, ssize, rsize) Ave_SifCallRpc(cmd, &SifRpcSend, ssize, &SifRpcRecv, rsize)

s32 Ave_SifUnBindRpc(void);
s32 Ave_SifCallRpcEnd(void);
void Ave_SifCallRpcSemaWait(void);
void Ave_SifCallRpcSemaSignal(void);
s16 Ave_TcpInitialize(void);
s16 Ave_TcpTerminate(void);
s16 Ave_Ifconfig(s32 address, s32 netmask, s32 broadcast);
s16 Ave_Ifdown(void);
s16 Ave_TcpOpen(s32 addr, u16 port, u16 openArg);
s16 Ave_TcpAbort(s16 sock);
s16 Ave_TcpStat(s16 sock, u16 *state, u16 *sendSpace, u16 *recvLen);
int Ave_TcpSend(s16 sock, u8 *data, s16 len);
int Ave_TcpRecv(s16 sock, void *buf, int len);
s16 Ave_TcpDelete(s16 sock);
s16 Ave_RouteAdd(s32 dest, s32 gateway);
s16 Ave_RouteDel(s32 dest, s32 gateway);
s16 Ave_PppInit(void);
s16 Ave_PppDisp(void);
s16 Ave_PppStart(s16 alwaysOne, s16 authFlag, char *confText, char *authName, char *authKey, char *authText,
                 char *chat0, s16 isPppoe, s32 phyMode, s16 lineMode);
s16 Ave_PppFinish(void);
s16 Ave_PppStatus(AveInfo *out);
s16 Ave_PppGetUsbDeviceId(s32 *out);
s16 Ave_NdgInit(void);
s16 Ave_NdgDisp(void);
s16 Ave_NdgStart(s32 phyMode);
s16 Ave_NdgPolling(void);
s16 Ave_NdgFinish(void);
s16 Ave_DhcpInit(void);
s16 Ave_DhcpDisp(void);
s16 Ave_DhcpGetDns(char *domain, s32 *primaryDns, s32 *secondaryDns);
s16 Ave_DhcpGetGateway(s32 *out);
s16 Ave_DhcpRequestNb(s32 address, s32 dhcpArg);
s16 Ave_DhcpGetIfInfo(s32 *address, s32 *netmask, s32 *broadcast);
s16 Ave_DhcpTimer(void);
s16 Ave_DhcpReleaseNb(s32 address, s32 dhcpArg);
s16 Ave_DnsInit(char *domain, s32 primaryDns, s32 secondaryDns);
s16 Ave_DnsDisp(void);
s16 Ave_DnsReleaseTicket(s16 id);
s16 Ave_DnsLookUp(s16 id, s32 *addr);
s16 Ave_DgGetDeviceInfoNum(s32 *out);
s16 Ave_DgGetDeviceInfo(void *dst, s32 count);
s16 Ave_DgSelectDevice(s32 deviceId);
s16 Ave_DgGetOption(void);
#else
s32 Ave_SifUnBindRpc(void);
s16 Ave_SifCallRpc(int cmd, int ssize, int rsize);
s16 Ave_SifCallRpcNb(int cmd, int ssize, int rsize);
s32 Ave_SifCallRpcEnd(void);
void Ave_SifCallRpcSemaWait(void);
void Ave_SifCallRpcSemaSignal(void);
s16 Ave_TcpInitialize(s32 ifFlag, s32 ifKind);
s16 Ave_TcpTerminate(void);
s16 Ave_Ifconfig(s32 address, s32 netmask, s32 broadcast);
s16 Ave_Ifdown(void);
s16 Ave_SetOpt(s16 sock, s16 option, s16 len, void *src);
s16 Ave_GetOpt(s16 sock, s16 option, s16 len, void *dst);
s16 Ave_TcpOpen(s32 addr, u16 port, u16 openArg);
s16 Ave_TcpAbort(s16 sock);
s16 Ave_TcpStat(s16 sock, u16 *state, u16 *sendSpace, u16 *recvLen);
int Ave_TcpSend(s16 sock, u8 *data, s16 len);
int Ave_TcpRecv(s16 sock, void *buf, int len);
s16 Ave_TcpDelete(s16 sock);
s16 Ave_RouteAdd(s32 dest, s32 gateway);
s16 Ave_RouteDel(s32 dest, s32 gateway);
s16 Ave_PppInit(void);
s16 Ave_PppDisp(void);
s16 Ave_PppStart(AveConfig *settings);
s16 Ave_PppFinish(void);
s16 Ave_PppStatus(AveInfo *out);
s16 Ave_PppGetUsbDeviceId(s32 *out);
s16 Ave_NdgInit(void);
s16 Ave_NdgDisp(void);
s16 Ave_NdgStart(s16 phyMode);
s16 Ave_NdgPolling(void);
s16 Ave_NdgFinish(void);
s16 Ave_DhcpInit(void);
s16 Ave_DhcpDisp(void);
s16 Ave_DhcpGetDns(char *domain, s32 *primaryDns, s32 *secondaryDns);
s16 Ave_DhcpGetGateway(s32 *out);
s32 Ave_DhcpRequestNb(s32 address, s32 dhcpArg);
s16 Ave_DhcpGetIfInfo(s32 *address, s32 *netmask, s32 *broadcast);
s16 Ave_DhcpTimer(void);
s16 Ave_DhcpReleaseNb(s32 address, s32 dhcpArg);
s16 Ave_DnsInit(char *domain, s32 primaryDns, s32 secondaryDns);
s16 Ave_DnsDisp(void);
s16 Ave_DnsReleaseTicket(s16 id);
s16 Ave_DnsLookUp(s16 id, s32 *addr);
s16 Ave_DgGetDeviceInfoNum(s32 *out);
s16 Ave_DgGetDeviceInfo(s32 selector, s32 *deviceId, s32 *unk4, s32 *unk8);
s16 Ave_DgSelectDevice(s32 deviceId);
s16 Ave_DgGetOption(s32 option, s32 len, void *dst);
#endif

#endif /* AVE_H */
