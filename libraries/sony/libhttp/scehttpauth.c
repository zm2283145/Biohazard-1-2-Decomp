// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttpauth.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c).
   HTTP authentication helpers: the Digest key and response hashes (RFC 2617), the challenge and vector lists, realm
   parsing and freeing. */

/* the donor headers' and sources' names for these */
#define MD5Init md5Init
#define digestMethod D_00715178
#define http_free_auth_data freevec
#define http_parse_realm parseb
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "http/httpmd5.h"
#include "http/scebase64.h"

/* Writes 16 bytes as 32 lowercase hex digits, without a NUL. */
// src: OPENBN src/http/scehttpauth.c http_hex32
void cvthex(const unsigned char *in, char *out) {
    unsigned int i;

    for (i = 0; i < 16; i++) {
        unsigned int v;

        v = in[i] >> 4;
        out[i * 2] = v < 10 ? v + '0' : v + ('a' - 10);
        v = in[i] & 0xf;
        out[i * 2 + 1] = v < 10 ? v + '0' : v + ('a' - 10);
    }
}

extern const char *digestMethod[8];

/* clang-format on */

/* Computes HA1 = MD5(username ":" realm ":" password) in hex; for MD5-sess
   (algorithm 2) MD5(HA1 ":" nonce ":" cnonce), hashing the binary HA1. */
extern char D_0071A730[];

// src: OPENBN src/http/scehttpauth.c digest_ha1
int digest_skey(struct sceHTTPDigest *au, char *out) {
    MD5_CTX ctx;
    unsigned char digest[16];

    if (au == 0) {
        goto bad;
    }
    if (out == 0) {
        goto bad;
    }
    if (au->username == 0) {
        goto bad;
    }
    if (au->password == 0) {
        goto bad;
    }
    if (au->realm == 0) {
        goto bad;
    }
    MD5Init(&ctx);
    MD5Update(&ctx, au->username, strlen(au->username));
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    MD5Update(&ctx, au->realm, strlen(au->realm));
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    MD5Update(&ctx, au->password, strlen(au->password));
    MD5Final(digest, &ctx);
    if (au->algorithm == 2) {
        if (au->nonce == 0) {
            goto bad;
        }
        if (au->cnonce == 0) {
        bad:
            return -1;
        }
        MD5Init(&ctx);
        MD5Update(&ctx, digest, 16);
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, au->nonce, strlen(au->nonce));
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, au->cnonce, strlen(au->cnonce));
        MD5Final(digest, &ctx);
    }
    cvthex(digest, out);
    return 0;
}

/* Writes the MD5 of data in hex. */
// src: OPENBN src/http/scehttpauth.c http_md5_hex
int digest_entity(const void *data, unsigned int len, char *out) {
    MD5_CTX ctx;
    unsigned char digest[16];

    if (data == 0 || out == 0) {
        return -1;
    }
    MD5Init(&ctx);
    MD5Update(&ctx, data, len);
    MD5Final(digest, &ctx);
    cvthex(digest, out);
    return 0;
}

/* Computes the RFC 2617 response: HA2 = MD5(method ":" uri [":" ha2]),
   without the method when flags is set and with ha2 only for auth-int, then
   MD5(HA1 ":" nonce ":" [nc ":" cnonce ":" qop ":"] HA2) in hex. */
extern char D_0071A730[];

extern char D_0071A7A8[];

extern char D_0071A7B8[];

extern char D_0071A7C0[];

// src: OPENBN src/http/scehttpauth.c digest_response
int digest_response(struct sceHTTPDigest *au, char *ha1, char *ha2, char *out, int flags) {
    MD5_CTX ctx;
    unsigned char digest[16];
    unsigned char resp[16];
    char hexa2[32];
    char ncbuf[9];
    const char *qop;

    if (au == 0) {
        goto bad;
    }
    if (ha1 == 0) {
        goto bad;
    }
    if (out == 0) {
        goto bad;
    }
    if (au->uri == 0) {
        goto bad;
    }
    if (au->nonce == 0) {
        goto bad;
    }
    if (au->method >= 8) {
        goto bad;
    }
    MD5Init(&ctx);
    if (flags == 0) {
        MD5Update(&ctx, digestMethod[au->method], strlen(digestMethod[au->method]));
    }
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    MD5Update(&ctx, au->uri, strlen(au->uri));
    if (au->qop == 2) {
        if (ha2 == 0) {
            return -1;
        }
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, ha2, 32);
    }
    MD5Final(digest, &ctx);
    cvthex(digest, hexa2);
    MD5Init(&ctx);
    MD5Update(&ctx, ha1, 32);
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    MD5Update(&ctx, au->nonce, strlen(au->nonce));
    MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    if (au->qop != 0) {
        if (au->cnonce == 0) {
        bad:
            return -1;
        }
        qop = au->qop == 2 ? D_0071A7A8 /* "auth-int" */ : D_0071A7B8 /* "auth" */;
        sprintf(ncbuf, D_0071A7C0 /* "%08x" */, au->nc);
        MD5Update(&ctx, ncbuf, 8);
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, au->cnonce, strlen(au->cnonce));
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
        MD5Update(&ctx, qop, strlen(qop));
        MD5Update(&ctx, D_0071A730 /* ":" */, 1);
    }
    MD5Update(&ctx, hexa2, 32);
    MD5Final(resp, &ctx);
    cvthex(resp, out);
    return 0;
}

/* Copies auth into a new node appended to list. Returns the node, or 0. */
// src: OPENBN src/http/scehttpauth.c http_append_auth
struct sceHTTPAuthList *addlist(struct sceHTTPAuthList *list, const struct sceHTTPAuth *data) {
    struct sceHTTPAuthList *n;

    n = (struct sceHTTPAuthList *)xcalloc(1, 72);
    if (n == 0) {
        return 0;
    }
    n->auth = *data;
    while (list != 0 && list->next != 0) {
        list = list->next;
    }
    n->prev = list;
    if (list != 0) {
        list->next = n;
    }
    return n;
}

/* Appends item to a NULL-terminated array, growing it to the next power of
   two. Returns the array, or 0. */
// src: OPENBN src/http/scehttpauth.c http_ptr_array_add
void **addvec(void **list, void *item) {
    void **p;
    void **nl;
    int n;
    int need;
    int cap;

    if (list == 0) {
        list = (void **)xmalloc(8);
        if (list == 0) {
            return 0;
        }
        list[0] = item;
        list[1] = 0;
    } else {
        n = 0;
        if (*list != 0) {
            p = list;
            do {
                p++;
                n++;
            } while (*p != 0);
        }
        need = n + 1;
        cap = 2;
        while (need >= cap) {
            cap <<= 1;
        }
        nl = (void **)xrealloc(list, cap * 4);
        if (nl == 0) {
            return 0;
        }
        list = nl;
        list[n] = item;
        list[n + 1] = 0;
    }
    return list;
}

void http_free_auth_data(void *data);

/* Parses realm="..." at str into a new string in *out. Returns 0, or -1. */
extern char D_0071A7C8[];

// src: OPENBN src/http/scehttpauth.c http_parse_realm
int http_parse_realm(char *str, char **out) {
    char *end;
    char *tok;
    char *p;
    char *q;
    char c;
    int quote;
    char *val;

    if (str == 0) {
        goto bad;
    }
    if (*str == 0) {
        goto bad;
    }
    goto body;
bad:
    return -1;
body:
    end = str + strlen(str);
    str = sceHTTPLibSkipWS(str);
    tok = sceHTTPLibSkipToken(str);
    if (tok == str) {
        return -1;
    }
    if (tok == 0) {
        return -1;
    }

    c = *tok;
    *tok = 0;
    if (sceHTTPLibStrcasecmp(str, D_0071A7C8 /* "realm" */) != 0) {
        return -1;
    }
    *tok = c;

    p = sceHTTPLibSkipWS(tok);
    if (*p != '=') {
        return -1;
    }
    p = sceHTTPLibSkipWS(p + 1);
    if (*p++ != '"') {
        return -1;
    }

    quote = '"';
    q = end;
    if (q >= p) {
        do {
            if (*q == quote) {
                tok = q;
                goto found;
            }
            q--;
        } while (q >= p);
    }
    tok = 0;
found:
    if (tok == 0) {
        goto bad;
    }

    val = sceHTTPLibStrnsave(p, tok - p);
    if (val == 0) {
        goto bad;
    }
    *out = val;
    return 0;
}

// src: OPENBN src/http/scehttpauth.c sceHTTPFreeAuthList
int sceHTTPFreeAuthList(struct sceHTTPAuthList *node) {
    struct sceHTTPAuthList *next;

    while (node != 0) {
        next = node->next;
        if (node->auth.realm) {
            xfree(node->auth.realm);
        }
        if (node->auth.nonce) {
            xfree(node->auth.nonce);
        }
        if (node->auth.opaque) {
            xfree(node->auth.opaque);
        }
        if (node->auth.domain) {
            http_free_auth_data(node->auth.domain);
        }
        xfree(node);
        node = next;
    }
    return 0;
}

/* Frees an auth info; returns -1 if p is NULL. */
// src: OPENBN src/http/scehttpauth.c sceHTTPFreeAuthInfo
int sceHTTPFreeAuthInfo(struct sceHTTPAuthInfo *p) {
    if (p == 0) {
        return -1;
    }
    if (p->nextnonce) {
        xfree(p->nextnonce);
    }
    if (p->cnonce) {
        xfree(p->cnonce);
    }
    if (p->rspauth) {
        xfree(p->rspauth);
    }
    xfree(p);
    return 0;
}
