// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* Doubly linked lists with an optional lock, and the nodes that go into them. */
#include "regional/network/net_buffer.h"

s32 NetList_Create(NetList **out, s32 (*lock)(void *state, s32 operation)) {
    NetList *list;
    s32 error;

    list = Net_Alloc(sizeof(NetList));
    if (list == 0) {
        return NET_LIST_NO_MEMORY;
    }
    error = NetList_Init(list, lock);
    *out = list;
    return error;
}

s32 NetList_Init(NetList *list, s32 (*lock)(void *state, s32 operation)) {
    s32 error = 0;

    list->next = (NetNode *)list;
    list->previous = (NetNode *)list;
    list->count = 0;
    list->flags = 0;
    list->lock = lock;
    list->lockState = 0;
    if (list->lock != 0) {
        error = list->lock(&list->lockState, NET_LOCK_CREATE);
    }
    return error;
}

u16 NetList_Count(register NetList *list) {
    return list->count;
}

s32 NetList_HasFlags(register NetList *list, register u16 flags) {
    return (list->flags & flags) == flags;
}

u16 NetList_SetFlags(register NetList *list, register u16 flags) {
    list->flags |= flags;
    return list->flags;
}

u16 NetList_ClearFlags(register NetList *list, register u16 flags) {
    list->flags &= ~flags;
    return list->flags;
}

s32 NetList_Append(NetList *list, void *item) {
    s32 error = 0;

    ((NetNode *)item)->next = (NetNode *)list;
    ((NetNode *)item)->previous = list->previous;
    ((NetNode *)item)->previous->next = item;
    list->previous = item;
    list->count++;
    return error;
}

s32 NetList_TakeFirst(NetList *list, void *out) {
    NetNode *first;
    s32 error = 0;

    first = list->next;
    if (first == (NetNode *)list) {
        *(NetNode **)out = 0;
        error = NET_LIST_EMPTY;
    } else {
        list->next = first->next;
        list->next->previous = (NetNode *)list;
        *(NetNode **)out = first;
        list->count--;
    }
    return error;
}

s32 NetList_Remove(NetList *list, NetNode *node) {
    s32 error = 0;

    error = NetList_Lock(list, NET_LOCK_ENTER);
    if (error != 0) {
        return error;
    }
    node->previous->next = node->next;
    node->next->previous = node->previous;
    list->count--;
    error = NetList_Lock(list, NET_LOCK_LEAVE);
    if (error != 0) {
        return error;
    }
    return error;
}

s32 NetList_InsertAfter(NetList *list, NetNode *after, NetNode *node) {
    s32 error;

    error = NetList_Lock(list, NET_LOCK_ENTER);
    if (error != 0) {
        return error;
    }
    node->next = after->next;
    node->previous = after;
    after->next = node;
    node->next->previous = node;
    list->count++;
    error = NetList_Lock(list, NET_LOCK_LEAVE);
    if (error != 0) {
        return error;
    }
    return error;
}

/* Calls visit for each node until it returns something other than 0. */
s32 NetList_ForEach(NetList *list, s32 (*visit)(NetNode *node, void *context), void *context) {
    s32 error = 0;
    NetNode *node;

    error = NetList_Lock(list, NET_LOCK_ENTER);
    if (error != 0) {
        return error;
    }
    for (node = list->next; node != (NetNode *)list; node = node->next) {
        error = visit(node, context);
        if (error != 0) {
            return error;
        }
    }
    error = NetList_Lock(list, NET_LOCK_LEAVE);
    if (error != 0) {
        return error;
    }
    return error;
}

/* Finds the first node that test accepts with a positive result. A negative result is an error. */
s32 NetList_Find(NetList *list, NetNode **out, s32 (*test)(NetNode *node, void *context), void *context) {
    s32 result = 0;
    NetNode *node;

    *out = 0;
    for (node = list->next; node != (NetNode *)list; node = node->next) {
        result = test(node, context);
        if (result > 0) {
            *out = node;
            return 0;
        }
        if (result < 0) {
            return result;
        }
    }
    return result;
}

s32 NetList_IsEnd(register NetList *list, register NetNode *node) {
    return list == (NetList *)node;
}

s32 NetList_Enter(NetList *list) {
    s32 error = 0;

    error = NetList_Lock(list, NET_LOCK_ENTER);
    return error;
}

s32 NetList_Leave(NetList *list) {
    s32 error = 0;

    error = NetList_Lock(list, NET_LOCK_LEAVE);
    return error;
}

s32 NetList_Delete(NetList *list) {
    s32 error = 0;

    if (list->count != 0) {
        return NET_LIST_NOT_EMPTY;
    }
    error = NetList_Lock(list, NET_LOCK_DELETE);
    if (error != 0) {
        return error;
    }
    Net_Free(list);
    return error;
}

s32 NetList_DeleteNodes(NetList *list) {
    s32 error = 0;
    NetNode *node;

    while (error == 0) {
        error = NetList_TakeFirst(list, &node);
        if (error == NET_LIST_EMPTY) {
            error = 0;
            break;
        }
        if (error == 0) {
            error = NetNode_Delete(node);
        }
    }
    return error;
}

s32 NetNode_Create(NetNode **out, u16 size, u16 kind) {
    NetNode *node;

    node = Net_Alloc(size);
    if (node == 0) {
        return NET_LIST_NO_MEMORY;
    }
    node->size = size;
    node->kind = kind;
    node->flags = 0;
    node->length = 0;
    *out = node;
    return 0;
}

s32 NetNode_CreateInList(NetList *list, NetNode **out, u16 size, u16 kind) {
    s32 error = 0;

    error = NetNode_Create(out, size, kind);
    if (error != 0) {
        return error;
    }
    error = NetList_Append(list, *out);
    if (error != 0) {
        return error;
    }
    return error;
}

s32 NetNode_HasFlags(register NetNode *node, register u16 flags) {
    return (node->flags & flags) == flags;
}

u16 NetNode_SetFlags(register NetNode *node, register u16 flags) {
    node->flags |= flags;
    return node->flags;
}

u16 NetNode_ClearFlags(register NetNode *node, register u16 flags) {
    node->flags &= ~flags;
    return node->flags;
}

u16 NetNode_Kind(register NetNode *node) {
    return node->kind;
}

u16 NetNode_SetKind(register NetNode *node, register u16 kind) {
    node->kind = kind;
    return node->kind;
}

u16 NetNode_Length(register NetNode *node) {
    return node->length;
}

u16 NetNode_SetLength(register NetNode *node, register u16 length) {
    node->length = length;
    return node->length;
}

u16 NetNode_Size(register NetNode *node) {
    return node->size;
}

NetNode *NetList_Last(register NetList *list) {
    return list->previous;
}

NetNode *NetList_First(register NetList *list) {
    return list->next;
}

NetNode *NetNode_Next(register NetNode *node) {
    return node->next;
}

NetNode *NetNode_Previous(register NetNode *node) {
    return node->previous;
}

/* The upper half of test selects flags and the lower half gives the values they must have. */
s32 NetNode_TestFlags(NetNode *node, u32 test) {
    if ((node->flags & (test >> 16)) == (test & 0xFFFF)) {
        return 1;
    }
    return 0;
}

s32 NetNode_Delete(NetNode *node) {
    Net_Free(node);
    return 0;
}

/* Always asks the lock routine to enter, whatever the operation. */
s32 NetList_Lock(register NetList *list, register s32 operation) {
    s32 error = 0;

    if (list->lock != 0) {
        error = list->lock(&list->lockState, NET_LOCK_ENTER);
    }
    return error;
}
