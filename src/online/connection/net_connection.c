/* BOTH GAMES | online > connection > net_connection.c */
/* The network connection state machine's device check and message handlers.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_connection.c. */

#include "capcom/common_9.h"
#include "capcom/yn.h"                /* NetDevice */
#include "capcom/net_tcp.h"
#include "capcom/arena.h"
#include "capcom/net_connection.h"

void *memset(void *p, s32 c, u32 n);

extern s32 gNetHostCacheNext;

extern NetDevice *CurDevice;

typedef struct HostEntry {
    s8 name[256];             /* 0x000 */
    s32 addr;                   /* 0x100 */
} HostEntry;

extern HostEntry gNetHostCache[8];

typedef s32 (*NetMsgFn)(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2,
                        s8 *err);

u32 parse_ipv4_string(const char *s);
int strncmp(const char *a, const char *b, u32 n);
void *strncpy(void *dst, const void *src, u32 n);
s32 CpInetDnsGetTicket(const char *name);
void CpInetDnsReleaseTicket(s32 ticket);
extern s16 D_0023BC5C;    /* the DNS query's ticket */
extern char lit_365_0036CF10[33];   /* "%03x NETR:%02d %02d %02d  ERR:%d" */
extern NetMsgFn gNetMsgHandlers[4];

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
        D_0023BC5C = CpInetDnsGetTicket(name);
        if (D_0023BC5C == -1) {
            return -1;
        }
        (*state)++;
        *timer = 0;
        break;
    case 1:
        r = CpInetDnsLookUp(D_0023BC5C, &ip);
        switch (r) {
        case -3:
            return 0;
        default:
        case -2:
        case -1:
            CpInetDnsReleaseTicket(D_0023BC5C);
            *state = 0;
            *timer = 0;
            return -1;
        case 1:
            CpInetDnsReleaseTicket(D_0023BC5C);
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
