// cc: ee-gcc2.9-991111a -O2 -G0 -DNO_ERR -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > scehttpauth_setdigest.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttpauth.c).
   sceHTTPSetDigestAuth: builds the Digest Authorization or Proxy-Authorization header and adds it to the request. */

/* the donor headers' and sources' names for these */
#define digestAlg D_00715198
#define digestQop D_007151A0
#define digest_ha1 digest_skey
#define http_md5_hex digest_entity
#include <stdio.h>
#include <string.h>
#include "nethttp/http/scehttp.h"
#include "http/httpmd5.h"
#include "http/scebase64.h"
#define HTTP_SET_ERR(c, e) do { HTTP_SET_ERROR(c, e); } while (0)

int digest_ha1(struct sceHTTPDigest *au, char *out);

int http_md5_hex(const void *data, unsigned int len, char *out);

int digest_response(struct sceHTTPDigest *au, char *ha1, char *ha2, char *out, int flags);

extern const char *digestAlg[2];

extern const char *digestQop[2];

/* Appends an "Authorization: Digest ..." header (or Proxy-Authorization)
   built from au to the request headers. Returns 0, or -1 with client_error
   set. */
extern char D_0071A740[];

extern char D_0071A758[];

extern char D_0071A7C0[];

extern char D_0071A898[];


extern char D_0071A8B8[];

extern char D_0071A8C8[];

extern char D_0071A8D8[];

extern char D_0071A8E0[];


extern char D_0071A8F8[];

extern char D_0071A900[];





// src: OPENBN src/http/scehttpauth.c sceHTTPSetDigestAuth
#line 765

extern unsigned char D_0071A7A8[];
extern unsigned char D_0071A7B8[];
extern unsigned char D_0071A808[];
extern unsigned char D_0071A810[];

const char *D_00715198[2] = {
    (const char *)D_0071A808, (const char *)D_0071A810,
};

const char *D_007151A0[2] = {
    (const char *)D_0071A7B8, (const char *)D_0071A7A8,
};

char D_0071A8B0[48] =
    "\",\0\0\0\0\0\0"
    " realm=\"\0\0\0\0\0\0\0\0"
    " nonce=\"\0\0\0\0\0\0\0\0"
    " uri=\"";

#ifndef VERSION_F2
char D_0071A8E0[16] = " algorithm=";
#endif

char D_0071A8F0[16] = {
    44, 0, 0, 0, 0, 0, 0, 0, 32, 113, 111, 112, 61, 0, 0, 0,
};

#ifndef VERSION_F2
char D_0071A900[8] = " nc=";
#endif

char D_0071A908[16] = " cnonce=\"";

char D_0071A918[16] = " opaque=\"";

char D_0071A928[16] = " response=\"";

char D_0071A938[] = "\"";

#ifdef VERSION_F2
char D_0071A8E0[] = " algorithm=";

char D_0071A900[] = " nc=";
#endif

int sceHTTPSetDigestAuth(struct sceHTTPClient *conn, struct sceHTTPDigest *au, int proxy) {
    char *str;
    char *tmp;
    struct sceHTTPHeaderList *hdr;
    char ha1[32];
    char ha2[32];
    char resp[33];
    char ncbuf[9];

    if (au->username == 0 || au->realm == 0 || au->password == 0 || au->nonce == 0 || au->uri == 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    if (au->qop >= 3 || au->algorithm >= 3) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }

    str = sceHTTPLibVStrcat(0, D_0071A898 /* "Digest username=\"" */, au->username, D_0071A8B0 /* "\"," */,
                            D_0071A8B8 /* " realm=\"" */, au->realm, D_0071A8B0 /* "\"," */,
                            D_0071A8C8 /* " nonce=\"" */, au->nonce, D_0071A8B0 /* "\"," */, D_0071A8D8 /* " uri=\"" */,
                            au->uri, D_0071A8B0 /* "\"," */, 0L);
    if (str == 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
        return -1;
    }

    if (au->algorithm != 0) {
        tmp = sceHTTPLibVStrcat(str, D_0071A8E0 /* " algorithm=" */, digestAlg[au->algorithm - 1], D_0071A8F0 /* "," */,
                                0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }
    if (au->qop != 0) {
        tmp = sceHTTPLibVStrcat(str, D_0071A8F8 /* " qop=" */, digestQop[au->qop - 1], D_0071A8F0 /* "," */, 0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }
    if (au->nc > 0) {
        sprintf(ncbuf, D_0071A7C0 /* "%08x" */, au->nc);
        ncbuf[8] = 0;
        tmp = sceHTTPLibVStrcat(str, D_0071A900 /* " nc=" */, ncbuf, D_0071A8F0 /* "," */, 0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }
    if (au->cnonce != 0) {
        tmp = sceHTTPLibVStrcat(str, D_0071A908 /* " cnonce=\"" */, au->cnonce, D_0071A8B0 /* "\"," */, 0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }
    if (au->opaque != 0) {
        tmp = sceHTTPLibVStrcat(str, D_0071A918 /* " opaque=\"" */, au->opaque, D_0071A8B0 /* "\"," */, 0);
        if (tmp == 0) {
            HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
            goto freeret;
        }
        str = tmp;
    }

    digest_ha1(au, ha1);
    if (au->qop == 2) {
        http_md5_hex(au->entity, au->entity_len, ha2);
    }
    if (digest_response(au, ha1, ha2, resp, 0) != 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_INVALID);
        goto freeret;
    }
    resp[32] = 0;
    tmp = sceHTTPLibVStrcat(str, D_0071A928 /* " response=\"" */, resp, D_0071A938 /* "\"" */, 0);
    if (tmp == 0) {
        HTTP_SET_ERR(conn, SCE_HTTP_ERR_NOMEM);
        goto freeret;
    }
    str = tmp;
    if (proxy != 0) {
        hdr = sceHTTPAddHeaderList(0, D_0071A740 /* "Proxy-Authorization" */, str);
    } else {
        hdr = sceHTTPAddHeaderList(0, D_0071A758 /* "Authorization" */, str);
    }
    xfree(tmp);
    if (hdr == 0) {
        return -1;
    }
    conn->headers = sceHTTPLibCatHeaderList(conn->headers, hdr);
    return 0;
freeret:
    if (str != 0) {
        xfree(str);
    }
    return -1;
}
