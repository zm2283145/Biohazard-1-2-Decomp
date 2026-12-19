/* BOTH GAMES | online > lobby > talking to the server > net_level2_list.c */
/* NETWK.BIN: leaving a lobby, the number of rooms, and who has entered a room's match.
 * Each function stands alone; read them in any order.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level2_list.c. */
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define LobbyPkt_BeginCmd SetSendCommand
#define LobbyPkt_End SetSendCommandLen
#define LobbyPkt_PutU16 SetSendData16
#define LobbyPkt_Send Write_Socket
#define gLobbyPkt send_work
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

int __cnet_SendReq_PieceExit();

/* cnLBS_LobbyExit: lobby server request, lobby exit.
   Leaves the lobby (request 0x6408); onReply gets the reply. Returns the request's slot, -1 if none is free.
   Both games. */
// src: MH2 0x00703410 (same shape as cnLBS_Read_LobbyCount)
s32 cnLBS_LobbyExit(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceExit(1);
        return i;
    }
    return -1;
}

/* cnLBS_Read_RoomCount: lobby server request, read room count.
   Asks for the number of rooms (request 0x6401); onReply gets the reply. Returns the request's slot, -1 if none is
   free.
   Both games. */
// src: MH2 0x00713970
s32 cnLBS_Read_RoomCount(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceCount(2);
        return i;
    }
    return -1;
}

/* __cnet_SendReq_MatchEntryUser: request to the lobby server, match entry user.
   Asks who has entered a room's match; returns the packet's sequence number.
   Both games. */
// src: MH2 0x007142F0
// src: MH1-SYM lobby 0x005A5640
s32 __cnet_SendReq_MatchEntryUser(u16 id) {
    s32 seq;

    seq = LobbyPkt_BeginCmd(&gLobbyPkt, LOBBY_CMD_LEVEL2_COLOR);
    LobbyPkt_PutU16(&gLobbyPkt, id);
    LobbyPkt_End(&gLobbyPkt);
    LobbyPkt_Send(&gLobbyPkt);
    return seq;
}

#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

/* LobbyReq_Level2Name: lobby request, level 2 name.
   Asks how many players are in a room; onReply gets the answer. Returns the request's slot, -1 if none is free.
   Both games. */
// src: MH2 0x00713CB0
s32 LobbyReq_Level2Name(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceJoinUser(2, id);
        return i;
    }
    return -1;
}
