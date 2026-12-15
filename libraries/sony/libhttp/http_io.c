// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > http_io.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp), the PS2 side of its I/O: a thread per connection does the socket
   calls while the caller waits on a semaphore, with a kernel alarm for the timeout. open-bn's Linux build does
   this with threads and signals, so these are written from the original code. */

#include "http/scehttp_2.h"

int TerminateThread(int id);

int DeleteThread(int id);

void sceNetGlueShutdown(int sock, int how);

void sceNetGlueThreadTerminate(int id);

void sceNetGlueAbortResolver(int id);

int sceHTTPLibAbortIO(struct sceHTTPClient *conn);

int sceHTTPSClose(struct sceHTTPClient *conn);

int sceHTTPLibCleanUpThreads(struct sceHTTPClient *conn);

int sceHTTPLibLaunchThreads(struct sceHTTPClient *conn, int stack, int prio);

int sceHTTPLibRestartThreads(struct sceHTTPClient *conn) {
    if (conn->request_busy != 0) {
        HTTP_SET_ERROR(conn, -1013);
        return -1;
    }
    sceHTTPLibCleanUpThreads(conn);
    return sceHTTPLibLaunchThreads(conn, conn->thread_stack, conn->thread_prio);
}

int sceHTTPAbort(struct sceHTTPClient *conn) {
    if (conn->abort_flag != 0) {
        return 0;
    }
    conn->abort_flag = 1;
    if (conn->request_id != -1) {
        sceHTTPLibAbortIO(conn);
        if (conn->sock_state == 2) {
            sceNetGlueAbortResolver(conn->request_id);
        }
    }
    return 0;
}

/* @bug: with a null conn, the error is stored through it. */
int sceHTTPClose(struct sceHTTPClient *conn) {
    if (conn == 0) {
        HTTP_SET_ERROR(conn, -1004);
        return -1;
    }
    if (conn->request_busy != 0) {
        HTTP_SET_ERROR(conn, -1013);
        return -1;
    }
    conn->sock_flags = 0;
    conn->sock_state = 5;
    sceHTTPSClose(conn);
    if (conn->sock != -1) {
        sceNetGlueShutdown(conn->sock, 2);
        sceNetGlueThreadTerminate(0);
    }
    conn->sock_state = 1;
    conn->sock = -1;
    if (conn->request_id != -1) {
        sceNetGlueThreadTerminate(conn->request_id);
        TerminateThread(conn->request_id);
        DeleteThread(conn->request_id);
        xfree(conn->request_stack);
        conn->request_id = -1;
        conn->redirect_flag = 0;
    }
    if (conn->open_thread != -1) {
        sceNetGlueThreadTerminate(conn->open_thread);
        TerminateThread(conn->open_thread);
        DeleteThread(conn->open_thread);
        xfree(conn->open_stack);
        conn->open_thread = -1;
    }
    conn->abort_flag = 0;
    conn->request_busy = 0;
    return 0;
}
