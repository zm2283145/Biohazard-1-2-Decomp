// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | online > connection > mcs_session_start.c */
/* mcs session: waiting for the start, choosing the master player and handing received data to the game.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/mcsls_r02.c. */

#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#include "capcom/mcsls.h"

void CCnNetMsg_CnWriteU16(CCnNetMsg *m, u16 v);
void CCnNetMsg_Construct(void *dst, void *src);
void mcsls_send_command_app_data(u8 *data, int n, int tag);
void CCnNetMsg_CnReadTop(CCnNetMsg *m);
void CCnNetMsg_CnClear(CCnNetMsg *m);
void mcsls_syssend_command_drop2(int dropped, int master);
int mcsls_send_size_get(CCnNetMsg *q);
int CCnNetMsg_CnGetBuffSizeLeft();
int CCnNetMsg_CnGetMsgSize();
int CCnNetMsg_CnGetReadSize();
u8 *CCnNetMsg_CnGetReadTopPtr(CCnNetMsg *m);
void CCnNetMsg_CnPurgeData(CCnNetMsg *m, int n);
int CnInetMcsReceive(s8 *out, s16 max);
f32 CCnNetMsg_CnReadNetTime();
void CCnNetMsg_CnRead();
void CCnNetMsg_CnReadSeek(CCnNetMsg *m, int n);
int CCnNetMsg_CnReadU16();
void mcsls_send_command_syncfrag(int flag);
void mcsls_set_status(int st);
void mcsls_set_error(int err, int errA, int errB);
void CCnNetMsg_CnWriteU8(CCnNetMsg *m, int v);
int CCnNetMsg_CnReadU8();
int CpInetTcpSend();
int mcsls_check_syncflag(int flag);
#ifdef VERSION_F2
extern s32 D_0023BBEC;
extern s32 D_00325940[];
extern u8 gOptionsRoom[], gOptionsScenario[], D_003137BD[], D_003137BB[];
#endif

extern CCnNetMsg mcs_recv_que[];
void CngNet_MSG_Write(void *m, u8 *src, int n);
void *memmove(void *, const void *, u32);
void *memcpy(void *, const void *, u32);


int mcsls_app_que_send(void);

#define MCSLS_ERR_SYNC()                                                                                               \
    do {                                                                                                               \
        mcsls_set_error(5, 0, 0);                                                                                      \
        mcsls_w.code = 0x15;                                                                                           \
        if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {                                                                \
            mcsls_w.code = 0x10;                                                                                       \
        }                                                                                                              \
    } while (0)

int CCnNetMsg_CnWrite();

f32 D_00239C90 = 0.06666667f;

/* Once the start hold is released (mcsls_run_game_move, called straight after mcsls_init), tells the others once
   (sync flag 2), then waits until every live player has said the same.
   Both games. */
// src: MH1 0x00231050
void mcsls_r0_wait_start(void) {
    switch (mcsls_w.step) {
    case 0:
        if (mcsls_w.holdStart != 0) {
            break;
        }
        mcsls_w.step++;
        mcsls_send_command_syncfrag(2);
        /* fallthrough */
    case 1:
        if (mcsls_check_syncflag(2) != 0) {
            mcsls_set_status(MCSLS_ST_START_INIT);
        }
        break;
    }
}

/* Marks the session as past its start-up and moves it to status 5 (running).
   File 1 only. */
// src: MH1 0x002310D0
void mcsls_r0_start_init(void) {
    mcsls_w.starting = 0;
    mcsls_set_status(MCSLS_ST_GAME);
}

/* Sends the queued app messages once enough time has passed since the last send; tries again next time when the
   send window has no room.
   Both games. */
void mcsls_r0_game_move(void) {
    if (mcsls_w.t_que >= D_00239C90) {
        if (mcsls_app_que_send() != 0) {
            mcsls_w.t_que = 0.0f;
        }
    }
}

/* Tells whether the send queue has room for n bytes of application data.
   Both games. */
// src: MH1 0x00231160
int mcsls_app_push_is_ready(int n) {
    if (mcsls_w.state == MCSLS_ST_GAME && CCnNetMsg_CnGetMsgSize(&app_send_que) > 200) {
        return 0;
    }
    if (CCnNetMsg_CnGetBuffSizeLeft(&app_send_que) > n + 2) {
        return 1;
    }
    return 0;
}

/* Appends an app message (n bytes, tagged with our player number) to the outgoing queue; error 5 when it does
   not fit.
   Both games. */
// src: MH1 0x002311E0
void mcsls_app_push(u8 *data, int n) {
    if (CCnNetMsg_CnGetBuffSizeLeft(&app_send_que) <= n + 2) {
        MCSLS_ERR_SYNC();
        return;
    }
    CCnNetMsg_CnWriteU16(&app_send_que, ((mcsls_w.me << 12) | (n & 0xFFF)) & 0xFFFF);
    CCnNetMsg_CnWrite(&app_send_que, data, n);
#ifdef VERSION_F2
    {
        s32 max = D_0023BBEC;
        s32 size = CCnNetMsg_CnGetReadSize(&app_send_que);

        if (max < size) {
            D_0023BBEC = size;
            D_00325940[0] = (gOptionsRoom[0] | (D_003137BD[0] << 8)) + (gOptionsScenario[0]
                    | (D_003137BB[0] << 8)) * 1000;
        }
    }
#endif
    mcsls_w.napp++;
}

/* Moves waiting app messages (up to 200 bytes, splitting a longer one into fragments) into app data packets,
   when the send window and our own queue have room.
   Both games. */
// src: MH1 0x002312C0
int mcsls_app_que_send(void) {
    CCnNetMsg q;
    s16 head;
    f32 d;
    int me;
    int room_r;
    int rest;
    int room_t;
    int len;
    int over;
    int n;
    int h;

    if (mcsls_w.clock <= mcsls_w.sendFreeAt) {
        d = mcsls_w.sendFreeAt - mcsls_w.clock;
        mcsls_w.bytesOwed = (u32)(600.0f * d);
        if (!(d <= D_00239C90)) {
            return 0;
        }
    }
    me = mcsls_w.me;
    room_t = CCnNetMsg_CnGetBuffSizeLeft(&tcp_send_buff);
    room_r = CCnNetMsg_CnGetBuffSizeLeft(&mcs_recv_que[me]);
    if (mcsls_w.pl[me].stock + mcsls_w.pl[me].nfrag < 8 && room_t > 200 && room_r > 200) {
        len = 0;
        over = 0;
        if (CCnNetMsg_CnGetMsgSize(&app_send_que) != 0) {
            CCnNetMsg_Construct(&q, &app_send_que);
            while (CCnNetMsg_CnGetReadSize(&q) != 0) {
                h = CCnNetMsg_CnReadU16(&q) & 0xFFFF;
                n = h & 0xFFF;
                CCnNetMsg_CnReadSeek(&q, n);
                if (n + 4 + len < 0xC9) {   /* the command, its own 2-byte head too, stays within 200 bytes */
                    len += n + 2;
                    if (((h >> 12) & 0xF) != 0xF) {
                        break;
                    }
                } else {
                    if (len == 0) {
                        over = n - 0xC4;    /* 196 data bytes go now; this many are left for later */
                        len = 0xC6;         /* the message's 2-byte head and those 196 bytes */
                    }
                    break;
                }
            }
        }
        if (len != 0) {
            if (over != 0) {
                mcsls_send_command_app_data(app_send_que.buf, len, 0x50);
                rest = app_send_que.size - len;
                memmove(app_send_que.buf + 2, app_send_que.buf + len, rest);
                app_send_que.size = rest + 2;
                app_send_que.rd = 0;
                head = (over & 0xFFF) | 0xF000;
                memcpy(app_send_que.buf, &head, 2);
            } else {
                mcsls_send_command_app_data(app_send_que.buf, len, 0x40);
                CCnNetMsg_CnPurgeData(&app_send_que, len);
            }
        }
        return 1;
    }
    return 0;
}

/* Tells whether any live player has received data waiting.
   Both games. */
// src: MH1 0x00231570
int mcsls_app_que_recv_is_stock(void) {
    int i;

    for (i = 0; i < mcsls_w.num; i++) {
        if (mcsls_w.pl[i].alive != 0 && mcsls_w.pl[i].stock != 0) {
            return 1;
        }
    }
    return 0;
}

/* Returns the index of the first live player, who acts as the master, or -1.
   Both games. */
// src: MH1 0x002315D0
int mcsls_calc_master_id(void) {
    int i;

    for (i = 0; i < mcsls_w.num; i++) {
        if (!mcsls_w.pl[i].alive) {
            continue;
        }
        return i;
    }
    return -1;
}

/* Moves the next packet of each player's received queue to the game's queue, joining a fragmented one, and drops a
   player who left once its last packet is taken; 0 when nothing is ready or a packet is broken.
   Both games. */
// src: MH1 0x00231630
int mcsls_app_que_recv_rot(void) {
    int i;
    int j;
    int len0;
    int l;
    int t;
    int v;

    if (mcsls_app_que_recv_is_stock() == 0) {
        return 0;
    }
    for (i = 0; i < mcsls_w.num; i++) {
        if (mcsls_w.pl[i].stock != 0) {
            CCnNetMsg_CnReadTop(&mcs_recv_que[i]);
            if (mcsls_w.pl[i].fragsize != 0) {
                CCnNetMsg_CnReadSeek(&mcs_recv_que[i], mcsls_w.pl[i].fragsize);
            }
            len0 = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
            v = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
            switch (v & 0xF0) {
            case 0x40:
                if (mcsls_w.pl[i].alive == 2 && mcsls_w.pl[i].stock == 1) {
                    mcsls_w.pl[i].alive = 0;
                    mcsls_w.alive--;
                    mcsls_w.master = mcsls_calc_master_id();
                    mcsls_syssend_command_drop2(i & 0xFF, mcsls_w.master);
                    CCnNetMsg_CnClear(&mcs_recv_que[i]);
                    mcsls_w.pl[i].npull++;
                    mcsls_w.pl[i].stock = 0;
                    mcsls_w.pl[i].fragsize = 0;
                    mcsls_w.pl[i].nfrag = 0;
                    break;
                }
                CCnNetMsg_CnReadTop(&mcs_recv_que[i]);
                if (mcsls_w.pl[i].nfrag != 0) {
                    for (j = 0; j < mcsls_w.pl[i].nfrag; j++) {
                        v = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
                        CCnNetMsg_CnReadU8(&mcs_recv_que[i]);
                        if (j > 0) {
                            CCnNetMsg_CnReadU16(&mcs_recv_que[i]);
                            v = (v - 2) & 0xFF;
                        }
                        t = (v & 0xFF) - 2;
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&mcs_recv_que[i]), t);
                        CCnNetMsg_CnReadSeek(&mcs_recv_que[i], t);
                    }
                    l = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
                    CCnNetMsg_CnReadU8(&mcs_recv_que[i]);
                    CCnNetMsg_CnReadU16(&mcs_recv_que[i]);
                    l = l & 0xFF;
                    if (l < 5) {
                        MCSLS_ERR_SYNC();
                        return 0;
                    }
                    t = l - 4;
                    if (t > 0) {
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&mcs_recv_que[i]), t);
                        CCnNetMsg_CnReadSeek(&mcs_recv_que[i], t);
                    }
                } else {
                    l = CCnNetMsg_CnReadU8(&mcs_recv_que[i]) & 0xFF;
                    CCnNetMsg_CnReadU8(&mcs_recv_que[i]);
                    t = (l & 0xFF) - 2;
                    if (t != 0) {
                        CCnNetMsg_CnWrite(&app_recv_que, CCnNetMsg_CnGetReadTopPtr(&mcs_recv_que[i]), t);
                        CCnNetMsg_CnReadSeek(&mcs_recv_que[i], t);
                    }
                }
                CCnNetMsg_CnPurgeData(&mcs_recv_que[i], -1);
                mcsls_w.pl[i].npull++;
                mcsls_w.pl[i].stock--;
                mcsls_w.pl[i].fragsize = 0;
                mcsls_w.pl[i].nfrag = 0;
                if (mcsls_w.pl[i].stock != 0 || mcsls_w.pl[i].nfrag != 0) {
                    if (mcs_recv_que[i].size == 0) {
                        MCSLS_ERR_SYNC();
                        return 0;
                    }
                }
                break;
            case 0x50:
                mcsls_w.pl[i].fragsize += len0 & 0xFF;
                mcsls_w.pl[i].nfrag++;
                mcsls_w.pl[i].stock--;
                if ((mcsls_w.pl[i].stock != 0 || mcsls_w.pl[i].nfrag != 0) && mcs_recv_que[i].size == 0) {
                    MCSLS_ERR_SYNC();
                    return 0;
                }
                break;
            default:
                MCSLS_ERR_SYNC();
                return 0;
            }
            CCnNetMsg_CnReadTop(&mcs_recv_que[i]);
        }
    }
    return 1;
}

/* Takes the next tagged piece of application data from the receive queue: *data points at it inside the
   queue and *tag gets its 4-bit tag. Returns its length, or 0 when the queue is empty.
   Both games. */
// src: MH1 0x00231AC0
int mcsls_app_pull(u8 **data, int *tag) {
    int h;
    int n;

    if (CCnNetMsg_CnGetReadSize(&app_recv_que) == 0) {
        return 0;
    }
    h = CCnNetMsg_CnReadU16(&app_recv_que) & 0xFFFF;
    *tag = (h >> 12) & 0xF;
    n = h & 0xFFF;
    *data = CCnNetMsg_CnGetReadTopPtr(&app_recv_que);
    CCnNetMsg_CnReadSeek(&app_recv_que, n);
    return n;
}

/* Drops the application data already read from the receive queue and moves what is left to the front.
   Both games. */
// src: MH1 0x00231B60
void mcsls_app_purge(void) {
    CCnNetMsg_CnPurgeData(&app_recv_que, -1);
}

/* Empty handler for a player dropping out.
   Both games. */
// src: MH1 0x00231130
void mcsls_r0_user_drop(void) {
}

/* Empty handler for an error.
   File 1 only. */
// src: MH1 0x00231140
void mcsls_r0_error(void) {
}

/* Empty handler for closing the session.
   File 1 only. */
// src: MH1 0x00231150
void mcsls_r0_close(void) {
}

/* mcsls_send: keeping online players in step, send.
   Sends the queued bytes to the server, as many whole packets as mcsls_send_size_get allows; a keep-alive packet first
   when nothing has gone out for a second or the server asked for one.
   Both games. */
// src: MH1 0x00231B70
void mcsls_send(void) {
    int n;
    int r;
    f32 d;

    if (mcsls_w.state == MCSLS_ST_ERROR) {
        return;
    }
    if ((CCnNetMsg_CnGetMsgSize(&tcp_send_buff) == 0 && (mcsls_w.time - mcsls_w.t_send) > 1.0f) ||
        send_health_ans != 0) {
        CCnNetMsg_CnWriteU8(&tcp_send_buff, 2);
        CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0xF0) & 0xFF);
        send_health_ans = 0;
    }
    /* match: the second test of n repeats the loop's; without it the loop is laid out differently (2 fewer
       instructions). */
    while ((n = mcsls_send_size_get(&tcp_send_buff)) != 0) {
        if (n != 0) {
            r = CpInetTcpSend(mcsls_w.sock, tcp_send_buff.buf, (s16)n);
            if (r < -1) {
                mcsls_set_error(2, r, 0);
                mcsls_w.code = 4;
                if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                    mcsls_w.code = 0x10;
                }
                return;
            }
            mcsls_w.nsent += n;
            mcsls_w.nsent16 += n;
            d = (f32)n * mcsls_w.byteTime;
#ifdef VERSION_F2
            if (!(mcsls_w.clock <= mcsls_w.sendFreeAt)) {
                mcsls_w.sendFreeAt = mcsls_w.clock + d;
            } else {
                mcsls_w.sendFreeAt = mcsls_w.sendFreeAt + d;
            }
#else
            /* @bug: the test is the wrong way round (File 2 and Monster Hunter have it right). While the send budget is
               still in use, its end is restarted from now and the bytes still owed are forgotten; once it is free,
               the bytes are added to an end time already past, so the budget seldom holds back the next send. */
            if (mcsls_w.clock < mcsls_w.sendFreeAt) {
                mcsls_w.sendFreeAt = mcsls_w.clock + d;
            } else {
                mcsls_w.sendFreeAt = mcsls_w.sendFreeAt + d;
            }
#endif
            CCnNetMsg_CnPurgeData(&tcp_send_buff, n);
            mcsls_w.t_send = mcsls_w.time;
        }
    }
}

/* Reads what came in on the session's socket: each message's head byte gives its length and the next its sender (low
   4 bits) and kind (high 4). Pings are answered and timed, sync flags noted, health checks answered, the game's data
   queued for mcsls_app_pull; a bad sender ends the session with error 0x15. Then drops each player silent for
   MCSLS_DROP_TIMEOUT seconds and passes the master on, and hands the queued data on to the game.
   Both games. */
// src: MH1 mcsls_recv (mh1-xbox mcsls_r0_nm.c): the same steps; Outbreak's differences written from the assembly
void mcsls_recv(void) {
    CCnNetMsg *rb = &tcp_recv_buff;
    CNMSGB msg;
    int v;
    int l;
    int cmd;
    int id;
    int k;
    int n;
    int i;
    int pid;
    f32 f;
    CCnNetMsg *q;

    if (mcsls_w.state == MCSLS_ST_ERROR) {
        return;
    }
    for (;;) {
        v = rb->size;
        if (v == 0) {
            v = CnInetMcsReceive((s8 *)rb->buf, rb->cap);
            if (v > 0) {
                mcsls_w.pl[mcsls_w.me].t_recv = mcsls_w.time;
            }
        }
        if (v == 0) {
            break;
        }
        if (v > 0) {
        rb->size = v;
        mcsls_w.nrecv += v;
        mcsls_w.nrecv16 += v;
        CCnNetMsg_CnReadTop(&tcp_recv_buff);
        while (CCnNetMsg_CnGetReadSize(&tcp_recv_buff) != 0) {
            CCnNetMsg_Construct(&msg, &tcp_recv_buff);
            l = CCnNetMsg_CnReadU8(&msg) & 0xFF;
            v = CCnNetMsg_CnReadU8(&msg) & 0xFF;
            id = v & 0xF;
            cmd = v & 0xF0;
            if (id < 0 || id >= mcsls_w.num) {
                MCSLS_ERR_SYNC();
                return;
            }
            if (cmd != 0x60) {
                if (id == mcsls_w.me) {
                    MCSLS_ERR_SYNC();
                    return;
                }
                if (mcsls_w.pl[id].alive == 0) {
                    CCnNetMsg_CnReadSeek(&tcp_recv_buff, l & 0xFF);
                    continue;
                }
            }
            if (cmd != 0x60) {
                mcsls_w.pl[id].nrecv++;
                mcsls_w.pl[id].t_recv = mcsls_w.time;
            }
            switch (cmd) {
            case 0xF0:
                break;
            case 0x60:
                CCnNetMsg_CnRead(&msg, &msg.code, 2);
                CCnNetMsg_CnRead(&msg, &msg.code, 2);
                switch (((msg.code << 8) & 0xFF00) | ((msg.code >> 8) & 0xFF)) {
                case 0x1032:
                    break;
                case 0x1021:
                    send_health_ans = 1;
                    break;
                }
                break;
            case 0x90:
                k = CCnNetMsg_CnReadU8(&msg) & 0xFF;
                switch (k) {
                case 4:
                    mcsls_w.pl[id].sync_lv++;
                    break;
                case 0:
                    mcsls_send_command_syncfrag(1);
                    break;
                default:
                    mcsls_w.pl[id].sync |= (1 << k) & 0xFF;
                    break;
                }
                break;
            case 0x20:
                CCnNetMsg_CnWriteU8(&tcp_send_buff, ((l & 0xFF) + 1) & 0xFF);
                CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0x30) & 0xFF);
                CCnNetMsg_CnWriteU8(&tcp_send_buff, id & 0xFF);
                CngNet_MSG_Write(&tcp_send_buff, CCnNetMsg_CnGetReadTopPtr(&msg.m), (l & 0xFF) - 2);
                break;
            case 0x30:
                if (mcsls_w.me == (CCnNetMsg_CnReadU8(&msg) & 0xFF)) {
                    pid = CCnNetMsg_CnReadU8(&msg) & 0xFF;
                    f = mcsls_w.time - CCnNetMsg_CnReadNetTime(&msg);
                    mcsls_w.pl[id].ping[pid] = (u32)(1000.0f * f);
                    mcsls_w.pl[id].ping_id = pid;
                }
                break;
            case 0x40:
            case 0x50:
                mcsls_w.pl[id].sent++;
                CCnNetMsg_CnWrite(&mcs_recv_que[id], CCnNetMsg_CnGetReadTopPtr(&tcp_recv_buff), l & 0xFF);
                mcsls_w.pl[id].stock++;
                break;
            case 0x70:
            case 0x80:
                n = l & 0xFF;
                mcsls_w.pl[id].sent++;
                q = &mcs_recv_que[id];
                CCnNetMsg_CnWriteU8(q, (n - 1) & 0xFF);
                CCnNetMsg_CnWriteU8(q, ((cmd - 0x30) | id) & 0xFF);
                CCnNetMsg_CnWrite(q, CCnNetMsg_CnGetReadTopPtr(&tcp_recv_buff) + 2, n - 3);
                mcsls_w.pl[id].stock++;
                break;
            }
            CCnNetMsg_CnReadSeek(&tcp_recv_buff, l & 0xFF);
        }
        CCnNetMsg_CnPurgeData(&tcp_recv_buff, -1);
        } else {
            mcsls_set_error(2, v, 0);
            mcsls_w.code = 3;
            if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                mcsls_w.code = 0x10;
            }
            break;
        }
    }
    for (i = 0; i < mcsls_w.num; i++) {
        if (i != mcsls_w.me && mcsls_w.pl[i].alive == 1 && (mcsls_w.time - mcsls_w.pl[i].t_recv) > MCSLS_DROP_TIMEOUT) {
            mcsls_w.pl[i].alive = 0;
            mcsls_w.alive--;
            mcsls_w.master = mcsls_calc_master_id();
            mcsls_syssend_command_drop2(i & 0xFF, mcsls_w.master);
        }
    }
    while (mcsls_app_que_recv_rot() != 0) {
    }
}

#ifdef VERSION_F2
f32 gStallLimitSeconds = 31.0f;
#endif

#ifdef VERSION_F2
s32 D_0024955C = 450;
#endif
