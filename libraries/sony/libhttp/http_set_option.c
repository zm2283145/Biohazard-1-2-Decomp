// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -fno-strength-reduce -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > http_set_option.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPSetOption. A callback or write function is saved with the
   caller's global pointer. Returns 0, or -1 with the client's error set (a URI that can't be copied sets none).
   Written from the original code: open-bn's Linux build has other options. */
#include <stdarg.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "http/sceurl.h"
#include "nethttp/libhttp_gp.h"

int sceHTTPLibRestartThreads(struct sceHTTPClient *conn);

int sceHTTPSetOption(struct sceHTTPClient *conn, int option, ...) {
    va_list ap;
    int ret;

    va_start(ap, option);
    switch (option) {
    case SCE_HTTP_OPT_USER_AGENT: {
        char *agent = sceHTTPLibStrsave(va_arg(ap, char *));

        if (agent == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            ret = -1;
            break;
        }
        if (conn->user_agent != 0) {
            xfree(conn->user_agent);
        }
        conn->user_agent = agent;
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_HTTP11: {
        unsigned int v = va_arg(ap, int);

        if (v >= 2) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        conn->http11 = v;
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_METHOD: {
        unsigned int v = va_arg(ap, int);

        if (v > SCE_HTTP_METHOD_UNLOCK) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        conn->method = v;
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_URI: {
        void *src = va_arg(ap, void *);
        struct sceHTTPParsedURI *uri;

        if (src == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        uri = sceHTTPCloneURI(src);
        if (uri == 0) {
            ret = -1;
            break;
        }
        if (conn->uri != 0) {
            sceHTTPFreeURI(conn->uri);
        }
        conn->uri = uri;
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_PROXY: {
        void *src = va_arg(ap, void *);
        struct sceHTTPParsedURI *uri;

        if (src == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        uri = sceHTTPCloneURI(src);
        if (uri == 0) {
            ret = -1;
            break;
        }
        if (conn->proxy_uri != 0) {
            sceHTTPFreeURI(conn->proxy_uri);
        }
        conn->proxy_uri = uri;
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_HEADERS: {
        struct sceHTTPHeaderList *list = va_arg(ap, struct sceHTTPHeaderList *);
        int mode = va_arg(ap, int);
        struct sceHTTPHeaderList *clone = sceHTTPLibCloneHeaderList(list);
        struct sceHTTPHeaderList *h;

        if (list != 0 && clone == 0) {
            ret = -1;
            break;
        }
        if (mode == 2) {
            for (h = clone; h != 0; h = h->next) {
                conn->headers = sceHTTPLibDelHeaderByName(conn->headers, h->name);
            }
            conn->headers = sceHTTPLibCatHeaderList(conn->headers, clone);
        } else if (mode == 1) {
            sceHTTPFreeHeaderList(conn->headers);
            conn->headers = clone;
        } else {
            conn->headers = sceHTTPLibCatHeaderList(conn->headers, clone);
        }
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_POST_DATA: {
        void *data = va_arg(ap, void *);
        int len = va_arg(ap, int);
        int flags = va_arg(ap, int);

        if (len != 0 && data == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        if (conn->post_data != 0 && !(conn->post_flags & 2)) {
            xfree(conn->post_data);
        }
        if (flags & 2) {
            conn->post_data = data;
            conn->post_len = len;
        } else if (flags & 1) {
            conn->post_data = sceURLLibEscapeN(data, len);
            if (conn->post_data == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                ret = -1;
                break;
            }
            conn->post_len = strlen(conn->post_data);
        } else {
            conn->post_data = xmalloc(len);
            if (conn->post_data == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                ret = -1;
                break;
            }
            if (len != 0) {
                memcpy(conn->post_data, data, len);
            }
            conn->post_len = len;
        }
        conn->post_flags = flags;
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_CONNECT_TIMEOUT:
        conn->connect_timeout = va_arg(ap, int);
        ret = 0;
        break;
    case SCE_HTTP_OPT_TIMEOUT:
        conn->timeout = va_arg(ap, int);
        ret = 0;
        break;
    case SCE_HTTP_OPT_TRANSFER_TIMEOUT:
        conn->transfer_timeout = va_arg(ap, int);
        ret = 0;
        break;
    case SCE_HTTP_OPT_REQUEST_ASYNC:
        conn->request_async = va_arg(ap, int) == 0;
        ret = 0;
        break;
    case SCE_HTTP_OPT_OPEN_ASYNC:
        conn->open_async = va_arg(ap, int) == 0;
        ret = 0;
        break;
    case SCE_HTTP_OPT_REQUEST_CB: {
        http_request_cb cb = va_arg(ap, http_request_cb);
        int arg = va_arg(ap, int);

        conn->request_cb = cb;
        conn->request_cb_arg = arg;
        GET_GP(conn->request_gp);
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_CHUNK_CB: {
        http_chunk_cb cb = va_arg(ap, http_chunk_cb);
        int arg = va_arg(ap, int);

        conn->chunk_cb = cb;
        conn->chunk_arg = arg;
        GET_GP(conn->chunk_gp);
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_OPEN_CB: {
        http_request_cb cb = va_arg(ap, http_request_cb);
        int arg = va_arg(ap, int);

        conn->open_cb = cb;
        conn->open_cb_arg = arg;
        GET_GP(conn->open_gp);
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_THREAD: {
        int stack = va_arg(ap, int);
        int prio = va_arg(ap, int);

        if (stack < 4096) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        if (prio <= 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        if (prio >= 128) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        conn->thread_stack = stack;
        conn->thread_prio = prio;
        conn->open_stack_size = stack;
        conn->open_prio = prio;
        ret = sceHTTPLibRestartThreads(conn) < 0 ? -1 : 0;
        break;
    }
    case SCE_HTTP_OPT_SSL_FLAGS:
        conn->ssl_flags = va_arg(ap, int);
        ret = 0;
        break;
    case SCE_HTTP_OPT_PROGRESS_CB: {
        http_progress_cb cb = va_arg(ap, http_progress_cb);
        int arg = va_arg(ap, int);

        conn->progress_cb = cb;
        conn->progress_arg = arg;
        GET_GP(conn->progress_gp);
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_BLOCK_SIZE: {
        unsigned int v = va_arg(ap, int);

        if (v < 512) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        conn->block_size = v;
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_OUT_FD:
        conn->out_fd = va_arg(ap, int);
        ret = 0;
        break;
    case SCE_HTTP_OPT_WRITE_FN: {
        http_write_fn fn = va_arg(ap, http_write_fn);

        if (fn == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        conn->write_fn = fn;
        conn->write_arg = 0;
        goto write_gp;
    }
    case SCE_HTTP_OPT_WRITE_FN_ARG: {
        http_write_fn fn = va_arg(ap, http_write_fn);
        int arg = va_arg(ap, int);

        if (fn == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
            ret = -1;
            break;
        }
        conn->write_fn = fn;
        conn->write_arg = arg;
    write_gp:
        GET_GP(conn->write_gp);
        ret = 0;
        break;
    }
    case SCE_HTTP_OPT_DEL_HEADER:
        conn->headers = sceHTTPLibDelHeaderByName(conn->headers, va_arg(ap, char *));
        ret = 0;
        break;
    case SCE_HTTP_OPT_STD_HEADERS:
        conn->std_headers = va_arg(ap, int);
        ret = 0;
        break;
    default:
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        ret = -1;
        break;
    }
    va_end(ap);
    return ret;
}
