// cc: ee-gcc2.9-991111+as210 -O2 -G0 -mlong32 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > http_threads.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp), its I/O threads on the PS2: one receives and one sends while the
   caller waits on a semaphore, with a kernel alarm for the timeout. Written from the original code. */
#include "http/scehttp_2.h"
#include "nethttp/libhttp_kernel.h"

int CreateSema(struct SemaParam *param);
int WaitSema(int id);
int SignalSema(int id);
int ReferSemaStatus(int id, struct SemaParam *status);
int iReferSemaStatus(int id, struct SemaParam *status);
int iSignalSema(int id);
int ReleaseTimerAlarm(int id);
void TimerBusClock2USec(unsigned long long clock, unsigned int *sec, unsigned int *usec);
int CreateThread(struct ThreadParam *param);
int StartThread(int id, void *arg);
int TerminateThread(int id);
int DeleteThread(int id);
int sceNetGlueThreadInit(int mode);
int http_open(struct sceHTTPClient *conn);
/* match: the socket calls return 64 bits (the original sign-extends the low word) */
long long sceNetGlueRecv(int sock, void *buf, int len, int flags);
long long sceNetGlueSend(int sock, const void *buf, int len, int flags);
int *__sceNetGlueErrnoLoc(void);
int sceHTTPLibCleanUpThreads(struct sceHTTPClient *conn);
extern char D_0071A480[]; /* "libhttp open" */
extern char D_0071A4B0[]; /* "libhttp io_rwait" */
extern char D_0071A4C8[]; /* "libhttp io_rdone" */
extern char D_0071A4E0[]; /* "libhttp io_swait" */
extern char D_0071A4F8[]; /* "libhttp io_sdone" */
extern char D_0071A510[]; /* "libhttp recieve" */
extern char D_0071A520[]; /* "libhttp send" */
void run_http_send_worker_semaphore_loop_candidate(struct sceHTTPClient *conn);

char D_0071A4B0[48] =
    "libhttp io_rwait\0\0\0\0\0\0\0\0"
    "libhttp io_rdone";

char D_0071A4E0[48] =
    "libhttp io_swait\0\0\0\0\0\0\0\0"
    "libhttp io_sdone";

char D_0071A510[16] = "libhttp recieve";

char D_0071A520[16] = "libhttp send";

/* Receives len bytes, through SSL when the connection uses it; with once, a single receive. Returns the bytes
   received, or the failing call's result. */
int recv_stream(struct sceHTTPClient *conn, char *buf, int len, int once) {
    int left = len;
    int n;

    while (left > 0) {
        if (conn->ssl != 0) {
            n = sceHTTPSRecv(conn, buf, left);
        } else {
            n = sceNetGlueRecv(conn->sock, buf, left, 0);
        }
        if (n < 0) {
            if (conn->client_error == 0) {
                HTTP_SET_ERROR(conn, -1003);
            }
            conn->socket_error = *__sceNetGlueErrnoLoc();
        }
        if (once) {
            return n;
        }
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            break;
        }
        left -= n;
        buf += n;
    }
    return len - left;
}

/* Sends len bytes as recv_stream receives them. */
int send_stream(struct sceHTTPClient *conn, const char *buf, int len, int once) {
    int left = len;
    int n;

    while (left > 0) {
        if (conn->ssl != 0) {
            n = sceHTTPSSend(conn, buf, left);
        } else {
            n = sceNetGlueSend(conn->sock, buf, left, 0);
        }
        if (n < 0) {
            if (conn->client_error == 0) {
                HTTP_SET_ERROR(conn, -1003);
            }
            conn->socket_error = *__sceNetGlueErrnoLoc();
        }
        if (once) {
            return n;
        }
        if (n <= 0) {
            return n;
        }
        left -= n;
        buf += n;
    }
    return len - left;
}

/* The receive thread ("libhttp recieve"). */
void run_http_receive_worker_semaphore_loop_candidate(struct sceHTTPClient *conn) {
    struct SemaParam status;
    int failed;

    failed = sceNetGlueThreadInit(0);
    for (;;) {
        WaitSema(conn->io_rwait);
        if (failed) {
            conn->io_result = 0;
            conn->sock_flags |= 0x40;
        } else {
            conn->io_result = recv_stream(conn, conn->io_buf, conn->io_len, conn->sock_flags & 1);
        }
        if (conn->io_alarm != -1) {
            ReleaseTimerAlarm(conn->io_alarm);
        }
        conn->sock_flags |= 2;
        ReferSemaStatus(conn->io_rdone, &status);
        if (status.numWaitThreads > 0) {
            SignalSema(conn->io_rdone);
        }
    }
}

/* The send thread ("libhttp send"). */
void run_http_send_worker_semaphore_loop_candidate(struct sceHTTPClient *conn) {
    struct SemaParam status;
    int failed;

    failed = sceNetGlueThreadInit(0);
    for (;;) {
        WaitSema(conn->io_swait);
        if (failed) {
            conn->io_result = 0;
            conn->sock_flags |= 0x40;
        } else {
            conn->io_result = send_stream(conn, conn->io_buf, conn->io_len, conn->sock_flags & 1);
        }
        if (conn->io_alarm != -1) {
            ReleaseTimerAlarm(conn->io_alarm);
        }
        conn->sock_flags |= 2;
        ReferSemaStatus(conn->io_sdone, &status);
        if (status.numWaitThreads > 0) {
            SignalSema(conn->io_sdone);
        }
    }
}

/* The alarm that ends a receive that takes too long. */
/* likely: ralarm_handler (medium; the send's twin is salarm_handler and the connect's calarm_handler) */
int http_receive_timeout_callback_advance_counter_and_wake_waiter_candidate(int id, unsigned long long scheduled, unsigned long long actual, struct sceHTTPClient *conn) {
    struct SemaParam status;
    unsigned int sec;
    unsigned int usec;

    TimerBusClock2USec(actual, &sec, &usec);
    conn->start_time += sec;
    conn->io_alarm = -1;
    conn->sock_flags |= 4;
    iReferSemaStatus(conn->io_rdone, &status);
    if (status.numWaitThreads > 0) {
        iSignalSema(conn->io_rdone);
    }
    return 0;
}

/* The alarm that ends a send that takes too long. */
int salarm_handler(int id, unsigned long long scheduled, unsigned long long actual, struct sceHTTPClient *conn) {
    struct SemaParam status;
    unsigned int sec;
    unsigned int usec;

    TimerBusClock2USec(actual, &sec, &usec);
    conn->start_time += sec;
    conn->io_alarm = -1;
    conn->sock_flags |= 4;
    iReferSemaStatus(conn->io_sdone, &status);
    if (status.numWaitThreads > 0) {
        iSignalSema(conn->io_sdone);
    }
    return 0;
}

/* Makes the connection's four semaphores and its receive and send threads, with stacks of size bytes each. */
int sceHTTPLibLaunchThreads(struct sceHTTPClient *conn, int size, int priority) {
    struct SemaParam sema;
    struct ThreadParam thread;
    struct ThreadParam *tp = &thread;
    int id;

    sema.option = (unsigned int)D_0071A4B0;
    sema.initCount = 0;
    sema.maxCount = 0;
    conn->io_rwait = CreateSema(&sema);
    sema.option = (unsigned int)D_0071A4C8;
    conn->io_rdone = CreateSema(&sema);
    sema.option = (unsigned int)D_0071A4E0;
    conn->io_swait = CreateSema(&sema);
    sema.option = (unsigned int)D_0071A4F8;
    conn->io_sdone = CreateSema(&sema);
    if (conn->io_rwait == -1 || conn->io_rdone == -1 || conn->io_swait == -1 || conn->io_sdone == -1) {
        goto fail;
    }
    if ((conn->recv_stack = xmalloc(size)) == 0) {
        goto fail;
    }
    if ((conn->send_stack = xmalloc(size)) == 0) {
        goto fail;
    }
    tp->entry = run_http_receive_worker_semaphore_loop_candidate;
    tp->stack = (void *)(((int)conn->recv_stack + 15) & ~15);
    tp->stackSize = size - 16;
    tp->option = (unsigned int)D_0071A510;
    tp->gpReg = 0;
    tp->initPriority = priority;
    if ((conn->recv_thread = id = CreateThread(tp)) == -1) {
        goto fail;
    }
    if (StartThread(id, conn) == -1) {
        goto fail;
    }
    tp->entry = run_http_send_worker_semaphore_loop_candidate;
    tp->stack = (void *)(((int)conn->send_stack + 15) & ~15);
    tp->stackSize = size - 16;
    tp->initPriority = priority;
    tp->option = (unsigned int)D_0071A520;
    tp->gpReg = 0;
    if ((conn->send_thread = id = CreateThread(tp)) == -1) {
        goto fail;
    }
    if (StartThread(id, conn) == -1) {
        goto fail;
    }
    return 0;
fail:
    sceHTTPLibCleanUpThreads(conn);
    HTTP_SET_ERROR(conn, -1001);
    return -1;
}

/* Opens the connection: at once, or on a thread of its own when open_async is set. */
int sceHTTPOpen(struct sceHTTPClient *conn) {
    struct ThreadParam thread;
    /* match: holds the -1 the thread ids are compared with and reset to; written as literals, the compiler takes
       StartThread's result for it after the failure test and keeps one register more */
    int none;

    if (conn->request_busy != 0) {
        HTTP_SET_ERROR(conn, -1013);
        return -1;
    }
    if (conn->open_async == 0) {
        return http_open(conn);
    }
    none = -1;
    if (conn->open_thread != none) {
        TerminateThread(conn->open_thread);
        DeleteThread(conn->open_thread);
        xfree(conn->open_stack);
        conn->open_thread = none;
    }
    /* match: here and below the error is stored without HTTP_SET_ERROR, whose loop note keeps the store out of the
       following delay slot */
    conn->open_stack = xmalloc(conn->open_stack_size);
    if (conn->open_stack == 0) {
        conn->client_error = -1002;
        goto check;
    }
    thread.entry = http_open;
    thread.stack = (void *)(((int)conn->open_stack + 15) & ~15);
    thread.stackSize = conn->open_stack_size - 16;
    thread.initPriority = conn->open_prio;
    thread.gpReg = 0;
    thread.option = (unsigned int)D_0071A480;
    conn->open_thread = CreateThread(&thread);
    if (conn->open_thread == none) {
        conn->client_error = -1001;
        goto release;
    }
    conn->request_busy = 1;
    if (StartThread(conn->open_thread, conn) != none) {
        return 0;
    }
    conn->request_busy = 0;
    conn->client_error = -1001;
    TerminateThread(conn->open_thread);
    DeleteThread(conn->open_thread);
    conn->open_thread = none;
release:
    xfree(conn->open_stack);
check:
    if (conn->client_error == -1011) {
        conn->abort_flag = 0;
        conn->request_busy = 0;
    }
    return -1;
}
