/* BOTH GAMES | online > connection > mcs_session_drop.c */
/* mcs session: telling the others a player dropped, and the critical error.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/mcsls_t03.c. */
#include "capcom/types_4.h"
#include "capcom/mcsls.h"

void *memcpy(void *dst, const void *src, u32 n);
void CCnNetMsg_CnWriteU8(CCnNetMsg *m, int v);
void CCnNetMsg_CnWriteU16(CCnNetMsg *m, u16 v);
void mcsls_set_error(int err, int errA, int errB);

/* Puts a player-drop message (a system message of 3 bytes) into the receive queue as if the system had sent it:
   which player dropped and who is the host now.
   Both games. */
// src: MH1 0x00232A90
void mcsls_syssend_command_drop2(int dropped, int master) {
    CCnNetMsg_CnWriteU16(&app_recv_que, (MCSLS_TAG_SYSTEM << 12) | 3);
    CCnNetMsg_CnWriteU8(&app_recv_que, 1);
    CCnNetMsg_CnWriteU8(&app_recv_que, dropped);
    CCnNetMsg_CnWriteU8(&app_recv_que, master);
}

/* mcsls_get_error_code: keeping online players in step, get error code.
   Returns the session's error code: the critical error's plus 100 when there is one, else the plain one.
   File 1 only. */
// src: MH1 0x00232B00
int mcsls_get_error_code(void) {
    if (mcsls_w.crit != 0) {
        return mcsls_w.crit + 100;
    }
    return mcsls_w.code;
}

/* mcsls_critical_error: keeping online players in step, critical error.
   Records a critical session error with the given code.
   Both games. */
// src: MH1 0x00232B50
void mcsls_critical_error(int code) {
    mcsls_set_error(6, code, 0);
    mcsls_w.crit = code;
}

/* Copies a message queue's record (its 20-byte header, not the bytes it holds).
   Both games. */
void CCnNetMsg_CnShareMSGDAT(void *dst, void *src) {
    memcpy(dst, src, 0x14);
}

/* CCnNetMsg_Construct: in-game network message, construct.
   Copies a message queue's record, so that a reader can look ahead without moving the original.
   Both games. */
void CCnNetMsg_Construct(void *dst, void *src) {
    CCnNetMsg_CnShareMSGDAT(dst, src);
}
