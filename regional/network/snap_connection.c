// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* The US and PAL network library: opening and closing a connection. */
#include "regional/network/snap.h"

#define PACKET_ROOM 0x380
#define FIRST_LOCAL_PORT 2000

s32 atoi(const char *text);
s32 strcmp(const char *a, const char *b);

s32 Snap_ConnectWith(char *host, u16 rate, char **options);
void SnapQueue_Delete(Snap *snap, SnapSendQueue *queue);
SnapSendQueue *SnapQueue_Create(s32 size);

Snap *gSnapConnections[2] = { 0, 0 };

s32 Snap_Connect(char *host, u16 rate) {
    return Snap_ConnectWith(host, rate, 0);
}

/* The options are pairs of names and values. */
s32 Snap_ConnectWith(char *host, u16 rate, char **options) {
    Snap *snap;
    NetSocketAddress local;
    u16 port;
    char *address;
    s32 error;
    s32 i;

    address = host;
    Net_ResetHeap();
    snap = Net_Alloc(sizeof(Snap));
    if ((snap = snap) == 0) {
        return -1;
    }
    memset(snap, 0, sizeof(Snap));
    strcpy(snap->host, host);
    snap->unk8 = 0;
    snap->sendSequence = 0;
    snap->hostAddress = Net_ParseAddress(address);
    snap->error = 0;
    snap->localPort = FIRST_LOCAL_PORT;
    snap->receiveSequence = 0;
    snap->rate = rate;
    snap->clientName[0] = 'S';
    snap->clientName[1] = 'N';
    snap->clientName[2] = 'A';
    snap->clientName[3] = 'P';
    snap->clientName[4] = '-';
    snap->clientName[5] = 'S';
    snap->clientName[6] = 'W';
    snap->clientName[7] = 'A';
    snap->clientName[8] = 'N';
    snap->clientName[9] = 0;
    error = NetPool_Create(&snap->pool, 110, 15, 10);
    if (error != 0) {
        Net_Free(snap);
        return -99;
    }
    Net_SetSocketPool(snap->pool, options);
    if ((snap->unconfirmed = SnapSendQueue_Create(0x10)) == 0) {
        NetPool_Delete(snap->pool);
        Net_Free(snap);
        return -2;
    }
    if ((snap->received = SnapReceiveQueue_Create(0x10)) == 0) {
        SnapSendQueue_Delete(snap, snap->unconfirmed);
        NetPool_Delete(snap->pool);
        Net_Free(snap);
        return -3;
    }
    if ((snap->waiting = SnapQueue_Create(0x24)) == 0) {
        SnapSendQueue_Delete(snap, snap->unconfirmed);
        SnapReceiveQueue_Delete(snap, snap->received);
        NetPool_Delete(snap->pool);
        Net_Free(snap);
        return -4;
    }
    error = NetList_Init(&snap->ready, 0);
    if (error != 0) {
        SnapQueue_Delete(snap, snap->waiting);
        SnapSendQueue_Delete(snap, snap->unconfirmed);
        SnapReceiveQueue_Delete(snap, snap->received);
        NetPool_Delete(snap->pool);
        Net_Free(snap);
        return -5;
    }
    if ((snap->socket = Net_Socket(NET_FAMILY, NET_UDP, 0)) == -1) {
        SnapQueue_Delete(snap, snap->waiting);
        SnapSendQueue_Delete(snap, snap->unconfirmed);
        SnapReceiveQueue_Delete(snap, snap->received);
        NetPool_Delete(snap->pool);
        Net_Free(snap);
        return -8;
    }
    port = FIRST_LOCAL_PORT;
    while (1) {
        bzero(&local, sizeof(local));
        local.port = Net_HostToNetwork16(port);
        local.family = NET_FAMILY;
        if (Net_Bind(snap->socket, &local, sizeof(local)) < 0) {
            port++;
        } else {
            break;
        }
    }
    snap->receiveSocket = snap->socket;
    snap->localPort = port;
    snap->session = (Net_NetworkToHost32(snap->hostAddress) << 16) | port;
    snap->userId = 0;
    gSnapConnections[1] = snap;
    snap->firstLatency = 34;
    snap->maxRetries = 4;
    if (options != 0) {
        for (i = 0; options[i] != 0; i++) {
            if (strcmp(options[i], "INITIAL_LATENCY") == 0) {
                snap->firstLatency = atoi(options[++i]);
            } else if (strcmp(options[i], "MAX_RETRIES") == 0) {
                snap->maxRetries = atoi(options[++i]);
            } else {
                i++;
            }
        }
    }
    snap->latency = snap->firstLatency;
    snap->traffic.packetsReceived = 0;
    snap->traffic.buffersMissing = 0;
    snap->traffic.packetsRead = 0;
    snap->traffic.packetsRefused = 0;
    snap->traffic.emptyReads = 0;
    snap->traffic.sendChecks = 0;
    snap->traffic.sendsDelayed = 0;
    snap->traffic.nothingToSend = 0;
    snap->traffic.sends = 0;
    return 1;
}

/* Returns the callback the slot had before. */
SnapCallback Snap_SetCallback(s32 connection, s32 slot, SnapCallback callback) {
    SnapCallback *callbacks;
    Snap *snap;
    SnapCallback old;

    if (connection != 1 || gSnapConnections[connection] == 0) {
        return 0;
    }
    snap = gSnapConnections[connection];
    callbacks = snap->callbacks;
    old = callbacks[slot];
    callbacks[slot] = callback;
    return old;
}

s32 Snap_Close(s32 connection) {
    Snap *snap;

    if (connection != 1 || gSnapConnections[connection] == 0) {
        return -1;
    }
    snap = gSnapConnections[connection];
    Net_Close(snap->socket);
    Net_ClearHeap();
    gSnapConnections[1] = 0;
    return 0;
}

s32 Snap_GetStats(s32 connection, SnapStats *stats) {
    Snap *snap;

    if (connection != 1 || gSnapConnections[connection] == 0) {
        return -1;
    }
    snap = gSnapConnections[connection];
    NetPool_GetStats(snap->pool, &stats->pool);
    stats->traffic.packetsReceived = snap->traffic.packetsReceived;
    stats->traffic.buffersMissing = snap->traffic.buffersMissing;
    stats->traffic.packetsRead = snap->traffic.packetsRead;
    stats->traffic.packetsRefused = snap->traffic.packetsRefused;
    stats->traffic.emptyReads = snap->traffic.emptyReads;
    stats->traffic.sendChecks = snap->traffic.sendChecks;
    stats->traffic.sendsDelayed = snap->traffic.sendsDelayed;
    stats->traffic.nothingToSend = snap->traffic.nothingToSend;
    stats->traffic.sends = snap->traffic.sends;
    return 0;
}

s32 Snap_ResetStats(s32 connection) {
    Snap *snap;

    if (connection != 1 || gSnapConnections[connection] == 0) {
        return -1;
    }
    snap = gSnapConnections[connection];
    NetPool_ResetStats(snap->pool);
    snap->traffic.packetsReceived = 0;
    snap->traffic.buffersMissing = 0;
    snap->traffic.packetsRead = 0;
    snap->traffic.packetsRefused = 0;
    snap->traffic.emptyReads = 0;
    snap->traffic.sendChecks = 0;
    snap->traffic.sendsDelayed = 0;
    snap->traffic.nothingToSend = 0;
    snap->traffic.sends = 0;
    return 0;
}

void Snap_SetServer(Snap *snap, u32 address, u16 port) {
    if (address != 0) {
        memcpy(&snap->server.address, &address, 4);
        snap->sendSequence = 0;
        snap->unconfirmed->last = 0;
        snap->received->sequence = 0;
    }
    if (port != 0) {
        snap->server.port = Net_HostToNetwork16(port);
    }
    snap->server.family = NET_FAMILY;
}

void SnapQueue_Delete(Snap *snap, SnapSendQueue *queue) {
    s32 error;
    NetNode *node = 0;

    while (1) {
        error = NetList_TakeFirst(&queue->list, &node);
        if (error == NET_LIST_EMPTY) {
            break;
        }
        if (node == 0) {
            break;
        }
        NetPool_Return(snap->pool, (NetBuffer *)node);
    }
    Net_Free(queue);
}

SnapSendQueue *SnapQueue_Create(s32 size) {
    SnapSendQueue *queue;

    queue = Net_Alloc(sizeof(SnapSendQueue));
    if (queue == 0) {
        return 0;
    }
    NetList_Init(&queue->list, 0);
    queue->last = 0;
    queue->wait = 0;
    return queue;
}

s32 Snap_Return0(Snap *snap) {
    return 0;
}

/* Makes a message with room for its header and size bytes of data. */
NetBuffer *Snap_NewMessage(Snap *snap, s32 size) {
    s32 error;
    NetBuffer *message;

    error = NetPool_Take(snap->pool, &message, size + sizeof(NetMessageHeader) + 4, 1, 1);
    if (error != 0) {
        return message;
    }
    if (NetBuffer_Extend(message, sizeof(NetMessageHeader)) == 0) {
        NetPool_Return(snap->pool, message);
        return 0;
    }
    return message;
}

NetBuffer *Snap_NewLargeMessage(Snap *snap) {
    return Snap_NewMessage(snap, 0x36C);
}

NetBuffer *Snap_NewPacket(Snap *snap) {
    NetBuffer *packet;

    NetPool_Take(snap->pool, &packet, PACKET_ROOM, 0, 1);
    return packet;
}

/* In milliseconds. */
s32 Snap_Time(void) {
    NetTime time;
    s32 zone[2];

    if (Net_GetTime(&time, zone) < 0) {
        return 1;
    }
    return time.seconds * 1000 + time.microseconds / 1000;
}
