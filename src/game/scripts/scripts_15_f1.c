/* FILE 1 ONLY | game > scripts > scripts_15_f1.c */
/* GAME.BIN (File 1 only): script ops that queue a request on the selected player record. */

#include "ver.h"
#include "common.h"
#include "gamedecl.h"

/* A player record (0x10E0 bytes, gPlayers) as the request ops see it: a queued request, its argument and
   parameter. */
typedef struct {
    u8 unk0[0xAD4];
    u8 request;
    u8 requestArg;
    u16 requestParam;
    u8 unkAD8[CHARACTER_SIZE - 0xAD8];
} PlayerRequest;

extern PlayerRequest gPlayers[];

/* script_op_queue_selected_actor_request: room script command, queue selected actor request.
   Script command: queues a request with an argument for the selected player actor.
   File 1 only. */
s32 script_op_queue_selected_actor_request(u32 *args) {
    u8 v = args[0];
    s32 n = gGamePlayerNo[0];

    gPlayers[n].request = 1;
    gPlayers[n].requestArg = v;
    gPlayers[n].requestParam = 0xFFFF;
    return 0;
}

/* script_op_queue_selected_actor_parameter: room script command, queue selected actor parameter.
   Script command: queues a request with an argument and a parameter for the selected player actor.
   File 1 only. */
s32 script_op_queue_selected_actor_parameter(u32 *args) {
    u8 v = args[0];
    s32 n = gGamePlayerNo[0];

    gPlayers[n].request = 1;
    gPlayers[n].requestArg = v;
    gPlayers[n].requestParam = args[1];
    return 0;
}
