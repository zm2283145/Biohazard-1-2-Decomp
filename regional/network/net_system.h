/* The US and PAL network library: memory, waiting, time, byte order and sockets.
   The sockets follow the usual Unix interface on top of the game's own TCP and UDP client. */
#ifndef REGIONAL_NETWORK_NET_SYSTEM_H
#define REGIONAL_NETWORK_NET_SYSTEM_H

#include "regional/network/net_buffer.h"

typedef long s64;

typedef struct NetWait {
    s32 seconds;
    s32 nanoseconds;
} NetWait;

typedef struct NetTime {
    s64 seconds;
    s64 microseconds;
} NetTime;

typedef struct NetSocketAddress {
    u16 family;
    u16 port;
    u32 address __attribute__((packed));
    u8 zero[8];
} NetSocketAddress;

enum { NET_FAMILY = 2 };
enum { NET_TCP = 1, NET_UDP = 2, NET_NO_SOCKET = 0xFFFF };
enum { NET_COUNT_WAITING = 0x71045EAD };

enum {
    NET_SOCKET_OPEN = 0x7F,
    NET_SOCKET_IDLE = 0xFF0,
    NET_SOCKET_CONNECTING = 0xFF1,
    NET_SOCKET_SENDING = 0xFF2,
    NET_SOCKET_CLOSING = 0xFF3,
    NET_SOCKET_HAS_DATA = 0xFF4,
    NET_SOCKET_LISTENING = 0xFF5,
    NET_SOCKET_HAS_CALLER = 0xFF6,
    NET_SOCKET_UNUSED = 0xFFFF
};

/* The C library's error numbers. */
enum {
    NET_EBADF = 9,
    NET_EFAULT = 14,
    NET_EINVAL = 22,
    NET_EPFNOSUPPORT = 96,
    NET_EPROTOTYPE = 107,
    NET_ENOTSOCK = 108,
    NET_ENOPROTOOPT = 109,
    NET_EADDRNOTAVAIL = 125
};

#define NET_SOCKET_COUNT 64

typedef struct NetSocket {
    s16 handle;
    u16 type;
    u16 state;
    NetList received;
    u32 address;
    s32 port;
} NetSocket;

typedef struct NetSocketSet {
    s64 bits[1];
} NetSocketSet;

#define NET_SET_HAS(set, n) ((s32)(((set)->bits[(n) / 64U] >> ((n) % 64U)) & 1))
#define NET_SET_CLEAR(set, n) ((set)->bits[(n) / 64U] &= ~((s64)1 << ((n) % 64U)))

s32 Net_Sleep(NetWait *wait, NetWait *left);
s32 Net_GetTime(NetTime *time, void *zone);
void Net_StartSockets(char **options);
void Net_SetSocketPool(NetPool *pool, char **options);
s32 Net_Socket(s32 family, s32 type, s32 protocol);
s32 Net_Connect(s32 socket, NetSocketAddress *address, s32 size);
s32 Net_Accept(s32 socket, NetSocketAddress *address, s32 *size);
s32 Net_Listen(s32 socket, s32 backlog);
s32 Net_Bind(s32 socket, NetSocketAddress *address, s32 size);
s32 Net_Send(s32 socket, void *data, s32 size, s32 flags);
s32 Net_SendTo(s32 socket, void *data, s32 size, s32 flags, NetSocketAddress *address, s32 addressSize);
s32 Net_Receive(s32 socket, void *data, s32 size, s32 flags);
s32 Net_ReceiveFrom(s32 socket, void *data, s32 size, s32 flags, NetSocketAddress *address, s32 *addressSize);
s32 Net_Select(s32 count, NetSocketSet *read, NetSocketSet *write, NetSocketSet *except, void *wait);
s32 Net_Close(s32 socket);
s32 Net_SocketOption(s32 socket, s32 option, s32 *value);
s64 Net_ParseAddress(char *text);

s32 *__errno(void);
s32 scePrintf(const char *format, ...);

#endif
