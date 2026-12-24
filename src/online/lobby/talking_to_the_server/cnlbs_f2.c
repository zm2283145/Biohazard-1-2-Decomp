/* FILE 2 ONLY | online > lobby > talking to the server > cnlbs_f2.c */
/* NETWK.BIN: File 2's own answers, requests and getters that File 1 does not have.
 * Each function stands alone; read them in any order.
 *
 * From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
 * contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c. */
#include "capcom/lbnet_proto.h"
#include "capcom/lbnet.h"
#pragma readonly_strings on
void UserSearch_ReadPlace(void);

/* File 2's answer to its player search: when the server reports success, reads where the searched player is
   (UserSearch_ReadPlace: the plaza, lobby and room numbers, and the kind of place), then reports to the
   request's callback.
   File 2 only. */
// src: MH1 0x005A2D10 (same shape as MH1's _cnet_RecvFromLbs_AnswerSearchUser, with File 2's own reader)
void func_0055F6D0(void) {
    if (CnetSys_w.rres == 0) {
        UserSearch_ReadPlace();
    }
    _cnet_Return_CallBack(0);
}

#pragma readonly_strings on

/* File 2's own request to search for a player by their 6-byte id (0x6707); returns the packet's sequence number.
   File 2 only. */
// src: MH1 0x005A2D50
int UserSearch_RequestByIdF2(int user_id) {
    int cmd = SetSendCommand(&send_work, 0xe7) & 0xFFFF;
    SetSendStringData2(&send_work, user_id, MH2V(6, 0xC));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return cmd;
}

#pragma readonly_strings on

/* File 2's own sender of message 0x61A1, which carries no data.
   File 2 only. */
// src: MH1 0x005AB680
void func_00557770(void) {
    SetSendCommand(&send_work, GV(0x25, 0x18));
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
}

/* Copies out the number of plazas (File 2's own copy).
   File 2 only. */
s32 Cnet_GetPlazaCountF2(u16 *count) {
    *count = CNET_F1(u16, 0x488C);
    return 0;
}
