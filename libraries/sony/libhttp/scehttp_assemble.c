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
const char D_0071A190[] = "HTTPS";
const char D_0071A198[] = "?";
const char D_0071A1A0[] = " ";
const char D_0071A1A8[] = "HTTPS/";
const char D_0071A1B0[] = "HTTP/";
const char D_0071A1B8[] = "1.1";
const char D_0071A1C0[] = "1.0";
const char D_0071A1C8[] = ": ";

#ifdef VERSION_F2
extern unsigned char D_00719FD8[];

extern unsigned char D_00719FE8[];

extern unsigned char D_00719FF8[];

extern unsigned char D_0071A008[];

extern unsigned char D_0071A018[];

extern unsigned char D_0071A028[];

extern unsigned char D_0071A038[];

extern unsigned char D_0071A048[];
#else
extern char D_00719FD8[];

extern char D_00719FE8[];

extern char D_00719FF8[];

extern char D_0071A008[];

extern char D_0071A018[];

extern char D_0071A028[];

extern char D_0071A048[];
#endif

unsigned int D_00719FD0[4] __attribute__((section(".data.D_00719FD0"))) = {
    0x4F4C4E55U, 0x00004B43U, 0x4B434F4CU, 0x00000000U,
};

char D_00719FE0[16] __attribute__((section(".data.D_00719FE0"))) =
    "MOVE\0\0\0\0"
    "COPY";

char D_00719FF0[48] __attribute__((section(".data.D_00719FF0"))) =
    "MKCOL\0\0\0"
    "PROPPATCH\0\0\0\0\0\0\0"
    "PROPFIND\0\0\0\0\0\0\0\0"
    "CONNECT";

char D_0071A020[16] __attribute__((section(".data.D_0071A020"))) =
    "TRACE\0\0\0"
    "DELETE";

#ifdef VERSION_F2
char D_0071A030[16] __attribute__((section(".data.D_0071A030"))) =
    "PUT\0\0\0\0\0"
    "POST";
#else
char D_0071A030[] __attribute__((section(".data.D_0071A030"))) = "PUT";

char D_0071A038[8] __attribute__((section(".data.D_0071A038"))) = "POST";
#endif

char D_0071A040[16] __attribute__((section(".data.D_0071A040"))) =
    "HEAD\0\0\0\0"
    "GET";

char D_0071A050[16] __attribute__((section(".data.D_0071A050"))) =
    "OPTIONS\0"
    "\015\n";

struct HttpMethod D_00714E40[15] __attribute__((section(".data.D_00714E40"))) = {
    { 0, (const char *)D_0071A050, 2 },
    { 1, (const char *)D_0071A048, 3 },
    { 2, (const char *)D_0071A040, 3 },
    { 3, (const char *)D_0071A038, 0 },
    { 4, (const char *)D_0071A030, 2 },
    { 5, (const char *)D_0071A028, 2 },
    { 6, (const char *)D_0071A020, 2 },
    { 7, (const char *)D_0071A018, 0 },
    { 8, (const char *)D_0071A008, 0 },
    { 9, (const char *)D_00719FF8, 0 },
    { 10, (const char *)D_00719FF0, 0 },
    { 11, (const char *)D_00719FE8, 0 },
    { 12, (const char *)D_00719FE0, 0 },
    { 13, (const char *)D_00719FD8, 0 },
    { 14, (const char *)D_00719FD0, 0 },
};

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
