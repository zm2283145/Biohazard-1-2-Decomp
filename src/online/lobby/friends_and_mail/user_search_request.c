/* BOTH GAMES | online > lobby > friends and mail > user_search_request.c */
/* NETWK.BIN: asking the lobby server where a user is, by the user's id. The user search asks it about each of its
 * three ids (message_dialogs_f2.c); the member lookup screen asks it too.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/net_downloads.c. */
#include "capcom/lbnet_proto.h"

/* LobbyReq_SearchUser: lobby request, search user.
   Asks the server to search for the user with the given id (server request 0x6703); done gets the reply. Returns the
   request's slot, or -1 when none is free.
   Both games. */
// src: MH2 0x00701C10
int LobbyReq_SearchUser(char *id, void (*done)()) {
    int slot = __cnetSub_Set_BgProcess(1, 0, done);

    if (slot != -1) {
        CnetSys_w.bg[slot].cmd = __cnet_SendReq_SearchUser(id);
        return slot;
    }
    return -1;
}
