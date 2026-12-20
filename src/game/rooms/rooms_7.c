// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > rooms > rooms_7.c */
/* GAME.BIN: the game's object pools. Most are an array of objects, a table of pointers to them and
   three counters (in use, free, and a third) that start empty. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0[0x14];
    s32 unk14;
    u8 unk18[0x40 - 0x18];
} Obj40b;
extern Obj40b gRoomNavNodes[0x20];    /* the route nodes (navnodes.c) */

/* Clears the 32 route point records, marks each one's link as unset and resets the count.
   Both games. */
void reset_runtime_route_point_records_and_count_candidate(void) {
    s8 i;

    memset(gRoomNavNodes, 0, sizeof(gRoomNavNodes));
    for (i = 0; i < 32; i++) {
        memset(&gRoomNavNodes[i].unk14, -1, 4);
    }
    gNavNodeCount = 0;
}
