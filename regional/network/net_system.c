// cc: ee-gcc2.96 -O0 -g -G8 -I.
/* The US and PAL network library: its memory, waiting and byte order. */
#include "regional/network/net_system.h"

#define HEAP_SIZE 0xCB20
#define BLOCK_FREE 0xFAFAFAFA
#define BLOCK_USED 0xFBFBFBFB

typedef struct NetBlock {
    u32 mark;
    u32 size;
} NetBlock;

typedef struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

s32 CreateSema(SemaParam *param);
s32 DeleteSema(s32 sema);
s32 iSignalSema(s32 sema);
s32 WaitSema(s32 sema);
s32 SetAlarm(u16 ticks, void (*handler)(s32 id, u16 ticks, void *data), void *data);
void abort(void);

extern u8 gNetHeap[];
s32 gNetSleepSema;

static void Net_ResetHeap(void) {
    NetBlock *block = (NetBlock *)gNetHeap;

    block->size = HEAP_SIZE - sizeof(NetBlock);
    block->mark = BLOCK_FREE;
}

void Net_ClearHeap(void) {
    u32 i;

    ;
    for (i = 0; i < HEAP_SIZE; i++) {
        gNetHeap[i] = 0;
    }
    Net_ResetHeap();
}

/* Free blocks are never joined again. */
void *Net_Alloc(s32 size) {
    u32 at;
    u32 room;
    NetBlock *block;
    void *result;

    size = ((size + 31) / 32) * 32;
    result = 0;
    for (at = 0; at < HEAP_SIZE;) {
        block = (NetBlock *)&gNetHeap[at];
        if (block->mark == BLOCK_FREE) {
            room = block->size;
            if (room >= size + sizeof(NetBlock)) {
                result = (void *)((u32)gNetHeap + at + sizeof(NetBlock));
                block->size = size;
                block->mark = BLOCK_FREE;
                block->mark = BLOCK_USED;
                block = (NetBlock *)((u32)gNetHeap + at + sizeof(NetBlock) + size);
                block->size = room - size - sizeof(NetBlock);
                block->mark = BLOCK_FREE;
                break;
            }
        } else if (block->mark != BLOCK_USED) {
            abort();
        }
        at = at + block->size + sizeof(NetBlock);
    }
    if (at > HEAP_SIZE) {
        return 0;
    }
    return result;
}

void Net_Free(void *memory) {
    u8 *data = memory;
    NetBlock *block = (NetBlock *)(data - sizeof(NetBlock));

    block->mark = BLOCK_FREE;
}

static void Net_WakeSleeper(s32 id, u16 ticks, void *data) {
    iSignalSema(*(s32 *)data);
}

/* An alarm tick is the time of one screen line, taken here as 63 microseconds. */
s32 Net_Sleep(NetWait *wait, NetWait *left) {
    u16 ticks;
    SemaParam param;
    s32 alarm;
    NetTime rest;
    NetTime before;
    NetTime after;

    *__errno() = 0;
    Net_GetTime(&before, 0);
    rest.seconds = wait->seconds;
    rest.microseconds = wait->nanoseconds / 1000;
    param.initCount = 0;
    param.maxCount = 1;
    param.option = 0;
    gNetSleepSema = CreateSema(&param);
    if (gNetSleepSema < 0) {
        *__errno() = NET_EFAULT;
        return -1;
    }
    while (rest.seconds >= 0 && rest.microseconds >= 0) {
        if (rest.seconds >= 4) {
            ticks = 3 * 15780;
        } else {
            ticks = rest.seconds * 15780 + rest.microseconds / 63;
        }
        if (ticks >= 2) {
            alarm = SetAlarm(ticks, Net_WakeSleeper, &gNetSleepSema);
            if (alarm < 0) {
                *__errno() = NET_EFAULT;
                return -1;
            }
            WaitSema(gNetSleepSema);
        }
        Net_GetTime(&after, 0);
        rest.seconds -= after.seconds - before.seconds;
        rest.microseconds -= after.microseconds - before.microseconds;
        while (rest.microseconds < 0) {
            rest.microseconds += 1000000;
            rest.seconds--;
        }
        before.seconds = after.seconds;
        before.microseconds = after.microseconds;
    }
    DeleteSema(gNetSleepSema);
    return 0;
}

u32 Net_HostToNetwork32(register u32 value) {
    return (value << 24) | ((value & 0xFF00) << 8) | ((value & 0xFF0000) >> 8) | (value >> 24);
}

u16 Net_HostToNetwork16(register u16 value) {
    return (value >> 8) | (value << 8);
}

u32 Net_NetworkToHost32(register u32 value) {
    return (value << 24) | ((value & 0xFF00) << 8) | ((value & 0xFF0000) >> 8) | (value >> 24);
}

u16 Net_NetworkToHost16(register u16 value) {
    return (value >> 8) | (value << 8);
}
