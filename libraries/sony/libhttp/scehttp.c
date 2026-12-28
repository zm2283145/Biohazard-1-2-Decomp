// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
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
#include "nethttp/libhttp_gp.h"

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

int sceHTTPLibCListSema = 0;

char D_0071A1D0[48] =
    "HTTP/%d.%d %d %s\0\0\0\0\0\0\0\0"
    "HTTPS/%d.%d %d %s";

char D_0071A260[16] =
    "timeout\0"
    "max";

char D_0071A270[48] =
    "close\0\0\0"
    "keep-alive\0\0\0\0\0\0"
    "Transfer-Encoding";

char D_0071A2A0[16] = "chunked";

char D_0071A2E0[24] = "libhttp list semaphore";

int sceHTTPLibIDV[6] = {
    4096, 63, 8192, 63, 4096, 63,
};

char D_0071A170[16] = "Connection";

char D_0071A180[16] = "Keep-Alive";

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

extern const char crlf[3];
int io_interrupted(struct sceHTTPClient *conn);
int getline(char **pbuf, int len, const char *data, int datalen, int *consumed, int cont);

/* Reads the status line and the header lines of the response, receiving more data as needed within the timeout; a
   line starting with a space or tab continues the previous header. Stops at the empty line. Returns the size of the
   last receive, or -1 with the error set. */
// src: OPENBN src/http/scehttp.c http_read_header_lines
int read_headers(struct sceHTTPClient *conn, char *buf, int bufsize, int avail, char **pdata, char **pline,
                 int *plinelen, int status_line) {
    char *line;
    char *data;
    char *nv;
    struct sceHTTPHeaderList *node;
    struct sceHTTPHeaderList *p;
    int consumed;
    int cont;
    int rc;
    char cr;
    int len;
    int n;
    int r;
    int tmo;
    int blank;

    len = 0;
    n = avail;
    cont = 0;
    rc = 0;
    line = 0;
    cr = crlf[0];

    for (;;) {
        if (avail == 0) {
            data = buf;
            if (conn->timeout != -1) {
                tmo = conn->timeout - http_time_elapsed(conn);
                if (tmo <= 0) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
                    goto free_line;
                }
            } else {
                tmo = -1;
            }
            n = sceHTTPLibRecv(conn, buf, bufsize, tmo, 1);
            if (n <= 0) {
                break;
            }
            avail = n;
        } else {
            data = *pdata;
        }
        while ((r = getline(&line, len, data, avail, &consumed, cont)) == 1) {
            len += consumed;
            if (status_line != 0) {
                goto parse;
            }
            blank = (line[0] == ' ' || line[0] == '\t');
            if (!blank) {
                goto parse;
            }
            p = conn->response.headers;
            if (p == 0) {
                node = 0;
            } else {
                while (p->next != 0) {
                    p = p->next;
                }
                node = p;
            }
            if (node != 0) {
                nv = sceHTTPLibStrcatsave(node->value, line);
                if (nv == 0) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                    goto free_line;
                }
                node->value = nv;
            }
            goto after;
        parse:
            rc = process_header(conn, line, len, status_line);
        after:
            if (rc < 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
                goto free_line;
            }
            status_line = 0;
            xfree(line);
            line = 0;
            len = 0;
            data += consumed;
            avail -= consumed;
        }
        if (r == 2) {
            xfree(line);
            line = 0;
            data += consumed;
            break;
        }
        if (r != 3) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            goto free_line;
        }
        avail = 0;
        cont = (buf[n - 1] == cr);
        len += consumed;
    }
    if (conn->response.status_code == 0) {
        if (io_interrupted(conn) == 0 && conn->client_error == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        }
        goto free_line;
    }
    *pdata = data;
    *pline = line;
    *plinelen = len;
    return n;
free_line:
    if (line != 0) {
        xfree(line);
    }
    *pdata = data;
    *pline = 0;
    *plinelen = 0;
    return -1;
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

/* The progress callback runs with the global pointer saved with it. */
#define CALL_PROGRESS(conn, bytes) \
    { \
        GET_GP(gp); \
        SET_GP((conn)->progress_gp); \
        (conn)->progress_cb((conn), (bytes), (conn)->progress_arg); \
        SET_GP(gp); \
    }

/* Calls progress_cb for each block boundary *pnext that the received total has passed (not on a PUT), then moves
   *pnext past the total. */
// src: OPENBN src/http/scehttp.c http_notify_progress (with the global pointer switch of the PS2 library)
static __inline__ void http_notify_progress(struct sceHTTPClient *conn, long long *pnext) {
    struct sceHTTPResponse *y = &conn->response;
    long long next = *pnext;
    void *gp;

    if (conn->block_size != -1) {
        while (y->length >= next) {
            if (conn->progress_cb != 0 && conn->method != SCE_HTTP_METHOD_PUT) {
                long long done;

                if (y->length < next + conn->block_size) {
                    done = y->length;
                } else {
                    done = next;
                }
                CALL_PROGRESS(conn, done)
            }
            next += conn->block_size;
        }
        *pnext = next;
    }
}

/* Receives up to len bytes in blocks of block_size within the transfer timeout, adding to response.length and
   reporting progress at each block. Sets response.timed_out on a timeout. Returns the bytes read, or the failing
   receive's result. */
// src: OPENBN src/http/scehttp.c http_recv_progress
int hashed_recv(struct sceHTTPClient *conn, void *buf, int len, int flags, long long *pnext) {
    struct sceHTTPResponse *x = &conn->response;
    int remaining = len;
    int timeout;
    int n;
    int r;

    for (;;) {
        if (remaining <= 0) {
            break;
        }
        if (conn->transfer_timeout != -1) {
            timeout = conn->transfer_timeout - http_time_elapsed(conn);
            if (timeout <= 0) {
                x->timed_out = 1;
                break;
            }
        } else {
            timeout = -1;
        }
        n = remaining;
        if (conn->block_size != -1) {
            n = conn->block_size < remaining ? conn->block_size : remaining;
        }
        r = sceHTTPLibRecv(conn, buf, n, timeout, flags);
        if (r < 0) {
            return r;
        }
        if (r == 0) {
            break;
        }
        remaining -= r;
        buf = (char *)buf + r;
        x->length += r;
        http_notify_progress(conn, pnext);
    }
    return len - remaining;
}

extern char D_0071A170[];
extern char D_0071A180[];
extern char D_0071A270[];
extern char D_0071A278[];
extern char D_0071A288[];
extern char D_0071A2A0[];
extern const char crlf[3];
int read_headers(struct sceHTTPClient *conn, char *buf, int bufsize, int avail, char **pdata, char **pline,
                 int *plinelen, int status_line);
int io_interrupted(struct sceHTTPClient *conn);
int io_aborted(struct sceHTTPClient *conn);
void lap_start(struct sceHTTPClient *conn);
int must_without_content(struct sceHTTPClient *conn);
long long get_content_length(struct sceHTTPClient *conn);
struct sceHTTPHeaderList *search(struct sceHTTPHeaderList *list, const char *name);
int parse_keep_alive(char *value, int *out_timeout, int *out_max);
int getline(char **pbuf, int len, const char *data, int datalen, int *consumed, int cont);
long long sceHTTPLibGetTime(void);

/* The PS2 library calls write_fn and chunk_cb with their saved global pointer. */
#define WRITE_FN(conn, fd, buf, len) \
    ({ \
        void *gp; \
        int r_; \
        const void *b_ = (buf); \
        http_write_fn f_ = (conn)->write_fn; \
        GET_GP(gp); \
        SET_GP((conn)->write_gp); \
        r_ = f_((fd), b_, (len), (conn)->write_arg); \
        SET_GP(gp); \
        r_; \
    })
#define CHUNK_CB(conn, data, len) \
    { \
        void *gp; \
        GET_GP(gp); \
        SET_GP((conn)->chunk_gp); \
        (conn)->chunk_cb((conn), (data), (len), (conn)->chunk_arg); \
        SET_GP(gp); \
    }

static __inline__ int http_is_xdigit(unsigned char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

static __inline__ int http_xdigit_val(unsigned char c) {
    int v;

    if (c >= '0' && c <= '9') {
        v = c - '0';
    } else if (c >= 'A' && c <= 'F') {
        v = c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        v = c - 'a' + 10;
    } else {
        v = -1;
    }
    return v;
}
/* Reads the response: the status line and headers, Connection and Keep-Alive, then the body with a known length,
   up to the close, or chunked (handing each chunk to chunk_cb). The body goes to memory, or to out_fd through
   write_fn when out_fd is not -1. Returns 0, or -1 with the error set.
   match: the two read_headers failures free the buffer, clean up and return in place, like the aborted exits
   beside them, instead of jumping to `fail`. The compiler joins the copies again, so the code is the same either
   way, but the function is then 10 instructions longer when the compiler's gcse pass runs, and that pass sizes its
   table from the instruction count (485 buckets, not 479), which decides the order of two of its temporaries on
   the stack (sp+0x64 and sp+0x68: the response's address and &next). With every failure through `fail`, 25 words
   differ. Other pairs of failure sites written out give the same code (9 of the 33 pairs that reach 485); these
   two are the ones that stand beside exits already written out. Proof: api-run/rewrite/reports/nm-3.md and
   fb-net.md. */
// src: OPENBN src/http/scehttp.c http_read_response
int read_response(struct sceHTTPClient *conn) {
    char *data;
    char *line;
    int linelen;
    int ka_timeout;
    int ka_max;
    long long next;
    int consumed;
    char *buf;
    char *body;
    struct sceHTTPResponse *resp;
    int bufsize;
    unsigned int body_len;
    long long clen;
    int chunked;
    int fd;
    long long remaining;
    struct sceHTTPHeaderList *h;
    unsigned int alloc;
    unsigned int size;
    unsigned int space;
    char *chunk;
    char *nb;
    char *p;
    int avail;
    int rc;
    int rc2;
    int cont;
    int tmo;

    next = 0;
    chunked = 0;
    bufsize = conn->block_size > 511 ? conn->block_size : 512;
    resp = &conn->response;
    if (bufsize > 0x8000) {
        bufsize = 0x8000;
    }
    fd = conn->out_fd;
    buf = (char *)xmalloc(bufsize);
    if (buf == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        return -1;
    }
    rc = read_headers(conn, buf, bufsize, 0, &data, &line, &linelen, 1);
    if (rc < 0) {
        xfree(buf);
        sceHTTPCleanUpResponse(conn);
        return -1;
    }
    if (io_interrupted(conn)) {
        if (line != 0) {
            xfree(line);
        }
        xfree(buf);
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
        return -1;
    }
    if (line != 0) {
        remaining = 0;
        body = line;
        body_len = linelen;
        clen = remaining;
        goto done;
    }
    resp->date = sceHTTPLibGetTime();
    conn->ka_timeout = 0;
    conn->ka_max = 0;
    h = search(resp->headers, D_0071A170 /* "Connection" */);
    if (h != 0) {
        if (sceHTTPLibStrcasecmp(h->value, D_0071A270 /* "close" */) == 0) {
            conn->sock_flags |= 0x10;
        } else if (sceHTTPLibStrcasecmp(h->value, D_0071A278 /* "keep-alive" */) == 0) {
            h = search(resp->headers, D_0071A180 /* "Keep-Alive" */);
            if (h == 0) {
                goto ka_default;
            }
            if (parse_keep_alive(h->value, &ka_timeout, &ka_max) == 0) {
                conn->ka_timeout = ka_timeout;
                conn->ka_max = ka_max;
            }
        }
    } else if (conn->http11 == 1 && resp->version_major == 1 && resp->version_minor == 1) {
ka_default:
        conn->ka_timeout = -1;
        conn->ka_max = -1;
    }
    if (conn->method == SCE_HTTP_METHOD_HEAD) {
        goto out;
    }
    if (must_without_content(conn)) {
        goto out;
    }
    clen = get_content_length(conn);
    if (clen == 0) {
        goto out;
    }
te:
    h = search(resp->headers, D_0071A288 /* "Transfer-Encoding" */);
    if (h != 0) {
        if (sceHTTPLibStrcasecmp(h->value, D_0071A2A0 /* "chunked" */) != 0) {
            goto te;
        }
        chunked = 1;
        clen = 0;
    }
    if (fd != -1 && clen > (unsigned int)conn->max_body) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        goto fail;
    }
    lap_start(conn);
    body_len = 0;
    resp->content_length = chunked == 0 ? clen : -1;
    resp->length = body_len;
    http_notify_progress(conn, &next);
    body = 0;
    alloc = clen > 0 ? clen : bufsize;
    avail = rc - (data - buf);
    if (chunked == 0) {
        if (fd == -1) {
            body = (char *)xmalloc(alloc);
            if (body == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                goto fail;
            }
        } else {
            body = 0;
        }
        if (clen > 0 && avail >= clen) {
            body_len = clen;
            if (fd != -1) {
                if (body_len != WRITE_FN(conn, fd, data, clen)) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                    goto fail;
                }
            } else {
                memcpy(body, data, clen);
            }
            remaining = clen - avail;
            goto done;
        }
        if (avail > 0) {
            body_len = avail;
            resp->length = body_len;
            http_notify_progress(conn, &next);
            if (fd != -1) {
                if (avail != WRITE_FN(conn, fd, data, avail)) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                    goto fail;
                }
            } else {
                memcpy(body, data, avail);
            }
        }
        if (conn->max_body != -1) {
            remaining = clen > 0 ? clen : (unsigned int)conn->max_body;
            remaining -= avail;
        } else if (clen > 0) {
            remaining = clen - avail;
        } else {
            remaining = -1;
        }
    } else {
        remaining = 0;
next_chunk:
        line = 0;
        cont = 0;
        linelen = 0;
        for (;;) {
            if (avail > 0) {
                rc2 = getline(&line, linelen, data, avail, &consumed, cont);
                if (rc2 == 1) {
                    linelen += consumed;
                    data += consumed;
                    break;
                }
                if (rc2 == 2) {
                    goto line_fail;
                }
                if (rc2 != 3) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                    goto fail;
                }
                cont = data[avail] == crlf[0];
                linelen += consumed;
            }
            data = buf;
            if (conn->timeout != -1) {
                tmo = conn->timeout - http_time_elapsed(conn);
                if (tmo <= 0) {
                    if (line != 0) {
                        xfree(line);
                    }
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
                    goto fail;
                }
            } else {
                tmo = -1;
            }
            rc = sceHTTPLibRecv(conn, buf, bufsize, tmo, 1);
            avail = rc;
            if (rc <= 0) {
                if (line != 0) {
                    xfree(line);
                }
                goto fail;
            }
        }
        avail -= consumed;
        p = strchr(line, ';');
        if (p != 0) {
            *p = 0;
        }
        p = sceHTTPLibSkipWS(line);
        if (*p == '0') {
            xfree(line);
            rc = read_headers(conn, buf, bufsize, avail, &data, &line, &linelen, 0);
            if (rc < 0) {
                xfree(buf);
                sceHTTPCleanUpResponse(conn);
                return -1;
            }
            if (io_interrupted(conn)) {
                if (line != 0) {
                    xfree(line);
                }
                xfree(buf);
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
                return -1;
            }
            line = 0;
            goto done;
        }
        size = 0;
        while (http_is_xdigit(*p)) {
            size = size * 16 + http_xdigit_val(*p++);
        }
        xfree(line);
        line = 0;
        if (size == 0) {
            resp->timed_out = 1;
            goto done;
        }
        if ((unsigned int)conn->max_body < body_len + size && conn->max_body != -1) {
            goto too_big;
        }
        chunk = (char *)xmalloc(size + 2);
        if (chunk == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            goto fail;
        }
        if (avail < size + 2) {
            if (avail > 0) {
                memcpy(chunk, data, avail);
            }
            rc = hashed_recv(conn, chunk + avail, size + 2 - avail, 0, &next);
            if (resp->timed_out) {
                goto done;
            }
            avail = 0;
            data = buf;
            if (rc <= 0) {
                xfree(chunk);
                if (io_interrupted(conn)) {
too_big:
                    resp->timed_out = 1;
                }
                goto done;
            }
        } else {
            avail -= size + 2;
            memcpy(chunk, data, size + 2);
            data += size + 2;
        }
        if (conn->chunk_cb != 0) {
            CHUNK_CB(conn, chunk, size)
            goto next_chunk;
        }
        if (fd == -1) {
            if (body_len == 0) {
                body = (char *)xmalloc(size);
            } else {
                nb = (char *)xrealloc(body, body_len + size);
                if (nb == 0) {
                    resp->timed_out = 1;
                    goto done;
                }
                body = nb;
            }
            memcpy(body + body_len, chunk, size);
            body_len += size;
            resp->length = body_len;
            http_notify_progress(conn, &next);
        } else {
            if (size != WRITE_FN(conn, fd, chunk, size)) {
                xfree(chunk);
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                goto fail;
            }
            body_len += size;
            resp->length = body_len;
            http_notify_progress(conn, &next);
        }
        xfree(chunk);
        goto next_chunk;
    }
    while (remaining > 0 || remaining == -1) {
        space = remaining != -1 && remaining < bufsize - avail ? remaining : bufsize - avail;
        rc = hashed_recv(conn, buf, space, 1, &next);
        if (resp->timed_out) {
            break;
        }
        avail = 0;
        if (rc <= 0) {
            break;
        }
        if (alloc < body_len + rc) {
            space = alloc - body_len;
            if (clen > 0) {
                if (fd != -1) {
                    if (space != WRITE_FN(conn, fd, buf, space)) {
                        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                        goto fail;
                    }
                } else {
                    memcpy(body + body_len, buf, space);
                }
                if (remaining != -1) {
                    remaining -= rc;
                }
                break;
            }
            alloc *= 2;
            if (fd == -1) {
                nb = (char *)xrealloc(body, alloc);
                if (nb == 0) {
                    memcpy(body + body_len, buf, space);
                    if (remaining != -1) {
                        remaining -= rc;
                    }
                    break;
                }
                body = nb;
            }
        }
        if (fd != -1) {
            if (rc != WRITE_FN(conn, fd, buf, rc)) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_WRITE);
                goto fail;
            }
        } else {
            memcpy(body + body_len, buf, rc);
        }
        body_len += rc;
        resp->length = body_len;
        http_notify_progress(conn, &next);
        if (remaining != -1) {
            remaining -= rc;
        }
    }
    if (io_interrupted(conn)) {
        resp->timed_out = 1;
    }
done:
    if (clen > 0 && remaining > 0 && rc >= 0 && resp->timed_out == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_LENGTH);
        rc = -1;
    }
    if (remaining < -1) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_LENGTH);
        rc = -1;
    }
    resp->body = body;
    resp->length = body_len;
    http_notify_progress(conn, &next);
out:
    xfree(buf);
    if (resp->timed_out) {
        if (io_aborted(conn)) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_ABORTED);
        } else {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
        }
        return -1;
    }
    return rc < 0 ? -1 : 0;
line_fail:
    xfree(line);
fail:
    xfree(buf);
    sceHTTPCleanUpResponse(conn);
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
