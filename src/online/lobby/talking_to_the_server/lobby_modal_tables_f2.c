/* FILE 2 ONLY | online > lobby > talking to the server > lobby_modal_tables_f2.c */
/* Lobby message-box layout and Shift-JIS text line tables indexed by modal ID. */

#include "common.h"

typedef struct {
    s8 kind;
    s8 pad1;
    s8 style;
    s8 pad3;
    s16 x;
    s16 y;
    char *text;
} LobbyModalLineF2;

/* no reader found: D_005DB918 with another value in its second byte */
LobbyModalLineF2 D_005DBC18[1] = {
    { 1, 24, 0, 2, 310, 76, "" },
};
