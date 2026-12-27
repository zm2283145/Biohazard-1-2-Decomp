// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* The US and PAL network library: the work a connection does each time it is updated.
   Messages travel in UDP packets that hold one or more of them. Reliable messages are sent again until the other side
   confirms them. A confirmation is carried by another message, or by an empty one. */
#include "regional/network/snap.h"

#define PACKET_ROOM 0x380
#define PACKET_MARK 0xBA476611

/* Flags of a message buffer. The low six bits say what kinds of messages are in it. */
enum {
    BUFFER_KINDS = 0x3F,
    BUFFER_MARKER = 0x200,
    BUFFER_SENT_AGAIN = 0x400,
    BUFFER_CONFIRMS = 0x1000,
    BUFFER_READY = 0x2000,
    BUFFER_RECEIVED = 0x4000,
    BUFFER_RELIABLE = 0x8000
};

/* Puts the messages that were not confirmed in time back in the queue. */
static s32 Snap_SendAgain(Snap *snap, u32 now) {
    NetNode *node;
    NetNode *next;
    s32 error;

    if (NetList_Count(&snap->unconfirmed->list) == 0) {
        return 0;
    }
    node = NetList_First(&snap->unconfirmed->list);
    while ((NetNode *)&snap->unconfirmed->list != node) {
        next = NetNode_Next(node);
        if (NetBuffer_FirstSent((NetBuffer *)node) + NetBuffer_Sequence((NetBuffer *)node) +
                NetBuffer_Deadline((NetBuffer *)node) <=
            now) {
            if (NetBuffer_CountSend((NetBuffer *)node) > snap->maxRetries) {
                snap->error = 300;
                return -1;
            }
            error = NetList_Remove(&snap->unconfirmed->list, node);
            if (error != 0) {
                snap->error = 200;
                return -1;
            }
            NetNode_SetFlags(node, BUFFER_SENT_AGAIN);
            NetBuffer_SetDeadline((NetBuffer *)node, NetBuffer_Deadline((NetBuffer *)node) + 200);
            NetNode_ClearFlags(node, BUFFER_CONFIRMS);
            NetBuffer_SetOwner((NetBuffer *)node, 0);
            error = NetList_Append(&snap->waiting->list, node);
            if (error != 0) {
                snap->error = 200;
                return -1;
            }
        }
        node = next;
    }
    return 0;
}

/* The header of a message that is ready to go out is already in network byte order. */
static void Snap_SetConfirmed(NetBuffer *message, u32 number) {
    u16 length;

    if (NetNode_HasFlags(&message->node, BUFFER_READY)) {
        length = Net_NetworkToHost16(((NetMessageHeader *)message->data)->length);
        length |= SNAP_CONFIRMS;
        ((NetMessageHeader *)message->data)->length = Net_HostToNetwork16(length);
        ((NetMessageHeader *)message->data)->wordC = Net_HostToNetwork32(number);
    } else {
        ((NetMessageHeader *)message->data)->length |= SNAP_CONFIRMS;
        ((NetMessageHeader *)message->data)->wordC = number;
    }
}

/* Which kind a packet gets when a message of the second kind joins one of the first, or -1 when it may not. */
static s32 Snap_JoinKinds(s16 first, s16 second) {
    s32 kind = -1;

    if (first & 1) {
        if ((second & 1) || (second & 0x20)) {
            kind = 0x20;
        }
        if ((second & 2) || (second & 4) || (second & 8)) {
            kind = 8;
        }
    }
    if (first & 2) {
        if ((second & 2) || (second & 4)) {
            kind = 4;
        }
        if ((second & 8) || (second & 0x10)) {
            kind = 0x10;
        }
    }
    if (first & 4) {
        if ((second & 2) || (second & 4)) {
            kind = 4;
        }
        if ((second & 8) || (second & 0x10)) {
            kind = 0x10;
        }
    }
    if (first & 0x20) {
        if ((second & 1) || (second & 0x20)) {
            kind = 0x20;
        }
        if ((second & 2) || (second & 4) || (second & 8)) {
            kind = 8;
        }
    }
    if (first & 8) {
        if ((second & 2) || (second & 4)) {
            kind = 8;
        }
    }
    if (first & 0x10) {
        if ((second & 2) || (second & 4)) {
            kind = 0x10;
        }
    }
    return kind;
}

/* Joins as many of the waiting messages as fit into the first one. */
static s32 Snap_FillPacket(Snap *snap) {
    NetNode *first;
    NetNode *node;
    NetMessageHeader *header;
    s32 more;
    s32 kind;
    s32 error;
    s32 size;

    if (NetList_Count(&snap->waiting->list) < 2U) {
        return 0;
    }
    first = NetList_First(&snap->waiting->list);
    if (NetList_IsEnd(&snap->waiting->list, first)) {
        return 0;
    }
    if (!NetNode_HasFlags(first, BUFFER_CONFIRMS)) {
        node = NetNode_Next(first);
        while (!NetList_IsEnd(&snap->waiting->list, node)) {
            if (NetNode_HasFlags(node, BUFFER_CONFIRMS)) {
                break;
            }
            node = NetNode_Next(node);
        }
        if (!NetList_IsEnd(&snap->waiting->list, node)) {
            NetBuffer_SetOwner((NetBuffer *)first, NetBuffer_Owner((NetBuffer *)node));
            NetNode_SetFlags(first, BUFFER_CONFIRMS);
            NetNode_ClearFlags(node, BUFFER_CONFIRMS);
            if (NetNode_HasFlags(node, BUFFER_MARKER)) {
                error = NetList_Remove(&snap->waiting->list, node);
                if (error != 0) {
                    return error;
                }
                error = NetPool_Return(snap->pool, (NetBuffer *)node);
                if (error != 0) {
                    return error;
                }
            }
        }
    }
    if (NetNode_HasFlags(first, BUFFER_READY)) {
        return 0;
    }
    if (NetNode_HasFlags(first, BUFFER_MARKER)) {
        node = NetNode_Next(first);
        if (!NetNode_HasFlags(node, BUFFER_CONFIRMS)) {
            NetBuffer_SetOwner((NetBuffer *)node, NetBuffer_Owner((NetBuffer *)first));
            NetNode_SetFlags(node, BUFFER_CONFIRMS);
            error = NetList_Remove(&snap->waiting->list, first);
            if (error != 0) {
                return error;
            }
            error = NetPool_Return(snap->pool, (NetBuffer *)first);
            if (error != 0) {
                return error;
            }
            first = node;
        }
    }
    if (NetNode_HasFlags(first, BUFFER_READY) || NetNode_HasFlags(first, BUFFER_MARKER)) {
        return 0;
    }
    node = first;
    kind = NetNode_SetFlags(first, 0);
    size = 4;
    more = 1;
    while (more) {
        node = NetNode_Next(node);
        if (NetList_IsEnd(&snap->waiting->list, node)) {
            break;
        }
        if (!NetNode_HasFlags(node, BUFFER_MARKER) && !NetNode_HasFlags(node, BUFFER_READY)) {
            if (NetNode_HasFlags(node, BUFFER_CONFIRMS)) {
                break;
            }
            kind = Snap_JoinKinds(kind, NetNode_SetFlags(node, 0));
            if (kind == -1) {
                break;
            }
            if (NetNode_Length(node) + size + NetNode_Length(first) < PACKET_ROOM) {
                size += NetNode_Length(node);
            } else {
                break;
            }
        }
    }
    if (!NetBuffer_HasRoom((NetBuffer *)first, size)) {
        if (NetNode_Kind(first) != 2) {
            error = NetPool_Take(snap->pool, (NetBuffer **)&node, NetNode_Length(first) + size, 1, 1);
            if (error == 0) {
                if (NetNode_Size(first) >= NetNode_Size(node)) {
                    NetPool_Return(snap->pool, (NetBuffer *)node);
                } else {
                    error = NetList_InsertAfter(&snap->waiting->list, first, node);
                    if (error != 0) {
                        return error;
                    }
                    error = NetBuffer_Copy((NetBuffer *)first, (NetBuffer *)node);
                    if (error != 0) {
                        return error;
                    }
                    error = NetList_Remove(&snap->waiting->list, first);
                    if (error != 0) {
                        return error;
                    }
                    NetPool_Return(snap->pool, (NetBuffer *)first);
                    first = node;
                }
            }
        }
    }
    node = first;
    more = size > 0;
    while (more) {
        node = NetNode_Next(node);
        if (NetList_IsEnd(&snap->waiting->list, node)) {
            break;
        }
        if (!NetNode_HasFlags(node, BUFFER_MARKER) && !NetNode_HasFlags(node, BUFFER_READY)) {
            if (NetNode_HasFlags(node, BUFFER_CONFIRMS)) {
                break;
            }
            kind = Snap_JoinKinds(NetNode_SetFlags(first, 0), NetNode_SetFlags(node, 0));
            if (kind == -1) {
                break;
            }
            error = NetBuffer_AppendBuffer((NetBuffer *)first, (NetBuffer *)node);
            if (error == NET_BUFFER_FULL) {
                break;
            }
            if (error != 0) {
                return error;
            }
            error = NetList_Remove(&snap->waiting->list, node);
            if (error != 0) {
                return error;
            }
            error = NetPool_Return(snap->pool, (NetBuffer *)node);
            if (error != 0) {
                return error;
            }
            NetNode_ClearFlags(first, BUFFER_KINDS);
            NetNode_SetFlags(first, kind);
            node = first;
        }
    }
    if (NetNode_HasFlags(first, 0x20) || NetNode_HasFlags(first, 4) || NetNode_HasFlags(first, 8) ||
        NetNode_HasFlags(first, 0x10)) {
        header = (NetMessageHeader *)NetBuffer_Data((NetBuffer *)first);
        header->length |= SNAP_BUNDLED;
    }
    return 0;
}

/* Gives a marker the header of a message that only confirms. */
static void Snap_FillMarker(Snap *snap, NetBuffer *marker) {
    NetMessageHeader *header;

    header = NetBuffer_Extend(marker, sizeof(NetMessageHeader));
    if (header == 0) {
        return;
    }
    header->length = SNAP_CONFIRMS | SNAP_FROM_CLIENT;
    header->length |= sizeof(NetMessageHeader);
    header->wordC = NetBuffer_Owner(marker);
    header->word4 = snap->session;
    header->word8 = 0;
    header->type = 0;
}

/* How long the packet takes at the connection's rate, rounded up, with 32 more bytes for what goes around it. */
#define PACKET_TIME(snap, packet) ((NetNode_Length(&(packet)->node) + (snap)->rate + 31) / (u32)(snap)->rate)

static void Snap_SendPacket(Snap *snap, u32 now) {
    NetBuffer *packet;
    u8 *position;
    NetMessageHeader header;
    s32 error;
    s32 sent;
    u32 mark;

    if (NetList_Count(&snap->waiting->list) == 0) {
        return;
    }
    error = Snap_FillPacket(snap);
    if (error != 0) {
        snap->error = 501;
        return;
    }
    error = NetList_TakeFirst(&snap->waiting->list, &packet);
    if (error != 0) {
        return;
    }
    if (NetNode_HasFlags(&packet->node, BUFFER_CONFIRMS)) {
        if (NetNode_HasFlags(&packet->node, BUFFER_MARKER)) {
            Snap_FillMarker(snap, packet);
        }
        Snap_SetConfirmed(packet, NetBuffer_Owner(packet));
    }
    snap->waiting->wait = PACKET_TIME(snap, packet) > 17 ? PACKET_TIME(snap, packet) : 17;
    if (NetNode_HasFlags(&packet->node, BUFFER_RELIABLE)) {
        if (!NetNode_HasFlags(&packet->node, BUFFER_READY)) {
            if (((NetMessageHeader *)packet->data)->length & SNAP_RELIABLE) {
                ((NetMessageHeader *)packet->data)->word8 = NetBuffer_SetAddress(packet, snap->unconfirmed->last++);
                snap->unconfirmed->wait++;
            } else {
                position = NetBuffer_Data(packet);
                memcpy(&header, position, sizeof(header));
                do {
                    if (header.length & SNAP_RELIABLE) {
                        break;
                    }
                    position = NetBuffer_NextMessage(packet, position, &header);
                } while (position != 0);
                if (position != 0) {
                    header.word8 = NetBuffer_SetAddress(packet, snap->unconfirmed->last++);
                    snap->unconfirmed->wait++;
                    memcpy(position, &header, sizeof(header));
                }
            }
        }
        NetBuffer_SetFirstSent(packet, now);
        NetBuffer_SetSequence(packet, PACKET_TIME(snap, packet) + snap->latency);
    }
    if (!NetNode_HasFlags(&packet->node, BUFFER_READY)) {
        NetBuffer_HeadersToNetwork(packet);
        mark = Net_HostToNetwork32(PACKET_MARK);
        NetBuffer_Append(packet, &mark, 4);
        NetNode_SetFlags(&packet->node, BUFFER_READY);
    }
    sent = Net_SendTo(snap->socket, NetBuffer_Data(packet), NetNode_Length(&packet->node), 0, &snap->server,
                      sizeof(snap->server));
    if (sent != NetNode_Length(&packet->node)) {
        snap->error = 500;
        return;
    }
    if (NetNode_HasFlags(&packet->node, BUFFER_RELIABLE)) {
        error = NetList_Append(&snap->unconfirmed->list, packet);
        if (error != 0) {
            return;
        }
    } else {
        error = NetPool_Return(snap->pool, packet);
        if (error != 0) {
            return;
        }
    }
    snap->waiting->last = now;
}

/* Splits a packet into its messages, and drops those that came before. */
static s32 Snap_TakeApart(NetBuffer *packet, Snap *snap, u32 now, s32 size) {
    NetBuffer *message;
    NetList *list;
    NetMessageHeader header;
    u8 *position;
    s32 length;
    s32 i;
    s32 drop = 1;
    u32 number = 0;
    s32 error;

    if (((NetMessageHeader *)packet->data)->length & SNAP_CONFIRMS) {
        SnapSendQueue_Confirm(snap, snap->unconfirmed, ((NetMessageHeader *)packet->data)->wordC, size);
        NetBuffer_SetOwner(packet, ((NetMessageHeader *)packet->data)->wordC);
    }
    if (((NetMessageHeader *)packet->data)->length & SNAP_RELIABLE) {
        number = ((NetMessageHeader *)packet->data)->word8;
        SnapSendQueue_AddMarker(snap, snap->waiting, number);
        if (number >= snap->received->sequence) {
            NetBuffer_SetAddress(packet, number);
            drop = 0;
        }
        list = &snap->received->list;
    } else {
        if (((NetMessageHeader *)packet->data)->word8 >= snap->receiveSequence) {
            snap->receiveSequence = ((NetMessageHeader *)packet->data)->word8;
            drop = 0;
        }
        list = &snap->ready;
    }
    if (!drop) {
        error = NetList_Append(list, packet);
        if (error != 0) {
            gSnapError = 6001;
            return error;
        }
    }
    if (((NetMessageHeader *)packet->data)->length & SNAP_BUNDLED) {
        position = NetBuffer_Data(packet);
        length = ((NetMessageHeader *)packet->data)->length & 0x3FF;
        for (i = 0; i < 56; i++) {
            position += length;
            if (position + sizeof(header) > NetBuffer_End(packet)) {
                break;
            }
            memcpy(&header, position, sizeof(header));
            length = header.length & 0x3FF;
            if (header.length & SNAP_RELIABLE) {
                if (number == 0) {
                    number = header.word8;
                    SnapSendQueue_AddMarker(snap, snap->waiting, number);
                }
                if (number < snap->received->sequence) {
                    continue;
                }
                list = &snap->received->list;
            } else {
                if (header.word8 < snap->receiveSequence) {
                    continue;
                }
                snap->receiveSequence = header.word8;
                list = &snap->ready;
            }
            error = NetPool_Take(snap->pool, &message, length, 1, 0);
            if (error < 0) {
                gSnapError = 6002;
                return error;
            }
            error = NetBuffer_Append(message, position, length);
            if (error < 0) {
                gSnapError = 6003;
                return error;
            }
            NetBuffer_SetAddress(message, number);
            error = NetList_Append(list, message);
            if (error != 0) {
                gSnapError = 6004;
                return error;
            }
        }
    }
    NetNode_SetLength(&packet->node, ((NetMessageHeader *)packet->data)->length & 0x3FF);
    if (drop) {
        error = NetPool_Return(snap->pool, packet);
        if (error != 0) {
            return error;
        }
    }
    return 0;
}

static s32 Snap_HandleReady(Snap *snap) {
    s32 error;
    NetBuffer *message;

    while (NetList_Count(&snap->ready) != 0) {
        error = NetList_TakeFirst(&snap->ready, &message);
        if (error == NET_LIST_EMPTY) {
            break;
        }
        if (error != 0) {
            return error;
        }
        Snap_Handle(snap, message);
        error = NetPool_Return(snap->pool, message);
        if (error != 0) {
            return error;
        }
    }
    return 0;
}

/* Introduces the client to the server that the login gave it. */
void Snap_SendMove(Snap *snap) {
    s32 error;
    s32 size;
    s32 optionSize;
    SnapLogin *login;
    NetBuffer *message;

    login = &snap->login;
    Snap_SetServer(snap, snap->nextAddress, snap->nextPort);
    size = login->dataSize + 0x128;
    login->dataSize = SWAP32(login->dataSize);
    message = Snap_NewLargeMessage(snap);
    if (message == 0) {
        return;
    }
    error = NetBuffer_Append(message, &snap->login, size);
    if (error != 0) {
        return;
    }
    if (NetBuffer_Extend(message, 14) == 0) {
        return;
    }
    SnapOptions_Clear(message->data + size + sizeof(NetMessageHeader));
    SnapOptions_Set(message->data + size + sizeof(NetMessageHeader), 'MR', snap->maxRetries);
    SnapOptions_Set(message->data + size + sizeof(NetMessageHeader), 'LC', snap->latency);
    optionSize = SnapOptions_Size(message->data + size + sizeof(NetMessageHeader));
    SnapOptions_ToNetwork(message->data + size + sizeof(NetMessageHeader));
    if (Snap_Send(snap, message, SNAP_FROM_CLIENT | SNAP_ABOUT_WORLD, size + optionSize, 1, 0) != 0) {
        return;
    }
}

static void Snap_UpdateLogin(Snap *snap) {
    switch (snap->state) {
        case SNAP_LOGGING_IN:
            if (snap->now > snap->stateTime + snap->timeout) {
                Snap_LoginTimedOut(snap);
            }
            break;
        case SNAP_MOVING:
            if (snap->now > snap->stateTime + 500) {
                if (NetList_Count(&snap->waiting->list) == 0) {
                    Snap_SendMove(snap);
                    snap->stateTime = snap->now;
                    snap->state = SNAP_MOVED;
                } else if (snap->now > snap->stateTime + snap->timeout) {
                    Snap_LoginTimedOut(snap);
                }
            }
            break;
        case SNAP_MOVED:
            if (snap->now > snap->timeout + snap->stateTime) {
                Snap_LoginTimedOut(snap);
            }
            break;
    }
}

#define SET_CLEAR(set) \
    ({ \
        u32 i; \
        char *next = (char *)(set); \
        for (i = 0; i < sizeof(*(set)); ++i) { \
            *next++ = 0; \
        } \
    })
#define SET_ADD(set, n) ((set)->bits[(n) / 64U] |= ((s64)1 << ((n) % 64U)))

/* Sends and receives what it can without waiting. The game calls this all the time. */
s32 Snap_Update(s32 connection) {
    Snap *snap;
    NetBuffer *packet = 0;
    NetSocketAddress from;
    NetTime wait;
    NetSocketSet read;
    NetSocketSet write;
    s32 ready;
    u32 size;
    s32 fromSize;
    u32 limit;
    u32 now;
    NetNode *first;
    u32 mark;
    u8 *end;
    s32 good;
    s32 waiting;
    s32 error;

    if (connection != 1 || gSnapConnections[connection] == 0) {
        return -1;
    }
    snap = gSnapConnections[connection];
    SET_CLEAR(&read);
    SET_CLEAR(&write);
    SET_ADD(&read, snap->receiveSocket);
    wait.seconds = 0;
    wait.microseconds = 0;
    now = Snap_Time();
    snap->now = now;
    Snap_UpdateLogin(snap);
    if (snap->error != 0) {
        gSnapError = snap->error;
        return SNAP_FAILED;
    }
    limit = snap->receiveSocket + 10;
    if (NetList_Count(&snap->waiting->list) != 0) {
        snap->traffic.sendChecks++;
        first = NetList_First(&snap->waiting->list);
        if (NetNode_HasFlags(first, BUFFER_CONFIRMS) ||
            (snap->waiting->last + snap->waiting->wait < now && NetList_Count(&snap->unconfirmed->list) < 10U)) {
            if (limit <= snap->socket) {
                limit = snap->socket + 1;
            }
            SET_ADD(&write, snap->socket);
        } else {
            snap->traffic.sendsDelayed++;
        }
    } else {
        snap->traffic.nothingToSend++;
    }
    ready = Net_Select(limit, &read, &write, 0, &wait);
    while (ready > 0) {
        ready = 0;
        if (NET_SET_HAS(&write, snap->socket)) {
            snap->traffic.sends++;
            Snap_SendPacket(snap, now);
            if (snap->error != 0) {
                gSnapError = snap->error;
                return SNAP_FAILED;
            }
        }
        if (NET_SET_HAS(&read, snap->receiveSocket)) {
            snap->traffic.packetsReceived++;
            error = Net_SocketOption(snap->receiveSocket, NET_COUNT_WAITING, &waiting);
            if (error != 0) {
                waiting = PACKET_ROOM;
            }
            if (waiting > PACKET_ROOM) {
                waiting = PACKET_ROOM;
            }
            error = NetPool_Take(snap->pool, &packet, waiting, 1, 0);
            if (error != 0) {
                snap->traffic.buffersMissing++;
                break;
            }
            fromSize = sizeof(from);
            size = Net_ReceiveFrom(snap->receiveSocket, packet->data, NetBuffer_Room(packet), 0, &from, &fromSize);
            good = 1;
            snap->traffic.packetsRead++;
            if (from.address != snap->server.address || from.port != snap->server.port) {
                good = 0;
            }
            if (size < sizeof(NetMessageHeader) + 4) {
                good = 0;
            }
            if (good) {
                NetNode_SetFlags(&packet->node, BUFFER_RECEIVED);
                end = packet->data;
                end = end + size - 4;
                memcpy(&mark, end, 4);
                size -= 4;
                mark = SWAP32(mark);
                if ((mark & ~0xFF) != (PACKET_MARK & ~0xFF)) {
                    good = 0;
                } else {
                    NetNode_SetLength(&packet->node, size);
                    error = NetBuffer_HeadersToHost(packet);
                    if (error != 0) {
                        good = 0;
                    }
                }
            }
            if (!good) {
                NetPool_Return(snap->pool, packet);
                packet = 0;
                snap->traffic.packetsRefused++;
            }
        } else {
            snap->traffic.emptyReads++;
        }
    }
    if (packet != 0) {
        error = Snap_TakeApart(packet, snap, now, size);
        if (error != 0) {
            return SNAP_FAILED;
        }
    }
    error = Snap_MoveReceived(snap);
    if (error != 0) {
        gSnapError = error + 7000;
        return SNAP_FAILED;
    }
    error = Snap_HandleReady(snap);
    if (error != 0) {
        gSnapError = error + 8000;
        return SNAP_FAILED;
    }
    error = Snap_SendAgain(snap, now);
    if (error != 0) {
        gSnapError = snap->error;
        return SNAP_FAILED;
    }
    return 0;
}
