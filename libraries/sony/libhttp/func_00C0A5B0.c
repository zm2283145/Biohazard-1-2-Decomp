// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C0A5B0.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPLibCleanUp: stops the client's threads and closes an open connection.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0A5B0.c. */

/* the shared headers below still use these donor placeholders */
#define func_00C09FD0 sceHTTPLibCleanUpThreads
#define func_00C0A5B0 sceHTTPLibCleanUp
#include "http/client_state.h"

extern s32 sceHTTPClose(HttpClient *client);

// src: PES6 src/overlays/https/func_00C0A5B0.c func_00C0A5B0
s32 sceHTTPLibCleanUp(HttpClient *client) {
    sceHTTPLibCleanUpThreads(client);
    if (client->socket != -1 || client->firstThread != -1 || client->secondThread != -1) {
        sceHTTPClose(client);
    }
    return 0;
}
