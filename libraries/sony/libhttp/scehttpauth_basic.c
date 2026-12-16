// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttpauth_basic.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c).
   sceHTTPSetBasicAuth: adds a Basic Authorization or Proxy-Authorization header. */

#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "http/httpmd5.h"
#include "http/scebase64.h"
#define HTTP_SET_ERR(c, e) do { (c)->client_error = (e); } while (0)

const char D_0071A730[] = ":";

const char D_0071A738[] = "Basic ";

const char D_0071A740[] = "Proxy-Authorization";

const char D_0071A758[] = "Authorization";

/* Appends an "Authorization: Basic <base64(user:pass)>" header (or
   Proxy-Authorization) to the request headers. Returns 0, or -1 with
   client_error SCE_HTTP_ERR_INVALID (':' in user) or SCE_HTTP_ERR_NOMEM (no memory). */
// src: OPENBN src/http/scehttpauth.c sceHTTPSetBasicAuth
#line 20

int sceHTTPSetBasicAuth(struct sceHTTPClient *conn, char *user, char *pass, int proxy) {
    char *plain;
    char *buf;
    int len;
    struct sceHTTPHeaderList *hdr;

    if (strchr(user, ':') != 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }

    plain = sceHTTPLibVStrcat(0, user, D_0071A730 /* ":" */, pass, 0);
    if (plain == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        return -1;
    }

    len = strlen(plain);
    buf = xmalloc(((len + 2) / 3) * 4 + 7);
    if (buf == 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
        xfree(plain);
        return -1;
    }

    memcpy(buf, D_0071A738 /* "Basic " */, 6);
    buf[sceBASE64Encoder(plain, buf + 6, len) + 6] = 0;
    xfree(plain);

    if (proxy != 0) {
        hdr = sceHTTPAddHeaderList(0, D_0071A740 /* "Proxy-Authorization" */, buf);
    } else {
        hdr = sceHTTPAddHeaderList(0, D_0071A758 /* "Authorization" */, buf);
    }
    xfree(buf);
    if (hdr == 0) {
        return -1;
    }
    conn->headers = sceHTTPLibCatHeaderList(conn->headers, hdr);
    return 0;
}
