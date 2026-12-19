/* FILE 2 ONLY | online > lobby > chat > chat_data_request_f2.c */
/* NETWK.BIN, File 2: sending chat data to the lobby server as a request. File 1 has no such request.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_chat.c, whose request functions have the same
 * shape. */
#include "capcom/lbnet_proto.h"

/* LobbyReq_ChatData: lobby request, chat data.
   Sends n bytes of chat data to the user with the given id (server command 0xF7); done gets the reply. Returns the
   request's slot, or -1 when none is free.
   File 2 only. */
// src: MH2 0x00700FE0
int LobbyReq_ChatData(void *to, void *data, int n, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendSet_ChatBinaryTU(to, data, n);
        return slot;
    }
    return -1;
}
