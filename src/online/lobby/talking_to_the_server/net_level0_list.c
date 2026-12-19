/* BOTH GAMES | online > lobby > talking to the server > net_level0_list.c */
/* NETWK.BIN: the lobby server's list of plazas: asking for the number of plazas and for each plaza's name.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level0_list.c. */
#define LobbyMsg_GetU8 GetRecvData8
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyRecvData recv_work
#define gLobbyNet CnetSys_w
#include "capcom/lobby_net.h"

/* Reads the message received as two bytes.
   Both games. */
// src: MH2 0x0070BFF0
// src: MH1-SYM lobby 0x005ADD50
u8 *__cnet_Recv_ByteByte(void *first, void *second) {
    return LobbyMsg_GetU8(second, LobbyMsg_GetU8(first, gLobbyRecvData));
}

/* cnLBS_Read_PlazaCount: lobby server request, read plaza count.
   Asks for the number of plazas (request 0x6203); onReply gets the reply. Returns the request's slot, -1 if none is
   free.
   Both games. */
// src: MH2 0x0070B7C0 (same shape as LobbyReq_Level0Count)
s32 cnLBS_Read_PlazaCount(void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceCount(0);
        return i;
    }
    return -1;
}

/* LobbyReq_Level0Kind: lobby request, level 0 kind.
   Asks for a plaza's name; onReply gets the answer. Returns the request's slot, -1 if none is free.
   Both games. */
// src: MH2 0x0070C0F0
s32 LobbyReq_Level0Kind(u16 id, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_PieceName(0, id);
        return i;
    }
    return -1;
}
