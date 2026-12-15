/* BOTH GAMES | game > game flow > game_flow_3.c */
/* GAME.BIN: small functions of the actors, rooms and scripts. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

void EvFlag_PutAsOurs(s32 id, s32 on);
void advance_actor_6d6de0_scenario_sequence_clear_substates(Npc *n);
void save_actor_6d6de0_transform_and_sequence(void);

/* When byte 0xFCC is 0, sets event flag 0x7A, advances the NPC's scenario sequence and saves where it stands. */
/* match: the save takes the NPC as its argument but is called without one, as in the original. */
void finish_actor_6d6de0_scenario_sequence(Npc *n) {
    if ((s8)n->unkFCC == 0) {
        EvFlag_PutAsOurs(0x7A, 1);
        advance_actor_6d6de0_scenario_sequence_clear_substates(n);
        save_actor_6d6de0_transform_and_sequence();
    }
}
