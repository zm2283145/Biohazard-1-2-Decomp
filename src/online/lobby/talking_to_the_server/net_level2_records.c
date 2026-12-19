/* BOTH GAMES | online > lobby > talking to the server > net_level2_records.c */
/* NETWK.BIN: asking whether a room's password may be changed, and the start of a rule's answer.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_records.c. */
#define LobbyMsg_GetU8 GetRecvData8
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyRecvData recv_work
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

s32 __cnet_SendReq_RoomPasswordPermission(u16 id);

/* cnLBS_Read_RoomPasswordPermission: lobby server request, read room password permission.
   Asks whether the room's password may be changed; onReply gets the answer. Returns the request's slot, -1 if none is
   free.
   Both games. */
// src: MH2 0x00716950
// src: MH1 0x005A5CF0
s32 cnLBS_Read_RoomPasswordPermission(s32 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_RoomPasswordPermission(id);
        return i;
    }
    return -1;
}

/* Reads the message received as a rule's number and one of its choices; *rest is what follows.
   Both games. */
// src: MH2 0x00717B40
// src: MH1 0x005A9130
void __cnet_Recv_RuleControl(u8 *rule, u8 *choice, u8 **rest) {
    *rest = LobbyMsg_GetU8(choice, LobbyMsg_GetU8(rule, gLobbyRecvData));
}
