/* BOTH GAMES | online > connection > mcs_session_state.c */
/* mcs session: setting its state and recording an error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/mcsls_t01.c. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"
#include "capcom/net_tcp.h"



/* mcsls_set_status: keeping online players in step, set status.
   Moves the online session to a status and clears its step counters.
   Both games. */
// src: MH1 0x002324A0
void mcsls_set_status(int st) {
    mcsls_w.state = st;
    mcsls_w.x09 = 0;
    mcsls_w.x08 = 0;
    mcsls_w.step = 0;
    mcsls_w.x0C = 0;
    mcsls_w.stepTimer = 0;
    mcsls_w.t_que = 0;
}

/* mcsls_set_error: keeping online players in step, set error.
   Records an error code and moves the session to the error status, unless it is already there.
   Both games. */
// src: MH1 0x002324E0
void mcsls_set_error(int err, int errA, int errB) {
    if (mcsls_w.state != MCSLS_ST_ERROR) {
        mcsls_w.err_a = errA;
        mcsls_w.err_b = errB;
        mcsls_w.err = err;
        mcsls_set_status(MCSLS_ST_ERROR);
    }
}

/* mcsls_send_size_get: keeping online players in step, send size get.
   How many bytes of whole packets in q fit the socket's free send window (keeping 7,682 bytes spare), at most
   200; a 40-byte packet in it is reported as error 5.
   Both games. */
// src: MH1 0x00232530
int mcsls_send_size_get(CCnNetMsg *q) {
    NetTcpStatus st;
    u8 *buf = q->buf;
    int n;
    u16 *win;
    u8 *p;
    int i;

    if (CpInetTcpGetStatus(mcsls_w.sock, &st.state) < 0) {
        return 0;
    }
    n = q->size;
    if (n < 200) {
        if (st.sendSpace - n < 7682) {
            return 0;
        }
        return n;
    }
    for (i = 0, win = &st.sendSpace; p = buf + i, i + *p <= 200; i += *p) {
        if (i == 200) {
            break;
        }
        if (*win - (i + *p) < 7682) {
            return i;
        }
        if (*p == 0x28) {
            mcsls_set_error(5, 0, 0);
            mcsls_w.code = 0x15;
            if (mcsls_w.stallFrames >= MCSLS_STALL_LIMIT) {
                mcsls_w.code = 0x10;
            }
        }
    }
    return i;
}
