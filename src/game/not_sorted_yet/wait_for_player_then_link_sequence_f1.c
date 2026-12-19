/* FILE 1 ONLY | game > not sorted yet > wait_for_player_then_link_sequence_f1.c */
/* GAME.BIN: what interrupts and dispatches the players' actions, enemies that hide or take over a pose from another
   player, enemy routes between rooms, two waiting screens, effects and loading. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"

extern DrawObjFull gPlayers[];
extern u32 gEventFlags[];
extern u32 D_0048AC18[];
void activate_actor_animation_track_banks(DrawObjFull *o);
void select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(Thing *t, s32 a);
void dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(Thing *t);

/* Waits until a player enters step 0xD7 or 0xD8 and takes hold of them (action 2 step 0); without one, event flag
   0x8000000 starts action 2 step 1.
   File 1 only. */
void wait_for_actor_states_d7_d8_then_link_model_sequence_or_start_global_fallback(Thing *t) {
    DrawObjFull *p;

    if (D_0048AC18[0] & 0x4000000) {
        t->visible = 0;
    } else {
        t->visible = 1;
    }
    for (p = gPlayers; p < &gPlayers[4]; p++) {
        if (p->act[0] == 1 && (p->act[1] == 0xD7 || p->act[1] == 0xD8)) {
            t->visible = 1;
            t->target = p;
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0;
            select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(t, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            dispatch_linked_sequence_or_timed_fallback_by_secondary_byte(t);
            return;
        }
    }
    if (gEventFlags[0] & 0x8000000) {
        t->act[0] = 2;
        t->act[1] = 1;
        t->act[2] = 0;
        t->timer1 = 0x88;
        t->timer2 = 0x41;
        select_linked_sequence_motion_with_signed_selector_and_zero_blend_arguments(t, 2);
    }
}
