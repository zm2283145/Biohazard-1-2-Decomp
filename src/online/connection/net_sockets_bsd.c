// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | online > connection > net_sockets_bsd.c */
/* BSD-style sockets over AVE's TCP and DNS: inet_addr, socket, connect, send, receive, close, lookups and the lookup
   cache.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_sockets.c. */
#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"
#include "capcom/net_sockets.h"
#include "capcom/libkernl_2.h"

extern s32 Err_no[4], Err_hno[4];   /* the socket layer's errno and h_errno */
extern s32 Fd_tbl[3], Cancel_id[3];
#undef NET_SOCK_MAX
/* match: the file is compiled at -O3 and raised to level 4 here; compiling it all at -O4 instead, or leaving it at 3,
   changes sceNetGlueRecv and sceNetGlueSend. */
#pragma optimization_level 4

#define NET_SOCK_MAX 3   /* Fd_tbl and Cancel_id hold three sockets here (MH2 has eight) */
#undef NET_POLL_TRIES
#define NET_POLL_TRIES 16800   /* the polls a call waits at most (MH2: 3000) */

void *memset(void *p, s32 c, u32 n);

extern s32 gHostCacheNext;

typedef struct HostEnt {
    s8 *h_name;                 /* 0x00 */
    s8 **h_aliases;             /* 0x04 */
    s32 h_addrtype;             /* 0x08 */
    s32 h_length;               /* 0x0C */
    s8 **h_addr_list;           /* 0x10 */
} HostEnt;

typedef struct HostSlot {
    s8 name[256];             /* 0x000 */
    s32 addr;                   /* 0x100 */
    u8 pad104[12];
    s8 *addrList[4];            /* 0x110 */
    HostEnt ent;                /* 0x120 */
} HostSlot;

extern HostSlot gHostCache[8];

s32 atoi(s8 *s);

u32 strlen(s8 *s);

s32 *sceNetGlueGethostbyname(s8 *name);

/*
 * inet_addr(): the dotted-quad address in str, in network order. Returns 0 when str is not
 * one: a run of more than 3 digits, a fourth dot, or any other character.
 * Both games.
 */
// src: MH2 0x00308BC0
// src: MH1-SYM 0x002368E0
s32 ipaddr_from_string(s8 *str) {
    s32 dots = 0;
    s32 digits = 0;
    s8 *cursor;
    u32 i;
    s32 ch;
    u8 oct0;
    u8 oct1;
    u8 oct2;
    u8 oct3;

    for (cursor = str; (ch = *cursor); cursor++) {
        if (ch >= '0' && ch <= '9') {
            if (++digits == 4) {
                return 0;
            }
        } else if (ch == '.') {
            if (++dots == 4) {
                return 0;
            }
            digits = 0;
        } else {
            return 0;
        }
    }
    i = 0;
    oct0 = atoi(str);
    for (; i < strlen(str) && str[i] != '.'; i++) {
    }
    if (i < strlen(str)) {
        i++;
    }
    oct1 = atoi(str + i);
    for (; i < strlen(str) && str[i] != '.'; i++) {
    }
    if (i < strlen(str)) {
        i++;
    }
    oct2 = atoi(str + i);
    for (; i < strlen(str) && str[i] != '.'; i++) {
    }
    if (i < strlen(str)) {
        i++;
    }
    oct3 = atoi(str + i);
    return ((oct3 << 24) & 0xFF000000) | (((oct2 << 16) & 0xFF0000) | ((oct0 & 0xFF) | ((oct1 << 8) & 0xFF00)));
}

/*
 * The address of host, in network order: a dotted address directly, otherwise a DNS lookup
 * (sceNetGlueGethostbyname). Returns -1 when the lookup fails.
 * Both games.
 */
// src: MH2 0x00309460
// src: MH1-SYM 0x00237180
s32 sceNetGlueInetAddr(s8 *host) {
    HostEnt *hent;
    s32 inetAddr;
    u8 *addrBytes;

    inetAddr = ipaddr_from_string(host);
    if (inetAddr != 0) {
        return inetAddr;
    }
    hent = (HostEnt *)sceNetGlueGethostbyname(host);
    if (hent == NULL) {
        return -1;
    }
    addrBytes = (u8 *)hent->h_addr_list[0];
    return ((addrBytes[3] << 24) & 0xFF000000) |
           (((addrBytes[2] << 16) & 0xFF0000) | (addrBytes[0] | ((addrBytes[1] << 8) & 0xFF00)));
}

/* Empties the cache of the last eight host names sceNetGlueGethostbyname looked up, holding the socket lock.
   Both games. */
// src: MH2 0x00309A90
// src: MH1 0x002377B0
void CpInetHttpResolvCacheInitialize(void) {
    wait_http_static_sema();
    memset(gHostCache, 0, 2464U);
    gHostCacheNext = 0;
    signal_http_static_sema();
}

/* Returns the address of the socket error number.
   Both games. */
// src: MH1 0x00236B50
s32 *__sceNetGlueErrnoLoc(void) {
    return Err_no;
}

/* Returns the address of the host lookup error number.
   Both games. */
// src: MH1 0x00236B60
s32 *__sceNetGlueHErrnoLoc(void) {
    return Err_hno;
}

/* Does nothing and returns -1: aborting a lookup is not supported.
   Both games. */
// src: MH1 0x00236C50
s32 sceNetGlueAbortResolver(void) {
    return -1;
}

/* Does nothing and returns 0.
   Both games. */
// src: MH1 0x00237790
s32 sceNetGlueThreadInit(void) {
    return 0;
}

/* Does nothing and returns 0.
   Both games. */
// src: MH1 0x002377A0
s32 sceNetGlueThreadTerminate(void) {
    return 0;
}

typedef struct SockAddr {
    u8 len;                     /* 0x0 */
    u8 family;                  /* 0x1 */
    u16 port;                   /* 0x2 */
    u32 addr;                   /* 0x4 */
} SockAddr;

s32 strncmp(s8 *a, s8 *b, s32 n);
s16 Ave_DnsGetTicket(char *name);

// src: MH2 src/sub_main/net_sockets.c sceNetGlueAbort
/*
 * Asks for socket fd to be cancelled: the next
 * wait in sceNetGlueConnect, sceNetGlueRecv or sceNetGlueGethostbyname fails with ECONNABORTED. Returns 0,
 * or -1 for a bad or free socket.
 * Both games.
 */
s32 sceNetGlueAbort(s32 fd) {
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        return -1;
    }
    wait_http_static_sema();
    if (Fd_tbl[fd] == NET_SOCK_OPENED) {
        Cancel_id[fd] = 1;
        signal_http_static_sema();
        return 0;
    }
    signal_http_static_sema();
    if (Fd_tbl[fd] < 0) {
        return -1;
    }
    wait_http_static_sema();
    Cancel_id[fd] = 1;
    signal_http_static_sema();
    return 0;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueSocket
/*
 * socket(): takes a free one of the three socket slots and marks it opened. domain is
 * ignored. Returns the slot, or -1 with EINVAL (type other than stream) or ENOMEM
 * (all 3 slots in use).
 * Both games.
 */
s32 sceNetGlueSocket(s32 domain, s32 type) {
    s32 i;

    if (type != 1) {
        Err_no[0] = NET_EINVAL;
        return -1;
    }
    wait_http_static_sema();
    for (i = 0; i < NET_SOCK_MAX; i++) {
        if (Fd_tbl[i] == NET_SOCK_FREE) {
            break;
        }
    }
    if (i == NET_SOCK_MAX) {
        Err_no[0] = NET_ENOMEM;
        signal_http_static_sema();
        return -1;
    }
    Fd_tbl[i] = NET_SOCK_OPENED;
    signal_http_static_sema();
    return i;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueConnect
/*
 * connect(): opens an AVE TCP connection for socket fd and polls it (at most
 * 16800 times, waiting between polls) while AVE's state is 2 or 3. Returns 0 if the state is then 4, connected
 * (NET_TCP_STATE_CONNECTED), or -1 with errno EBADF, EHOSTUNREACH (open failed), ECONNABORTED (sceNetGlueAbort) or
 * ECONNRESET.
 * Both games.
 */
s32 sceNetGlueConnect(s32 fd, SockAddr *addr, s32 addrLen) {
    s16 state;
    u16 sendSpace;
    s16 recvLen;
    s32 handle;
    s16 i;

    state = 0;
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    if (Fd_tbl[fd] != NET_SOCK_OPENED) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    handle = Ave_TcpOpen(addr->addr, addr->port, 0);
    if (handle < 0) {
        Err_no[0] = NET_EHOSTUNREACH;
        return -1;
    }
    wait_http_static_sema();
    Fd_tbl[fd] = handle;
    signal_http_static_sema();
    i = 0;
    while (i++ < NET_POLL_TRIES) {
        wait_http_static_sema();
        if (Cancel_id[fd] == 1) {
            Cancel_id[fd] = -1;
            Err_no[0] = NET_ECONNABORTED;
            signal_http_static_sema();
            return -1;
        }
        signal_http_static_sema();
        if (Ave_TcpStat(Fd_tbl[fd], (u16 *)&state, &sendSpace, (u16 *)&recvLen) < 0) {
            Err_no[0] = NET_ECONNRESET;
            return -1;
        }
        if (state != 2 && state != 3) {
            break;
        }
        http_wait_thread();
    }
    if (state != 4) {
        Err_no[0] = NET_ECONNRESET;
        return -1;
    }
    return 0;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueGethostbyname
/* gethostbyname(): from the cache, or a DNS request polled (until it answers, fails
 * or a socket is closed) whose answer is cached; the hostent, or NULL with the lookup error in h_errno.
 * The two labels are Monster Hunter 2's: a cache hit and a new answer share the hostent set-up (found), and every
 * failure shares the unlock (fail).
 * match: the two gotos. With a break on a cache hit and a return at each failure it is 162 instructions, not 156.
 * Both games. */
s32 *sceNetGlueGethostbyname(s8 *name) {
    s16 i;
    s16 dnsId;
    s16 res;
    s16 k;
    HostSlot *slot;

    wait_http_static_sema();
    for (i = 0, slot = gHostCache; i < 8; i++, slot++) {
        if (strncmp(slot->name, name, 256) == 0) {
            goto found;
        }
    }
    slot = &gHostCache[gHostCacheNext];
    dnsId = Ave_DnsGetTicket((char *)name);
    switch (dnsId) {
    case AVE_ERR_RPC:
    case -1:
        Err_hno[0] = -1;
        goto fail;
    }
    signal_http_static_sema();
    for (;;) {
        wait_http_static_sema();
        for (k = 0; k < NET_SOCK_MAX; k++) {
            if (Cancel_id[k] == 1) {
                Cancel_id[k] = -1;
                Ave_DnsReleaseTicket(dnsId);
                Err_hno[0] = NET_ECONNABORTED;
                goto fail;
            }
        }
        res = Ave_DnsLookUp(dnsId, &slot->addr);
        switch (res) {
        case -6:
        case -1:
            Ave_DnsReleaseTicket(dnsId);
            Err_hno[0] = 1;
            goto fail;
        case AVE_DNS_PENDING:
            break;
        }
        if (0 < res) {
            Ave_DnsReleaseTicket(dnsId);
            signal_http_static_sema();
            break;
        }
        signal_http_static_sema();
        http_wait_thread();
    }
    wait_http_static_sema();
    strncpy((char *)slot->name, (char *)name, 256);
    gHostCacheNext++;
    gHostCacheNext %= 8;
found:
    slot->ent.h_aliases = NULL;
    slot->ent.h_addrtype = 2;
    slot->ent.h_length = 4;
    slot->addrList[0] = (s8 *)&slot->addr;
    slot->ent.h_addr_list = slot->addrList;
    signal_http_static_sema();
    return (s32 *)&slot->ent;
fail:
    signal_http_static_sema();
    return NULL;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueRecv
/*
 * recv(): polls until data is waiting or the peer has closed, then reads at most
 * len bytes. Returns the count (0 at end of stream), or -1 with errno EBADF, ECONNABORTED
 * (sceNetGlueAbort) or ECONNRESET. AVE's state 4 is connected (NET_TCP_STATE_CONNECTED); in states 5 and -1
 * (AVE_TCP_STATE_NONE) what is waiting is still read, and the count is 0 when nothing is.
 * Both games.
 */
s32 sceNetGlueRecv(s32 fd, void *buf, u32 len) {
    s16 state;
    u16 sendSpace;
    s16 avail;
    s16 i;
    s16 got;

    state = 0;
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    if (Fd_tbl[fd] < 0) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    for (;;) {
        wait_http_static_sema();
        if (Cancel_id[fd] == 1) {
            Cancel_id[fd] = -1;
            Err_no[0] = NET_ECONNABORTED;
            signal_http_static_sema();
            return -1;
        }
        signal_http_static_sema();
        i = 0;
        while (i++ < NET_POLL_TRIES) {
            if (Ave_TcpStat(Fd_tbl[fd], (u16 *)&state, &sendSpace, (u16 *)&avail) < 0) {
                Err_no[0] = NET_ECONNRESET;
                return -1;
            }
            if (state != 2 && state != 3) {
                break;
            }
            http_wait_thread();
        }
        if (state == 5) {
            if (avail == 0) {
                break;
            }
        } else if (state == -1) {
            if (avail == 0) {
                break;
            }
        } else if (state != 4) {
            Err_no[0] = NET_ECONNRESET;
            return -1;
        }
        if (0 < avail) {
            break;
        }
        http_wait_thread();
    }
    if (avail == 0) {
        got = 0;
    } else {
        if (avail < len) {
            len = avail;
        }
        got = Ave_TcpRecv(Fd_tbl[fd], buf, (s16)len);   /* match: the length goes in as 16 bits */
        if (got < 0) {
            Err_no[0] = NET_ECONNRESET;
            return -1;
        }
        if ((state == 5 || state == -1) && got == len && got == avail) {
            Err_no[0] = NET_ECONNRESET;
        }
    }
    return got;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueSend
/*
 * send(): polls (at most 16800 times, waiting between polls) while the socket is busy (state 2 or 3),
 * then sends len bytes. Returns len, or -1 with errno EBADF or ECONNRESET.
 * Both games.
 */
s64 sceNetGlueSend(s32 fd, void *data, u32 len) {
    s16 state;
    u16 sendSpace;
    s16 recvLen;
    s16 i;
    s32 *handle;

    state = 0;
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    handle = &Fd_tbl[fd];
    if (*handle < 0) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    i = 0;
    while (i++ < NET_POLL_TRIES) {
        if (Ave_TcpStat(*handle, (u16 *)&state, &sendSpace, (u16 *)&recvLen) < 0) {
            Err_no[0] = NET_ECONNRESET;
            return -1;
        }
        if (state != 2 && state != 3) {
            break;
        }
        http_wait_thread();
    }
    if ((s16)Ave_TcpSend(*handle, data, len) < 0) {   /* match: read as 16 bits, like CpInetTcpSend */
        Err_no[0] = NET_ECONNRESET;
        return -1;
    }
    return len;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueShutdown
/*
 * close(): aborts and deletes fd's AVE TCP connection, and just frees a socket that never
 * connected. Returns 0, or -1 with EBADF for a bad or free socket.
 * Both games.
 */
s32 sceNetGlueShutdown(s32 fd) {
    s32 *handle;

    if (fd < 0 || fd >= NET_SOCK_MAX) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    wait_http_static_sema();
    handle = &Fd_tbl[fd];
    if (*handle == NET_SOCK_OPENED) {
        *handle = -1;
        Cancel_id[fd] = -1;
        signal_http_static_sema();
        return 0;
    }
    signal_http_static_sema();
    if (*handle < 0) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    wait_http_static_sema();
    Ave_TcpAbort(Fd_tbl[fd]);
    Ave_TcpDelete(Fd_tbl[fd]);
    Fd_tbl[fd] = NET_SOCK_FREE;
    Cancel_id[fd] = -1;
    signal_http_static_sema();
    return 0;
}
