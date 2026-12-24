/* BOTH GAMES | online > lobby > chat > rule_choice_requests.c */
/* NETWK.BIN: two requests about a room's rules, sent while the lobby shows a room's settings: the name of one
 * choice of a rule and its values. The caller is the room settings reader in cnlbsd.c; both replies go to
 * _cnet_CallBack_Result_RoomRuleCaption. Not chat code: the file waits for the one-tree move.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_chat.c. */
#include "capcom/lbnet_proto.h"

int LobbyPkt_TownMsgTo();

/* LobbyReq_TownMsgTo: lobby request, town message to.
   Asks the server for the name of one choice of a room's rule (server request 0x6608); done gets the reply. Returns
   the request's slot, or -1 when none is free.
   Both games. */
// src: MH2 0x00700FE0
int LobbyReq_TownMsgTo(int room, int rule, int choice, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = LobbyPkt_TownMsgTo(room, rule, choice);
        return slot;
    }
    return -1;
}

/* Asks the server for the values of one choice of a room's rule (server request 0x660E); done gets the reply.
   Returns the request's slot, or -1 when none is free.
   Both games. */
// src: MH2 0x00700FE0 (the same code as LobbyReq_TownMsgTo, other symbols)
int RoomRule_RequestChoiceValues(int room, int rule, int choice, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_RuleControl(room, rule, choice);
        return slot;
    }
    return -1;
}
