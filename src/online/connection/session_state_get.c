/* BOTH GAMES | online > connection > session_state_get.c */
/* The peer-to-peer session's state (CngSessionStatGet).
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/packs.c. */
#include "capcom/common_9.h"
#include "cngnet.h"

/* Returns the session's state: 0 idle to 3 running, 5 error.
   Both games. */
// src: MH2 0x003362E0
// src: MH1-SYM 0x0022E850
s32 CngSessionStatGet(CNGP2P *p) {
    return p->state;
}
