// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > scehttp_headers.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c).
   Request preparation: adds the standard headers a request lacks (recording which in a mask), drops a stale
   Keep-Alive header, and reads the response's Content-Length. */

/* the donor headers' and sources' names for these */
#define http_find_header search
#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "http/scehttp_2.h"

struct sceHTTPHeaderList *http_find_header(struct sceHTTPHeaderList *list, const char *name);

/* Adds the standard headers that the request does not have yet (Host,
   Accept, Accept-Encoding, Accept-Charset, Pragma and Cache-Control,
   User-Agent, Content-Type, Content-Length; the Accept* and User-Agent ones
   only if enabled in std_headers) and sets in *mask a bit for each one added.
   Then drops a Keep-Alive "Connection" header left by the last response. */

extern char D_0071A068[];

















extern char D_0071A170[];

extern char D_0071A180[];

// src: OPENBN src/http/scehttp.c http_save_std_headers
#line 252

#ifdef VERSION_F2
char f2_D_00709980[8] = "1.2.61";

char *sceHTTPLibVersion = (char *)f2_D_00709980;
#else
char D_0071A980[8] = "1.2.61";

char *sceHTTPLibVersion = (char *)D_0071A980;
#endif

char D_0071A078[16] = "*/*;q=0.01";

char D_0071A098[8] = "";

char D_0071A0B0[24] = "iso-8859-1;q=0.01";

char D_0071A0D0[16] = "no-cache";

char D_0071A100[24] = "unknown (sceHTTPSLib-";

char D_0071A118[8] = ")";

char D_0071A130[40] = "application/x-www-form-urlencoded";

char D_0071A168[8] = "%d";

char D_0071A060[16] =
    "HOST\0\0\0\0"
    "Host";

#ifdef VERSION_F2
char D_0071A070[] = "Accept";
#else
char D_0071A070[8] = "Accept";
#endif

char D_0071A088[16] = "Accept-Encoding";

char D_0071A0A0[16] = "Accept-Charset";

char D_0071A0C8[8] = "Pragma";

char D_0071A0E0[16] = "Cache-Control";

char D_0071A0F0[16] = "User-Agent";

char D_0071A120[16] = "Content-Type";

char D_0071A158[16] = "Content-Length";

int prepare_headers(struct sceHTTPClient *conn, unsigned int *mask) {
    struct sceHTTPHeaderList *node;
    char *ua;
    char *p;
    char buf[16];

    *mask = 0;

    if (http_find_header(conn->headers, D_0071A060 /* "HOST" */) == 0) {
        node = sceHTTPAddHeaderList(conn->headers,
                                    (conn->std_headers & 0x10) ? D_0071A068 /* "Host" */ : D_0071A060 /* "HOST" */,
                                    conn->uri->host);
        if (node == 0) {
            return -1;
        }
        if (conn->headers == 0) {
            conn->headers = node;
        }
        *mask |= 0x01;
    }
    if (conn->std_headers & 0x01) {
        if (http_find_header(conn->headers, D_0071A070 /* "Accept" */) == 0) {
            node = sceHTTPAddHeaderList(conn->headers, D_0071A070 /* "Accept" */, D_0071A078);
            if (node == 0) {
                return -1;
            }
            if (conn->headers == 0) {
                conn->headers = node;
            }
            *mask |= 0x02;
        }
    }
    if (conn->std_headers & 0x08) {
        if (http_find_header(conn->headers, D_0071A088 /* "Accept-Encoding" */) == 0) {
            node = sceHTTPAddHeaderList(conn->headers, D_0071A088 /* "Accept-Encoding" */, D_0071A098 /* "" */);
            if (node == 0) {
                return -1;
            }
            if (conn->headers == 0) {
                conn->headers = node;
            }
            *mask |= 0x80;
        }
    }
    if (conn->std_headers & 0x02) {
        if (http_find_header(conn->headers, D_0071A0A0 /* "Accept-Charset" */) == 0) {
            node = sceHTTPAddHeaderList(conn->headers, D_0071A0A0 /* "Accept-Charset" */,
                                        D_0071A0B0 /* "iso-8859-1;q=0.01" */);
            if (node == 0) {
                return -1;
            }
            if (conn->headers == 0) {
                conn->headers = node;
            }
            *mask |= 0x04;
        }
    }
    if (conn->redirect_flag != 0) {
        node = sceHTTPAddHeaderList(conn->headers, D_0071A0C8 /* "Pragma" */, D_0071A0D0 /* "no-cache" */);
        if (node == 0) {
            return -1;
        }
        if (conn->headers == 0) {
            conn->headers = node;
        }
        node = sceHTTPAddHeaderList(conn->headers, D_0071A0E0 /* "Cache-Control" */, D_0071A0D0 /* "no-cache" */);
        if (node == 0) {
            return -1;
        }
        if (conn->headers == 0) {
            conn->headers = node;
        }
        *mask |= 0x08;
    }
    if (conn->std_headers & 0x04) {
        if (http_find_header(conn->headers, D_0071A0F0 /* "User-Agent" */) == 0) {
            p = conn->user_agent;
            if (p != 0) {
                p = sceHTTPLibSkipWS(p);
                if (*p != 0) {
                    p = sceHTTPLibStrsave(p);
                    if (p == 0) {
                        return -1;
                    }
                    ua = p;
                    goto got_ua;
                }
            }
            ua = sceHTTPLibVStrcat(0, D_0071A100 /* "unknown (sceHTTPSLib-" */, sceHTTPLibVersion, D_0071A118 /* ")" */,
                                   0);
        got_ua:
            if (ua == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                return -1;
            }
            node = sceHTTPAddHeaderList(conn->headers, D_0071A0F0 /* "User-Agent" */, ua);
            xfree(ua);
            if (node == 0) {
                return -1;
            }
            if (conn->headers == 0) {
                conn->headers = node;
            }
            *mask |= 0x10;
        }
    }
    if (conn->method == SCE_HTTP_METHOD_POST || conn->method == SCE_HTTP_METHOD_PUT) {
        if ((conn->post_len > 0 && conn->post_data != 0) || conn->post_len == 0) {
            if (http_find_header(conn->headers, D_0071A120 /* "Content-Type" */) == 0) {
                if (conn->post_flags & 0x01) {
                    node = sceHTTPAddHeaderList(conn->headers, D_0071A120 /* "Content-Type" */,
                                                D_0071A130 /* "application/x-www-form-urlencoded" */);
                    if (node == 0) {
                        return -1;
                    }
                    if (conn->headers == 0) {
                        conn->headers = node;
                    }
                    *mask |= 0x20;
                }
            }
            if (http_find_header(conn->headers, D_0071A158 /* "Content-Length" */) == 0) {
                memset(buf, 0, 16);
                sprintf(buf, D_0071A168 /* "%d" */, conn->post_len);
                node = sceHTTPAddHeaderList(conn->headers, D_0071A158 /* "Content-Length" */, buf);
                if (node == 0) {
                    return -1;
                }
                if (conn->headers == 0) {
                    conn->headers = node;
                }
                *mask |= 0x40;
            }
        }
    }
    if (conn->proxy_uri == 0) {
        return 0;
    }
    if (conn->http11 != 0) {
        return 0;
    }
    node = http_find_header(conn->headers, D_0071A170 /* "Connection" */);
    if (node == 0) {
        return 0;
    }
    if (sceHTTPLibStrcasecmp(node->value, D_0071A180 /* "Keep-Alive" */) != 0) {
        return 0;
    }
    if (node->prev != 0) {
        node->prev->next = node->next;
    } else {
        /* match: stored as a plain pointer, or node->next is read again after it */
        *(void **)&conn->headers = node->next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    node->prev = 0;
    node->next = 0;
    sceHTTPFreeHeaderList(node);
    return 0;
}

/* Returns the value of the Content-Length header of the response, -1 if
   missing or malformed. */
extern char D_0071A158[];

// src: OPENBN src/http/scehttp.c http_find_content_length
long long get_content_length(struct sceHTTPClient *conn) {
    struct sceHTTPHeaderList *node;
    const char *p;
    const char *end;
    long long val;

    node = conn->response.headers;
    while (node != 0) {
        if (sceHTTPLibStrcasesub(node->name, D_0071A158 /* "Content-Length" */) == 0) {
            p = sceHTTPLibSkipWS(node->value);
            val = sceHTTPLibStrtodi(p, &end);
            if (end == p || *end != 0) {
                return -1;
            }
            return val;
        }
        node = node ? node->next : 0;
    }
    return -1;
}
