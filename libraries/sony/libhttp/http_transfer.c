// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* BOTH GAMES | libraries > sony > libhttp > http_transfer.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): one transfer on the connection's I/O thread. The caller hands the buffer
   over, wakes the thread and waits for it, with a kernel alarm for the timeout. Both return the thread's result, or -1
   with the client's error set. */
#include "http/scehttp_2.h"

unsigned long TimerUSec2BusClock(unsigned int sec, unsigned int usec);
int SetTimerAlarm(unsigned long clocks, int (*handler)(), void *arg);
int GetThreadId(void);
int ChangeThreadPriority(int id, int priority);
int SignalSema(int id);
int WaitSema(int id);
int sceNetGlueAbort(int sock);
int http_receive_timeout_callback_advance_counter_and_wake_waiter_candidate(); /* the receive alarm's handler (http_threads.c) */
int salarm_handler();

int sceHTTPLibRecv(struct sceHTTPClient *conn, void *buf, unsigned int len, int timeout, int flags) {
    int tid;
    int prio;

    if (conn->abort_flag != 0) {
        conn->sock_flags |= 8;
        HTTP_SET_ERROR(conn, -1011);
        return -1;
    }
    conn->io_buf = buf;
    conn->io_len = len;
    conn->sock_flags = flags | (conn->sock_flags & 0x10);
    if (timeout != -1) {
        conn->io_timeout = timeout;
        conn->io_alarm = SetTimerAlarm(TimerUSec2BusClock(timeout, 0), http_receive_timeout_callback_advance_counter_and_wake_waiter_candidate, conn);
        if (conn->io_alarm == -1) {
            HTTP_SET_ERROR(conn, -1001);
            return -1;
        }
    } else {
        conn->io_alarm = timeout;
    }
    tid = GetThreadId();
    prio = ChangeThreadPriority(tid, conn->thread_prio < 2 ? 1 : conn->thread_prio - 1);
    if (prio == -1) {
        HTTP_SET_ERROR(conn, -1001);
        return -1;
    }
    SignalSema(conn->io_rwait);
    WaitSema(conn->io_rdone);
    ChangeThreadPriority(tid, prio);
    if (conn->sock_flags & 0x40) {
        HTTP_SET_ERROR(conn, -1016);
        return -1;
    }
    if (conn->abort_flag != 0) {
        conn->sock_flags |= 8;
        HTTP_SET_ERROR(conn, -1011);
        return -1;
    }
    if (conn->sock_flags & 4) {
        sceNetGlueAbort(conn->sock);
        HTTP_SET_ERROR(conn, -1005);
        return -1;
    }
    return conn->io_result;
}

int sceHTTPLibSend(struct sceHTTPClient *conn, const void *buf, unsigned int len, int timeout, int flags) {
    int tid;
    int prio;

    if (conn->abort_flag != 0) {
        conn->sock_flags |= 8;
        HTTP_SET_ERROR(conn, -1011);
        return -1;
    }
    conn->io_buf = (void *)buf;
    conn->io_len = len;
    conn->sock_flags = flags | (conn->sock_flags & 0x10);
    if (timeout != -1) {
        conn->io_timeout = timeout;
        conn->io_alarm = SetTimerAlarm(TimerUSec2BusClock(timeout, 0), salarm_handler, conn);
        if (conn->io_alarm == -1) {
            HTTP_SET_ERROR(conn, -1001);
            return -1;
        }
    } else {
        conn->io_alarm = timeout;
    }
    tid = GetThreadId();
    prio = ChangeThreadPriority(tid, conn->thread_prio < 2 ? 1 : conn->thread_prio - 1);
    if (prio == -1) {
        HTTP_SET_ERROR(conn, -1001);
        return -1;
    }
    SignalSema(conn->io_swait);
    WaitSema(conn->io_sdone);
    ChangeThreadPriority(tid, prio);
    if (conn->sock_flags & 0x40) {
        HTTP_SET_ERROR(conn, -1016);
        return -1;
    }
    if (conn->abort_flag != 0) {
        conn->sock_flags |= 8;
        HTTP_SET_ERROR(conn, -1011);
        return -1;
    }
    if (conn->sock_flags & 4) {
        sceNetGlueAbort(conn->sock);
        HTTP_SET_ERROR(conn, -1005);
        return -1;
    }
    return conn->io_result;
}
