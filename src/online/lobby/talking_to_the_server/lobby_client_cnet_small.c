/* BOTH GAMES | online > lobby > talking to the server > lobby_client_cnet_small.c */
/* NETWK.BIN: small getters and answers of the lobby client: the numbers of plazas, lobbies and rooms, the login's
 * warning answer, the match record kept for the server, and the server messages that need nothing done.
 * Each function stands alone; read them in any order. */
#include "capcom/lbnet_proto.h"
#include "netwk_ver.h"

/* The record of the match just played (lbs_send_rule.c), as words for the copy. */
typedef struct { u32 a[0x21]; } NetBlock84;

extern NetBlock84 D_0064CA94[];

void __cnet_SendAns_WarningMessage(int answer);
int func_00714A40();

/* Answers the server's message at the login (0x6105) with the player's answer. */
s32 cnLBS_Answer_LoginWarningMessage(int answer) {
    __cnet_SendAns_WarningMessage(answer);
    return 0;
}

/* Tells the server that the login is done (__cnet_SendSet_LoginFinish). */
s32 cnLBS_Send_LoginFinish(void) {
    __cnet_SendSet_LoginFinish();
    return 0;
}

/* The server's request 0x6102: sends the telephone number. */
void _cnet_RecvFromLbs_RequestTelephoneNumber(void) {
    __cnet_SendSet_TelephoneNumber();
}

/* The server's request 0x6189: nothing to do. */
void _cnet_RecvFromLbs_RequestPersonalDataRegist(void) {
}

/* Keeps the record of the match just played until the server asks for it (0x6138). */
void cnLBS_Set_BattleResult(NetBlock84 *src) {
    D_0064CA94[0] = *src;
}

/* The number of plazas. */
s32 func_005597A0(u16 *count) {
    *count = CNET_F1(u16, 0x488C);
    return 0;
}

/* The number of lobbies. */
s32 func_00559E90(u16 *count) {
    *count = CNET_F1(u16, 0x488E);
    return 0;
}

/* The number of rooms. */
s32 func_0055A630(u16 *count) {
    *count = CNET_F1(u16, 0x4890);
    return 0;
}

/* The number of the plaza, lobby or room received last. */
s32 cnetGet_Room_LastRecvNumber(u16 *id) {
    *id = CnetSys_w.last_id;
    return 0;
}

/* Copies the room's rules, names and choices. */
// src: MH1 0x005BF950 (same shape as cnLBS_Get_RoomRuleAllocation)
int snapshot_area_data_block(int unused, CNET_RULETBL *d) {
    *d = CnetSys_w.ruletbl;
    return 0;
}

/* The answer to request 0x6609: nothing to do. */
void _cnet_RecvFromLbs_AnswerRoomSetName(void) {
}

/* The answer to request 0x660B: nothing to do. */
void _cnet_RecvFromLbs_AnswerRoomSetRule(void) {
}

/* How many answers the list being read takes in all (cnlbs.c and cnlbsd.c work it out). */
s32 cnLBS_Get_AllocationProgressCount(u16 *count) {
    *count = CNET_F1(u16, 0x1032);
    return 0;
}

/* Copies out the number of players in the annex. */
s32 func_0055EC90(u16 *value) {
    *value = CNET_F1(u16, 0x32706);
    return 0;
}

/* Answers 0x6124 with a halfword; returns the packet's sequence number. */
int __cnet_Send_PatchLineCheck(int value) {
    int seq = (u16)SetSendCommand(&send_work, BY_GAME(0xBD, 0xC1));

    SetSendData16(&send_work, value);
    SetSendCommandLen(&send_work);
    Write_Socket(&send_work);
    return seq;
}

/* The server's notice 0x6123: nothing to do. */
void _cnet_RecvFromLbs_NoticePatchFooter(void) {
}

/* The server's request 0x6110: nothing to do. */
void _cnet_RecvFromLbs_RequestRegurationVersion(void) {
}

/* The server's notice 0x6111: nothing to do. */
void _cnet_RecvFromLbs_NoticeRegurationAddress(void) {
}

/* The answer with the server's regulation data. MH1 passes it on to _cnet_RecvFromLbs_AnswerBrowserMethodGet;
   Outbreak jumps to 0x00714A40, outside NETWK.BIN. In NETHTTP.BIN that address is func_00714A40 of cp_http.c, the
   step that reads the body of an HTTP answer; whether that module is the one in memory here is not known. */
void _cnet_RecvFromLbs_AnswerRegurationData(void) {
    func_00714A40();
}

/* The answer to request 0x6112: nothing to do. */
void _cnet_RecvFromLbs_AnswerRegurationAgree(void) {
}

/* Sends a chat line: its kind, its text and the text's length. */
void cnLBS_Send_ChatMessage(int kind, int text, int len) {
    __cnet_SendSet_ChatMessage(kind, text, len);
}

/* An empty step. The web page's work objects get it as both their task and their draw step when the page's objects
   are cleared (Page_AllocObjs), so an unused object does nothing. */
void func_00560F80(void) {
}
