/* BOTH GAMES | online > connection > message_buffer_append.c */
/* Message buffers: appending bytes.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsgx01.c. */
#include "capcom/types_4.h"
#include "cngnet.h"

void *memcpy(void *, const void *, int);

int mcsls_critical_error();

/* CngNet_MSG_Write: in-game network library, message write.
   Appends n bytes to a message, and raises a session error when they do not fit.
   Both games. */
// src: MH1 0x0022C760
void CngNet_MSG_Write(CNGMSG *m, u8 *src, int n) {
    int wr = m->wr;

    if (wr + n > m->cap) {
        mcsls_critical_error(4);
    } else {
        memcpy(m->base + wr, src, n);
        m->wr = m->wr + n;
    }
}
