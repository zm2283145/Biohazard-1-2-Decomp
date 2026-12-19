/* BOTH GAMES | online > connection > netdev_rpc_init.c */
/* Network devices: initialises the CpInet RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/netdev09.c. */
#include "capcom/types_4.h"

typedef struct {
    u8 unk0[0x24];
    void *serve;
} SifRpcClient;

int CpInetInitialize();
int sceSifBindRpc(SifRpcClient *client, int id, int mode);

/* Binds client to the IOP's RPC server id, retrying until the server is there.
   match: the original stores 0x10000 in a volatile on the stack, reads it back and stores 0: what is left of a wait
   between tries.
   Both games. */
// src: MH1 0x00233940
void bind_rpc_blocking(SifRpcClient *client, int id) {
    volatile int i;

    for (;;) {
        if (sceSifBindRpc(client, id, 0) >= 0 && client->serve != 0) {
            break;
        }
        i = 0x10000;
        i *= 0;
    }
}

/* rpc_initialize: remote call (RPC) initialize.
   Starts the network library.
   Both games. */
// src: MH1 0x002339E0
int rpc_initialize(void) {
    CpInetInitialize();
    return 0;
}
