/* FILE 2 ONLY | game > game flow > game_flow_8_f2.c */
/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#ifdef NON_MATCHING

/* Marks the actor as resting in the given mode: its action bytes are cleared when the mode changes. */
static void set_resting_mode(ActorSaved *a, u8 mode) {
    if (a->unkFD3 != mode) {
        a->act[0] = 0;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unkFD4 = 0;
    }
    a->unkFD3 = mode;
    a->visible = 1;
}

extern f32 D_006FD8E0[3];
void Npc_WalkTo(ActorSaved *a, f32 *to);
f32 Char_GetDistance(ActorSaved *a, f32 *pos);
void advance_actor_6d6de0_scenario_sequence_clear_substates(ActorSaved *a);

/* REWRITE | 46 words off (59 vs 70) | confidence high | next: the original copies the target vector with an 8-byte move and a word; keep it in a local array and copy it to the actor first.
   Walks the actor towards a fixed scenario position; within 20 units of it, sets its facing and rest mode 13 and goes to the next step of the scenario sequence. */
void tick_actor_6d6de0_approach_fixed_scenario_position_candidate(ActorSaved *a) {
    f32 target[3];

    target[0] = D_006FD8E0[0];
    target[1] = D_006FD8E0[1];
    target[2] = D_006FD8E0[2];
    a->goalPos[0] = target[0];
    a->goalPos[1] = target[1];
    a->goalPos[2] = target[2];
    Npc_WalkTo(a, target);
    if (!(a->flags & 0x08000000)) {
        set_resting_mode(a, 1);
    }
    if (Char_GetDistance(a, a->goalPos) < 20.0f) {
        a->restoreYaw = 0x5780;
        a->unkFE8 = 1;
        if (!(a->flags & 0x08000000)) {
            set_resting_mode(a, 0xD);
        }
        advance_actor_6d6de0_scenario_sequence_clear_substates(a);
    }
}
#endif
