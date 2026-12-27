// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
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

extern unsigned char D_0071A778[];
extern unsigned char D_0071A788[];
extern unsigned char D_0071A798[];

char D_0071A768[8] = "CONNECT";

char D_0071A770[16] =
    "TRACE\0\0\0"
    "DELETE";

char D_0071A780[16] =
    "PUT\0\0\0\0\0"
    "POST";

char D_0071A790[16] =
    "HEAD\0\0\0\0"
    "GET";

char D_0071A7A0[32] =
    "OPTIONS\0"
    "auth-int\0\0\0\0\0\0\0\0"
    "auth";

const char *D_00715178[8] = {
    (const char *)D_0071A7A0, (const char *)D_0071A798, (const char *)D_0071A790, (const char *)D_0071A788,
    (const char *)D_0071A780, (const char *)D_0071A778, (const char *)D_0071A770, (const char *)D_0071A768,
};

char D_0071A7D0[16] =
    "nonce\0\0\0"
    "opaque";

char D_0071A7E0[16] =
    "stale\0\0\0"
    "true";

char D_0071A7F0[32] =
    "false\0\0\0"
    "algorithm\0\0\0\0\0\0\0"
    "MD5";

char D_0071A820[16] =
    "qop\0\0\0\0\0"
    "domain";

char D_0071A830[16] = "nextnonce";

char D_0071A840[16] =
    "cnonce\0\0"
    "rspauth";

char D_0071A850[32] = {
    110, 99, 0, 0, 0, 0, 0, 0, 87, 87, 87, 45, 65, 117, 116, 104, 101, 110, 116, 105, 99, 97, 116, 101, 0, 0, 0, 0, 0,
    0, 0, 0,
};

char D_0071A7C0[16] =
    "%08x\0\0\0\0"
    "realm";

char D_0071A810[16] = "MD5-sess";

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

extern char D_0071A7D0[];

extern char D_0071A7D8[];

extern char D_0071A7E0[];

extern char D_0071A7E8[];

extern char D_0071A7F0[];

extern char D_0071A7F8[];

extern char D_0071A808[];

extern char D_0071A810[];

extern char D_0071A820[];

extern char D_0071A828[];

/* The last c in s..e, or 0. */
// src: OPENBN src/http/scehttpauth.c http_rfind
static __inline__ char *http_rfind(char *s, char *e, int c) {
    for (; e >= s; e--) {
        if (*e == c) {
            return e;
        }
    }
    return 0;
}

/* Parses the parameters of a Digest challenge (realm, nonce, opaque, stale, algorithm, qop, domain); only the first
   occurrence of each counts, unknown ones are skipped. Returns 0, or -1 freeing what was copied. */
// src: OPENBN src/http/scehttpauth.c http_parse_digest_body (with the PS2 library's order of the first zeroings)
int parse(char *p, char **realm_out, char **nonce_out, char **opaque_out, void ***domain_out, int *stale_out,
          int *algorithm_out, int *qop_out) {
    char *q, *semi, *t;
    char c;
    int qop;
    char *end;
    char *realm, *nonce, *opaque;
    void **domain;
    int stale, algorithm;
    char *v;

    if (p == 0 || *p == 0) {
        return -1;
    }
    opaque = 0;
    nonce = 0;
    qop = 0;
    realm = 0;
    domain = 0;
    algorithm = 0;
    stale = 0;
    end = p + strlen(p);
    while (*p != 0) {
        p = sceHTTPLibSkipWS(p);
        q = sceHTTPLibSkipToken(p);
        if (q == p || q == 0) {
            goto fail;
        }
        c = *q;
        *q = 0;
        t = strchr(q + 1, ',');
        semi = t ? t : end;
        if (sceHTTPLibStrcasecmp(p, D_0071A7C8 /* "realm" */) == 0 && realm == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((realm = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A7D0 /* "nonce" */) == 0 && nonce == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((nonce = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A7D8 /* "opaque" */) == 0 && opaque == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((opaque = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A7E0 /* "stale" */) == 0 && stale == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            q = sceHTTPLibSkipToken(p);
            if (q == p || q == 0) {
                goto fail;
            }
            c = *q;
            *q = 0;
            if (sceHTTPLibStrcasecmp(p, D_0071A7E8 /* "true" */) == 0) {
                stale = 1;
            } else if (sceHTTPLibStrcasecmp(p, D_0071A7F0 /* "false" */) == 0) {
                stale = 2;
            } else {
                stale = 0;
            }
            *q = c;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A7F8 /* "algorithm" */) == 0 && algorithm == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            q = sceHTTPLibSkipToken(p);
            if (q == p || q == 0) {
                goto fail;
            }
            c = *q;
            *q = 0;
            if (sceHTTPLibStrcasecmp(p, D_0071A808 /* "MD5" */) == 0) {
                algorithm = 1;
            } else if (sceHTTPLibStrcasecmp(p, D_0071A810 /* "MD5-sess" */) == 0) {
                algorithm = 2;
            } else {
                algorithm = 0;
            }
            *q = c;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A820 /* "qop" */) == 0 && qop == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            do {
                q = sceHTTPLibSkipToken(p);
                if (q == p || q == 0) {
                    goto fail;
                }
                c = *q;
                *q = 0;
                if (sceHTTPLibStrcasecmp(p, D_0071A7B8 /* "auth" */) == 0) {
                    qop |= 1;
                } else if (sceHTTPLibStrcasecmp(p, D_0071A7A8 /* "auth-int" */) == 0) {
                    qop |= 2;
                }
                *q = c;
                q = sceHTTPLibSkipWS(q);
                p = sceHTTPLibSkipWS(q + 1);
            } while (*q == ',');
            if (*q != '"') {
                goto fail;
            }
            t = strchr(q + 1, ',');
            semi = t ? t : end;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A828 /* "domain" */) == 0 && domain == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            do {
                void **nd;
                char *e;

                e = sceHTTPLibSkipToken(p);
                while (*e == '/' || *e == '@') {
                    e = sceHTTPLibSkipToken(e + 1);
                }
                if (e == p) {
                    v = 0;
                } else {
                    if (e == 0) {
                        goto fail;
                    }
                    if ((v = sceHTTPLibStrnsave(p, e - p)) == 0) {
                        goto fail;
                    }
                }
                nd = addvec(domain, v);
                if (nd == 0) {
                    goto fail;
                }
                domain = nd;
                p = sceHTTPLibSkipWS(e);
            } while (*p != '"');
        }
next:
        p = semi + (*semi == ',');
    }
    *realm_out = realm;
    *nonce_out = nonce;
    *opaque_out = opaque;
    *domain_out = domain;
    *stale_out = stale;
    *algorithm_out = algorithm;
    *qop_out = qop;
    return 0;

fail:
    if (realm != 0) {
        xfree(realm);
    }
    if (nonce != 0) {
        xfree(nonce);
    }
    if (opaque != 0) {
        xfree(opaque);
    }
    if (domain != 0) {
        http_free_auth_data(domain);
    }
    return -1;
}

extern char D_0071A830[];
extern char D_0071A840[];
extern char D_0071A848[];
extern char D_0071A850[];

/* The value of a lowercase hex digit, -1 if c is not one. */
static __inline__ int http_hexval(unsigned char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}


/* Parses the parameters of an Authentication-Info header (nextnonce, cnonce, rspauth, qop, nc). Returns 0, or -1
   freeing what was copied. */
// src: OPENBN src/http/scehttpauth.c http_parse_authinfo_value
int parsei(char *p, char **nextnonce_out, char **rspauth_out, char **cnonce_out, int *nc_out, int *qop_out) {
    char *q, *semi, *t;
    char *hex;
    char c;
    char *end;
    char *rspauth, *cnonce, *nextnonce;
    int qop;
    int nc;
    int i, d;

    if (p == 0 || *p == 0) {
        return -1;
    }
    rspauth = 0;
    cnonce = 0;
    nextnonce = 0;
    qop = 0;
    nc = 0;
    end = p + strlen(p);
    while (*p != 0) {
        p = sceHTTPLibSkipWS(p);
        q = sceHTTPLibSkipToken(p);
        if (q == p || q == 0) {
            goto fail;
        }
        c = *q;
        *q = 0;
        t = strchr(q + 1, ',');
        semi = t ? t : end;
        if (sceHTTPLibStrcasecmp(p, D_0071A830 /* "nextnonce" */) == 0 && nextnonce == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((nextnonce = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A840 /* "cnonce" */) == 0 && cnonce == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((cnonce = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A848 /* "rspauth" */) == 0 && rspauth == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            if (*p != '"') {
                goto fail;
            }
            p++;
            q = http_rfind(p, semi, '"');
            if (q == 0) {
                goto fail;
            }
            if ((rspauth = sceHTTPLibStrnsave(p, q - p)) != 0) {
                goto next;
            }
            goto fail;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A820 /* "qop" */) == 0 && qop == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            p = sceHTTPLibSkipWS(p + 1);
            q = sceHTTPLibSkipToken(p);
            if (q == p || q == 0) {
                goto fail;
            }
            c = *q;
            *q = 0;
            if (sceHTTPLibStrcasecmp(p, D_0071A7B8 /* "auth" */) == 0) {
                qop = 1;
            } else if (sceHTTPLibStrcasecmp(p, D_0071A7A8 /* "auth-int" */) == 0) {
                qop = 2;
            } else {
                qop = 0;
            }
            *q = c;
        } else if (sceHTTPLibStrcasecmp(p, D_0071A850 /* "nc" */) == 0) {
            *q = c;
            p = sceHTTPLibSkipWS(q);
            if (*p != '=') {
                goto fail;
            }
            /* match: the count's eight digits have their own pointer. Read through p itself, p and q come out in
               each other's registers: the compiler serves the busier of the two first, and these uses tip it. */
            hex = sceHTTPLibSkipWS(p + 1);
            q = sceHTTPLibSkipToken(hex);
            if (q == 0 || q - hex != 8) {
                goto fail;
            }
            c = *q;
            *q = 0;
            for (i = 0, nc = 0; i < 8; i++) {
                d = http_hexval(hex[i]);
                if (d < 0) {
                    goto fail;
                }
                nc = nc * 16 + d;
            }
            *q = c;
        }
next:
        p = semi + (*semi == ',');
    }
    *nextnonce_out = nextnonce;
    *cnonce_out = cnonce;
    *rspauth_out = rspauth;
    *nc_out = nc;
    *qop_out = qop;
    return 0;

fail:
    if (nextnonce != 0) {
        xfree(nextnonce);
    }
    if (cnonce != 0) {
        xfree(cnonce);
    }
    if (rspauth != 0) {
        xfree(rspauth);
    }
    return -1;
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
