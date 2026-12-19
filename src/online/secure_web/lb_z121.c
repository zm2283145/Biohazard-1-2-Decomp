/* BOTH GAMES | online > secure web > lb_z121.c */
/* NETHTTP.BIN: gives a transfer slot of Capcom's HTTP client back.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z121.c. */
#include "nethttp/cp_http.h"

void *memset();

/* Both games. */
// src: MH1 0x005D9710
int HttpTaskPush(CpHttp *http) {
    if (http->used != 0) {
        memset(http, 0, sizeof(CpHttp));
    }
    return 0;
}
