// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -fno-strength-reduce -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > http_connect.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): asking a proxy for a tunnel (CONNECT), and opening a client's
   connection on a thread of its own while this one waits, with a kernel alarm for the connect timeout. Written from
   the original code: open-bn's Linux build does this with threads and signals. */
#include <stdio.h>
#include <string.h>
#include "http/scehttp_2.h"
#include "nethttp/libhttp_gp.h"
#include "nethttp/libhttp_kernel.h"

int CreateThread(struct ThreadParam *param);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int DeleteThread(int id);
int CreateSema(struct SemaParam *param);
int WaitSema(int id);
int DeleteSema(int id);
unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec);
int SetTimerAlarm(unsigned long clocks, int (*handler)(), void *arg);
int ReleaseTimerAlarm(int id);
void sceNetGlueShutdown(int sock, int how);
void sceNetGlueThreadTerminate(int id);
char *readline(struct sceHTTPClient *conn, int *len);
void open_thread(struct sceHTTPClient *conn);
int calarm_handler(); /* the connect timeout's alarm handler */
extern char D_0071A438[]; /* "%d" */
extern char D_0071A440[]; /* "CONNECT " */
extern char D_0071A450[]; /* ":" */
extern char D_0071A458[]; /* " HTTP/1.0\r\n\r\n" */
extern char D_0071A468[]; /* "HTTP" */
extern char D_0071A470[]; /* "200 " */
extern char D_0071A480[]; /* "libhttp open" */
extern char D_0071A490[]; /* "libhttp c_wait0" */
extern char D_0071A4A0[]; /* "libhttp c_wait1" */

/* Sends the proxy a CONNECT for the client's host and reads its answer. Returns 0 when it says 200, else -1 with the
   error set and the socket closed.
   @bug: also returns 0 when reading the headers after the status line fails. */
int connect_proxy(struct sceHTTPClient *conn) {
    char port[16];
    int len;
    char *line = 0;
    char *request;
    char *p;
    int n;
    int error;
    struct sceHTTPParsedURI *uri = conn->uri;

    sprintf(port, D_0071A438, (unsigned short)uri->port);
    request = sceHTTPLibVStrcat(0, D_0071A440, uri->host, D_0071A450, port, D_0071A458, 0);
    if (request == 0) {
        error = SCE_HTTP_ERR_NOMEM;
        goto fail;
    }
    len = strlen(request);
    n = sceHTTPLibSend(conn, request, len, -1, 0);
    xfree(request);
    if (n < 0) {
        goto release;
    }
    if (n != len) {
        if (conn->client_error == 0) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_IO);
        }
        goto release;
    }
    line = readline(conn, &len);
    if (line == 0) {
        goto close;
    }
    if (sceHTTPLibStrcasesub(line, D_0071A468) != 0) {
        goto bad_response;
    }
    p = strchr(line, ' ');
    if (p == 0) {
        goto bad_response;
    }
    if (strncmp(p + 1, D_0071A470, 4) != 0) {
        goto bad_response;
    }
    xfree(line);
    do {
        line = readline(conn, &len);
        if (line == 0) {
            return 0;
        }
        xfree(line);
    } while (len > 0);
    return 0;
bad_response:
    /* match: the loop note aligns the label below */
    do {
        error = SCE_HTTP_ERR_RESPONSE;
    } while (0);
fail:
    /* match: stored without HTTP_SET_ERROR, as the loop note above already aligns the label */
    conn->client_error = error;
release:
    if (line != 0) {
        xfree(line);
    }
close:
    /* match: the loop counts the client's uses twice, which puts it in the first saved register */
    do {
        conn->sock_state = 5;
        sceNetGlueShutdown(conn->sock, 2);
        sceNetGlueThreadTerminate(0);
    } while (0);
    conn->sock = -1;
    conn->sock_state = 1;
    return -1;
}

/* Runs open_connection on the client's request thread and waits for it, at most connect_timeout seconds. Returns
   what it returned, or -1 with the error set; an asynchronous open also hands the result to open_cb. */
int http_open(struct sceHTTPClient *conn) {
    struct ThreadParam thread;
    struct SemaParam sema;
    struct SemaParam *param = &sema; /* match: filled through a pointer, held in a saved register */
    int result = -1;
    int alarm;
    void *gp;

    if (conn->request_id != -1) {
        TerminateThread(conn->request_id);
        DeleteThread(conn->request_id);
        xfree(conn->request_stack);
        conn->request_id = -1;
    }
    conn->request_stack = xmalloc(conn->thread_stack);
    if (conn->request_stack == 0) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_NOMEM);
        goto done;
    }
    thread.entry = open_thread;
    thread.stack = (void *)(((int)conn->request_stack + 15) & ~15);
    thread.stackSize = conn->thread_stack - 16;
    thread.initPriority = conn->thread_prio;
    thread.gpReg = 0;
    thread.option = (unsigned int)D_0071A480;
    conn->request_id = CreateThread(&thread);
    if (conn->request_id == -1) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_THREAD);
        goto free_stack;
    }
    conn->sock_flags = 0;
    param->initCount = 0;
    param->option = (unsigned int)D_0071A490;
    param->maxCount = 0;
    conn->connect_sema = CreateSema(param);
    if (conn->connect_sema == -1) {
        goto free_stack;
    }
    param->option = (unsigned int)D_0071A4A0;
    conn->connect_done_sema = CreateSema(param);
    if (conn->connect_done_sema == -1) {
        goto delete_sema0;
    }
    conn->request_busy = 1;
    if (StartThread(conn->request_id, conn) == -1) {
        HTTP_SET_ERROR(conn, SCE_HTTP_ERR_THREAD);
        conn->request_busy = 0;
        goto delete_sema1;
    }
    if (conn->connect_timeout != -1) {
        conn->connect_alarm_secs = conn->connect_timeout;
        conn->connect_alarm = SetTimerAlarm(TimerUSec2BusClock(conn->connect_timeout, 0), calarm_handler, conn);
        if (conn->connect_alarm == -1) {
            HTTP_SET_ERROR(conn, SCE_HTTP_ERR_THREAD);
            goto kill;
        }
    } else {
        conn->connect_alarm = -1;
    }
    WaitSema(conn->connect_sema);
    result = conn->io_result;
    if (conn->connect_alarm != -1) {
        ReleaseTimerAlarm(conn->connect_alarm);
    }
    if (conn->sock_flags & 4) {
        sceHTTPAbort(conn);
        WaitSema(conn->connect_done_sema);
        /* match: here and below stored without HTTP_SET_ERROR, so that the jumps' delay slots take the stores */
        conn->client_error = SCE_HTTP_ERR_TIMEOUT;
        goto failed;
    }
    WaitSema(conn->connect_done_sema);
    if (conn->abort_flag != 0) {
        conn->client_error = SCE_HTTP_ERR_ABORTED;
    failed:
        result = -1;
    }
    sceNetGlueThreadTerminate(conn->request_id);
kill:
    TerminateThread(conn->request_id);
    DeleteThread(conn->request_id);
    conn->request_id = -1;
delete_sema1:
    DeleteSema(conn->connect_done_sema);
    conn->connect_done_sema = -1;
delete_sema0:
    DeleteSema(conn->connect_sema);
    conn->connect_sema = -1;
free_stack:
    xfree(conn->request_stack);
done:
    conn->abort_flag = 0;
    conn->sock_flags = 0;
    if (conn->open_async != 0 && conn->open_cb != 0) {
        GET_GP(gp);
        SET_GP(conn->open_gp);
        conn->open_cb(conn, result, conn->open_cb_arg);
        SET_GP(gp);
    }
    return result;
}
