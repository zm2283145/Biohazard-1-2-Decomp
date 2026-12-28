/* BOTH GAMES | online > connection > mcs_session_update.c */
/* The mcs session (the layer that keeps the players of an online game in step): setting it up (mcsls_init) and its
   update each frame (mcsls_move), which runs the current state's step from _jump_tbl. The states, in order:
   0 mcsls_r0_init, 1 mcsls_r0_wait_attend, 2 mcsls_r0_pingpong, 3 mcsls_r0_wait_start, 4 mcsls_r0_start_init,
   5 mcsls_r0_game_move (the game running), 6 mcsls_r0_user_drop, 7 mcsls_r0_error, 8 mcsls_r0_close; they are in
   mcs_session_start.c and mcs_session_attend.c. Also two byte-swapped ("Bob") readers of a message.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cnmsg03.c. */

#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "capcom/net_tcp.h"

int CngNet_MSGBOB_ReadU16();

int CCnNetMsg_CnReadU8(void *);
f32 CngNetTimeGet(void);
void mcsls_recv(void);
void mcsls_send(void);
void mcsls_set_error(int err, int errA, int errB);
extern void (*_jump_tbl[])(void);
#ifdef VERSION_F2
extern s32 D_0023BBEC, D_0024AE18, D_00249560;

extern s32 D_00325940[];        /* [1]: the most sent in one second, [2]: when */

extern f32 mcsls_timeout_default; /* seconds without a queue flush that end the session */

extern u8 gOptionsScenario[], gOptionsRoom[], D_003137BB[], D_003137BD[];
#else
extern s32 D_0023BBEC, D_0023BBE8;
#endif
extern CCnNetMsg tcp_recv_buff, udp_send_buff, rudp_send_buff, mcs_recv_que[];
extern u8 _tcp_recv_buff[], _tcp_send_buff[], _udp_send_buff[], _rudp_send_buff[], _app_send_que[], _app_recv_que[];
extern u8 _mcs_recv_que[][4096];
extern f32 mcsls_byte_send_time;   /* 1/600 s: the session sends at most 600 bytes a second */
void *memset(void *, int, u32);
void tmplCCnNetMsg_CnClear(CCnNetMsg *m, void *buf, int size);
int CnInetMcsInitialize(int sock);
void mcsls_init(int sock, s8 me, u8 num);

#ifndef VERSION_F2
void mcsls_r0_close();
void mcsls_r0_error();
void mcsls_r0_start_init();
#endif
void mcsls_r0_game_move();
void mcsls_r0_init();
void mcsls_r0_pingpong();
void mcsls_r0_user_drop();
void mcsls_r0_wait_attend();
void mcsls_r0_wait_start();
#ifdef VERSION_F2
void func_001CCAF0();
void func_001CCB60();
void func_001CCB70();
#endif

#ifdef VERSION_F2
void (*_jump_tbl[12])(void) = {
    (void (*)(void))mcsls_r0_init, (void (*)(void))mcsls_r0_wait_attend, (void (*)(void))mcsls_r0_pingpong,
    (void (*)(void))mcsls_r0_wait_start, (void (*)(void))func_001CCAF0, (void (*)(void))mcsls_r0_game_move,
    (void (*)(void))mcsls_r0_user_drop, (void (*)(void))func_001CCB60, (void (*)(void))func_001CCB70, NULL, NULL,
    NULL,
};
#else
void (*_jump_tbl[12])(void) = {
    (void (*)(void))mcsls_r0_init, (void (*)(void))mcsls_r0_wait_attend, (void (*)(void))mcsls_r0_pingpong,
    (void (*)(void))mcsls_r0_wait_start, (void (*)(void))mcsls_r0_start_init, (void (*)(void))mcsls_r0_game_move,
    (void (*)(void))mcsls_r0_user_drop, (void (*)(void))mcsls_r0_error, (void (*)(void))mcsls_r0_close, NULL, NULL,
    NULL,
};
#endif

f32 mcsls_byte_send_time = 0.0016666667f;

/* Reads a 16-bit value from a byte-swapped message.
   Both games. */
// src: MH1 0x00230710
int CCnNetMsgBob_CnReadU16(void *a) {
    return CngNet_MSGBOB_ReadU16(a);
}

/* Reads one byte from a byte-swapped message.
   Both games. */
// src: MH1 0x00230720
int CCnNetMsgBob_CnReadU8(void *a) {
    return CCnNetMsg_CnReadU8(a);
}

/* mcsls_get_execute_state: keeping online players in step, get execute state.
   Returns 1 while the session is still starting up, and 0 once the game is running.
   Both games. */
// src: MH1 0x00230730
int mcsls_get_execute_state(void) {
    return mcsls_w.starting;
}

/* Releases the session's start hold, which mcsls_r0_wait_start waits on. Both callers (CngSessionStart_online and
   CngNetMcsP2PPoll) call it straight after mcsls_init, so in this game the hold never delays the start.
   Both games. */
// src: MH1 0x00230740 (same body, and the same place just after mcsls_get_execute_state)
void mcsls_run_game_move(void) {
    mcsls_w.holdStart = 0;
}

/* One frame of the session: the clock, receiving, the current state's step, sending, ageing the byte counters
   each second and watching for a stalled session or a shrinking send window. -1 once the session has ended.
   Both games. */
// src: MH1 0x00230990
int mcsls_move(void) {
    NetTcpStatus st;
    f32 now;
    f32 dt;
    f32 t;
    u16 w;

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
        if (mcsls_w.nsent_prev > D_00325940[1]) {
            D_00325940[1] = mcsls_w.nsent_prev;
            D_00325940[2] = (gOptionsScenario[0] | (D_003137BB[0] << 8)) * 1000 + (gOptionsRoom[0]
                    | (D_003137BD[0] << 8));
        }
#endif
    }
    t = mcsls_w.t_que + mcsls_w.dt;
    mcsls_w.t_que = t;
#ifdef VERSION_F2
if (!(t <= mcsls_timeout_default)) {
        mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
        mcsls_w.code = 0x12;
        if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
            mcsls_w.code = 0x10;
        }
    } else {
        if (CpInetTcpGetStatus(mcsls_w.sock, &st.state) != 0) {
            mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
            mcsls_w.code = 0x13;
        } else {
            w = st.sendSpace;
            if (w > 8192 - D_0024AE18) {
                mcsls_w.stallFrames = 0;
            } else if (w <= mcsls_w.lastSendSpace) {
                if (mcsls_w.stallFrames < 0xFFFF) {
                    mcsls_w.stallFrames++;
                }
            } else if (mcsls_w.stallFrames != 0) {
                mcsls_w.stallFrames--;
            }
            mcsls_w.lastSendSpace = w;
            if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
                mcsls_w.code = 0x10;
            }
        }
    }
#else
if (!(t <= 50.0f)) {
        mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
        mcsls_w.code = 0x12;
        if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
            mcsls_w.code = 0x10;
        }
    } else {
        if (CpInetTcpGetStatus(mcsls_w.sock, &st.state) != 0) {
            mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
            mcsls_w.code = 0x13;
        } else {
            w = st.sendSpace;
            if (w > 7992) {
                mcsls_w.stallFrames = 0;
            } else if (w < 7883) {
                if (mcsls_w.stallFrames < 0xFFFF) {
                    mcsls_w.stallFrames++;
                }
            } else if (mcsls_w.stallFrames != 0) {
                mcsls_w.stallFrames--;
            }
            if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                mcsls_set_error(4, mcsls_w.state, mcsls_w.step);
                mcsls_w.code = 0x10;
            }
        }
    }
#endif
    return -(mcsls_w.state == MCSLS_ST_ERROR);
}

/* mcsls_init: keeping online players in step, set up.
   Sets up the mcs session over sock for num players (we are me): the state cleared, every player alive, the byte
   queues and the clocks.
   Both games. */
// src: MH1 0x00230760
void mcsls_init(int sock, s8 me, u8 num) {
    int i;
    int j;
    f32 t;

    memset(&mcsls_w, 0, sizeof(mcsls_w));
    mcsls_w.me = me;
    mcsls_w.sock = sock;
#ifdef VERSION_F2
mcsls_w.num = num;

send_health_ans = 0;

mcsls_w.alive = num;
#endif

D_0023BBEC = 0;

#ifdef VERSION_F2
D_0024AE18 = D_00249560;
#else
mcsls_w.num = num;

D_0023BBE8 = 0;

mcsls_w.alive = num;

send_health_ans = 0;
#endif

mcsls_w.starting = 1;

mcsls_w.holdStart = 1;

#ifdef VERSION_F2
D_00325940[0] = 0;

D_00325940[1] = 0;

D_00325940[2] = 0;

D_00325940[3] = 0;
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
    CnInetMcsInitialize(sock);
    t = CngNetTimeGet();
    mcsls_w.t_prev = t;
    mcsls_w.time = t;
    for (i = 0; i < mcsls_w.num; i++) {
        mcsls_w.pl[i].t_recv = mcsls_w.time;
    }
    mcsls_w.byteTime = mcsls_byte_send_time;
}

#ifdef VERSION_F2
void f2_func_001CC130(void) {
}
#endif
