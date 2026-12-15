// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -fno-strength-reduce -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > http_get_option.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPGetOption. Returns 0, or -1 with the client's error set for an
   unknown option or a null destination. Written from the original code. */
#include <stdarg.h>
#include "http/scehttp_2.h"

/* an option read through one pointer */
#define GET1(type, value) \
    { \
        type *p = va_arg(ap, type *); \
\
        if (p == 0) { \
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID); \
            ret = -1; \
            break; \
        } \
        *p = (value); \
        ret = 0; \
        break; \
    }

/* an option read through two pointers */
#define GET2(type1, value1, type2, value2) \
    { \
        type1 *p = va_arg(ap, type1 *); \
        type2 *q = va_arg(ap, type2 *); \
\
        if (p == 0 || q == 0) { \
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID); \
            ret = -1; \
            break; \
        } \
        *p = (value1); \
        *q = (value2); \
        ret = 0; \
        break; \
    }

int sceHTTPGetOption(struct sceHTTPClient *conn, int option, ...) {
    va_list ap;
    int ret;

    va_start(ap, option);
    switch (option) {
    case SCE_HTTP_OPT_USER_AGENT:
        GET1(char *, conn->user_agent)
    case SCE_HTTP_OPT_HTTP11:
        GET1(int, conn->http11)
    case SCE_HTTP_OPT_METHOD:
        GET1(int, conn->method)
    case SCE_HTTP_OPT_URI:
        GET1(struct sceHTTPParsedURI *, conn->uri)
    case SCE_HTTP_OPT_PROXY:
        GET1(struct sceHTTPParsedURI *, conn->proxy_uri)
    case SCE_HTTP_OPT_HEADERS:
        GET1(struct sceHTTPHeaderList *, conn->headers)
    case SCE_HTTP_OPT_POST_DATA:
        GET2(void *, conn->post_data, int, conn->post_len)
    case SCE_HTTP_OPT_CONNECT_TIMEOUT:
        GET1(int, conn->connect_timeout)
    case SCE_HTTP_OPT_TIMEOUT:
        GET1(int, conn->timeout)
    case SCE_HTTP_OPT_TRANSFER_TIMEOUT:
        GET1(int, conn->transfer_timeout)
    case SCE_HTTP_OPT_REQUEST_ASYNC:
        GET1(int, conn->request_async == 0)
    case SCE_HTTP_OPT_OPEN_ASYNC:
        GET1(int, conn->open_async == 0)
    case SCE_HTTP_OPT_REQUEST_CB:
        GET2(http_request_cb, conn->request_cb, int, conn->request_cb_arg)
    case SCE_HTTP_OPT_CHUNK_CB:
        GET2(http_chunk_cb, conn->chunk_cb, int, conn->chunk_arg)
    case SCE_HTTP_OPT_OPEN_CB:
        GET2(http_request_cb, conn->open_cb, int, conn->open_cb_arg)
    case SCE_HTTP_OPT_THREAD:
        GET2(int, conn->thread_stack, int, conn->thread_prio)
    case SCE_HTTP_OPT_SSL_FLAGS:
        GET1(int, conn->ssl_flags)
    case SCE_HTTP_OPT_KEEP_ALIVE:
        GET2(int, conn->ka_timeout, int, conn->ka_max)
    case SCE_HTTP_OPT_PROGRESS_CB:
        GET2(http_progress_cb, conn->progress_cb, int, conn->progress_arg)
    case SCE_HTTP_OPT_BLOCK_SIZE:
        GET1(int, conn->block_size)
    case SCE_HTTP_OPT_OUT_FD:
        GET1(int, conn->out_fd)
    case SCE_HTTP_OPT_WRITE_FN:
        GET1(http_write_fn, conn->write_fn)
    case SCE_HTTP_OPT_WRITE_FN_ARG:
        GET2(http_write_fn, conn->write_fn, int, conn->write_arg)
    case SCE_HTTP_OPT_STD_HEADERS:
        GET1(int, conn->std_headers)
    default:
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        ret = -1;
        break;
    }
    va_end(ap);
    return ret;
}
