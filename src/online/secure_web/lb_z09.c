/* BOTH GAMES | online > secure web > lb_z09.c */
/* NETHTTP.BIN: state 16 of Capcom's HTTP client: goes on to state 17 with only the URLs left to free.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z09.c. */
#include "nethttp/cp_http.h"

/* Both games. */
// src: MH1 0x005DB990
void http_test_16(CpHttp *http) {
    http->error_stage = 1;
    http->state = 0x11;
}
