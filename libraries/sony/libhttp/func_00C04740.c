// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libhttp > func_00C04740.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp).
   sceHTTPDestroy: shuts the client down and frees its addresses, headers, buffer, response and itself.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C04740.c. */

/* the shared headers below still use these donor placeholders */
#define func_00C07798 sceHTTPFreeURI
#define func_00C07CB8 sceHTTPFreeHeaderList
#define func_00C0A5B0 sceHTTPLibCleanUp
#define func_00C0B7D0 xfree
#include "http/client_state.h"

extern s32 sceHTTPCleanUpResponse(HttpClient *client);

// src: PES6 src/overlays/https/func_00C04740.c func_00C04740
s32 sceHTTPDestroy(HttpClient *client) {
    sceHTTPLibCleanUp(client);
    client->active = 0;
    client->state = 0;
    sceHTTPFreeURI(client->addresses);
    client->addresses = 0;
    sceHTTPFreeURI(client->proxyAddresses);
    client->proxyAddresses = 0;
    sceHTTPFreeHeaderList(client->headers);
    client->headers = 0;
    if (client->buffer && !(client->flags & 2)) {
        xfree(client->buffer);
    }
    client->buffer = 0;
    client->bufferSize = 0;
    sceHTTPCleanUpResponse(client);
    if (client->allocation) {
        xfree(client->allocation);
    }
    xfree(client);
    return 0;
}
