/* BOTH GAMES | online > connection > session_message_write.c */
/* Session messages (CCnNetMsg): appending bytes, which only forwards to the message buffer's own write.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/scene.c. */
#include "capcom/common_9.h"
#include "cngnet.h"

void CngNet_MSG_Write(CNGMSG *m, u8 *src, s32 n);

/* Appends n bytes to a message.
   Both games. */
// src: MH2 0x00327810
// src: MH1-SYM 0x002305D0
void CCnNetMsg_CnWrite(CNGMSG *m, u8 *src, s32 n) {
    CngNet_MSG_Write(m, src, n);
}
