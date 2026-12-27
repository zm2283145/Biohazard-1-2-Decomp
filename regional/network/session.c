// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* The US and PAL games' session layer (mcsls): it keeps the players of an online game in step. The Japanese games send
   every message through one TCP connection. Here the messages go through the SNAP library, in two queues: one for the
   commands that must arrive, and one for those that may be lost.
   The state, the queues and most names are those of the Japanese files mcs_session_*.c. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"

/* A queued command starts with this header; its data follows, padded to a multiple of four bytes. */
#define COMMAND_HEAD 12
#define COMMAND_KIND 2
#define COMMAND_SIZE 3
#define COMMAND_RELIABLE 4

/* mcsls_w.code: why the session ended. */
enum {
    MCSLS_RECEIVE_FAILED = 3,
    MCSLS_SEND_FAILED = 4,
    MCSLS_STALLED = 0x10,
    MCSLS_SILENT = 0x12,
    MCSLS_BAD_MESSAGE = 0x15
};

/* The busiest moments of the session, each with the scenario and room where it happened. */
typedef struct SessionPeaks {
    s32 queuedWhere;
    s32 perSecond;
    s32 perSecondWhere;
    s32 unused;
} SessionPeaks;

extern CCnNetMsg udp_send_buff;
extern CCnNetMsg rudp_send_buff;
extern u8 _tcp_recv_buff[];
extern u8 _tcp_send_buff[];
extern u8 _udp_send_buff[];
extern u8 _rudp_send_buff[];
extern u8 _app_send_que[];
extern u8 _app_recv_que[];
extern u8 _mcs_recv_que[][4096];

extern void (*_jump_tbl[])(void);
extern f32 mcsls_byte_send_time;
extern f32 mcsls_timeout_default;
extern f32 gAppSendInterval;
extern s32 gStallLimitFrames;

/* The application server sets these three. */
extern f32 gSessionDropSeconds;
extern f32 gSessionReliableInterval;
extern f32 gSessionPlainInterval;

extern f32 gSinceReliableSend;
extern f32 gSincePlainSend;
extern s32 gSessionUnused;
extern SessionPeaks gSessionPeaks;
extern s32 gMostQueued;
#ifdef VERSION_F2
extern s32 gStallLimitStart;
extern s32 gStallLimitGame;
extern s32 gStallLimit;
#endif

extern u8 gOptionsRoom[];
extern u8 gOptionsRoomHigh[];
extern u8 gOptionsScenario[];
extern u8 gOptionsScenarioHigh[];

void *memset(void *, int, u32);
f32 CngNetTimeGet(void);
void tmplCCnNetMsg_CnClear(CCnNetMsg *queue, void *buffer, int size);
void CCnNetMsg_CnClear(CCnNetMsg *queue);
void CCnNetMsg_Construct(void *to, void *from);
int CCnNetMsg_CnGetBuffSizeLeft(CCnNetMsg *queue);
int CCnNetMsg_CnGetMsgSize(CCnNetMsg *queue);
int CCnNetMsg_CnGetReadSize(CCnNetMsg *queue);
u8 *CCnNetMsg_CnGetReadTopPtr(CCnNetMsg *queue);
void CCnNetMsg_CnPurgeData(CCnNetMsg *queue, int size);
void CCnNetMsg_CnReadSeek(CCnNetMsg *queue, int size);
int CCnNetMsg_CnReadU16();
void CCnNetMsg_CnRead();
void CCnNetMsg_CnWrite();
void CCnNetMsg_CnWriteU8(CCnNetMsg *queue, int value);
void CCnNetMsg_CnWriteU16(CCnNetMsg *queue, u16 value);

void SessionSocket_Set(int handle);
int SessionSocket_SendReliable(u8 *data, int size);
int SessionSocket_SendPlain(u8 *data, int size);
int SessionSocket_Receive(u8 *data, s16 room);
void SessionSocket_Init(void);

void mcsls_set_status(int status);
void mcsls_set_error(int error, int a, int b);
int mcsls_calc_master_id(void);
int mcsls_app_que_send(void);
void mcsls_send(void);
void mcsls_recv(void);
void mcsls_recv_broken(CCnNetMsg *queue);
void mcsls_syssend_command_drop2(int dropped, int master);

/* Ends the session. A session that had stalled for too long reports that instead. */
#define END_SESSION(error, a, b, why)                                                                                  \
    do {                                                                                                               \
        mcsls_set_error(error, a, b);                                                                                  \
        mcsls_w.code = why;                                                                                            \
        if (mcsls_w.stallFrames >= gStallLimitFrames) {                                                                \
            mcsls_w.code = MCSLS_STALLED;                                                                              \
        }                                                                                                              \
    } while (0)

#define WHERE_WE_ARE()                                                                                                 \
    ((gOptionsRoom[0] | (gOptionsRoomHigh[0] << 8)) + (gOptionsScenario[0] | (gOptionsScenarioHigh[0] << 8)) * 1000)

void mcsls_socket_init(void) {
    SessionSocket_Init();
}

void mcsls_init(int sock, s8 me, u8 num) {
    int i;
    int j;
    f32 now;

    memset(&mcsls_w, 0, sizeof(mcsls_w));
    mcsls_w.me = me;
    mcsls_w.sock = sock;
    mcsls_w.num = num;
    mcsls_w.alive = num;
    mcsls_w.starting = 1;
    mcsls_w.holdStart = 1;
    gSessionUnused = 0;
    gMostQueued = 0;
    gSessionPeaks.queuedWhere = 0;
    gSessionPeaks.perSecond = 0;
    gSessionPeaks.perSecondWhere = 0;
    gSessionPeaks.unused = 0;
    gSinceReliableSend = gSessionReliableInterval;
    gSincePlainSend = gSessionPlainInterval;
#ifdef VERSION_F2
    gStallLimit = gStallLimitStart;
#endif
    for (i = 0; i < mcsls_w.num; i++) {
        mcsls_w.pl[i].alive = 1;
    }
    tmplCCnNetMsg_CnClear(&tcp_recv_buff, _tcp_recv_buff, 2048);
    tmplCCnNetMsg_CnClear(&tcp_send_buff, _tcp_send_buff, 2048);
    tmplCCnNetMsg_CnClear(&udp_send_buff, _udp_send_buff, 1024);
    tmplCCnNetMsg_CnClear(&rudp_send_buff, _rudp_send_buff, 1024);
    tmplCCnNetMsg_CnClear(&app_send_que, _app_send_que, 2048);
    tmplCCnNetMsg_CnClear(&app_recv_que, _app_recv_que, 16384);
    for (j = 0; j < mcsls_w.num; j++) {
        tmplCCnNetMsg_CnClear(&mcs_recv_que[j], _mcs_recv_que[j], 4096);
    }
    SessionSocket_Set(sock);
    now = CngNetTimeGet();
    mcsls_w.t_prev = now;
    mcsls_w.time = now;
    for (i = 0; i < mcsls_w.num; i++) {
        mcsls_w.pl[i].t_recv = mcsls_w.time;
    }
    mcsls_w.byteTime = mcsls_byte_send_time;
}

/* One frame of the session. -1 once it has ended. */
int mcsls_move(void) {
    f32 now;
    f32 dt;
    f32 t;

    now = CngNetTimeGet();
    mcsls_w.time = now;
    dt = now - mcsls_w.t_prev;
    mcsls_w.t_prev = now;
    mcsls_w.dt = dt;
    mcsls_w.clock = mcsls_w.clock + mcsls_w.dt;
    mcsls_recv();
    _jump_tbl[mcsls_w.state]();
    mcsls_send();
    t = mcsls_w.t_sec + mcsls_w.dt;
    mcsls_w.t_sec = t;
    if (!(t <= 1.0f)) {
        mcsls_w.t_sec = t - 1.0f;
        mcsls_w.nsent_prev = mcsls_w.nsent16;
        mcsls_w.nrecv_prev = mcsls_w.nrecv16;
        mcsls_w.nsent16 = 0;
        mcsls_w.nrecv16 = 0;
#ifdef VERSION_F2
        if (mcsls_w.nsent_prev > gSessionPeaks.perSecond) {
            gSessionPeaks.perSecond = mcsls_w.nsent_prev;
            gSessionPeaks.perSecondWhere = WHERE_WE_ARE();
        }
#endif
    }
    t = mcsls_w.t_que + mcsls_w.dt;
    mcsls_w.t_que = t;
    if (!(t <= mcsls_timeout_default)) {
        END_SESSION(4, mcsls_w.state, mcsls_w.step, MCSLS_SILENT);
    }
    return -(mcsls_w.state == MCSLS_ST_ERROR);
}

/* The players are known when the session starts here, so the steps that waited for them do nothing. */
void mcsls_r0_init(void) {
    mcsls_set_status(MCSLS_ST_WAIT_ATTEND);
}

void mcsls_r0_wait_attend(void) {
    mcsls_set_status(MCSLS_ST_PINGPONG);
}

void mcsls_r0_pingpong(void) {
    mcsls_set_status(MCSLS_ST_WAIT_START);
}

void mcsls_r0_wait_start(void) {
    mcsls_set_status(MCSLS_ST_START_INIT);
}

#ifdef VERSION_F2
void mcsls_r0_start_init(void) {
    mcsls_w.starting = 0;
    gStallLimit = gStallLimitGame;
    mcsls_set_status(MCSLS_ST_GAME);
}
#endif

void mcsls_r0_game_move(void) {
    if (mcsls_w.t_que >= gAppSendInterval) {
        if (mcsls_app_que_send() != 0) {
            mcsls_w.t_que = 0.0f;
        }
    }
}

void mcsls_r0_user_drop(void) {
}

void mcsls_r0_error(void) {
}

void mcsls_r0_close(void) {
}

/* Tells whether the send queue has room for this many bytes of the game's data. */
int mcsls_app_push_is_ready(int size) {
    if (mcsls_w.state == MCSLS_ST_GAME && CCnNetMsg_CnGetMsgSize(&app_send_que) > 200) {
        return 0;
    }
    if (CCnNetMsg_CnGetBuffSizeLeft(&app_send_que) > size + 2) {
        return 1;
    }
    return 0;
}

/* Queues the game's data, tagged with our player number. */
void mcsls_app_push(u8 *data, int size) {
    int most;
    int queued;

    if (CCnNetMsg_CnGetBuffSizeLeft(&app_send_que) <= size + 2) {
        END_SESSION(5, 0, 0, MCSLS_BAD_MESSAGE);
        return;
    }
    CCnNetMsg_CnWriteU16(&app_send_que, ((mcsls_w.me << 12) | (size & 0xFFF)) & 0xFFFF);
    CCnNetMsg_CnWrite(&app_send_que, data, size);
    most = gMostQueued;
    queued = CCnNetMsg_CnGetReadSize(&app_send_que);
    if (most < queued) {
        gMostQueued = queued;
        gSessionPeaks.queuedWhere = WHERE_WE_ARE();
    }
    mcsls_w.napp++;
}

#ifdef VERSION_F2_PAL
/* A command's size rounded up to a multiple of 4. The other discs work it out in the loops below.
   The pointer to a pointer and the pragma are only there to give this disc's instructions. */
static __inline int command_length(u8 *command) {
    u8 *size;
    u8 **at = &size;
    int length;

    *at = command + COMMAND_SIZE;
    length = **at;
    if (length % 4 != 0) {
        length += 4 - length % 4;
    }
    return length;
}

#pragma push
#pragma opt_loop_invariants off
#endif
/* Sorts the queued commands: those that must arrive go to one send queue, the rest to the other. Each also goes to our
   own receive queue, as the other players' commands do. */
int mcsls_app_que_send(void) {
    int whole;
    int left;
    u8 command[256];
    int head;
    int reliable;
    int size;
    int plain;
    CCnNetMsg from;
    int length;

    while ((size = CCnNetMsg_CnGetReadSize(&app_send_que)) != 0) {
        if (size < 2) {
            return 0;
        }
        plain = 0;
        reliable = 0;
        CCnNetMsg_Construct(&from, &app_send_que);
        head = CCnNetMsg_CnReadU16(&from) & 0xFFFF;
        left = head & 0xFFF;
        whole = left + 2;
        while (left != 0) {
            if (left < COMMAND_HEAD + 1) {
                END_SESSION(5, 0, 0, MCSLS_BAD_MESSAGE);
                return 0;
            }
            CCnNetMsg_CnRead(&from, command, COMMAND_HEAD);
#ifdef VERSION_F2_PAL
            left -= COMMAND_HEAD;
            length = command_length(command);
#else
            length = command[COMMAND_SIZE];
            left -= COMMAND_HEAD;
            if (length % 4 != 0) {
                length += 4 - length % 4;
            }
#endif
            if (command[COMMAND_KIND] != COMMAND_RELIABLE) {
                plain += length;
            } else {
                reliable += length;
            }
            CCnNetMsg_CnReadSeek(&from, length - COMMAND_HEAD);
            left -= length - COMMAND_HEAD;
        }
        CCnNetMsg_Construct(&from, &app_send_que);
        head = CCnNetMsg_CnReadU16(&from) & 0xFFFF;
        left = head & 0xFFF;
        if (plain != 0) {
            CCnNetMsg_CnWriteU16(&udp_send_buff, ((mcsls_w.me << 12) | (plain & 0xFFF)) & 0xFFFF);
        }
        if (reliable != 0) {
            CCnNetMsg_CnWriteU16(&rudp_send_buff, ((mcsls_w.me << 12) | (reliable & 0xFFF)) & 0xFFFF);
        }
        CCnNetMsg_CnWriteU16(&app_recv_que, ((mcsls_w.me << 12) | (left & 0xFFF)) & 0xFFFF);
        while (left != 0) {
            if (left < COMMAND_HEAD + 1) {
                END_SESSION(5, 0, 0, MCSLS_BAD_MESSAGE);
                return 0;
            }
            CCnNetMsg_CnRead(&from, command, COMMAND_HEAD);
#ifdef VERSION_F2_PAL
            left -= COMMAND_HEAD;
            length = command_length(command);
#else
            length = command[COMMAND_SIZE];
            left -= COMMAND_HEAD;
            if (length % 4 != 0) {
                length += 4 - length % 4;
            }
#endif
            if (command[COMMAND_KIND] != COMMAND_RELIABLE) {
                CCnNetMsg_CnWrite(&udp_send_buff, command, COMMAND_HEAD);
                CCnNetMsg_CnWrite(&udp_send_buff, CCnNetMsg_CnGetReadTopPtr(&from), length - COMMAND_HEAD);
            } else {
                CCnNetMsg_CnWrite(&rudp_send_buff, command, COMMAND_HEAD);
                CCnNetMsg_CnWrite(&rudp_send_buff, CCnNetMsg_CnGetReadTopPtr(&from), length - COMMAND_HEAD);
            }
            CCnNetMsg_CnWrite(&app_recv_que, command, COMMAND_HEAD);
            CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&from), length - COMMAND_HEAD);
            CCnNetMsg_CnReadSeek(&from, length - COMMAND_HEAD);
            left -= length - COMMAND_HEAD;
        }
        CCnNetMsg_CnPurgeData(&app_send_que, whole);
    }
    return 1;
}
#ifdef VERSION_F2_PAL
#pragma pop
#endif

/* Takes the next tagged piece of the game's data. Returns its length, or 0 when there is none. */
int mcsls_app_pull(u8 **data, int *tag) {
    int head;
    int size;

    if (CCnNetMsg_CnGetReadSize(&app_recv_que) == 0) {
        return 0;
    }
    head = CCnNetMsg_CnReadU16(&app_recv_que) & 0xFFFF;
    *tag = (head >> 12) & 0xF;
    size = head & 0xFFF;
    *data = CCnNetMsg_CnGetReadTopPtr(&app_recv_que);
    CCnNetMsg_CnReadSeek(&app_recv_que, size);
    return size;
}

/* Both senders wait for their interval, then send all that is queued. -1 when that ended the session. */
int mcsls_send_reliable(void) {
    int size;
    int result;
    int sent;

    gSinceReliableSend += mcsls_w.dt;
    sent = 0;
    if (gSinceReliableSend < gSessionReliableInterval) {
        return 0;
    }
    while ((size = CCnNetMsg_CnGetReadSize(&rudp_send_buff)) != 0) {
        result = SessionSocket_SendReliable(CCnNetMsg_CnGetReadTopPtr(&rudp_send_buff), size);
        if (result < 0) {
            END_SESSION(2, result, 0, MCSLS_SEND_FAILED);
            return -1;
        }
        if (result <= 0) {
            break;
        }
        sent += size;
        CCnNetMsg_CnPurgeData(&rudp_send_buff, size);
    }
    if (sent > 0) {
        gSinceReliableSend = 0.0f;
    }
    return sent;
}

int mcsls_send_plain(void) {
    int size;
    int result;
    int sent;

    gSincePlainSend += mcsls_w.dt;
    sent = 0;
    if (gSincePlainSend < gSessionPlainInterval) {
        return 0;
    }
    while ((size = CCnNetMsg_CnGetReadSize(&udp_send_buff)) != 0) {
        result = SessionSocket_SendPlain(CCnNetMsg_CnGetReadTopPtr(&udp_send_buff), size);
        if (result < 0) {
            END_SESSION(2, result, 0, MCSLS_SEND_FAILED);
            return -1;
        }
        if (result <= 0) {
            break;
        }
        sent += size;
        CCnNetMsg_CnPurgeData(&udp_send_buff, size);
    }
    if (sent > 0) {
        gSincePlainSend = 0.0f;
    }
    return sent;
}

/* Sends both queues. After a second with nothing to send, an empty message tells the others that we are still here. */
void mcsls_send(void) {
    int reliable;
    int plain;
    int sent;
    int result;
    f32 cost;

    if (mcsls_w.state == MCSLS_ST_ERROR) {
        return;
    }
    if ((reliable = mcsls_send_reliable()) == -1) {
        return;
    }
    if ((plain = mcsls_send_plain()) == -1) {
        return;
    }
    if (reliable + plain == 0) {
        if (mcsls_w.time - mcsls_w.t_send > 1.0f) {
            CCnNetMsg_CnClear(&tcp_send_buff);
            CCnNetMsg_CnWriteU16(&tcp_send_buff, (mcsls_w.me << 12) & 0xFFFF);
            result = SessionSocket_SendPlain(CCnNetMsg_CnGetReadTopPtr(&tcp_send_buff), 2);
            if (result < 0) {
                END_SESSION(2, result, 0, MCSLS_SEND_FAILED);
                return;
            }
            if (result > 0) {
                plain += 2;
            }
        }
    }
    sent = reliable + plain;
    if (sent > 0) {
        mcsls_w.nsent += sent;
        mcsls_w.nsent16 += sent;
        cost = mcsls_w.byteTime * (f32)sent;
        if (!(mcsls_w.clock <= mcsls_w.sendFreeAt)) {
            mcsls_w.sendFreeAt = mcsls_w.clock + cost;
        } else {
            mcsls_w.sendFreeAt = mcsls_w.sendFreeAt + cost;
        }
        mcsls_w.t_send = mcsls_w.time;
    }
}

/* Reads what has arrived and queues it for the game, then drops each player who has been silent for too long. */
void mcsls_recv(void) {
    int size;
    u16 head;
    int room;
    int id;
    int waiting;
    int i;
    CCnNetMsg *in = &tcp_recv_buff;
    int length;
    int whole;
    CCnNetMsg from;

    if (mcsls_w.state == MCSLS_ST_ERROR) {
        return;
    }
    room = CCnNetMsg_CnGetBuffSizeLeft(in);
    if (room != 0) {
        size = SessionSocket_Receive(in->buf + in->size, room);
        if (size < 0) {
            END_SESSION(2, size, 0, MCSLS_RECEIVE_FAILED);
            return;
        }
        in->size += size;
        mcsls_w.pl[mcsls_w.me].t_recv = mcsls_w.time;
    }
    while ((waiting = CCnNetMsg_CnGetReadSize(&tcp_recv_buff)) != 0) {
        if (waiting < 0) {
            mcsls_recv_broken(&tcp_recv_buff);
            END_SESSION(4, 0, 0, MCSLS_BAD_MESSAGE);
            return;
        }
        if (waiting < 2) {
            break;
        }
        CCnNetMsg_Construct(&from, &tcp_recv_buff);
        head = CCnNetMsg_CnReadU16(&from) & 0xFFFF;
        id = (head >> 12) & 0xF;
        length = head & 0xFFF;
#ifdef VERSION_F2
        whole = length + 2;
        if (waiting < whole) {
            break;
        }
#endif
        if (id < 0 || id >= mcsls_w.num) {
            mcsls_recv_broken(&tcp_recv_buff);
            END_SESSION(5, 0, 0, MCSLS_BAD_MESSAGE);
            return;
        }
#ifndef VERSION_F2
        whole = (length & 0xFFFF) + 2;
        if (waiting < whole) {
            break;
        }
#endif
        if (mcsls_w.pl[id].alive == 0) {
            CCnNetMsg_CnPurgeData(&tcp_recv_buff, whole);
            continue;
        }
        mcsls_w.pl[id].nrecv++;
        mcsls_w.pl[id].t_recv = mcsls_w.time;
        if (length != 0) {
            CCnNetMsg_CnWriteU16(&app_recv_que, head);
            CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&from), (u16)length);
        }
        CCnNetMsg_CnPurgeData(&tcp_recv_buff, whole);
        mcsls_w.nrecv += whole;
        mcsls_w.nrecv16 += whole;
    }
    for (i = 0; i < mcsls_w.num; i++) {
        if (i != mcsls_w.me && mcsls_w.pl[i].alive == 1 && mcsls_w.time - mcsls_w.pl[i].t_recv > gSessionDropSeconds) {
            mcsls_w.pl[i].alive = 0;
            mcsls_w.alive--;
            mcsls_w.master = mcsls_calc_master_id();
            mcsls_syssend_command_drop2(i & 0xFF, mcsls_w.master);
        }
    }
}

/* Queues the news that a player has gone, and who is the master now, as if it had been received. */
void mcsls_syssend_command_drop2(int dropped, int master) {
    CCnNetMsg_CnWriteU16(&app_recv_que, (MCSLS_TAG_SYSTEM << 12) | 3);
    CCnNetMsg_CnWriteU8(&app_recv_que, 1);
    CCnNetMsg_CnWriteU8(&app_recv_que, dropped);
    CCnNetMsg_CnWriteU8(&app_recv_que, master);
}

int mcsls_get_error_code(void) {
    if (mcsls_w.crit != 0 || mcsls_w.code != 0) {
        return mcsls_w.crit != 0 ? mcsls_w.crit + 890 : mcsls_w.code + 850;
    }
    return 0;
}

void mcsls_recv_broken(CCnNetMsg *queue) {
}

/* The bytes that still wait to be sent: the game's own queue and the commands that must arrive. */
int count_pending_send_bytes(void) {
    int size;

    if (mcsls_w.state == MCSLS_ST_ERROR) {
        return 0;
    }
    size = 0;
    size += CCnNetMsg_CnGetReadSize(&app_send_que);
    size += CCnNetMsg_CnGetReadSize(&rudp_send_buff);
    return size;
}
