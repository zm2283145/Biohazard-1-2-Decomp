// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_7_f2.c */
/* More File 2 versions of shared functions that differ from File 1 in shape: motion event schedules, action choices,
   the resource action block test, the room record pass and the child render work. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
s32 func_005F1230(Thing *t);
void func_005F0DD0(Thing *t);

/* Picks the next action when the character has a target: an idle or roaming step while its score for the target is
   below 250, else a new target step. */
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005F0DD0(t);
        return;
    }
    if ((u8)t->unkC25 == 2) {
        if (t->unkBF8[(u8)t->unkC25][0] < 0xFA) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            return;
        }
    } else {
        if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 0xFA) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            return;
        }
    }
    if (func_005F1230(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005F0DD0(t);
        t->unkC36 = 1;
    }
}
