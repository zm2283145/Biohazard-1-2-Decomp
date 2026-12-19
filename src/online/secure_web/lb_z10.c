/* BOTH GAMES | online > secure web > lb_z10.c */
/* NETHTTP.BIN: states 19 and 20 of Capcom's HTTP client: step on, and mark the transfer finished.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z10.c. */
#include "nethttp/cp_http.h"

/* Both games. */
// src: MH1 0x005DBA60
void http_test_19(CpHttp *http) {
    http->state = http->state + 1;
}

/* Both games. */
// src: MH1 0x005DBA70
void http_test_20(CpHttp *http) {
    http->used = 2;
}
