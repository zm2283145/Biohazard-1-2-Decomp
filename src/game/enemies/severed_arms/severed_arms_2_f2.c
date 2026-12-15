/* FILE 2 ONLY | game > enemies > severed arms > severed_arms_2_f2.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_006BBB60(Thing *t, s32 a, s32 b);
void func_006CBA10(Thing *t);

/* Sets the actor's byte 0x32 to 0xFF and, when the animation ends, puts it in action 3 and clears flag 0x2000. */
void func_006CB750(Thing *t) {
    t->unk32 = 0xFF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        func_006BBB60(t, 3, 0);
        t->unkC94 &= ~0x2000;
    }
}

/* Saves the actor's action and moves it to the given action and substate with fresh counters. */
void func_006BBB60(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006CBA10(t);
    t->unkC36 = 1;
}
