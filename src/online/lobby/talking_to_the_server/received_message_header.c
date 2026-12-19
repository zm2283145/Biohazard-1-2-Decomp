/* BOTH GAMES | online > lobby > talking to the server > received_message_header.c */
/* NETWK.BIN: a message received from the lobby server: __cnetSub_RecvThreeData takes the code, category, sequence
 * number, size and result out of the header and runs the code's handler.
 *
 * From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/lobby_net.c. */
#include "capcom/lbnet.h"
#include "capcom/lobby_net.h"

extern LobbyHdr recv_header;

/* Takes the code, category, sequence number, size and result out of the header received and runs the code's handler.
   Both games. */
// src: MH2 0x00718AB0
void __cnetSub_RecvThreeData(void) {
    u16 cmd;

    CnetSys_w.rcat = recv_header.flag;
    cmd = recv_header.cmd[0] << 8;
    cmd |= recv_header.cmd[1];
    CnetSys_w.rres = recv_header.err;
    CnetSys_w.rcmd = cmd;
    CnetSys_w.rseq = recv_header.echo[0] << 8;
    CnetSys_w.rseq |= recv_header.echo[1];
    CnetSys_w.rseq2 = recv_header.size[0] << 8;
    CnetSys_w.rseq2 |= recv_header.size[1];
    if (__cnet_RecvFromLbs(cmd, recv_header.magic >> 4 & 0xF, recv_header.flag) == 0) {
        return;
    }
}
