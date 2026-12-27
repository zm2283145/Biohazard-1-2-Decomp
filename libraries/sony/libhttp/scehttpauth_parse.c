// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > scehttpauth_parse.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c).
   Reading authentication replies: the challenges of WWW-Authenticate and Proxy-Authenticate, and the check of the
   server's Authentication-Info. */

/* the donor headers' and sources' names for these */
#define digest_ha1 digest_skey
#define http_append_auth addlist
#define http_md5_hex digest_entity
#define http_parse_digest_body parse
#define http_parse_realm parseb
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "http/httpmd5.h"
#include "http/scebase64.h"
#define HTTP_SET_ERR(c, e) do { (c)->client_error = (e); } while (0)

int digest_ha1(struct sceHTTPDigest *au, char *out);

int http_md5_hex(const void *data, unsigned int len, char *out);

int digest_response(struct sceHTTPDigest *au, char *ha1, char *ha2, char *out, int flags);

struct sceHTTPAuthList *http_append_auth(struct sceHTTPAuthList *list, const struct sceHTTPAuth *data);

int http_parse_realm(char *str, char **out);

int http_parse_digest_body(char *p, char **realm_out, char **nonce_out, char **opaque_out, void ***domain_out,
                           int *stale_out, int *algorithm_out, int *qop_out);

/* Returns a list with the Basic and Digest challenges of the
   WWW-Authenticate and Proxy-Authenticate headers of resp, or 0. */
extern char D_0071A858[];


extern char D_0071A888[];

char D_0071A870[32] =
    "Proxy-Authenticate\0\0\0\0\0\0"
    "Basic";

char D_0071A890[32] =
    "Digest\0\0"
    "Digest username=\"";

#ifndef VERSION_F2
char D_0071A940[24] = "Authentication-Info";
#endif

char D_0071A958[24] = "Proxy-Authenticate-Info";

#ifdef VERSION_F2
char D_0071A940[] = "Authentication-Info";
#endif

// src: OPENBN src/http/scehttpauth.c sceHTTPParseAuth
struct sceHTTPAuthList *sceHTTPParseAuth(struct sceHTTPResponse *resp) {
    void *list = 0;
    void *newlist;
    struct sceHTTPHeaderList *h;
    struct sceHTTPAuth auth;
    int proxy;
    char *realm;
    char *nonce;
    char *opaque;
    void **domain;
    int stale;
    int algorithm;
    int qop;

    if (resp == 0) {
        return 0;
    }
    h = resp->headers;
    if (h == 0) {
        goto done;
    }

    while (h != 0) {
        if (sceHTTPLibStrcasecmp(h->name, D_0071A858 /* "WWW-Authenticate" */) == 0 ||
            sceHTTPLibStrcasecmp(h->name, D_0071A870 /* "Proxy-Authenticate" */) == 0) {
            proxy = sceHTTPLibStrcasecmp(h->name, D_0071A870 /* "Proxy-Authenticate" */) == 0;
            if (sceHTTPLibStrcasesub(h->value, D_0071A888 /* "Basic" */) == 0) {
                memset(&auth, 0, sizeof(auth));
                auth.type = 0;
                auth.proxy = proxy;
                if (http_parse_realm(h->value + 5, &auth.realm) != 0) {
                    goto fail;
                }
                newlist = http_append_auth((struct sceHTTPAuthList *)list, &auth);
                if (newlist == 0) {
                    goto fail;
                }
                list = newlist;
            } else if (sceHTTPLibStrcasesub(h->value, D_0071A890 /* "Digest" */) == 0) {
                if (http_parse_digest_body(h->value + 6, &realm, &nonce, &opaque, &domain, &stale, &algorithm, &qop) !=
                    0) {
                    goto fail;
                }
                auth.type = 1;
                auth.realm = realm;
                auth.nonce = nonce;
                auth.opaque = opaque;
                auth.domain = domain;
                auth.stale = stale;
                auth.algorithm = algorithm;
                auth.qop = qop;
                auth.proxy = proxy;
                newlist = http_append_auth((struct sceHTTPAuthList *)list, &auth);
                if (newlist == 0) {
                    goto fail;
                }
                list = newlist;
            }
        }
        h = h->next;
    }
done:
    return list;
fail:
    if (list != 0) {
        sceHTTPFreeAuthList(list);
    }
    return 0;
}

extern char D_0071A940[];       /* "Authentication-Info" */
extern char D_0071A958[];       /* "Proxy-Authenticate-Info" */

int parsei(char *p, char **nextnonce_out, char **rspauth_out, char **cnonce_out, int *nc_out, int *qop_out);

/* The first Authentication-Info or Proxy-Authenticate-Info header of resp as a structure, or 0. */
// src: OPENBN src/http/scehttpauth.c sceHTTPParseAuthInfo
struct sceHTTPAuthInfo *sceHTTPParseAuthInfo(struct sceHTTPResponse *resp) {
    struct sceHTTPAuthInfo *info = 0;
    struct sceHTTPHeaderList *h;
    char *nextnonce;
    char *rspauth;
    char *cnonce;
    int nc;
    int qop;

    if (resp == 0) {
        return 0;
    }
    h = resp->headers;
    while (h != 0) {
        if (sceHTTPLibStrcasecmp(h->name, D_0071A940) == 0 || sceHTTPLibStrcasecmp(h->name, D_0071A958) == 0) {
            info = xcalloc(1, sizeof(struct sceHTTPAuthInfo));
            if (parsei(h->value, &nextnonce, &rspauth, &cnonce, &nc, &qop) != 0) {
                goto fail;
            }
            info->nc = nc;
            info->nextnonce = nextnonce;
            info->cnonce = cnonce;
            info->rspauth = rspauth;
            info->qop = qop;
            if (sceHTTPLibStrcasecmp(h->name, D_0071A958) == 0) {
                info->proxy = 1;
            } else {
                info->proxy = 0;
            }
            break;
        }
        h = h->next;
    }
    return info;
fail:
    if (info != 0) {
        xfree(info);
    }
    return 0;
}

/* Checks the rspauth computed by the server against au. Returns 1 if it
   matches or there is nothing to check, 0 if it does not, -1 with
   client_error SCE_HTTP_ERR_INVALID on bad arguments. */
/* @bug: a null conn goes to the failure path, which stores the error through it. */
// src: OPENBN src/http/scehttpauth.c sceHTTPVerifyAuthInfo
#line 909

/* @bug: a reply is rejected only when both the nonce count and the client nonce differ; either difference alone
   passes. */
int sceHTTPVerifyAuthInfo(struct sceHTTPClient *conn, struct sceHTTPAuthInfo *info, struct sceHTTPDigest *au,
                          int flags) {
    char ha1[32];
    char ha2[32];
    char resp[33];

    if (conn == 0 || info == 0 || au == 0) {
        goto fail;
    }
    if ((info->qop & 3) == 0) {
        return 0;
    }
    if (info->nc != au->nc && strcmp(info->cnonce, au->cnonce) != 0) {
        return 0;
    }
    if ((flags & 1) == 0) {
        return 1;
    }
    if (info->qop == 2 && (conn->out_fd != -1 || au->entity == 0)) {
        return 1;
    }
    digest_ha1(au, ha1);
    if (info->qop == 2) {
        http_md5_hex(au->entity, au->entity_len, ha2);
    }
    if (digest_response(au, ha1, ha2, resp, 1) != 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        goto fail;
    }
    resp[32] = 0;
    return strcmp(info->rspauth, resp) == 0;
fail:
    HTTP_SET_ERR(conn, SCE_HTTP_ERR_INVALID);
    return -1;
}
