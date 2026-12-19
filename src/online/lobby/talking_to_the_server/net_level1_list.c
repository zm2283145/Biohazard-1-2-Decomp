/* BOTH GAMES | online > lobby > talking to the server > net_level1_list.c */
/* NETWK.BIN: the lobby server's list of lobbies: asking for the number of lobbies and for each lobby's name.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_list.c. */

/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

/* cnLBS_Read_LobbyCount: lobby server request, read lobby count.
   Asks for the number of lobbies (0x6301); onReply gets the answer. Returns the request's slot, -1 if none is free.
   Both games. */
// src: MH2 0x00703410
s32 cnLBS_Read_LobbyCount(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceCount(1);
        return i;
    }
    return -1;
}

/* cnLBS_Read_LobbyName: lobby server request, read lobby name.
   Asks for the name of lobby id (request 0x6302); onReply gets the reply. Returns the request's slot, -1 if none is
   free.
   Both games. */
// src: MH2 0x007034E0
s32 cnLBS_Read_LobbyName(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceName(1, id);
        return i;
    }
    return -1;
}
