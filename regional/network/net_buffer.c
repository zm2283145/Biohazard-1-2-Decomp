// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* Packet buffers, and the pools they are taken from and returned to. */
#include "regional/network/net_buffer.h"

#define BUFFER_ROOM(size) ((size) - sizeof(NetBuffer))

s32 NetPool_Create(NetPool **out, u16 smallCount, u16 mediumCount, u16 largeCount) {
    s32 error;
    NetPool *pool;
    NetNode *node;

    pool = Net_Alloc(sizeof(NetPool));
    if (pool == 0) {
        return NET_LIST_NO_MEMORY;
    }
    pool->stats.smallSize = 0xEC;
    pool->stats.mediumSize = 0x22C;
    pool->stats.largeSize = 0x3AC;
    pool->smallLow = 6;
    pool->mediumLow = 3;
    pool->largeLow = 3;
    NetPool_ResetStats(pool);
    error = NetList_Init(&pool->small, 0);
    if (error != 0) {
        return error;
    }
    for (pool->stats.smallTotal = 0; pool->stats.smallTotal < smallCount; pool->stats.smallTotal++) {
        error = NetNode_CreateInList(&pool->small, &node, pool->stats.smallSize, 0);
        if (error != 0) {
            return error;
        }
    }
    pool->stats.smallLeast = pool->stats.smallTotal;
    error = NetList_Init(&pool->medium, 0);
    if (error != 0) {
        return error;
    }
    for (pool->stats.mediumTotal = 0; pool->stats.mediumTotal < mediumCount; pool->stats.mediumTotal++) {
        error = NetNode_CreateInList(&pool->medium, &node, pool->stats.mediumSize, 1);
        if (error != 0) {
            return error;
        }
    }
    pool->stats.mediumLeast = pool->stats.mediumTotal;
    error = NetList_Init(&pool->large, 0);
    if (error != 0) {
        return error;
    }
    for (pool->stats.largeTotal = 0; pool->stats.largeTotal < largeCount; pool->stats.largeTotal++) {
        error = NetNode_CreateInList(&pool->large, &node, pool->stats.largeSize, 2);
        if (error != 0) {
            return error;
        }
    }
    pool->stats.largeLeast = pool->stats.largeTotal;
    *out = pool;
    return error;
}

/* Takes a buffer with room for size bytes. A list that has run low is skipped when keepReserve is set. */
s32 NetPool_Take(NetPool *pool, NetBuffer **out, u16 size, s32 smallFirst, s32 keepReserve) {
    s32 error = NET_POOL_EMPTY;

    *out = 0;
    if (smallFirst != 0) {
        if (size <= BUFFER_ROOM(pool->stats.smallSize)) {
            if (NetList_HasFlags(&pool->small, 1) == 0 || keepReserve == 0) {
                error = NetList_TakeFirst(&pool->small, out);
                if (error == 0) {
                    pool->stats.smallTaken++;
                    if (NetList_Count(&pool->small) < pool->stats.smallLeast) {
                        pool->stats.smallLeast = NetList_Count(&pool->small);
                    }
                    if (NetList_Count(&pool->small) < pool->smallLow) {
                        NetList_SetFlags(&pool->small, 1);
                    }
                    return error;
                }
                if (error != NET_LIST_EMPTY) {
                    return error;
                }
            }
            pool->stats.smallFirstMisses++;
        }
        if (size <= BUFFER_ROOM(pool->stats.mediumSize)) {
            if (NetList_HasFlags(&pool->medium, 1) == 0 || keepReserve == 0) {
                error = NetList_TakeFirst(&pool->medium, out);
                if (error == 0) {
                    pool->stats.mediumTaken++;
                    if (NetList_Count(&pool->medium) < pool->stats.mediumLeast) {
                        pool->stats.mediumLeast = NetList_Count(&pool->medium);
                    }
                    if (NetList_Count(&pool->medium) < pool->mediumLow) {
                        NetList_SetFlags(&pool->medium, 1);
                    }
                    return error;
                }
                if (error != NET_LIST_EMPTY) {
                    return error;
                }
            }
            pool->stats.smallFirstMisses++;
        }
        if (size <= BUFFER_ROOM(pool->stats.largeSize)) {
            if (NetList_HasFlags(&pool->large, 1) == 0 || keepReserve == 0) {
                error = NetList_TakeFirst(&pool->large, out);
                if (error == 0) {
                    pool->stats.largeTaken++;
                    if (NetList_Count(&pool->large) < pool->stats.largeLeast) {
                        pool->stats.largeLeast = NetList_Count(&pool->large);
                    }
                    if (NetList_Count(&pool->large) < pool->largeLow) {
                        NetList_SetFlags(&pool->large, 1);
                    }
                    return error;
                }
                if (error != NET_LIST_EMPTY) {
                    return error;
                }
            }
            pool->stats.smallFirstMisses++;
        }
    } else {
        if (size <= BUFFER_ROOM(pool->stats.largeSize)) {
            if (NetList_HasFlags(&pool->large, 1) == 0 || keepReserve == 0) {
                error = NetList_TakeFirst(&pool->large, out);
                if (error == 0) {
                    pool->stats.largeTaken++;
                    if (NetList_Count(&pool->large) < pool->stats.largeLeast) {
                        pool->stats.largeLeast = NetList_Count(&pool->large);
                    }
                    if (NetList_Count(&pool->large) < pool->largeLow) {
                        NetList_SetFlags(&pool->large, 1);
                    }
                    return error;
                }
                if (error != NET_LIST_EMPTY) {
                    return error;
                }
            }
            pool->stats.largeFirstMisses++;
        }
        if (size <= BUFFER_ROOM(pool->stats.mediumSize)) {
            if (NetList_HasFlags(&pool->medium, 1) == 0 || keepReserve == 0) {
                error = NetList_TakeFirst(&pool->medium, out);
                if (error == 0) {
                    pool->stats.mediumTaken++;
                    if (NetList_Count(&pool->medium) < pool->stats.mediumLeast) {
                        pool->stats.mediumLeast = NetList_Count(&pool->medium);
                    }
                    if (NetList_Count(&pool->medium) < pool->mediumLow) {
                        NetList_SetFlags(&pool->medium, 1);
                    }
                    return error;
                }
                if (error != NET_LIST_EMPTY) {
                    return error;
                }
            }
            pool->stats.largeFirstMisses++;
        }
        if (size <= BUFFER_ROOM(pool->stats.smallSize)) {
            if (NetList_HasFlags(&pool->small, 1) == 0 || keepReserve == 0) {
                error = NetList_TakeFirst(&pool->small, out);
                if (error == 0) {
                    pool->stats.smallTaken++;
                    if (NetList_Count(&pool->small) < pool->stats.smallLeast) {
                        pool->stats.smallLeast = NetList_Count(&pool->small);
                    }
                    if (NetList_Count(&pool->small) < pool->smallLow) {
                        NetList_SetFlags(&pool->small, 1);
                    }
                    return error;
                }
                if (error != NET_LIST_EMPTY) {
                    return error;
                }
            }
            pool->stats.largeFirstMisses++;
        }
    }
    return error;
}

s32 NetPool_Return(NetPool *pool, NetBuffer *buffer) {
    s32 error = 0;
    NetNode *node = &buffer->node;

    error = NetBuffer_Clear(buffer);
    if (error != 0) {
        return error;
    }
    if (NetNode_Size(node) == pool->stats.smallSize) {
        NetNode_SetKind(node, 0);
        pool->stats.smallReturned++;
        error = NetList_Append(&pool->small, node);
        if (error != 0) {
            return error;
        }
        if (NetList_HasFlags(&pool->small, 1) != 0 && NetList_Count(&pool->small) > pool->smallLow) {
            NetList_ClearFlags(&pool->small, 1);
        }
    }
    if (NetNode_Size(node) == pool->stats.mediumSize) {
        NetNode_SetKind(node, 1);
        pool->stats.mediumReturned++;
        error = NetList_Append(&pool->medium, node);
        if (error != 0) {
            return error;
        }
        if (NetList_HasFlags(&pool->medium, 1) != 0 && NetList_Count(&pool->medium) > pool->mediumLow) {
            NetList_ClearFlags(&pool->medium, 1);
        }
    }
    if (NetNode_Size(node) == pool->stats.largeSize) {
        NetNode_SetKind(node, 2);
        pool->stats.largeReturned++;
        error = NetList_Append(&pool->large, node);
        if (error != 0) {
            return error;
        }
        if (NetList_HasFlags(&pool->large, 1) != 0 && NetList_Count(&pool->large) > pool->largeLow) {
            NetList_ClearFlags(&pool->large, 1);
        }
    }
    return error;
}

s32 NetPool_Update(NetPool *pool) {
    return 0;
}

s32 NetPool_GetStats(NetPool *pool, NetPoolStats *out) {
    memcpy(out, &pool->stats, sizeof(NetPoolStats));
    return 0;
}

s32 NetPool_ResetStats(NetPool *pool) {
    pool->stats.smallTaken = 0;
    pool->stats.smallReturned = 0;
    pool->stats.mediumTaken = 0;
    pool->stats.mediumReturned = 0;
    pool->stats.largeTaken = 0;
    pool->stats.largeReturned = 0;
    pool->stats.largeFirstMisses = 0;
    pool->stats.smallFirstMisses = 0;
    pool->stats.smallLeast = pool->stats.smallTotal;
    pool->stats.mediumLeast = pool->stats.mediumTotal;
    pool->stats.largeLeast = pool->stats.largeTotal;
    return 0;
}

s32 NetPool_Delete(NetPool *pool) {
    s32 error = 0;
    NetBuffer *buffer;

    if (NetList_Count(&pool->small) != pool->stats.smallTotal ||
        NetList_Count(&pool->medium) != pool->stats.mediumTotal ||
        NetList_Count(&pool->large) != pool->stats.largeTotal) {
        return NET_POOL_IN_USE;
    }
    error = 0;
    while (error != NET_LIST_EMPTY) {
        error = NetList_TakeFirst(&pool->small, &buffer);
        if (error == NET_LIST_EMPTY) {
            continue;
        }
        if (error != 0) {
            return error;
        }
        error = NetBuffer_Delete(buffer);
        if (error != 0) {
            return error;
        }
    }
    error = 0;
    while (error != NET_LIST_EMPTY) {
        error = NetList_TakeFirst(&pool->medium, &buffer);
        if (error == NET_LIST_EMPTY) {
            continue;
        }
        if (error != 0) {
            return error;
        }
        error = NetBuffer_Delete(buffer);
        if (error != 0) {
            return error;
        }
    }
    error = 0;
    while (error != NET_LIST_EMPTY) {
        error = NetList_TakeFirst(&pool->large, &buffer);
        if (error == NET_LIST_EMPTY) {
            continue;
        }
        if (error != 0) {
            return error;
        }
        error = NetBuffer_Delete(buffer);
        if (error != 0) {
            return error;
        }
    }
    Net_Free(pool);
    return 0;
}

s32 NetBuffer_Clear(NetBuffer *buffer) {
    buffer->sentTime = 0;
    buffer->sequence = 0;
    buffer->firstSent = 0;
    buffer->deadline = 0;
    buffer->sendCount = 0;
    buffer->owner = 0;
    buffer->address = 0;
    NetNode_SetLength(&buffer->node, 0);
    NetNode_ClearFlags(&buffer->node, 0xFFFF);
    return 0;
}

s32 NetBuffer_Create(NetBuffer **out, u16 size, s32 kind) {
    s32 error = 0;
    NetBuffer *buffer;

    error = NetNode_Create((NetNode **)&buffer, size, kind);
    if (error != 0) {
        return error;
    }
    error = NetBuffer_Clear(buffer);
    if (error != 0) {
        return error;
    }
    *out = buffer;
    return error;
}

s32 NetBuffer_CreateInList(NetList *list, NetBuffer **out, u16 size, s32 kind) {
    s32 error = 0;
    NetBuffer *buffer;

    error = NetBuffer_Create(&buffer, size, kind);
    if (error != 0) {
        return error;
    }
    error = NetList_Append(list, buffer);
    if (error != 0) {
        return error;
    }
    *out = buffer;
    return error;
}

u8 *NetBuffer_End(register NetBuffer *buffer) {
    u8 *end = buffer->data;

    end += NetNode_Length(&buffer->node);
    return end;
}

u8 *NetBuffer_Empty(register NetBuffer *buffer) {
    NetNode_SetLength(&buffer->node, 0);
    return NetBuffer_End(buffer);
}

/* Adds size bytes to the end of the buffer and returns where they start, or 0 when they do not fit. */
void *NetBuffer_Extend(register NetBuffer *buffer, register u16 size) {
    u8 *start = NetBuffer_End(buffer);

    if (NetBuffer_HasRoom(buffer, size) != 0) {
        NetNode_SetLength(&buffer->node, NetNode_Length(&buffer->node) + size);
    } else {
        return 0;
    }
    return start;
}

s32 NetBuffer_HasRoom(register NetBuffer *buffer, register u16 size) {
    register s32 fits;

    fits = NetNode_Length(&buffer->node) + size <= NetNode_Size(&buffer->node) - sizeof(NetBuffer);
    return fits;
}

s32 NetBuffer_SentTime(register NetBuffer *buffer) {
    return buffer->sentTime;
}

s32 NetBuffer_SetSentTime(register NetBuffer *buffer, register s32 time) {
    buffer->sentTime = time;
    return buffer->sentTime;
}

s32 NetBuffer_Sequence(register NetBuffer *buffer) {
    return buffer->sequence;
}

s32 NetBuffer_SetSequence(register NetBuffer *buffer, register s32 sequence) {
    buffer->sequence = sequence;
    return buffer->sequence;
}

s32 NetBuffer_FirstSent(register NetBuffer *buffer) {
    return buffer->firstSent;
}

s32 NetBuffer_SetFirstSent(register NetBuffer *buffer, register s32 time) {
    buffer->firstSent = time;
    return buffer->firstSent;
}

s32 NetBuffer_Deadline(register NetBuffer *buffer) {
    return buffer->deadline;
}

s32 NetBuffer_SetDeadline(register NetBuffer *buffer, register s32 time) {
    buffer->deadline = time;
    return buffer->deadline;
}

s32 NetBuffer_IsBefore(register NetBuffer *buffer, register s32 time) {
    return buffer->deadline < time;
}

s32 NetBuffer_SendCount(register NetBuffer *buffer) {
    return buffer->sendCount;
}

s32 NetBuffer_SetSendCount(register NetBuffer *buffer, register s32 count) {
    buffer->sendCount = count;
    return buffer->sendCount;
}

s32 NetBuffer_CountSend(register NetBuffer *buffer) {
    return ++buffer->sendCount;
}

void *NetBuffer_Owner(register NetBuffer *buffer) {
    return buffer->owner;
}

void *NetBuffer_SetOwner(register NetBuffer *buffer, register void *owner) {
    buffer->owner = owner;
    return buffer->owner;
}

u32 NetBuffer_Address(register NetBuffer *buffer) {
    return buffer->address;
}

u32 NetBuffer_SetAddress(register NetBuffer *buffer, register u32 address) {
    buffer->address = address;
    return buffer->address;
}

u8 *NetBuffer_Data(register NetBuffer *buffer) {
    u8 *data = buffer->data;

    return data;
}

s32 NetBuffer_Room(NetBuffer *buffer) {
    return NetNode_Size(&buffer->node) - NetNode_Length(&buffer->node) - sizeof(NetBuffer);
}

s32 NetBuffer_Append(NetBuffer *buffer, void *data, s32 size) {
    if (NetBuffer_HasRoom(buffer, size) == 0) {
        return NET_BUFFER_FULL;
    }
    memcpy(NetBuffer_End(buffer), data, size);
    NetBuffer_Extend(buffer, size);
    return 0;
}

s32 NetBuffer_CopyOut(NetBuffer *buffer, void *out, s32 size) {
    s32 length;

    length = NetNode_Length(&buffer->node);
    if (length > size) {
        length = size;
    }
    memcpy(out, NetBuffer_Data(buffer), length);
    return length;
}

s32 NetBuffer_AppendBuffer(NetBuffer *buffer, NetBuffer *from) {
    s32 length;

    length = NetNode_Length(&from->node);
    if (NetBuffer_HasRoom(buffer, (u16)length + 4) == 0) {
        return NET_BUFFER_FULL;
    }
    memcpy(NetBuffer_End(buffer), NetBuffer_Data(from), length);
    NetBuffer_Extend(buffer, length);
    return 0;
}

s32 NetBuffer_Copy(NetBuffer *from, NetBuffer *to) {
    if (NetNode_Size(&to->node) - sizeof(NetBuffer) < NetNode_Length(&from->node)) {
        return NET_BUFFER_FULL;
    }
    memcpy(&to->sentTime, &from->sentTime, NetNode_Length(&from->node) + sizeof(NetBuffer) - sizeof(NetNode));
    NetNode_SetLength(&to->node, NetNode_Length(&from->node));
    NetNode_ClearFlags(&to->node, 0xFFFF);
    NetNode_SetFlags(&to->node, NetNode_SetFlags(&from->node, 0));
    return 0;
}

/* The name says what the code does. It was probably meant to test for an address on a multiple of four. */
s32 NetBuffer_IsNull(NetBuffer *buffer, void *address) {
    register u32 result;

    result = (u32)address & ~3;
    result = result == 0;
    return result;
}

s32 NetBuffer_AppendMessage(NetBuffer *buffer, void *message) {
    s32 error;
    s32 length;
    NetMessageHeader header;

    memcpy(&header, message, sizeof(header));
    length = (u16)(header.length & 0x3FF);
    error = NetBuffer_Append(buffer, message, length);
    return error;
}

/* The message after the given one, or 0. Its header is copied to header when that is given. */
u8 *NetBuffer_NextMessage(NetBuffer *buffer, u8 *message, NetMessageHeader *header) {
    s32 left;
    s32 length;
    NetMessageHeader *used;
    NetMessageHeader copy;

    if (header == 0) {
        used = &copy;
    } else {
        used = header;
    }
    memcpy(used, message, sizeof(copy));
    length = (u16)(used->length & 0x3FF);
    left = NetNode_Length(&buffer->node) - (message - NetBuffer_Data(buffer)) - length;
    if (left < (s32)sizeof(copy)) {
        return 0;
    }
    return message + length;
}

s32 NetBuffer_HeadersToNetwork(NetBuffer *buffer) {
    s32 length;
    s32 left;
    u8 *message;
    NetMessageHeader *header;
    NetMessageHeader copy;

    left = NetNode_Length(&buffer->node);
    message = NetBuffer_Data(buffer);
    while (message != 0) {
        if (left < (s32)sizeof(copy)) {
            return NET_BUFFER_BAD_LENGTH;
        }
        if (NetBuffer_IsNull(buffer, message) != 0) {
            header = (NetMessageHeader *)message;
        } else {
            memcpy(&copy, message, sizeof(copy));
            header = &copy;
        }
        length = (u16)(header->length & 0x3FF);
        header->length = Net_HostToNetwork16(header->length);
        header->type = Net_HostToNetwork16(header->type);
        header->word4 = Net_HostToNetwork32(header->word4);
        header->word8 = Net_HostToNetwork32(header->word8);
        header->wordC = Net_HostToNetwork32(header->wordC);
        if (NetBuffer_IsNull(buffer, message) == 0) {
            memcpy(message, &copy, sizeof(copy));
        }
        left -= length;
        if (left == 0) {
            break;
        }
        message = NetBuffer_Advance(buffer, message, length);
    }
    return 0;
}

s32 NetBuffer_HeadersToHost(NetBuffer *buffer) {
    s32 length;
    s32 left;
    u8 *message;
    NetMessageHeader *header;
    NetMessageHeader copy;

    left = NetNode_Length(&buffer->node);
    message = NetBuffer_Data(buffer);
    while (message != 0) {
        if (left < (s32)sizeof(copy)) {
            return NET_BUFFER_BAD_LENGTH;
        }
        if (NetBuffer_IsNull(buffer, message) != 0) {
            header = (NetMessageHeader *)message;
        } else {
            memcpy(&copy, message, sizeof(copy));
            header = &copy;
        }
        header->length = Net_NetworkToHost16(header->length);
        header->type = Net_NetworkToHost16(header->type);
        header->word4 = Net_NetworkToHost32(header->word4);
        header->word8 = Net_NetworkToHost32(header->word8);
        header->wordC = Net_NetworkToHost32(header->wordC);
        length = (u16)(header->length & 0x3FF);
        if (length < (s32)sizeof(copy) || length > left) {
            return NET_MESSAGE_TOO_SHORT;
        }
        if (NetBuffer_IsNull(buffer, message) == 0) {
            memcpy(message, &copy, sizeof(copy));
        }
        left -= length;
        if (left == 0) {
            break;
        }
        if (left < 0) {
            return NET_BUFFER_BAD_LENGTH;
        }
        message = NetBuffer_Advance(buffer, message, length);
    }
    return 0;
}

s32 NetBuffer_HasAddress(NetNode *node, u32 address) {
    NetBuffer *buffer = (NetBuffer *)node;

    if (buffer->address == address) {
        return 1;
    }
    return 0;
}

s32 NetBuffer_Delete(NetBuffer *buffer) {
    Net_Free(buffer);
    return 0;
}

/* The place size bytes after position, or 0 when that is outside the buffer's data. */
u8 *NetBuffer_Advance(NetBuffer *buffer, register u8 *position, register s32 size) {
    position += size;
    if (NetBuffer_Data(buffer) > position || NetBuffer_Data(buffer) + NetNode_Length(&buffer->node) <= position) {
        return 0;
    }
    return position;
}
