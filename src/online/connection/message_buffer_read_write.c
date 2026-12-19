/* BOTH GAMES | online > connection > message_buffer_read_write.c */
/* Message buffers: reading and writing bytes, halfwords and words.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg02.c. */
#include "capcom/types_4.h"
#include "cngnet.h"

void *memcpy(void *, const void *, int);

int mcsls_critical_error();

void CngNet_MSG_Write(CNGMSG *m, u8 *src, int n);

/* CngNet_MSG_Read: in-game network library, message read.
   Reads n bytes from a message into dst, and raises a session error when fewer are left.
   Both games. */
// src: MH1 0x0022C7D0
void CngNet_MSG_Read(CNGMSG *m, u8 *dst, int n) {
    if (m->wr < m->rd + n) {
#ifdef VERSION_F2
        mcsls_critical_error(3);
#else
        mcsls_critical_error(4);
#endif
    }
    memcpy(dst, m->base + m->rd, n);
    m->rd = m->rd + n;
}

/* CngNet_MSG_ReadTop: in-game network library, message read top.
   Moves a message's read position back to the start.
   Both games. */
// src: MH1 0x0022C850
void CngNet_MSG_ReadTop(CNGMSG *m) {
    m->rd = 0;
}

/* Appends one byte to a message.
   Both games. */
// src: MH1 0x0022C860
void CngNet_MSG_WriteU8(CNGMSG *m, u8 v) {
    u8 b = v;

    CngNet_MSG_Write(m, &b, 1);
}

/* Reads one byte from a message.
   Both games. */
// src: MH1 0x0022C890
u8 CngNet_MSG_ReadU8(CNGMSG *m) {
    u8 b;

    CngNet_MSG_Read(m, &b, 1);
    return b;
}

/* Reads a 32-bit value from a message.
   Both games. */
// src: MH1 0x0022C8C0
u32 CngNet_MSG_ReadU32(CNGMSG *m) {
    u32 v;

    CngNet_MSG_Read(m, (u8 *)&v, 4);
    return v;
}

/* Appends a 16-bit value to a message.
   Both games. */
// src: MH1 0x0022C8F0
void CngNet_MSG_WriteU16(CNGMSG *m, u16 v) {
    u16 b = v;

    CngNet_MSG_Write(m, (u8 *)&b, 2);
}

/* Reads a 16-bit value from a message.
   Both games. */
// src: MH1 0x0022C920
u16 CngNet_MSG_ReadU16(CNGMSG *m) {
    u16 v;

    CngNet_MSG_Read(m, (u8 *)&v, 2);
    return v;
}
