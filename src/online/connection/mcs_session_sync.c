/* BOTH GAMES | online > connection > mcs_session_sync.c */
/* mcs session: checking and sending sync flags and pings.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/mcsls_t02.c. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"

void CCnNetMsg_CnWriteU8(CCnNetMsg *m, int v);
int CCnNetMsg_CnWrite();
extern CCnNetMsg mcs_recv_que[];

int CCnNetMsg_CnWriteNetTime(CCnNetMsg *, f32);

#ifdef VERSION_F2
char D_00243950[32] = "DROP CHECK.%d.%d. [%d==%d] ";
#endif

#ifdef VERSION_F2
void InetDbgPrint(int level, int id, int flags, char *format, ...);

extern char D_00243950[];

/* Returns 1 when every live player has sent sync flag `flag`. For flag 4 the session's needed sync level n counts
   instead: 1 when exactly the player count less n of the players are alive, heard from and at level n or above.
   The counts are also passed to the log, which is compiled out.
   match: the two counts are read into locals, need first, and read again after the print.
   File 2 only. */
// src: MH1 0x00232680
int mcsls_check_syncflag(int flag) {
    int i;
    int ret = 1;
    int cnt;
    int num;
    int need;

    if ((flag & 0xFF) == 4) {
        cnt = 0;
        need = mcsls_w.sync_need;
        num = mcsls_w.num;
        for (i = 0; i < num; i++) {
            if (mcsls_w.pl[i].alive != 0 && mcsls_w.pl[i].sync_lv >= need && mcsls_w.pl[i].nrecv != 0) {
                cnt++;
            }
        }
        InetDbgPrint(1, 7, 0, D_00243950, num, need, cnt, num - need);
        if (cnt != mcsls_w.num - mcsls_w.sync_need) {
            ret = 0;
        }
    } else {
        for (i = 0; i < mcsls_w.num; i++) {
            if (mcsls_w.pl[i].alive != 0 && (mcsls_w.pl[i].sync & (1 << (flag & 0xFF))) == 0) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#else
/* Returns 1 when every live player has sent sync flag `flag`; for flag 4, when all players but sync_need of them are
   live, at sync level sync_need and heard from.
   File 1 only. */
// src: MH1 0x00232680
int mcsls_check_syncflag(int flag) {
    int i;
    int cnt;
    int ret = 1;

    if ((flag & 0xFF) == 4) {
        cnt = 0;
        for (i = 0; i < mcsls_w.num; i++) {
            if (mcsls_w.pl[i].alive != 0 && mcsls_w.pl[i].sync_lv >= mcsls_w.sync_need && mcsls_w.pl[i].nrecv != 0) {
                cnt++;
            }
        }
        if (cnt != mcsls_w.num - mcsls_w.sync_need) {
            ret = 0;
        }
    } else {
        for (i = 0; i < mcsls_w.num; i++) {
            if (mcsls_w.pl[i].alive != 0 && (mcsls_w.pl[i].sync & (1 << (flag & 0xFF))) == 0) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
#endif

/* Sends the session command that tells the other players this player reached a sync point.
   Both games. */
// src: MH1 0x00232780
void mcsls_send_command_syncfrag(int flag) {
    int k;

    CCnNetMsg_CnWriteU8(&tcp_send_buff, 3);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0x90) & 0xFF);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, flag);
    k = flag & 0xFF;
    mcsls_w.pl[mcsls_w.me].sync |= (1 << k) & 0xFF;
    if (k == 0) {
        mcsls_w.pl[mcsls_w.me].sync |= 2;
    }
}

/* mcsls_send_command_ping: keeping online players in step, send command ping.
   Sends the session ping command with an id and the current network time.
   Both games. */
// src: MH1 0x00232850
void mcsls_send_command_ping(int id) {
    CCnNetMsg_CnWriteU8(&tcp_send_buff, 7);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, ((mcsls_w.me & 0xF) | 0x20) & 0xFF);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, id);
    CCnNetMsg_CnWriteNetTime(&tcp_send_buff, mcsls_w.time);
    mcsls_w.pl[mcsls_w.me].ping_id = id;
}

/* Queues an app data packet (length, tag with our player number, data) for ourselves and sends it to the others;
   a 40-byte packet is padded by one byte and its tag marked as padded.
   Both games. */
// src: MH1 0x00232900
void mcsls_send_command_app_data(u8 *data, int n, int tag) {
    int len = n;
    int t = tag;

    mcsls_w.pl[mcsls_w.me].sent++;
    CCnNetMsg_CnWriteU8(&mcs_recv_que[mcsls_w.me], (len + 2) & 0xFF);
    CCnNetMsg_CnWriteU8(&mcs_recv_que[mcsls_w.me], (u8)((u8)t | (mcsls_w.me & 0xF)));
    if (len != 0) {
        CCnNetMsg_CnWrite(&mcs_recv_que[mcsls_w.me], data, len);
    }
    mcsls_w.pl[mcsls_w.me].stock++;
    mcsls_w.x30 = mcsls_w.x30 + 1;
    if (len + 2 == 0x28) {
        len++;
        t = (t + 0x30) & 0xFF;
    }
    CCnNetMsg_CnWriteU8(&tcp_send_buff, (len + 2) & 0xFF);
    CCnNetMsg_CnWriteU8(&tcp_send_buff, (u8)((u8)t | (mcsls_w.me & 0xF)));
    if (len != 0) {
        CCnNetMsg_CnWrite(&tcp_send_buff, data, len);
    }
}
