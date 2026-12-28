// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc -fdata-sections
/* BOTH GAMES | libraries > sony > libhttp > http_misc.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): cleaning up a response, a client's last errors, and releasing the
   library's alarm and semaphore. The names are the game's symbol lists' (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

int cleanup_response(struct sceHTTPClient *conn, int keep);
int ReleaseTimerAlarm(int id);
int DeleteSema(int sema);
void lock_terminate(void);
extern int date_timer[]; /* the alarm sceHTTPLibGetTime sets, -1 without one */
extern int memlock;    /* the semaphore of libhttp's allocator, -1 without one */

int sceHTTPCleanUpResponse(struct sceHTTPClient *conn) {
    return cleanup_response(conn, 1);
}

int sceHTTPGetSocketError(struct sceHTTPClient *conn) {
    if (conn == 0) {
        return -1;
    }
    return conn->socket_error;
}

int sceHTTPGetResolveError(struct sceHTTPClient *conn) {
    if (conn == 0) {
        return -1;
    }
    return conn->resolve_error;
}

void sceHTTPLibReleaseDateTimer(void) {
    if (date_timer[0] != -1) {
        ReleaseTimerAlarm(date_timer[0]);
    }
}

int lmalloc_terminate(void) {
    lock_terminate();
    return 0;
}

void lock_terminate(void) {
    if (memlock != -1) {
        DeleteSema(memlock);
    }
}

int date_timer[2] = {
    -1, 1,
};
