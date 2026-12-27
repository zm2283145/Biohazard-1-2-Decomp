/* BOTH GAMES | online > lobby > talking to the server > cnlbs_annex_exit.c */
/* NETWK.BIN: the lobby client's request to leave the annex.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c. */

#include "capcom/lbnet_proto.h"
#include "common.h"
#include "netwk_ver.h"

/* This one has a file to itself, away from the other requests in cnlbs.c, because the US and PAL builds of File 2 do not
   have it: their request 0xDA asks for the annex's members, so this function's Japanese code is what they hold
   for __cnet_SendReq_AnnexMember, and a file is taken in its regional form only as a whole. */
/* __cnet_SendReq_AnnexExit: request to the lobby server, annex exit.
   Sends the request to leave the annex (0x6211); returns the packet's sequence number.
   Both games. */
// src: guess in Capcom's pattern; the same shape as MH1 0x005A3470
int __cnet_SendReq_AnnexExit(void) {
    int cmd = SetSendCommand(&send_work, LBS_CMD(0xD5, 0xDA)) & 0xFFFF;

    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}
