/* FILE 1 ONLY | game > scripts > scripts_15_f1.c */
/* GAME.BIN (File 1 only): script ops that queue a request on the selected player record. */

#include "common.h"
#include "gamedecl.h"

/* A player record (0x10E0 bytes, D_00476DD0) as the request ops see it: a queued request, its argument and
   parameter. */
typedef struct {
    u8 unk0[0xAD4];
    u8 request;
    u8 requestArg;
    u16 requestParam;
    u8 unkAD8[0x10E0 - 0xAD8];
} PlayerRequest;

extern PlayerRequest D_00476DD0[];

/* Script command: queues a request with an argument for the selected player actor. */
s32 script_op_queue_selected_actor_request(u32 *args) {
    u8 v = args[0];
    s32 n = D_0048BF7D[0];

    D_00476DD0[n].request = 1;
    D_00476DD0[n].requestArg = v;
    D_00476DD0[n].requestParam = 0xFFFF;
    return 0;
}

/* Script command: queues a request with an argument and a parameter for the selected player actor. */
s32 script_op_queue_selected_actor_parameter(u32 *args) {
    u8 v = args[0];
    s32 n = D_0048BF7D[0];

    D_00476DD0[n].request = 1;
    D_00476DD0[n].requestArg = v;
    D_00476DD0[n].requestParam = args[1];
    return 0;
}
