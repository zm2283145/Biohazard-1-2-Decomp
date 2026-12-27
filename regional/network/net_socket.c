// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* The US and PAL network library: Unix-style sockets on top of the game's own TCP and UDP client, and the clock. */
#include "regional/network/net_system.h"

typedef struct sceCdCLOCK {
    u8 stat;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad;
    u8 day;
    u8 month;
    u8 year;
} sceCdCLOCK;

s32 sceCdReadClock(sceCdCLOCK *clock);
s32 sceCdInit(s32 mode);
s32 sceCdMmode(s32 media);
s32 strcmp(const char *a, const char *b);
char *strcpy(char *to, const char *from);
char *strtok(char *text, const char *separators);
s32 atoi(const char *text);

s16 NetTcp_Connect(u32 address, u16 port, u16 localPort);
s16 NetTcp_Listen(u32 address, u16 port, u16 localPort);
s16 NetTcp_Accept(s16 handle);
s16 NetTcp_Close(s16 handle);
s16 NetTcp_Status(s16 handle, s16 *state, s16 *unsent, s16 *waiting);
s16 NetTcp_Send(s16 handle, void *data, s16 size);
s16 NetTcp_Receive(s16 handle, void *data, s16 size);
s16 NetTcp_Caller(s16 handle, s16 *caller, u32 *address, u16 *port);
s16 NetTcp_Flush(s16 handle);
s16 NetUdp_Open(u32 address, u16 port, u16 localPort);
s16 NetUdp_Send(s16 handle, s16 size, u32 address, u16 port, void *data);
s32 NetUdp_Receive(s16 *handle, u16 *size, u32 *address, u16 *port, void *data);
s16 NetUdp_Close(s16 handle);

/* The time in seconds since 1970, once it has been read. */
NetTime gNetTime = { 0, 0 };
NetSocket gNetSocketTable[NET_SOCKET_COUNT] = { { 0 } };
NetSocket *gNetSockets = gNetSocketTable;
NetPool *gNetSocketPool = 0;
s64 gNetTimeStart = 0;
s32 gNetStarts = 0;

static s16 Net_UpdateSocket(register NetSocket *socket);

/* The options are pairs of names and values. */
void Net_StartSockets(char **options) {
    s32 i;
    s32 dvd = 0;
    NetSocket *socket = gNetSockets;
    s32 result;

    gNetStarts++;
    if (gNetStarts < 2) {
        if (options != 0) {
            for (i = 0; options[i] != 0; i++) {
                if (strcmp(options[i], "PS2_DVD_INIT") == 0) {
                    dvd = 1;
                }
                i++;
            }
        }
        result = sceCdInit(0);
        if (result == 0) {
            scePrintf("sceCdInit failed, reason code %d\n", result);
        }
        if (dvd) {
            result = sceCdMmode(2);
        } else {
            result = sceCdMmode(1);
        }
        if (result == 0) {
            scePrintf("sceCdMmode failed, reason code %d\n", result);
        }
        gNetTimeStart = 0;
    }
    for (i = 0; i < NET_SOCKET_COUNT; i++) {
        if (gNetStarts < 2) {
            socket->handle = -1;
            socket->type = NET_NO_SOCKET;
            socket->state = NET_SOCKET_UNUSED;
        }
        NetList_Init(&socket->received, 0);
        socket++;
    }
}

void Net_SetSocketPool(NetPool *pool, char **options) {
    Net_StartSockets(options);
    gNetSocketPool = pool;
}

static s32 Net_DropReceived(NetSocket *socket) {
    s32 error;
    NetNode *node;

    for (error = 0; error == 0;) {
        error = NetList_TakeFirst(&socket->received, &node);
        if (error != 0) {
            continue;
        }
        if (gNetSocketPool != 0) {
            error = NetPool_Return(gNetSocketPool, (NetBuffer *)node);
        }
    }
    if (error == NET_LIST_EMPTY) {
        error = 0;
    }
    return error;
}

s32 Net_Socket(s32 family, s32 type, s32 protocol) {
    s32 socketFamily;
    s32 socketType;
    s32 i;
    s32 result;
    NetSocket *socket;

    *__errno() = 0;
    if (family != NET_FAMILY) {
        *__errno() = NET_EPFNOSUPPORT;
        return -1;
    }
    socketFamily = NET_FAMILY;
    switch (type) {
        case NET_TCP:
            socketType = NET_TCP;
            break;
        case NET_UDP:
            socketType = NET_UDP;
            break;
        default:
            *__errno() = NET_ENOPROTOOPT;
            return -1;
    }
    for (i = 0; i < NET_SOCKET_COUNT; i++) {
        if (gNetSockets[i].type == NET_TCP) {
            Net_UpdateSocket(&gNetSockets[i]);
        }
        if (gNetSockets[i].type == NET_NO_SOCKET) {
            break;
        }
    }
    if (i >= NET_SOCKET_COUNT) {
        *__errno() = NET_ENOTSOCK;
        return -1;
    }
    result = i;
    socket = gNetSockets + result;
    socket->type = socketType;
    socket->handle = -1;
    socket->state = NET_SOCKET_UNUSED;
    Net_DropReceived(socket);
    return result;
}

s64 Net_ParseAddress(char *text) {
    char copy[128];
    char *part;
    s64 a;
    s64 b;
    s64 c;
    s64 d;

    strcpy(copy, text);
    part = strtok(copy, ".");
    a = atoi(part);
    part = strtok(0, ".");
    b = atoi(part);
    part = strtok(0, ".");
    c = atoi(part);
    part = strtok(0, ".");
    d = atoi(part);
    return (b * 0x100) | a | (c * 0x10000) | (d * 0x1000000);
}

static NetSocket *Net_FindSocket(s32 socket) {
    if (socket >= 0 && socket < NET_SOCKET_COUNT) {
        return &gNetSockets[socket];
    }
    return 0;
}

static NetSocket *Net_FindHandle(s16 handle) {
    s32 i;

    for (i = 0; i < NET_SOCKET_COUNT; i++) {
        if (gNetSockets[i].handle == handle) {
            return &gNetSockets[i];
        }
    }
    return 0;
}

s32 Net_Connect(s32 socket, NetSocketAddress *address, s32 size) {
    s16 handle;
    NetSocket *found;
    NetSocketAddress *to;

    *__errno() = 0;
    to = address;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    if (found->type == NET_TCP) {
        *__errno() = NET_ENOPROTOOPT;
        return -1;
    }
    if (found->state != NET_SOCKET_UNUSED) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    handle = NetTcp_Connect(to->address, to->port, 0);
    if (handle < 0) {
        return handle;
    }
    found->handle = handle;
    return 0;
}

s32 Net_Accept(s32 socket, NetSocketAddress *address, s32 *size) {
    s16 result;
    s16 caller;
    u32 callerAddress;
    u16 callerPort;
    s32 i;
    NetSocket *found;
    NetSocket *accepted;
    NetSocketAddress *from;
    NetWait wait = { 0, 1000000 };

    *__errno() = 0;
    from = address;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    result = Net_UpdateSocket(found);
    if (result < 0) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    if (found->state != NET_SOCKET_LISTENING && found->state != NET_SOCKET_HAS_CALLER) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    result = NetTcp_Accept(found->handle);
    if (result != -1) {
        if (result < 0) {
            *__errno() = NET_EFAULT;
            return -1;
        }
    }
    while ((result = NetTcp_Caller(found->handle, &caller, &callerAddress, &callerPort)) != 0) {
        if (result != -1) {
            *__errno() = NET_EFAULT;
            return -1;
        }
        Net_Sleep(&wait, 0);
    }
    for (i = 0; i < NET_SOCKET_COUNT; i++) {
        if (gNetSockets[i].type == NET_TCP) {
            Net_UpdateSocket(&gNetSockets[i]);
        }
        if (gNetSockets[i].type == NET_NO_SOCKET) {
            break;
        }
    }
    if (i >= NET_SOCKET_COUNT) {
        *__errno() = NET_ENOTSOCK;
        return -1;
    }
    accepted = gNetSockets + i;
    accepted->handle = caller;
    accepted->type = NET_TCP;
    accepted->state = NET_SOCKET_OPEN;
    accepted->port = callerPort;
    accepted->address = callerAddress;
    from->family = NET_FAMILY;
    from->port = accepted->port;
    from->address = accepted->address;
    *size = 8;
    return i;
}

s32 Net_Listen(s32 socket, s32 backlog) {
    s16 handle;
    NetSocket *found;

    *__errno() = 0;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    if (found->state != NET_SOCKET_UNUSED) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    handle = NetTcp_Listen(found->address, 0, found->port);
    if (handle < 0) {
        return handle;
    }
    found->state = NET_SOCKET_LISTENING;
    found->handle = handle;
    return 0;
}

s32 Net_Bind(s32 socket, NetSocketAddress *address, s32 size) {
    NetSocket *found;
    NetSocketAddress *local;
    s16 handle;

    *__errno() = 0;
    local = address;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_ENOTSOCK;
        return -1;
    }
    if (found->state != NET_SOCKET_UNUSED) {
        *__errno() = 107;
        return -1;
    }
    if (size != sizeof(NetSocketAddress)) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    switch (found->type) {
        default:
            *__errno() = NET_ENOTSOCK;
            return -1;
        case NET_UDP:
            handle = NetUdp_Open(0, 0, local->port);
            scePrintf("UDP Handle: %x \n", handle);
            if (handle == -4) {
                *__errno() = NET_EADDRNOTAVAIL;
                return -1;
            }
            if (handle == -3) {
                *__errno() = 0xFFFF;
                return -1;
            }
            found->handle = handle;
            found->type = NET_UDP;
            found->state = NET_SOCKET_OPEN;
            break;
        case NET_TCP:
            found->address = local->address;
            found->port = local->port;
            break;
    }
    return 0;
}

s32 Net_Send(s32 socket, void *data, s32 size, s32 flags) {
    NetSocket *found;
    s16 result;

    *__errno() = 0;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    if (found->type != NET_TCP) {
        *__errno() = 107;
        return -1;
    }
    result = Net_UpdateSocket(found);
    if (result < 0) {
        *__errno() = NET_EBADF;
        return -1;
    }
    if (found->state != NET_SOCKET_HAS_DATA && found->state != NET_SOCKET_OPEN) {
        *__errno() = NET_EBADF;
        return -1;
    }
    result = NetTcp_Send(found->handle, data, size);
    if (result == -1) {
        found->state = NET_SOCKET_SENDING;
    } else if (result < 0) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    return 0;
}

s32 Net_SendTo(s32 socket, void *data, s32 size, s32 flags, NetSocketAddress *address, s32 addressSize) {
    NetSocket *found;
    s16 result;
    NetSocketAddress *to;

    *__errno() = 0;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_ENOTSOCK;
        return -1;
    }
    if (found->state != NET_SOCKET_OPEN) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    if (found->type != NET_UDP) {
        *__errno() = 107;
        return -1;
    }
    if (addressSize != sizeof(NetSocketAddress)) {
        *__errno() = NET_EADDRNOTAVAIL;
        return -1;
    }
    to = address;
    result = NetUdp_Send(found->handle, size, to->address, to->port, data);
    if (result != 0) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    return size;
}

s32 Net_Receive(s32 socket, void *data, s32 size, s32 flags) {
    NetSocket *found;
    s16 result;
    NetNode *node;

    *__errno() = 0;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_ENOTSOCK;
        return -1;
    }
    if (found->state == NET_SOCKET_UNUSED) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    switch (found->type) {
        case NET_UDP:
            result = NetList_TakeFirst(&found->received, &node);
            if (result == NET_LIST_EMPTY) {
                result = 0;
            } else if (result != 0) {
                *__errno() = result;
                result = -1;
            } else {
                result = NetBuffer_CopyOut((NetBuffer *)node, data, size);
                NetPool_Return(gNetSocketPool, (NetBuffer *)node);
            }
            break;
        case NET_TCP:
            result = Net_UpdateSocket(found);
            if (result == 0) {
                if (found->state == NET_SOCKET_OPEN || found->state == NET_SOCKET_HAS_DATA) {
                    result = NetTcp_Receive(found->handle, data, size);
                }
            }
            break;
        default:
            *__errno() = 107;
            result = -1;
            break;
    }
    return result;
}

s32 Net_ReceiveFrom(s32 socket, void *data, s32 size, s32 flags, NetSocketAddress *address, s32 *addressSize) {
    NetSocketAddress from;
    NetSocket *found;
    s32 result;
    NetNode *node;

    *__errno() = 0;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_ENOTSOCK;
        return -1;
    }
    if (found->state == NET_SOCKET_UNUSED) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    if (found->type != NET_UDP) {
        *__errno() = 107;
        return -1;
    }
    result = NetList_TakeFirst(&found->received, &node);
    if (result == NET_LIST_EMPTY) {
        return 0;
    }
    if (result != 0) {
        *__errno() = result;
        return -1;
    }
    result = NetBuffer_CopyOut((NetBuffer *)node, data, size);
    from.address = NetBuffer_SentTime((NetBuffer *)node);
    from.port = NetBuffer_Deadline((NetBuffer *)node);
    memcpy(address, &from, sizeof(from));
    NetPool_Return(gNetSocketPool, (NetBuffer *)node);
    return result;
}

/* Until it is read, a packet keeps who sent it where other buffers keep times. */
static void Net_ReceiveAllUdp(void) {
    s32 error = 0;
    NetSocket *socket;
    NetBuffer *buffer;
    u8 data[0x800];
    s16 handle;
    u16 size;
    u32 address;
    u16 port;

    while (1) {
        error = NetUdp_Receive(&handle, &size, &address, &port, data);
        if (error == 0) {
            socket = Net_FindHandle(handle);
            if (socket == 0) {
                continue;
            }
            error = NetPool_Take(gNetSocketPool, &buffer, size, 1, 0);
            if (error != 0) {
                scePrintf("Pool allocation failure, %d\n", error);
                return;
            }
            NetBuffer_Append(buffer, data, (s16)size);
            NetBuffer_SetSentTime(buffer, address);
            NetBuffer_SetDeadline(buffer, port);
            error = NetList_Append(&socket->received, &buffer->node);
            if (error != 0) {
                scePrintf("Enqueue failure, %d\n", error);
                NetPool_Return(gNetSocketPool, buffer);
                return;
            }
        } else {
            break;
        }
    }
}

/* Does not wait, and does not look at the last two parameters. */
s32 Net_Select(s32 count, NetSocketSet *read, NetSocketSet *write, NetSocketSet *except, void *wait) {
    s32 i;
    NetSocket *socket;
    s32 ready;
    s32 receivedUdp;
    s32 updated;
    s16 result;

    receivedUdp = 0;
    updated = 0;
    ready = 0;
    if (count > NET_SOCKET_COUNT) {
        count = NET_SOCKET_COUNT;
    }
    for (i = 0; i < count; i++) {
        updated = 0;
        if (read != 0 && NET_SET_HAS(read, i)) {
            socket = gNetSockets + i;
            switch (socket->type) {
                case NET_UDP:
                    if (!receivedUdp) {
                        Net_ReceiveAllUdp();
                        receivedUdp = 1;
                    }
                    if (socket->state == NET_SOCKET_OPEN) {
                        if (NetList_Count(&socket->received) == 0) {
                            NET_SET_CLEAR(read, i);
                        } else {
                            ready++;
                        }
                    } else {
                        ready++;
                    }
                    break;
                case NET_TCP:
                    if (!updated) {
                        result = Net_UpdateSocket(socket);
                        updated = 1;
                    }
                    if (socket->state == NET_SOCKET_HAS_DATA || socket->state == NET_SOCKET_HAS_CALLER) {
                        ready++;
                    } else {
                        NET_SET_CLEAR(read, i);
                    }
                    break;
            }
        }
        if (write != 0 && NET_SET_HAS(write, i)) {
            socket = gNetSockets + i;
            switch (socket->type) {
                case NET_UDP:
                    ready++;
                    break;
                case NET_TCP:
                    if (!updated) {
                        result = Net_UpdateSocket(socket);
                        updated = 1;
                    }
                    if (socket->state == NET_SOCKET_OPEN) {
                        ready++;
                    } else {
                        NET_SET_CLEAR(write, i);
                    }
                    break;
            }
        }
    }
    return ready;
}

s32 Net_Close(s32 socket) {
    NetSocket *found;

    *__errno() = 0;
    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_ENOTSOCK;
        return -1;
    }
    if (found->type == NET_TCP) {
        NetTcp_Close(found->handle);
        found->state = NET_SOCKET_CLOSING;
    } else if (found->type == NET_UDP) {
        Net_ReceiveAllUdp();
        Net_ReceiveAllUdp();
        Net_ReceiveAllUdp();
        NetUdp_Close(found->handle);
        found->type = NET_NO_SOCKET;
        found->state = NET_SOCKET_UNUSED;
    }
    Net_DropReceived(found);
    return 0;
}

/* Knows one option: how many bytes the next packet has. */
s32 Net_SocketOption(s32 socket, s32 option, s32 *value) {
    NetSocket *found;
    NetNode *node;
    s32 waiting = 0;

    found = Net_FindSocket(socket);
    if (found == 0) {
        *__errno() = NET_ENOTSOCK;
        return -1;
    }
    if (found->state != NET_SOCKET_OPEN) {
        *__errno() = NET_EBADF;
        return -1;
    }
    if (option != NET_COUNT_WAITING) {
        *__errno() = NET_EINVAL;
        return -1;
    }
    node = NetList_First(&found->received);
    if (node != 0) {
        waiting = NetNode_Length(node);
    }
    *value = waiting;
    return 0;
}

u32 gNetLastCount = 0;
u32 gNetCounts = 0;

static u32 Net_ReadCount(void) {
    u32 count;

    __asm__("mfc0 %0, $9" : "=r"(count));
    return count;
}

#define FROM_BCD(x) (((u8)((x) >> 4)) * 10 + ((u8)((x) & 0xF)))

/* Reads the console's clock once. From then on it counts processor cycles, taking 300 of them as a microsecond. */
s32 Net_GetTime(NetTime *time, void *zone) {
    u32 now;
    u32 passed;
    sceCdCLOCK clock;
    s32 result;
    u32 year;
    u32 month;
    u32 day;
    u32 hour;
    u32 minute;
    u32 second;
    s32 daysBefore[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };

    *__errno() = 0;
    if (gNetTime.seconds == 0) {
        result = sceCdReadClock(&clock);
        if (result == 0) {
            *__errno() = NET_EFAULT;
            return -1;
        }
        year = FROM_BCD(clock.year);
        month = FROM_BCD(clock.month);
        day = FROM_BCD(clock.day);
        hour = FROM_BCD(clock.hour);
        minute = FROM_BCD(clock.minute);
        second = FROM_BCD(clock.second);
        if (year < 70) {
            year += 2000;
        } else {
            year += 1900;
        }
        gNetTime.seconds = (year - 1970) * 365;
        if (year > 1972) {
            gNetTime.seconds += (year - 1973) / 4;
        }
        gNetTime.seconds += daysBefore[month - 1] + day;
        if (year % 4 == 0 && month > 2) {
            gNetTime.seconds++;
        }
        gNetTime.seconds *= 24;
        gNetTime.seconds += hour;
        gNetTime.seconds *= 60;
        gNetTime.seconds += minute;
        gNetTime.seconds *= 60;
        gNetTime.seconds += second;
        gNetTime.microseconds = 0;
    }
    now = Net_ReadCount();
    if (now > gNetLastCount) {
        gNetCounts += now - gNetLastCount;
    } else {
        gNetCounts += (s64)now - (s64)gNetLastCount + 0x100000000;
    }
    gNetLastCount = now;
    if (gNetCounts > 300) {
        passed = gNetCounts / 300;
        gNetCounts = gNetCounts % 300;
        gNetTime.microseconds += passed;
        if (gNetTime.microseconds > 1000000) {
            gNetTime.seconds += gNetTime.microseconds / 1000000;
            gNetTime.microseconds = gNetTime.microseconds % 1000000;
        }
    }
    time->microseconds = gNetTime.microseconds;
    time->seconds = gNetTime.seconds;
    return 0;
}

/* A test of the clock and of waiting that nothing calls. */
s32 Net_TestTime(void) {
    s16 result;
    sceCdCLOCK clock;
    u32 year;
    u32 month;
    u32 day;
    u32 hour;
    u32 minute;
    u32 second;
    NetTime time;
    NetWait wait = { 5, 0 };

    result = sceCdReadClock(&clock);
    if (result == 0) {
        scePrintf("Error getting RTC: %d\n", result);
        return -1;
    }
    year = FROM_BCD(clock.year);
    month = FROM_BCD(clock.month);
    day = FROM_BCD(clock.day);
    hour = FROM_BCD(clock.hour);
    minute = FROM_BCD(clock.minute);
    second = FROM_BCD(clock.second);
    if (year < 70) {
        year += 2000;
    } else {
        year += 1900;
    }
    Net_GetTime(&time, 0);
    scePrintf("TOY clock: %04d-%02d-%02d %02d:%02d:%02d GMT\n", year, month, day, hour, minute, second);
    scePrintf("Timeval: %d.%06d\n", time.seconds, time.microseconds);
    scePrintf("Wait 5 seconds\n");
    Net_Sleep(&wait, 0);
    result = sceCdReadClock(&clock);
    if (result == 0) {
        scePrintf("Error getting RTC: %d\n", result);
        return -1;
    }
    year = FROM_BCD(clock.year);
    month = FROM_BCD(clock.month);
    day = FROM_BCD(clock.day);
    hour = FROM_BCD(clock.hour);
    minute = FROM_BCD(clock.minute);
    second = FROM_BCD(clock.second);
    if (year < 70) {
        year += 2000;
    } else {
        year += 1900;
    }
    Net_GetTime(&time, 0);
    scePrintf("TOY clock: %04d-%02d-%02d %02d:%02d:%02d GMT\n", year, month, day, hour, minute, second);
    scePrintf("Timeval: %d.%06d\n", time.seconds, time.microseconds);
    Net_GetTime(&time, 0);
    scePrintf("Timeval: %d.%06d\n", time.seconds, time.microseconds);
    scePrintf("Wait .5 seconds\n");
    wait.seconds = 0;
    wait.nanoseconds = 500000000;
    Net_Sleep(&wait, 0);
    Net_GetTime(&time, 0);
    scePrintf("Timeval: %d.%06d\n", time.seconds, time.microseconds);
    return 0;
}

/* Brings the state of a TCP socket up to date. */
static s16 Net_UpdateSocket(register NetSocket *socket) {
    s16 result;
    s16 state;
    s16 unsent;
    s16 waiting;
    s32 changed = 1;

    if (socket->state == NET_SOCKET_UNUSED) {
        return -1;
    }
    if (socket->state == NET_SOCKET_IDLE) {
        return 0;
    }
    result = NetTcp_Status(socket->handle, &state, &unsent, &waiting);
    if (result < 0) {
        NetTcp_Close(socket->handle);
        socket->state = NET_SOCKET_CLOSING;
        return result;
    }
    while (changed) {
        changed = 0;
        switch (socket->state) {
            case NET_SOCKET_CONNECTING:
                if (state == 4) {
                    socket->state = NET_SOCKET_OPEN;
                    changed = 1;
                }
                break;
            case NET_SOCKET_OPEN:
                if (waiting > 0) {
                    socket->state = NET_SOCKET_HAS_DATA;
                    changed = 1;
                }
                break;
            case NET_SOCKET_HAS_DATA:
                if (waiting == 0) {
                    socket->state = NET_SOCKET_OPEN;
                    changed = 1;
                }
                break;
            case NET_SOCKET_SENDING:
                result = NetTcp_Flush(socket->handle);
                if (result == 0) {
                    socket->state = NET_SOCKET_OPEN;
                    changed = 1;
                }
                break;
            case NET_SOCKET_CLOSING:
                if (state == 0) {
                    socket->state = NET_SOCKET_UNUSED;
                    socket->type = NET_NO_SOCKET;
                    changed = 1;
                }
                break;
            case NET_SOCKET_LISTENING:
                if (waiting > 0) {
                    socket->state = NET_SOCKET_HAS_CALLER;
                    changed = 1;
                }
                break;
            case NET_SOCKET_HAS_CALLER:
                if (waiting == 0) {
                    socket->state = NET_SOCKET_LISTENING;
                    changed = 1;
                }
                break;
            default:
                result = -1;
                break;
        }
    }
    return result;
}
