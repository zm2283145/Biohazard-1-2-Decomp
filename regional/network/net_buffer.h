/* Lists, packet buffers and buffer pools of the US and PAL network library.
   The library's own names are unknown: the names here describe what the code does. */
#ifndef REGIONAL_NETWORK_NET_BUFFER_H
#define REGIONAL_NETWORK_NET_BUFFER_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

enum {
    NET_LIST_NO_MEMORY = -6999,
    NET_LIST_EMPTY = -6998,
    NET_LIST_NOT_EMPTY = -6997,
    NET_POOL_IN_USE = -7999,
    NET_BUFFER_FULL = -7998,
    NET_BUFFER_BAD_LENGTH = -7997,
    NET_POOL_EMPTY = -7996,
    NET_MESSAGE_TOO_SHORT = -7995
};

/* What a list asks its lock routine to do. */
enum { NET_LOCK_CREATE, NET_LOCK_ENTER, NET_LOCK_LEAVE, NET_LOCK_DELETE };

typedef struct NetNode {
    struct NetNode *next;
    struct NetNode *previous;
    u16 size;
    u16 kind;
    u16 length;
    u16 flags;
} NetNode;

typedef struct NetList {
    NetNode *next;
    NetNode *previous;
    s32 (*lock)(void *state, s32 operation);
    u16 count;
    u16 flags;
    s32 lockState;
} NetList;

typedef struct NetBuffer {
    NetNode node;
    s32 sentTime;
    s32 sequence;
    s32 firstSent;
    s32 deadline;
    s32 sendCount;
    void *owner;
    u32 address;
    u8 data[0];
} NetBuffer;

/* The header in front of every message in a packet. The low ten bits of the first field are the length. */
typedef struct NetMessageHeader {
    u16 length;
    u16 type;
    u32 word4;
    u32 word8;
    u32 wordC;
} NetMessageHeader;

typedef struct NetPoolStats {
    s32 smallTaken;
    s32 smallReturned;
    s32 mediumTaken;
    s32 mediumReturned;
    s32 largeTaken;
    s32 largeReturned;
    s32 largeFirstMisses;
    s32 smallFirstMisses;
    u16 smallTotal;
    u16 smallSize;
    u16 smallLeast;
    u16 mediumTotal;
    u16 mediumSize;
    u16 mediumLeast;
    u16 largeTotal;
    u16 largeSize;
    u16 largeLeast;
    u16 pad;
} NetPoolStats;

/* Three lists of free buffers, one for each buffer size. */
typedef struct NetPool {
    NetList small;
    NetList medium;
    NetList large;
    NetPoolStats stats;
    u16 smallLow;
    u16 mediumLow;
    u16 largeLow;
} NetPool;

void *Net_Alloc(s32 size);
void Net_Free(void *block);
u32 Net_NetworkToHost32(u32 value);
u16 Net_NetworkToHost16(u16 value);
u32 Net_HostToNetwork32(u32 value);
u16 Net_HostToNetwork16(u16 value);

s32 NetList_Create(NetList **out, s32 (*lock)(void *state, s32 operation));
s32 NetList_Init(NetList *list, s32 (*lock)(void *state, s32 operation));
u16 NetList_Count(NetList *list);
s32 NetList_HasFlags(NetList *list, u16 flags);
u16 NetList_SetFlags(NetList *list, u16 flags);
u16 NetList_ClearFlags(NetList *list, u16 flags);
s32 NetList_Append(NetList *list, void *node);
s32 NetList_TakeFirst(NetList *list, void *out);
s32 NetList_Remove(NetList *list, NetNode *node);
s32 NetList_InsertAfter(NetList *list, NetNode *after, NetNode *node);
s32 NetList_Lock(NetList *list, s32 operation);

s32 NetNode_Create(NetNode **out, u16 size, u16 kind);
s32 NetNode_CreateInList(NetList *list, NetNode **out, u16 size, u16 kind);
s32 NetNode_Delete(NetNode *node);
u16 NetNode_SetFlags(NetNode *node, u16 flags);
u16 NetNode_ClearFlags(NetNode *node, u16 flags);
u16 NetNode_SetKind(NetNode *node, u16 kind);
u16 NetNode_Length(NetNode *node);
u16 NetNode_SetLength(NetNode *node, u16 length);
u16 NetNode_Size(NetNode *node);
NetNode *NetNode_Next(NetNode *node);
NetNode *NetNode_Previous(NetNode *node);
NetNode *NetList_First(NetList *list);
NetNode *NetList_Last(NetList *list);

s32 NetPool_ResetStats(NetPool *pool);
s32 NetPool_Take(NetPool *pool, NetBuffer **out, u16 size, s32 smallFirst, s32 keepReserve);
s32 NetPool_Return(NetPool *pool, NetBuffer *buffer);

s32 NetBuffer_Clear(NetBuffer *buffer);
s32 NetBuffer_Create(NetBuffer **out, u16 size, s32 kind);
s32 NetBuffer_Delete(NetBuffer *buffer);
u8 *NetBuffer_End(NetBuffer *buffer);
u8 *NetBuffer_Data(NetBuffer *buffer);
void *NetBuffer_Extend(NetBuffer *buffer, u16 size);
s32 NetBuffer_HasRoom(NetBuffer *buffer, u16 size);
s32 NetBuffer_Append(NetBuffer *buffer, void *data, s32 size);
s32 NetBuffer_IsNull(NetBuffer *buffer, void *address);
u8 *NetBuffer_Advance(NetBuffer *buffer, u8 *position, s32 size);

s32 NetList_ForEach(NetList *list, s32 (*visit)(NetNode *node, void *context), void *context);
s32 NetList_Find(NetList *list, NetNode **out, s32 (*test)(NetNode *node, void *context), void *context);
s32 NetList_IsEnd(NetList *list, NetNode *node);
s32 NetList_Enter(NetList *list);
s32 NetList_Leave(NetList *list);
s32 NetList_Delete(NetList *list);
s32 NetList_DeleteNodes(NetList *list);
s32 NetNode_HasFlags(NetNode *node, u16 flags);
u16 NetNode_Kind(NetNode *node);
s32 NetNode_TestFlags(NetNode *node, u32 test);
s32 NetPool_Create(NetPool **out, u16 smallCount, u16 mediumCount, u16 largeCount);
s32 NetPool_Update(NetPool *pool);
s32 NetPool_GetStats(NetPool *pool, NetPoolStats *out);
s32 NetPool_Delete(NetPool *pool);
s32 NetBuffer_CreateInList(NetList *list, NetBuffer **out, u16 size, s32 kind);
u8 *NetBuffer_Empty(NetBuffer *buffer);
s32 NetBuffer_SentTime(NetBuffer *buffer);
s32 NetBuffer_SetSentTime(NetBuffer *buffer, s32 time);
s32 NetBuffer_Sequence(NetBuffer *buffer);
s32 NetBuffer_SetSequence(NetBuffer *buffer, s32 sequence);
s32 NetBuffer_FirstSent(NetBuffer *buffer);
s32 NetBuffer_SetFirstSent(NetBuffer *buffer, s32 time);
s32 NetBuffer_Deadline(NetBuffer *buffer);
s32 NetBuffer_SetDeadline(NetBuffer *buffer, s32 time);
s32 NetBuffer_IsBefore(NetBuffer *buffer, s32 time);
s32 NetBuffer_SendCount(NetBuffer *buffer);
s32 NetBuffer_SetSendCount(NetBuffer *buffer, s32 count);
s32 NetBuffer_CountSend(NetBuffer *buffer);
void *NetBuffer_Owner(NetBuffer *buffer);
void *NetBuffer_SetOwner(NetBuffer *buffer, void *owner);
u32 NetBuffer_Address(NetBuffer *buffer);
u32 NetBuffer_SetAddress(NetBuffer *buffer, u32 address);
s32 NetBuffer_Room(NetBuffer *buffer);
s32 NetBuffer_CopyOut(NetBuffer *buffer, void *out, s32 size);
s32 NetBuffer_AppendBuffer(NetBuffer *buffer, NetBuffer *from);
s32 NetBuffer_Copy(NetBuffer *from, NetBuffer *to);
s32 NetBuffer_AppendMessage(NetBuffer *buffer, void *message);
u8 *NetBuffer_NextMessage(NetBuffer *buffer, u8 *message, NetMessageHeader *header);
s32 NetBuffer_HeadersToNetwork(NetBuffer *buffer);
s32 NetBuffer_HeadersToHost(NetBuffer *buffer);
s32 NetBuffer_HasAddress(NetNode *node, u32 address);

void *memcpy(void *to, const void *from, u32 size);

#define SWAP32(x) \
    ((((x) & 0xFF) << 24) | (((x) & 0xFF00) << 8) | (((x) & 0xFF0000) >> 8) | (((x) & 0xFF000000) >> 24))
#define SWAP16(x) ((((x) & 0xFF) << 8) | (((x) & 0xFF00) >> 8))

#endif
