/* BOTH GAMES | online > secure web > lb_z08.c */
/* NETHTTP.BIN: state 2 of Capcom's HTTP client: makes the libhttp client.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z08.c. */
#include "nethttp/cp_http.h"

struct sceHTTPClient *sceHTTPCreate(void);

/* Both games. */
// src: MH1 0x005D9C70
void http_test_02(CpHttp *http) {
    struct sceHTTPClient *client;

    if (http->abort != 0) {
        CP_HTTP_END(http, 0x11, 1, 0xB);
        return;
    }
    client = sceHTTPCreate();
    http->client = client;
    if (client == 0) {
        CP_HTTP_END(http, 2, 1, 0xB);
        return;
    }
    http->state = http->state + 1;
    http->step = 0;
}
