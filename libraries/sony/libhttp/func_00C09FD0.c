// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C09FD0.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPLibCleanUpThreads: terminates and frees both worker threads and deletes the four semaphores.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C09FD0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00C09FD0 sceHTTPLibCleanUpThreads
#define func_00C0B7D0 xfree
#include "http/client_state.h"

extern s32 sceNetGlueThreadTerminate(s32 thread);

extern s32 TerminateThread(s32 thread), DeleteThread(s32 thread), DeleteSema(s32 semaphore);

/* @bug: after deleting semaphore 3 it writes -1 to slot 2 again, so slot 3 keeps the deleted semaphore's identifier. */
// src: PES6 src/overlays/https/func_00C09FD0.c func_00C09FD0
s32 sceHTTPLibCleanUpThreads(HttpClient *client) {
    if (client->worker[1] != -1) {
        sceNetGlueThreadTerminate(client->worker[1]);
        TerminateThread(client->worker[1]);
        DeleteThread(client->worker[1]);
        xfree(client->stack[1]);
    }
    client->worker[1] = -1;
    if (client->worker[0] != -1) {
        sceNetGlueThreadTerminate(client->worker[0]);
        TerminateThread(client->worker[0]);
        DeleteThread(client->worker[0]);
        xfree(client->stack[0]);
    }
    client->worker[0] = -1;
    if (client->semaphore[0] != -1) {
        DeleteSema(client->semaphore[0]);
    }
    client->semaphore[0] = -1;
    if (client->semaphore[1] != -1) {
        DeleteSema(client->semaphore[1]);
    }
    client->semaphore[1] = -1;
    if (client->semaphore[2] != -1) {
        DeleteSema(client->semaphore[2]);
    }
    client->semaphore[2] = -1;
    if (client->semaphore[3] != -1) {
        DeleteSema(client->semaphore[3]);
    }
    client->semaphore[2] = -1;
    return 0;
}
