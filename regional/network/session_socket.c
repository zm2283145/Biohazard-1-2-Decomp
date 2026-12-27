// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* The US and PAL games' session socket: what the session layer (session.c) sends and receives through the SNAP
   connection, and the thread that keeps that connection going. The Japanese games use a TCP connection instead.
   The function names describe what the code does. */
#include "capcom/types_4.h"
#include "kernel.h"

/* The Japanese games' byte queue (CCnNetMsg). */
typedef struct NetQueue {
    s32 unused;
    s32 readAt;
    u8 *buffer;
    s32 size;
    s32 capacity;
    s32 unk14;
} NetQueue;

/* What a message callback gets about its message. */
typedef struct SessionMessage {
    s32 from;
    u16 size;
} SessionMessage;

/* snap.h's SNAP_RELIABLE. Its header and types_4.h cannot be read together. */
#define SNAP_RELIABLE_MESSAGE 0x8000

#define RECEIVED_MOST 0x1000
#define THREAD_STACK 0x2000
#define THREAD_PRIORITY 4
#define TICK 0x100
#define READ_AT_ONCE 900

enum { SESSION_SOCKET_ERROR = -16, SESSION_SOCKET_AGAIN = -12 };

#ifdef VERSION_F2
/* The SDK's way to leave an interrupt handler. */
#define ExitHandler() \
    asm { sync.l };   \
    asm { ei }
#endif

extern s32 gSessionLock;
extern u8 *gSessionReceiveEnd;
extern s32 gSessionThread;
extern s32 gSessionThreadEnded;
extern s32 gSessionTick;

extern s32 gSessionReceivedSize;
extern s32 gSessionUpdateError;
extern s32 gSessionSendError;
extern s32 gSessionThreadStop;
extern u8 gSessionThreadStack[];
extern u8 gSessionSocketUnused;
extern u8 gSessionReceived[];

extern NetQueue gSessionQueue;
extern u8 gSessionQueueBuffer[];
extern s32 gUsNetState;
extern s32 gSnapError;
extern u8 _gp[];

s32 SetAlarm(u16 time, void (*callback)(s32 id, u16 time, void *arg), void *arg);
void ExitDeleteThread(void);
void *memcpy(void *, const void *, u32);
void *memmove(void *, const void *, u32);
s32 Snap_SetCallback(s32 connection, s32 slot, void *callback);
s32 Snap_SendToEveryone(s32 connection, s32 type, void *data, s32 size);
s32 Snap_Update(s32 connection);

void tmplCCnNetMsg_CnClear(NetQueue *queue, void *buffer, int size);
int CCnNetMsg_CnGetReadSize(NetQueue *queue);
u8 *CCnNetMsg_CnGetReadTopPtr(NetQueue *queue);
void CCnNetMsg_CnPurgeData(NetQueue *queue, int size);

void SessionSocket_Lock(void);
void SessionSocket_Unlock(void);
void SessionSocket_Update(void);

void SessionSocket_LockIfRunning(void) {
    if (gSessionThread != -1) {
        SessionSocket_Lock();
    }
}

void SessionSocket_UnlockIfRunning(void) {
    if (gSessionThread != -1) {
        SessionSocket_Unlock();
    }
}

void SessionSocket_StopThread(void) {
    gSessionThreadStop = 1;
    SessionSocket_Unlock();
    WaitSema(gSessionThreadEnded);
    DeleteSema(gSessionThreadEnded);
    gSessionThreadEnded = -1;
    gSessionThread = -1;
}

void SessionSocket_OnTick(s32 id, u16 time, void *arg) {
    if (gSessionTick != -1) {
        iSignalSema(gSessionTick);
#ifdef VERSION_F2
        ExitHandler();
#endif
    }
}

static inline int IsStopping(void) {
    return !!gSessionThreadStop;
}

void SessionSocket_Thread(void *arg) {
    while (!IsStopping()) {
        if (gSessionTick == -1) {
            break;
        }
        SessionSocket_Update();
        SetAlarm(TICK, SessionSocket_OnTick, 0);
        WaitSema(gSessionTick);
    }
    DeleteSema(gSessionTick);
    gSessionTick = -1;
    DeleteSema(gSessionLock);
    gSessionLock = -1;
    SignalSema(gSessionThreadEnded);
    ExitDeleteThread();
}

void SessionSocket_StartThread(void) {
    struct ThreadParam thread;
    struct SemaParam sema;

    gSessionUpdateError = 0;
    gSessionSendError = 0;
    gSessionThreadStop = 0;
    sema.initCount = 0;
    sema.maxCount = 1;
    sema.option = 0;
    gSessionTick = CreateSema(&sema);
    sema.initCount = 0;
    sema.maxCount = 1;
    sema.option = 0;
    gSessionThreadEnded = CreateSema(&sema);
    sema.initCount = 0;
    sema.maxCount = 1;
    sema.option = 0;
    gSessionLock = CreateSema(&sema);
    thread.stackSize = THREAD_STACK;
    thread.gpReg = _gp;
    thread.entry = SessionSocket_Thread;
    thread.stack = gSessionThreadStack;
    thread.initPriority = THREAD_PRIORITY;
    gSessionThread = CreateThread(&thread);
    StartThread(gSessionThread, 0);
}

int SessionSocket_SendResult(void) {
    switch (gSnapError) {
    case 100:
        return SESSION_SOCKET_AGAIN;
    case 101:
        return SESSION_SOCKET_AGAIN;
    case 102:
        return SESSION_SOCKET_AGAIN;
    case 103:
        return SESSION_SOCKET_AGAIN;
    default:
        return SESSION_SOCKET_ERROR;
    }
}

/* Returns size, or an error. */
int SessionSocket_SendReliable(void *data, int size) {
    if (gSessionUpdateError != 0 || gSessionSendError != 0) {
        return SESSION_SOCKET_ERROR;
    }
    SessionSocket_Lock();
    gSessionSendError = Snap_SendToEveryone(gUsNetState, SNAP_RELIABLE_MESSAGE, data, size);
    SessionSocket_Unlock();
    if (gSessionSendError != 0) {
        return SessionSocket_SendResult();
    }
    return size;
}

int SessionSocket_SendPlain(void *data, int size) {
    if (gSessionUpdateError != 0 || gSessionSendError != 0) {
        return SESSION_SOCKET_ERROR;
    }
    SessionSocket_Lock();
    gSessionSendError = Snap_SendToEveryone(gUsNetState, 0, data, size);
    SessionSocket_Unlock();
    if (gSessionSendError != 0) {
        return SessionSocket_SendResult();
    }
    return size;
}

/* Moves up to room received bytes to data. Returns how many. */
int SessionSocket_Take(void *data, int room) {
    int size;
    int left;

    if (gSessionUpdateError != 0 || gSessionSendError != 0) {
        return SESSION_SOCKET_ERROR;
    }
    SessionSocket_Lock();
    size = gSessionReceivedSize < room ? gSessionReceivedSize : room;
    if (size > 0) {
        memcpy(data, gSessionReceived, size);
    }
    left = gSessionReceivedSize - size;
    if (left != 0) {
        memmove(gSessionReceived, gSessionReceived + size, left);
    }
    gSessionReceiveEnd = gSessionReceived + (gSessionReceivedSize -= size);
    SessionSocket_Unlock();
    return size;
}

void SessionSocket_Lock(void) {
    WaitSema(gSessionLock);
}

void SessionSocket_Unlock(void) {
    SignalSema(gSessionLock);
}

/* The two message callbacks. A message that does not fit is lost. */
void SessionSocket_OnReliable(SessionMessage *message, void *data) {
    if (gSessionUpdateError != 0 || gSessionSendError != 0) {
        return;
    }
    if (gSessionReceiveEnd + message->size < gSessionReceived + RECEIVED_MOST) {
        memcpy(gSessionReceiveEnd, data, message->size);
        gSessionReceiveEnd += message->size;
        gSessionReceivedSize += message->size;
    }
}

void SessionSocket_OnPlain(SessionMessage *message, void *data) {
    if (gSessionUpdateError != 0 || gSessionSendError != 0) {
        return;
    }
    if (gSessionReceiveEnd + message->size < gSessionReceived + RECEIVED_MOST) {
        memcpy(gSessionReceiveEnd, data, message->size);
        gSessionReceiveEnd += message->size;
        gSessionReceivedSize += message->size;
    }
}

void SessionSocket_OnOther(SessionMessage *message, void *data) {
}

void SessionSocket_Init(void) {
    gSessionReceivedSize = 0;
    gSessionUpdateError = 0;
    gSessionReceiveEnd = gSessionReceived;
    gSessionSendError = 0;
    gSessionSocketUnused = 0;
    SessionSocket_Lock();
    Snap_SetCallback(gUsNetState, 0x12, SessionSocket_OnReliable);
    Snap_SetCallback(gUsNetState, 0x14, SessionSocket_OnPlain);
    Snap_SetCallback(gUsNetState, 0x13, SessionSocket_OnOther);
    Snap_SetCallback(gUsNetState, 0x15, SessionSocket_OnOther);
    SessionSocket_Unlock();
}

void SessionSocket_Update(void) {
    if (gSessionUpdateError != 0 || gSessionSendError != 0) {
        return;
    }
    SessionSocket_Lock();
    gSessionUpdateError = Snap_Update(gUsNetState);
    SessionSocket_Unlock();
}

#ifndef VERSION_F2
void SessionSocket_UpdateNow(void) {
    if (gSessionUpdateError != 0 || gSessionSendError != 0) {
        return;
    }
    gSessionUpdateError = Snap_Update(gUsNetState);
}
#endif

/* Fills queue with what has been received, at most 900 bytes. */
int SessionSocket_Fill(int handle, NetQueue *queue) {
    int room;
    int size;

    room = queue->capacity - queue->size;
    if (room > READ_AT_ONCE) {
        room = READ_AT_ONCE;
    }
    size = SessionSocket_Take(queue->buffer + queue->size, room);
    if (size > 0) {
        queue->size += size;
    }
    return size;
}

int SessionSocket_Set(int handle) {
    tmplCCnNetMsg_CnClear(&gSessionQueue, gSessionQueueBuffer, 0x400);
    return 0;
}

/* Returns how many bytes were received, or an error. If there is more than one part, each overwrites the last. */
int SessionSocket_Receive(u8 *data, s16 room) {
    int total;
    int size;

    total = SessionSocket_Fill(0, &gSessionQueue);
    if (total >= 0) {
        if (CCnNetMsg_CnGetReadSize(&gSessionQueue) != 0) {
            total = 0;
            while ((size = CCnNetMsg_CnGetReadSize(&gSessionQueue)) != 0) {
                memcpy(data, CCnNetMsg_CnGetReadTopPtr(&gSessionQueue), size);
                CCnNetMsg_CnPurgeData(&gSessionQueue, size);
                total += size;
            }
        }
    }
    return total;
}
