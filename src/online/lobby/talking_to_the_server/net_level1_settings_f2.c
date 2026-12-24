/* FILE 2 ONLY | online > lobby > talking to the server > net_level1_settings_f2.c */
/* NETWK.BIN: File 2's own request for whether a room's rule may be changed.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_level1_settings.c. */
/* These files keep Monster Hunter 2's types (capcom/lobby_net.h), which clash with capcom/lbnet.h's in one file, so
   the library's helpers and data keep MH2's names here and are mapped to the names the other files use. */
#define gLobbyNet CnetSys_w
#include "capcom/common_9.h"
#include "capcom/item_2.h"
#include "capcom/scene_2.h"
#include "capcom/em_2.h"
#include "capcom/player.h"
#include "capcom/save.h"
#include "capcom/pad_2.h"
#include "capcom/lobby_net.h"
s32 __cnet_SendReq_SendMail(u8 *user_id, u8 *text);
s32 __cnet_SendSet_MiniDataRegist(u8 *data, s32 len);

s32 PersonalData_RequestSendF2(u8 *data, s32 len, void (*onReply)(NetMsg, NetMsg *));
s32 Mail_RequestSendF2(u8 *user_id, u8 *text, void (*onReply)(NetMsg, NetMsg *));

/* File 2's own request that sends the player's details (0x6190); onReply gets the answer. Returns the request's slot,
   -1 if none is free.
   File 2 only. */
// src: MH2 0x007067F0
s32 PersonalData_RequestSendF2(u8 *data, s32 len, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendSet_MiniDataRegist(data, len);
        return i;
    }
    return -1;
}

/* File 2's own request that sends a mail (0x6704); onReply gets the answer. Returns the request's slot, -1 if none is
   free.
   File 2 only. */
// src: MH2 0x007067F0
s32 Mail_RequestSendF2(u8 *user_id, u8 *text, void (*onReply)(NetMsg, NetMsg *)) {
    s32 i;

    i = __cnetSub_Set_BgProcess(1, NULL, onReply);
    if (i != -1) {
        gLobbyNet.req[i].seq = __cnet_SendReq_SendMail(user_id, text);
        return i;
    }
    return -1;
}
