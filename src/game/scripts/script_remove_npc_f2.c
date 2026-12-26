// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > scripts > script_remove_npc_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Two small steps of File 2's scripts. */

#include "common.h"
#include "script_remove_npc_f2.h"

/* Sets one of the marks a place has in the state of the game: a bit of its own byte, places counted from 1.
   File 2 only. */
void Game_SetPlaceMark(PlaceMarkArgs *args) {
    GamePlaceMarks *g = &gGame;
    s32 row;
    u16 mask = 1 << args->bit;
    row = args->area - 1;

    if ((args->area - 1) < 0) {
        row = 0;
    }
    g->bits[row] &= ~mask;
    g->bits[row] |= mask;
}

/* Script step: takes an NPC out of the room and out of the list.
   File 2 only. */
s32 Script_RemoveNpc(u32 *op) {
    u32 id = *op++;
    s32 i;
    NpcRecordId *r;

    if (id >= 0xC8) {
        id = gRoomNpcIds[id] + 0xC8;
    }
    if (func_00663960(id, *op)) {
        for (i = 0, r = gNpcRecords; i < 64; i++, r++) {
            if (r->id == id) {
                unregister_first_room_actor_matching(1, i);
                break;
            }
        }
    }
    return 0;
}
