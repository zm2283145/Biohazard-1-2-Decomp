// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > game flow > game_flow_2.c */
/* The room's things: the enemies (and such) its enemy sets place, from the pool D_003FFCA0. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

/* The same as advance_room_route_script_phase_and_clear_local_subphase_state_candidate. */
void advance_actor_6d6de0_scenario_sequence_clear_substates(void *o) {
    FIELD(o, u8, VER(0xFD0, 0xFEC)) = 0;
    FIELD(o, s32, VER(0x1150, 0x1168))++;
    FIELD(o, u8, VER(0xFD2, 0xFEE)) = 0;
    FIELD(o, u8, VER(0xFD3, 0xFEF)) = 0;
}
