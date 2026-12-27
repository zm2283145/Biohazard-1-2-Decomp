// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* The US and PAL network library: the queues of a connection. */
#include "regional/network/snap.h"

SnapSendQueue *SnapSendQueue_Create(s32 size) {
    SnapSendQueue *queue;

    queue = Net_Alloc(sizeof(SnapSendQueue));
    if (queue == 0) {
        return queue;
    }
    queue->wait = 0;
    queue->last = 0;
    NetList_Init(&queue->list, 0);
    return queue;
}

void SnapSendQueue_Delete(Snap *snap, SnapSendQueue *queue) {
    NetNode *node;
    s32 error = 0;

    while (error == 0) {
        error = NetList_TakeFirst(&queue->list, &node);
        if (error != 0) {
            break;
        }
        error = NetPool_Return(snap->pool, (NetBuffer *)node);
    }
    Net_Free(queue);
}

SnapReceiveQueue *SnapReceiveQueue_Create(s32 size) {
    SnapReceiveQueue *queue;

    queue = Net_Alloc(sizeof(SnapReceiveQueue));
    if (queue == 0) {
        return queue;
    }
    queue->sequence = 0;
    NetList_Init(&queue->list, 0);
    return queue;
}

s32 SnapReceiveQueue_Delete(Snap *snap, SnapReceiveQueue *queue) {
    NetNode *node;
    s32 error = 0;

    while (error == 0) {
        error = NetList_TakeFirst(&queue->list, &node);
        if (error != 0) {
            break;
        }
        error = NetPool_Return(snap->pool, (NetBuffer *)node);
    }
    Net_Free(queue);
    return 0;
}

s32 SnapSendQueue_AddMarker(Snap *snap, SnapSendQueue *queue, u32 owner) {
    NetNode *node;
    s32 error;

    node = NetList_First(&queue->list);
    while (!NetList_IsEnd(&queue->list, node)) {
        if (!NetNode_HasFlags(node, 0x1000)) {
            break;
        }
        node = NetNode_Next(node);
    }
    if (NetList_IsEnd(&queue->list, node)) {
        error = NetPool_Take(snap->pool, (NetBuffer **)&node, 0x10, 1, 0);
        if (error != 0) {
            return error;
        }
        NetList_Append(&queue->list, node);
        NetNode_SetFlags(node, 0x200);
    }
    NetNode_SetFlags(node, 0x1000);
    NetBuffer_SetOwner((NetBuffer *)node, owner);
    return 0;
}

/* The message must already have its header and its data. */
s32 Snap_Send(Snap *snap, NetBuffer *message, u16 type, u16 size, u8 number, u8 sequence) {
    if (snap->error != 0) {
        return SNAP_FAILED;
    }
    if (NetNode_Length(&message->node) != size + sizeof(NetMessageHeader)) {
        return SNAP_FAILED;
    }
    ((NetMessageHeader *)message->data)->word4 = snap->session;
    ((NetMessageHeader *)message->data)->length = type;
    ((NetMessageHeader *)message->data)->type = sequence;
    ((NetMessageHeader *)message->data)->type <<= 8;
    ((NetMessageHeader *)message->data)->type |= number;
    ((NetMessageHeader *)message->data)->length |= (size + sizeof(NetMessageHeader)) & 0x3FF;
    if (type & SNAP_RELIABLE) {
        NetBuffer_SetDeadline(message, 0x11);
        NetNode_SetFlags(&message->node, 0x8001);
    } else {
        NetNode_SetFlags(&message->node, 2);
        ((NetMessageHeader *)message->data)->word8 = snap->sendSequence++;
    }
    NetList_Append(&snap->waiting->list, &message->node);
    return 0;
}

static void Snap_MeasureLatency(Snap *snap, NetBuffer *message, s32 size) {
    s32 answeredSent = 0;

    if (NetBuffer_SendCount(message) > 0) {
        answeredSent = NetBuffer_FirstSent(message) - NetBuffer_SendCount(message) * snap->latency -
                       NetBuffer_Deadline(message);
    }
    Snap_UpdateLatency(&snap->latency, snap->now, NetBuffer_FirstSent(message), answeredSent,
                       NetBuffer_SendCount(message), NetNode_Length(&message->node) + size);
}

/* The other side has the reliable message with this number. It may be waiting to be sent again. */
void SnapSendQueue_Confirm(Snap *snap, SnapSendQueue *queue, u32 number, s32 size) {
    NetNode *found;
    NetList *list;
    s32 error;

    error = NetList_Find(&queue->list, &found, NetBuffer_HasAddress, number);
    if (error < 0) {
        return;
    }
    if (found == 0) {
        error = NetList_Find(&snap->waiting->list, &found, NetBuffer_HasAddress, number);
        if (error < 0) {
            return;
        }
        if (found == 0) {
            return;
        }
        list = &snap->waiting->list;
    } else {
        list = &queue->list;
    }
    NetNode_SetFlags(found, 0x800);
    NetList_Remove(list, found);
    Snap_MeasureLatency(snap, (NetBuffer *)found, size);
    NetPool_Return(snap->pool, (NetBuffer *)found);
}

/* Moves the reliable messages whose turn it is to the list of messages to handle. */
s32 Snap_MoveReceived(Snap *snap) {
    s32 error;
    s32 moved;
    NetNode *node;
    NetNode *next;
    NetList *list;

    list = &snap->received->list;
    while (NetList_Count(list) != 0) {
        node = NetList_First(list);
        moved = 0;
        while (!NetList_IsEnd(list, node)) {
            next = NetNode_Next(node);
            if (NetBuffer_Address((NetBuffer *)node) == snap->received->sequence) {
                moved = 1;
                error = NetList_Remove(list, node);
                if (error != 0) {
                    return error;
                }
                error = NetList_Append(&snap->ready, node);
                if (error != 0) {
                    return error;
                }
            }
            node = next;
        }
        if (!moved) {
            break;
        }
        snap->received->sequence++;
    }
    return 0;
}
