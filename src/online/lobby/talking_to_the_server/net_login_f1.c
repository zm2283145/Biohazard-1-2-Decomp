/* FILE 1 ONLY | online > lobby > talking to the server > net_login_f1.c */
/* NETWK.BIN, File 1: _cnet_RecvFromLbs_AnswerBillEstimate, a login answer File 1 ignores; File 2's is in
   lobby_server_requests_f2.c (the same code is in Monster Hunter 2's decomp,
   mh2-decomp, CC0, src/lobby/net_login.c; the name is Capcom's, from Monster Hunter's symbol table). */
#include "common.h"
#include "menu_ver.h"

/* _cnet_RecvFromLbs_AnswerBillEstimate: message from the lobby server, answer bill estimate.
   The answer to the server's bill estimate (command 0x6189): File 1 does nothing with it.
   File 1 only. */
// src: MH2 0x00707C80
// src: MH1-SYM lobby 0x005AAB20
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}
