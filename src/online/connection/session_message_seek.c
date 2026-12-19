/* BOTH GAMES | online > connection > session_message_seek.c */
/* Session messages (CCnNetMsg): skipping ahead in a message.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cnmsg02.c. */
#include "capcom/types_4.h"
#include "cngnet.h"

void mcsls_critical_error(int);

/* Skips n bytes of a message, and raises a session error when fewer are left.
   Both games. */
// src: MH1 0x002306C0
void CCnNetMsg_CnReadSeek(CCnNetMsg *m, int n) {
    if (m->size < m->rd + n) {
        mcsls_critical_error(1);
    } else {
        m->rd = m->rd + n;
    }
}
