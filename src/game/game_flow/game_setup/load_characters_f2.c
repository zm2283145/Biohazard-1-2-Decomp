// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > game setup > load_characters_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's loading of what the characters of a scenario need. */

#include "common.h"
#include "options.h"
#include "actor_f2.h"
#include "load_characters_f2.h"

/* Loads the models of the characters and what they share: the players' motions, the scenario's own motions, effects,
   textures and object models. Memory is packed together between the steps.
   File 2 only. */
void Scenario_LoadCharacterModels(void) {
    DrawObjFull *o;
    s32 i;

    for (o = gPlayers, i = 0; i < D_0023BE14; i++, o++) {
        CharModel_EnsureSlot(i, o);
        if (gOptions.useArchives == 0) {
            if (Character_LoadDataBlock(o, 0, ((ActorF2 *)o)->set)) {
                func_00347580(o, o->kind);
            }
        }
    }
    flCompact();
    load_common_player_motion_once();
    load_npc_motion_table_if_allowed(gOptions.scenario);
    flCompact();
    load_scenario_effects();
    flCompact();
    load_room_object_textures(gOptions.scenario);
    load_object_model_with_pictures(gOptions.scenario);
    flCompact();
}
