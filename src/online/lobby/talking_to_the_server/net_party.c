/* BOTH GAMES | online > lobby > talking to the server > net_party.c */
/* NETWK.BIN: the answer to the server's message and the users a search found.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_party.c. */
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"

extern u8 D_006878A4[];             /* how many users the search found */
extern u8 D_006878A8[];             /* their records, CNET_USER_SIZE bytes each */

/* Answers the server's message to the players (0x6706).
   Both games. */
// src: MH2 0x0070AAD0
void cnLBS_AnswerAdminMessage(void) {
    SetSendCommand(&send_work, BY_GAME(0xEA, 0xF1));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* _cnet_RecvFromLbs_AnswerUserSearch: message from the lobby server, answer user search.
   The answer to requests 0x6709 and 0x670A: the id, handle and mini data of each user found.
   Both games. */
void _cnet_RecvFromLbs_AnswerUserSearch(void) {
    if (CnetSys_w.rres == 0) {
        u8 count;
        s32 i;
        u8 *user;
        int r = GetRecvData8(&count, recv_work);

        D_006878A4[0] = count;
        for (user = D_006878A8, i = 0; i < count; user += CNET_USER_SIZE, i++) {
            r = GetRecvDataOption3(user, 8, r);
            r = GetRecvDataOption3(user + 8, 0x10, r);
            r = GetRecvDataOption3(user + 0x1C, CNET_MINI_SIZE, r);
        }
    }
    _cnet_Return_CallBack(0);
}
