// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > find_floor_of_room_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Which floor of the map a room is on.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "map_state.h"
#include "find_floor_of_room.h"
#include "enums/scenario.h"

#ifdef VERSION_F2
/* Returns 1 in the Underbelly scenario's room 4 when the local player is Jim (character 2), else 0. The map asks each
   frame (Map_RunScreen, Map_DrawScreen): there the floor buttons do nothing.
   match: static, though other files call it too; the original has it in one file with find_floor_of_room.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static s32 is_jim_in_underbelly_room_4(void) {
    if (gOptions.scenario == SCENARIO_UNDERBELLY && gOptions.room == 4 && gPlayers[gGamePlayerNo[0]].character == 2) {
        return 1;
    }
    return 0;
}
#endif

/* Whether a room of the map is the given one.

   Games: Both games.
   Versions: Japanese. */
static inline s32 is_room(MapRoom *r, u8 room) {
    return r->id == room;
}

/* Finds which floor of the map a room is on, given a height y (game units): it looks only at floors lower than the
   floor above y, and gives the first of them whose parts include the room. Out: the floor, or -1 when none. Runs when
   the map opens and when a room or a character is placed on the map (open_map_view, list_room_map_parts,
   find_npc_floor).

   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 find_floor_of_room(u8 room, s16 y) {
    MapState *st = &gMapScreen;
    u32 i;
    s32 k;
    s32 n;
    s16 above;
    u32 next;
    MapFloor *f;
    MapFloor *floors;
    MapPart *part;

#ifdef VERSION_F2
    if (is_jim_in_underbelly_room_4()) {
        return 11;
    }
#endif
    for (i = 0; i < st->nfloors; i++) {
        floors = st->floors;
        f = &floors[i];
        if (VER(1, f->level != 0xFF) /* File 2: on a level */ && i != st->nfloors - 1) {
            next = i + 1;
            floors = &floors[next];
            above = floors->height;
            if (floors->group == f->group) {
                if (y >= above) {
                    continue;
                }
            }
        }
        part = (MapPart *)MAP_FILE_AT(f->parts);
        n = f->nparts;
        for (k = 0; k < n; part++, k++) {
            if (is_room(&st->rooms[part->room], room)) {
                return i;
            }
        }
    }
    return -1;
}
