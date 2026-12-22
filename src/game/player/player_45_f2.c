// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_45_f2.c */
/* Player. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect.h"
#include "options.h"
#include "item.h"

extern u8 D_0071A069[][0x60];
void reroll_actor_step(Thing *t);
s32 choose_response_action(Thing *t);
void func_0062E560(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
u8 Enemy_IsHiddenFromPlayer(Thing *t, s8 p);
f32 Thing_MeasurePlayerDistance(Thing *t, s8 p);
f32 Thing_MeasureNpcDistance(Thing *t, s8 n);
u8 func_0057B240(Thing *t, DrawObjFull *o, s32 range);
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o, u8 what);
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *o);
s32 serialize_actor_state_message_candidate(void *o, s32 kind);

/* Tells whether a related actor may start interacting with character p: it must be in range and view, not blocked, and
   either close and flagged or not hidden by the cached target check.
   File 2 only. */
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, DrawObjFull *p, u32 range, s32 a, f32 far) {
    f32 d;

    if (t == NULL || p == NULL) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (p->status & 0x8DC8) {
        return 0;
    }
    switch (p->motionKind) {
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xD:
    case 0x2B:
        return 0;
    }
    if (Char_IsOutOfGame(p, 0)) {
        return 0;
    }
    if (test_actor_category_two_substate_forty_one_candidate(p)) {
        return 0;
    }
    if (range == 0) {
        return 0;
    }
    switch (p->type) {
    case 0:
        d = Thing_MeasurePlayerDistance(t, p->kind);
        break;
    case 1:
        d = Thing_MeasureNpcDistance(t, p->kind);
        break;
    default:
        d = flvecCalcDistance(t->pos, p->pos);
        break;
    }
    if (far < d) {
        return 0;
    }
    if (func_0057B240(t, p, range) == 0) {
        if (!(300.0f < d) && (p->status & 0x800)) {
            return 1;
        }
        if (Enemy_IsHiddenFromPlayer(t, p->kind) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Tells whether the character cannot start the resource action `what` now: a busy status, a wrong action step, or a
   step that blocks it.
   File 2 only. */
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what) {
    s32 f = o->status;

    if (f & 0x1C0) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x20) {
        return 1;
    }
    if ((f & 0x8) && what != 2) {
        return 1;
    }
    if (o->act[1] == 0xBA) {
        return 1;
    }
    switch (what) {
    case 9:
        if (o->act[0] == 1 && o->act[1] == 0x98) {
            break;
        }
    case 1:
    case 3:
    case 6:
        if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, what) != 0) {
            return 1;
        }
        if (o->floorKind == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Reacts to the character's target: an idle or roaming step while the set is quiet or its score for the target is low,
   else the chosen response, then the approach turn and the restored phase.
   File 2 only. */
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    if (D_0071A069[t->set][0] != 0) {
        reroll_actor_step(t);
        return;
    }
    if (t->interest[(u8)t->unkC25][t->targetIndex] <= 249) {
        reroll_actor_step(t);
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if ((s8)choose_response_action(t) < 0) {
        return;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && !(t->prevAct[0] == 1 && t->prevAct[1] == 5)) {
        t->act[0] = 1;
        t->act[1] = 5;
        t->act[2] = 5;
    } else if (t->act[0] == 1 && t->act[1] == 5) {
        if (t->targetAngle < -0x800 || t->targetAngle > 0x800) {
            t->act[0] = 1;
            t->act[3] = t->act[1];
            t->act[1] = 8;
            t->act[2] = 0;
        }
    } else if (t->prevAct[0] == 1 && t->prevAct[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[2] = 10;
    }
    func_0062E560(t);
    t->tellOthers = 7;
}

/* Sets the state bit for mode 1, 2 or 4 of the character's status; mode 2 also seeds its two random countdowns (halved
   in the second room variant) and starts the effect.
   match: default first keeps the compare chain's delay slots open; the countdown is one ternary.
   File 2 only. */
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 mode) {
    switch (mode) {
    default:
        return;
    case 1:
        o->status |= 1;
        break;
    case 2:
        if (!(o->status & 2)) {
            o->status |= 2;
            o->poisonTick = gOptions.halfRate ? 0x1E : 0x3C;
            o->poisonTime = gOptions.halfRate ? ((u16)random_number(1) % 0x19C8 + 0x960) / 2
                    : (u16)random_number(1) % 0x19C8 + 0x960;
            construct_context_attached_type15_effect_with_random_counter_candidate(o);
            serialize_actor_state_message_candidate(o, 0xE);
        }
        break;
    case 4:
        o->status |= 4;
        break;
    }
}
