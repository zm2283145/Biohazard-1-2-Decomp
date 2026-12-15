/* BOTH GAMES | game > game flow > game setup > game_setup_6.c */
/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool D_003E8230, placed
   from the 64 NPC records D_003614F0. */

#define D_0023AE88_IS_ARRAY
#define ROOM_ENTITY_ID_IS_INT
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
void compact_resource_heap_around_two_parameterized_load_calls_candidate(u8 slot, u8 model, u8 a, u8 b);
void func_001D50F0(u8 slot, u8 model, u8 a);
void send_room_member_op(u8 slot, u8 model, u8 a, u8 b);

/* NPC slot's model (and its held item's). */
void compact_resource_heap_around_two_parameterized_load_calls_candidate(u8 slot, u8 model, u8 a, u8 b) {
    flCompact();
    func_001D50F0(slot, model, a);
    send_room_member_op(slot, model, a, b);
    flCompact();
}
