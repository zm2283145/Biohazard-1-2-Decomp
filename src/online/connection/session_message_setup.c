/* BOTH GAMES | online > connection > session_message_setup.c */
/* Session messages (CCnNetMsg): pointing a message at its storage and emptying it.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/scene.c. */
#include "capcom/common_9.h"
#include "cngnet.h"

void CngNet_MSG_Init(CNGMSG *m, u8 *buf, s32 cap);
void CngNet_MSG_Clear(CNGMSG *m);

/* Sets up a message over a buffer and empties it.
   Both games. */
// src: MH2 0x00328920
void tmplCCnNetMsg_CnClear(CNGMSG *m, u8 *buf, s32 cap) {
    CngNet_MSG_Init(m, buf, cap);
    CngNet_MSG_Clear(m);
}
