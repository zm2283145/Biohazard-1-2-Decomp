/* BOTH GAMES | online > secure web > lb_dr2.c */
/* NETHTTP.BIN: two states of Capcom's HTTP client (nethttp/cp_http.h): picking up the response body, and parsing the
   transfer's URLs.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_dr2.c. */
#include "nethttp/cp_http.h"

/* netwk's EUC to Shift-JIS conversion, in place. likely: KanjiEuc2SjisEx (high; Monster Hunter's handler calls it at
   the same place) */
#define KanjiEuc2SjisEx euc_string_to_sjis_in_place

void *memcpy(void *, const void *, unsigned int);
extern int strlen();
CpResponse *sceHTTPGetResponse(struct sceHTTPClient *client);
struct sceHTTPParsedURI *sceHTTPParseURI(const char *uri, int flags);
int CpInetInterfaceProblemEnable(int on);
int is_sjis(CpHttp *http, unsigned char *s, int n);
void KanjiEuc2SjisEx();

/* State 6: copies the response body into the transfer's buffer, converted to Shift-JIS when asked and the page is not
   already in it.
   Both games. */
// src: MH1 0x005DA880
void http_test_06(CpHttp *http) {
    CpResponse *response;
    int body;
    int size;
    int length;

    if (http->abort != 0) {
        CP_HTTP_END(http, 0x11, 3, 0xB);
        return;
    }
    response = sceHTTPGetResponse(http->client);
    http->response = response;
    if (response == 0) {
        CP_HTTP_END(http, 7, 3, 0xB);
        return;
    }
    body = (int)http->response->body;
    if (body != 0) {
        size = http->response->length;
        length = http->buf_size;
        if (length <= size) {
            size = length - 1;
        }
        memcpy(http->buf, (void *)body, size);
        http->buf[size] = 0;
        http->len = size;
        if (http->convert != 0) {
#ifndef VERSION_F2_PAL    /* no Japanese pages */
            if (is_sjis(http, http->buf, size) == 0) {
                KanjiEuc2SjisEx(http->buf);
            }
#endif
            http->len = strlen((char *)http->buf);
        }
    } else {
        *http->buf = 0;
        http->len = 0;
    }
    http->state = http->state + 1;
}

/* State 1: parses the request's URL, and the proxy URLs the flags ask for.
   Both games. */
// src: MH1 0x005D9B20
void http_test_01(CpHttp *http) {
    int flags;

    switch (http->step) {
    case 0:
        http->step = 5;
        CpInetInterfaceProblemEnable(0);
        return;
    case 5:
        if (http->abort != 0) {
            CP_HTTP_END(http, 0x11, 0, 0xB);
            return;
        }
        http->uri_70 = sceHTTPParseURI(http->url, 0x60);
        if (http->uri_70 == 0) {
            CP_HTTP_END(http, 1, 0, 0xB);
            return;
        }
        /* match: the first test goes through an int copy of the byte, sign-extended again */
        flags = http->flags;
        if (flags != 0) {
            if ((signed char)flags & 1) {
                http->uri_74 = sceHTTPParseURI(http->proxy_url, 0);
                if (http->uri_74 == 0) {
                    CP_HTTP_END(http, 1, 1, 0xB);
                    return;
                }
            }
            if (http->flags & 2) {
                http->uri_78 = sceHTTPParseURI(http->secure_proxy_url, 0);
                if (http->uri_78 == 0) {
                    CP_HTTP_END(http, 1, 1, 0xB);
                    return;
                }
            }
        }
        http->state = http->state + 1;
        http->step = 0;
    }
}
