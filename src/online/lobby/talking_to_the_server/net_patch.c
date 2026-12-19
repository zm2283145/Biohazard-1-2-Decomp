/* BOTH GAMES | online > lobby > talking to the server > net_patch.c */
/* NETWK.BIN: checking a patch from the lobby server.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_patch.c. */
#include "capcom/lbnet_proto.h"

/* The server's request 0x6124 during the login: sends the same halfword back.
   Both games. */
// src: MH2 0x0070AE50
// src: MH1 0x005ACDF0
void _cnet_RecvFromLbs_ReqestPatchLineCheck(void) {
    u16 value;

    if (CnetSys_w.burst[0].state != 0) {
        __cnet_Recv_Word(&value);
        __cnet_Send_PatchLineCheck(value);
    }
}

/* 1 when the n bytes of buf add up to sum
   Both games. */
// src: MH2 0x0070B090
// src: MH1 0x005AD030
s32 __cnet_CheckCheckSum(u8 *buf, u32 n, u32 sum) {
    u32 i;
    u32 total = 0;

    for (i = 0; i < n; i++) {
        total += *buf++;
    }
    return sum == total;
}
