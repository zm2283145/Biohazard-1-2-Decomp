/* BOTH GAMES | online > lobby > talking to the server > lobby_connect.c */
/* NETWK.BIN: opening the connection to the lobby server: connect_ps2 opens the socket; the caller then sends the
 * login.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_connect.c. */

#include "capcom/lobby_globals.h"
#include "capcom/common_9.h"

void LobbyRecv_Reset(void);

/* Opens a TCP connection to addr and port and clears the receive state. Its callers keep the result as the socket.
   @bug: nothing is returned. The socket reaches the callers only because CpInetTcpOpen leaves it in v0 and
   LobbyRecv_Reset does not touch v0; a port has to return CpInetTcpOpen's value.
   Both games. */
// src: MH2 0x007AF690
// src: MH1 0x005B53F0
s32 connect_ps2(u32 addr, u16 port, s32 openArg) {
    NetAddr dest;

    dest.addr = addr;
    dest.port = port;
    dest.openArg = openArg;
    CpInetTcpOpen(&dest);
    LobbyRecv_Reset();
}

extern s32 gLobbyRecvGot;           /* bytes of the payload received */
extern s32 gLobbyRecvSize;          /* its size still to come */
extern s8 gLobbyRecvPart;           /* the part's number, from 1 */
extern s8 gLobbyRecvHdrDone;        /* 1 once the header is in */

/* Clears the receive state: the next message starts with its header.
   Both games. */
// src: MH2 0x007AF660
void LobbyRecv_Reset(void) {
    gLobbyRecvGot = 0;
    gLobbyRecvSize = 0;
    gLobbyRecvPart = 1;
    gLobbyRecvHdrDone = 0;
}
