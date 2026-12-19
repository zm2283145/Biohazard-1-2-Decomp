/* BOTH GAMES | online > connection > message_buffer_float.c */
/* Message buffers: writing and reading a float.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cngmsg05.c. */
#include "capcom/types_4.h"
#include "cngnet.h"

void CngNet_MSG_Write(CNGMSG *m, u8 *src, int n);

void CngNet_MSG_Read(CNGMSG *m, u8 *dst, int n);

/* CngNet_MSG_WriteFloat32: in-game network library, message write float 32.
   Appends a float to a message.
   Both games. */
// src: MH1 0x0022C950
void CngNet_MSG_WriteFloat32(CNGMSG *m, f32 v) {
    /* match: the original stores v to the stack twice; without the self-assignment there is only one store. */
    v = v;
    CngNet_MSG_Write(m, (u8 *)&v, 4);
}

/* CngNet_MSG_ReadFloat32: in-game network library, message read float 32.
   Reads a float from a message.
   Both games. */
// src: MH1 0x0022C980
f32 CngNet_MSG_ReadFloat32(CNGMSG *m) {
    f32 r;

    CngNet_MSG_Read(m, (u8 *)&r, 4);
    /* match: the original stores the value back after loading it; without the self-assignment the store is
       missing. */
    r = r;
    return r;
}
