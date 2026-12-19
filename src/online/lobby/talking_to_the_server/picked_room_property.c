// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | online > lobby > talking to the server > picked_room_property.c */
/* NETWK.BIN: the first property byte of the room picked.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_dialog_box.c. The names are
 * MH2's, where they belong to its dialog box. */
#include "capcom/common_9.h"

extern s16 gLobbyDialogGrow;        /* the first property byte of the room picked (handle_room_property_answer) */

/* Returns the first property byte of the room picked, which the return to the offline game uses.
   Both games. */
// src: MH2 0x007B18A0
s16 LobbyDialog_GetGrow(void) {
    return gLobbyDialogGrow;
}
