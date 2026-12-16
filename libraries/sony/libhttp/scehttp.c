// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > scehttp.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp) (scehttp.c). HTTP client library: connections, request building and
   sending, response parsing (status line, headers, Keep-Alive, Content-Length and chunked bodies), redirects, and the
   library tables and settings. */

/* the donor headers' and sources' names for these */
#define _ctype_ D_002193E8
#define g_http_char_class cattr
#define http_send_progress hashed_send
#define http_time_elapsed laptime
#include <ctype.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "http/scehttp_2.h"

/* the kernel's semaphore parameters (include/kernel.h, which ee-gcc can't take) */
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

int CreateSema(struct SemaParam *param);

int DeleteSema(int id);

extern int sceHTTPLibIDV[6];

extern int sceHTTPLibCListSema;

extern char D_0071A2E0[];

int sceHTTPLibInitIO(void);

int sceHTTPLibTerminateIO(void);

int sceHTTPLibTerminateMemory(void);

void sceHTTPLibReleaseDateTimer(void);

int sceHTTPLibAbortIO(struct sceHTTPClient *conn);

unsigned char g_http_char_class[256] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x02, 0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x01, 0x01, 0x02, 0x02, 0x01, 0x02, 0x02, 0x01,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x01, 0x01, 0x01, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x01, 0x02, 0x01, 0x02, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

long http_time_elapsed(struct sceHTTPClient *conn);

/* Returns 1 if p is a non-empty RFC 2616 token. */
// src: OPENBN src/http/scehttp.c http_is_token
int istoken(const char *p) {
    char c;

    if (p == 0) {
        return 0;
    }
    c = *p;
    if (c == 0) {
        return 0;
    }
    while (c != 0) {
        if (!(g_http_char_class[c] & 2)) {
            return 0;
        }
        p++;
        c = *p;
    }
    return 1;
}

// src: OPENBN src/http/scehttp.c sceHTTPLibSkipToken
char *sceHTTPLibSkipToken(char *p) {
    char c;

    if (p == 0) {
        return 0;
    }
    c = *p;
    while (c != 0) {
        if (!(g_http_char_class[c] & 2)) {
            return p;
        }
        p++;
        c = *p;
    }
    return p;
}

// src: OPENBN src/http/scehttp.c sceHTTPLibSkipWS
char *sceHTTPLibSkipWS(char *p) {
    char *q = p;
    int c;
    int isws;

    for (;;) {
        c = *q;
        if (c == 0) {
            break;
        }
        isws = (c == ' ' || c == '\t');
        if (!isws) {
            break;
        }
        q++;
    }
    return q;
}

/* Removes the standard headers selected by mask (the bits of
   http_save_std_headers). */
extern char D_0071A060[];

extern char D_0071A070[];

extern char D_0071A088[];

extern char D_0071A0A0[];

extern char D_0071A0C8[];

extern char D_0071A0E0[];

extern char D_0071A0F0[];

extern char D_0071A120[];

extern char D_0071A158[];

// src: OPENBN src/http/scehttp.c http_del_std_headers
void delete_auto_headers(struct sceHTTPClient *conn, unsigned int mask) {
    if (mask & 0x01) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A060 /* "HOST" */);
    }
    if (mask & 0x02) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A070 /* "Accept" */);
    }
    if (mask & 0x04) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A0A0 /* "Accept-Charset" */);
    }
    if (mask & 0x80) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A088 /* "Accept-Encoding" */);
    }
    if (mask & 0x08) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A0C8 /* "Pragma" */);
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A0E0 /* "Cache-Control" */);
    }
    if (mask & 0x10) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A0F0 /* "User-Agent" */);
    }
    if (mask & 0x20) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A120 /* "Content-Type" */);
    }
    if (mask & 0x40) {
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, D_0071A158 /* "Content-Length" */);
    }
}

/* Sends a whole string within the remaining timeout. Returns 0, or -1 with
   client_error SCE_HTTP_ERR_TIMEOUT (timeout) or SCE_HTTP_ERR_IO (short send). */
// src: OPENBN src/http/scehttp.c http_send_string
#line 476

int send_request(struct sceHTTPClient *conn, const char *buf) {
    int len = strlen(buf);
    int remaining;
    int r;

    if (conn->timeout != -1) {
        remaining = conn->timeout - http_time_elapsed(conn);
        if (remaining <= 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
            return -1;
        }
    } else {
        remaining = -1;
    }
    r = sceHTTPLibSend(conn, buf, len, remaining, 0);
    if (r < 0) {
        return r;
    }
    if (r == len) {
        return 0;
    }
    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_IO);
    return -1;
}

int http_send_progress(struct sceHTTPClient *conn, const void *buf, int len);

/* Sends len bytes within the remaining timeout, through
   http_send_progress when block_size is not -1. */
// src: OPENBN src/http/scehttp.c http_send_block
#line 555

int send_body(struct sceHTTPClient *conn, const void *buf, int len) {
    int remaining;
    int r;

    if (conn->block_size != -1) {
        r = http_send_progress(conn, buf, len);
    } else {
        if (conn->transfer_timeout != -1) {
            remaining = conn->transfer_timeout - http_time_elapsed(conn);
            if (remaining <= 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
                return -1;
            }
        } else {
            remaining = -1;
        }
        conn->sent = 0;
        r = sceHTTPLibSend(conn, buf, len, remaining, 0);
        if (r > 0) {
            conn->sent = r;
        }
    }
    if (r < 0) {
        return r;
    }
    if (r == len) {
        return 0;
    }
    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_IO);
    return -1;
}

/* Parses one line of the response: the status line when status_line is
   set ("HTTP/x.y code", or "HTTPS/..."), else a "Name: value" header that
   is appended to the header list. */
extern char D_0071A190[];

extern char D_0071A1D0[];

extern char D_0071A1E8[];

// src: OPENBN src/http/scehttp.c http_parse_resp_line
#line 647

int process_header(struct sceHTTPClient *conn, char *line, unsigned int len, int status_line) {
    char *buf;
    const char *fmt;
    char *p;
    char *q;
    int blank;
    int major;
    int minor;
    int status;
    char *value;
    struct sceHTTPHeaderList *node;

    if (status_line) {
        fmt = D_0071A1D0 /* "HTTP/%d.%d %d %s" */;
        buf = xmalloc(len);
        if (sceHTTPLibStrcasesub(line, D_0071A190 /* "HTTPS" */) == 0) {
            conn->response.https = 1;
            fmt = D_0071A1E8 /* "HTTPS/%d.%d %d %s" */;
        }
        if (buf == 0) {
            goto no_mem;
        }
        if (sscanf(line, fmt, &major, &minor, &status, buf) != 4) {
            xfree(buf);
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            return -2;
        no_mem:
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            return -2;
        }
        conn->response.version_major = major;
        conn->response.version_minor = minor;
        conn->response.status_code = status;
        conn->response.reason = buf;
        return 0;
    }

    p = strchr(line, ':');
    if (p == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    *p = 0;
    q = p;
    while (line < q) {
        blank = (*q == ' ' || *q == '\t');
        if (!blank) {
            break;
        }
        *q = 0;
        q--;
    }
    if (!istoken(line)) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    value = sceHTTPLibSkipWS(p + 1);
    node = sceHTTPAddHeaderList(conn->response.headers, line, value);
    if (node == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        return -1;
    }
    if (conn->response.headers == 0) {
        conn->response.headers = node;
    }
    return 0;
}

/* Parses a Keep-Alive header value "timeout=<n>, max=<n>" into the two
   out-parameters. Returns 0, or -1 if malformed. */
extern char D_0071A260[];

extern char D_0071A268[];

// src: OPENBN src/http/scehttp.c http_parse_keepalive
int parse_keep_alive(char *value, int *out_timeout, int *out_max) {
    char *tok;
    char *end;
    char *next;
    char save;
    int max;
    int timeout;

    if (value == 0) {
        goto bad;
    }
    if (*value == 0) {
        goto bad;
    }
    max = 0;
    timeout = 0;
    end = value + strlen(value);
    while (*value != 0) {
        value = sceHTTPLibSkipWS(value);
        tok = sceHTTPLibSkipToken(value);
        if (tok == value) {
            goto bad;
        }
        if (tok == 0) {
            goto bad;
        }
        save = *tok;
        *tok = 0;
        next = strchr(tok + 1, ',');
        if (next == 0) {
            next = end;
        }
        if (sceHTTPLibStrcasecmp(value, D_0071A260 /* "timeout" */) == 0 && timeout == 0) {
            *tok = save;
            value = sceHTTPLibSkipWS(tok);
            if (*value != '=') {
                goto bad;
            }
            value = sceHTTPLibSkipWS(value + 1);
            tok = sceHTTPLibSkipToken(value);
            if (tok == 0) {
                goto bad;
            }
            save = *tok;
            *tok = 0;
            while (isdigit(*value)) {
                timeout = timeout * 10 + *value++ - '0';
            }
            if (*value != 0) {
                goto bad;
            }
            *tok = save;
        } else if (sceHTTPLibStrcasecmp(value, D_0071A268 /* "max" */) == 0 && max == 0) {
            *tok = save;
            value = sceHTTPLibSkipWS(tok);
            if (*value != '=') {
                goto bad;
            }
            value = sceHTTPLibSkipWS(value + 1);
            tok = sceHTTPLibSkipToken(value);
            if (tok == 0) {
                goto bad;
            }
            save = *tok;
            *tok = 0;
            while (isdigit(*value)) {
                max = max * 10 + *value++ - '0';
            }
            if (*value != 0) {
                goto bad;
            }
            *tok = save;
        }
        value = next + (*next == ',');
    }
    *out_timeout = timeout;
    *out_max = max;
    return 0;
bad:
    return -1;
}

/* Sets the stack size and priority (1..127) of the three internal
   threads. */
// src: OPENBN src/http/scehttp.c sceHTTPSetDefaultThreadValue
int sceHTTPSetDefaultThreadValue(int stack_size, int prio) {
    if ((unsigned int)(prio - 1) >= 127) {
        return -1;
    }
    sceHTTPLibIDV[0] = stack_size;
    sceHTTPLibIDV[1] = prio;
    sceHTTPLibIDV[2] = stack_size;
    sceHTTPLibIDV[3] = prio;
    sceHTTPLibIDV[4] = stack_size;
    sceHTTPLibIDV[5] = prio;
    return 0;
}

// src: OPENBN src/http/scehttp.c sceHTTPAbortRequest
int sceHTTPAbortRequest(struct sceHTTPClient *conn) {
    if (conn->request_async == 0) {
        HTTP_SET_ERROR(conn, -1004);
        return -1;
    }
    conn->abort_flag = 1;
    if (conn->request_id != -1) {
        sceHTTPLibAbortIO(conn);
    }
    return 0;
}

/* The PS2 library tests the method for PUT first (open-bn's Linux build tests it the other way round). */
// src: OPENBN src/http/scehttp.c sceHTTPGetTransferedBytes
long long sceHTTPGetTransferedBytes(struct sceHTTPClient *conn) {
    if (conn->method == SCE_HTTP_METHOD_PUT) {
        return conn->sent;
    }
    return conn->response.length;
}

// src: OPENBN src/http/scehttp.c sceHTTPGetPostedBytes
long long sceHTTPGetPostedBytes(struct sceHTTPClient *conn) {
    if (conn->method == SCE_HTTP_METHOD_POST) {
        return conn->sent;
    }
    return (unsigned int)-1;
}

/* Creates the semaphore that guards the list of clients and starts the I/O threads. */
int sceHTTPInit(void) {
    struct SemaParam sema;

    sema.initCount = 1;
    sema.maxCount = 1;
    sema.option = (unsigned int)D_0071A2E0;
    sceHTTPLibCListSema = CreateSema(&sema);
    if (sceHTTPLibCListSema == -1) {
        return -1;
    }
    return sceHTTPLibInitIO() ? -1 : 0;
}

int sceHTTPTerminate(void) {
    sceHTTPLibReleaseDateTimer();
    if (DeleteSema(sceHTTPLibCListSema) < 0) {
        return -1;
    }
    if (sceHTTPLibTerminateIO()) {
        return -1;
    }
    return sceHTTPLibTerminateMemory() ? -1 : 0;
}
