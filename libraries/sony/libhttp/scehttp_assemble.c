// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttp_assemble.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c). The request line and headers of a client's request as one
   string. Through a proxy, except for HTTPS, the absolute URI is sent. */
#include "http/scehttp_2.h"

struct HttpMethod {
    int id;
    const char *name;
    int flag;
};

extern struct HttpMethod D_00714E40[15]; /* the request methods */
extern const char crlf[3];
extern char D_0071A190[]; /* "HTTPS" */
extern char D_0071A198[]; /* "?" */
extern char D_0071A1A0[]; /* " " */
extern char D_0071A1A8[]; /* "HTTPS/" */
extern char D_0071A1B0[]; /* "HTTP/" */
extern char D_0071A1B8[]; /* "1.1" */
extern char D_0071A1C0[]; /* "1.0" */
extern char D_0071A1C8[]; /* ": " */

/* Returns the request as a string the caller frees, or null with the client's error set. */
// src: OPENBN src/http/scehttp.c assemble_request
char *assemble_request(struct sceHTTPClient *conn) {
    char *p;
    char *q;
    char *path;
    char *t;
    struct sceHTTPHeaderList *h;

    /* @bug: lets method 15 through, past the table's 15 entries */
    if (conn->method < 0 || conn->method >= 16) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return 0;
    }
    p = sceHTTPLibStrsave(D_00714E40[conn->method].name);
    if (p == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        return 0;
    }
    if (sceHTTPLibStrcasecmp(conn->uri->scheme, D_0071A190) == 0 || conn->proxy_uri == 0) {
        t = sceHTTPLibStrsave(conn->uri->path);
        if (t == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            return 0;
        }
        path = t;
        if (conn->uri->query != 0) {
            t = sceHTTPLibVStrcat(t, D_0071A198, conn->uri->query, 0);
            if (t == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                return 0;
            }
            path = t;
        }
    } else {
        path = sceHTTPUnparseURI(conn->uri);
    }
    q = sceHTTPLibVStrcat(p, D_0071A1A0, path, D_0071A1A0, conn->https == 1 ? D_0071A1A8 : D_0071A1B0,
        conn->http11 == 1 ? D_0071A1B8 : D_0071A1C0, crlf, 0);
    if (q == 0) {
        goto free_all;
    }
    /* match: written as a loop (a macro's, likely), which keeps p in the first saved register */
    do {
        p = q;
    } while (0);
    for (h = conn->headers; h != 0; h = h->next) {
        q = sceHTTPLibVStrcat(p, h->name, D_0071A1C8, h->value, crlf, 0);
        if (q == 0) {
            goto free_all;
        }
        p = q;
    }
    q = sceHTTPLibStrcatsave(p, crlf);
    if (q == 0) {
        goto free_all;
    }
    p = q;
    xfree(path);
    return p;
free_all:
    xfree(p);
    xfree(path);
    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
    return 0;
}
