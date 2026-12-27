// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -fno-strength-reduce -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > http_client.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): making a client, moving a body in blocks with progress reports,
   doing a request (on a thread of its own when the client asks for that) and reading one line of a response.
   open-bn's Linux build differs here, so these are written from the original code. */
#include "http/scehttp_2.h"
#include "nethttp/libhttp_gp.h"
#include "nethttp/libhttp_kernel.h"

int CreateThread(struct ThreadParam *param);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int DeleteThread(int id);
int sceNetGlueThreadInit(int mode);
int sceWrite(int fd, const void *buf, int len);
int sceHTTPLibLaunchThreads(struct sceHTTPClient *conn, int stack, int prio);
int cleanup_response(struct sceHTTPClient *conn, int keep);
int prepare_headers(struct sceHTTPClient *conn, unsigned int *added);
void delete_auto_headers(struct sceHTTPClient *conn, unsigned int added);
void lap_start(struct sceHTTPClient *conn);
int laptime(struct sceHTTPClient *conn);
char *assemble_request(struct sceHTTPClient *conn);
int send_request(struct sceHTTPClient *conn, const char *buf);
int send_body(struct sceHTTPClient *conn, const void *buf, int len);
int read_response(struct sceHTTPClient *conn);
int check_state(struct sceHTTPClient *conn);

/* stack size and priority, once for each of a client's three kinds of thread (sceHTTPSetDefaultThreadValue) */
extern int sceHTTPLibIDV[6];
extern char D_0071A2C8[]; /* the request thread's name */

/* The progress callback runs with the global pointer saved with it. */
#define CALL_PROGRESS(conn, bytes) \
    { \
        GET_GP(gp); \
        SET_GP((conn)->progress_gp); \
        (conn)->progress_cb((conn), (bytes), (conn)->progress_arg); \
        SET_GP(gp); \
    }

/* The request callback runs with the global pointer saved with it. */
#define CALL_REQUEST(conn, result) \
    { \
        GET_GP(gp); \
        SET_GP((conn)->request_gp); \
        (conn)->request_cb((conn), (result), (conn)->request_cb_arg); \
        SET_GP(gp); \
    }

char D_0071A2C8[24] = "libhttp transaction";

/* A new client with the default options and its I/O threads, or null. */
struct sceHTTPClient *sceHTTPCreate(void) {
    struct sceHTTPClient *conn = xcalloc(1, sizeof(struct sceHTTPClient));

    if (conn == 0) {
        return 0;
    }
    conn->max_body = 0xFFFFFFFF;
    conn->block_size = 1024;
    conn->std_headers = 15;
    conn->http11 = 0;
    conn->connect_timeout = -1;
    conn->timeout = -1;
    conn->transfer_timeout = -1;
    conn->sock = -1;
    conn->out_fd = -1;
    conn->method = 1;
    conn->state = 1;
    conn->thread_stack = sceHTTPLibIDV[2];
    conn->thread_prio = sceHTTPLibIDV[1];
    conn->request_id = -1;
    conn->open_stack_size = sceHTTPLibIDV[4];
    conn->open_prio = sceHTTPLibIDV[5];
    conn->open_thread = -1;
    if (sceHTTPLibLaunchThreads(conn, sceHTTPLibIDV[0], sceHTTPLibIDV[1]) < 0) {
        xfree(conn);
        return 0;
    }
    conn->write_fn = sceWrite;
    GET_GP(conn->write_gp);
    sceHTTPSSetDefaultOption(conn);
    return conn;
}

/* Sends a body a block at a time, reporting progress on a PUT at each full block. Returns the bytes sent, or the
   failing send's result. */
int hashed_send(struct sceHTTPClient *conn, const char *buf, int len) {
    int left;
    unsigned int next;
    int n;
    int timeout;
    void *gp;

    conn->sent = 0;
    if (conn->progress_cb != 0 && conn->method == SCE_HTTP_METHOD_PUT) {
        CALL_PROGRESS(conn, 0)
    }
    next = conn->block_size;
    for (left = len; left > 0;) {
        if (conn->transfer_timeout != -1) {
            timeout = conn->transfer_timeout - laptime(conn);
            if (timeout <= 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_TIMEOUT);
                return -1;
            }
        } else {
            timeout = -1;
        }
        n = sceHTTPLibSend(conn, buf, conn->block_size < left ? conn->block_size : left, timeout, 0);
        if (n <= 0) {
            return n;
        }
        left -= n;
        buf += n;
        conn->sent += n;
        while (conn->sent >= next) {
            if (conn->progress_cb != 0 && conn->method == SCE_HTTP_METHOD_PUT) {
                int bytes = conn->sent < next + conn->block_size ? conn->sent : next;

                CALL_PROGRESS(conn, bytes)
            }
            next += conn->block_size;
        }
    }
    return len - left;
}

/* Does the client's request: builds and sends it with its body and reads the response, again while check_state asks
   for that. On a request thread it also hands the result to the callback and frees the client. Returns 0 or -1. */
int transaction(struct sceHTTPClient *conn) {
    unsigned int added;
    char *request;
    int result;
    void *gp;

    cleanup_response(conn, 0);
    if (conn->request_async != 0 && sceNetGlueThreadInit(0) != 0) {
        HTTP_SET_ERROR(conn, -1016);
        return -1;
    }
    prepare_headers(conn, &added);
retry:
    lap_start(conn);
    request = assemble_request(conn);
    if (request == 0) {
        goto fail;
    }
    if (send_request(conn, request) != 0) {
        goto error;
    }
    xfree(request);
    request = 0;
    if ((conn->method == SCE_HTTP_METHOD_POST || conn->method == SCE_HTTP_METHOD_PUT) && conn->post_len > 0
        && conn->post_data != 0) {
        if (send_body(conn, conn->post_data, conn->post_len) != 0) {
            goto error;
        }
    }
    if (read_response(conn) != 0) {
        goto error;
    }
    result = check_state(conn);
    if (result == 1) {
        goto retry;
    }
    goto done;
error:
    if (request != 0) {
        xfree(request);
    }
fail:
    result = -1;
done:
    delete_auto_headers(conn, added);
    if (conn->request_async != 0) {
        conn->request_result = result;
        if (conn->request_cb != 0) {
            CALL_REQUEST(conn, result)
        }
        conn->redirect_flag = 0;
        conn->abort_flag = 0;
        conn->request_busy = 0;
    }
    return result;
}

/* Starts the client's request: on a new thread running transaction when request_async is set (returns 0), at once
   otherwise (returns transaction's result). -1 on failure.
   @bug: with a null conn, the error is stored through it. */
int sceHTTPRequest(struct sceHTTPClient *conn) {
    struct ThreadParam thread;
    int result;
    void *gp;

    if (conn == 0 || conn->sock == -1) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_INVALID);
        return -1;
    }
    if (conn->sock_flags & 0x10) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_CONNECT);
        return -1;
    }
    /* match: stored without HTTP_SET_ERROR, whose loop note keeps the -1 above from being used below */
    conn->client_error = 0;
    sceHTTPSClearErrnum(conn);
    if (conn->request_id != -1) {
        if (conn->request_busy != 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_BUSY);
            return -1;
        }
        TerminateThread(conn->request_id);
        DeleteThread(conn->request_id);
        xfree(conn->request_stack);
        conn->request_id = -1;
    }
    if (conn->request_async != 0) {
        /* match: result holds the -1 the thread id is compared with and reset to; written as literals, the compiler
           takes StartThread's result for it after the failure test */
        result = -1;
        conn->request_stack = xmalloc(conn->thread_stack);
        if (conn->request_stack == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
            goto fail;
        }
        thread.entry = transaction;
        thread.stack = (void *)(((int)conn->request_stack + 15) & ~15);
        thread.stackSize = conn->thread_stack - 16;
        thread.initPriority = conn->thread_prio;
        thread.gpReg = 0;
        thread.option = (unsigned int)D_0071A2C8;
        conn->request_id = CreateThread(&thread);
        if (conn->request_id == result) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_THREAD);
            goto release;
        }
        if (StartThread(conn->request_id, conn) != result) {
            conn->request_busy = 1;
            return 0;
        }
        /* match: stored without HTTP_SET_ERROR, so that the store fills the next call's delay slot */
        conn->client_error = SCE_HTTP_ERR_THREAD;
        TerminateThread(conn->request_id);
        DeleteThread(conn->request_id);
        conn->request_id = result;
    release:
        xfree(conn->request_stack);
    fail:
        conn->redirect_flag = 0;
        conn->abort_flag = 0;
        return -1;
    }
    result = transaction(conn);
    if (conn->request_cb != 0) {
        CALL_REQUEST(conn, result)
    }
    conn->redirect_flag = 0;
    return result;
}

/* Receives a response line a byte at a time into a buffer that doubles as needed, without its CR and LF. Returns the
   buffer (the caller frees it) with its length in *len, or null.
   @bug: after the buffer grows, p still points into the old one. */
char *readline(struct sceHTTPClient *conn, int *len) {
    int size = 128;
    char *line;
    char *p;
    int n;
    int r;

    line = xmalloc(128);
    if (line == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        goto fail;
    }
    n = 0;
    p = line;
    for (;;) {
        r = sceHTTPLibRecv(conn, p, 1, -1, 1);
        if (r <= 0) {
            if (conn->client_error == 0) {
                if (r < 0) {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_IO);
                } else {
                    HTTP_SET_ERROR(conn, SCE_HTTP_ERR_RESPONSE);
                }
            }
            goto fail;
        }
        if (*p == '\n') {
            *p = 0;
            if (n > 0 && *(p - 1) == '\r') {
                *(p - 1) = 0;
                n--;
            }
            goto done;
        }
        n++;
        p++;
        if (n >= size) {
            char *grown;

            size <<= 1;
            grown = xrealloc(line, size);
            if (grown == 0) {
                HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
                goto fail;
            }
            line = grown;
        }
    }
done:
    *len = n;
    return line;
fail:
    xfree(line);
    *len = 0;
    return 0;
}
