/* BOTH GAMES | game > enemies > severed arms > severed_arms_take_hit.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "severed_arms.h"
#include "ver.h"

s16 func_00346C50(const f32 *a, const f32 *b);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 step);

/* Resolves hit damage on the severed arms, interrupts any active grab, plays a hit sound, and starts the reaction or
   knockdown.
   Both games. */
s32 SeveredArms_TakeHit(Thing *t, s32 unused) {
    DrawObjFull *attacker;
    u8 death;

    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (attacker != NULL && (attacker->type == 0 || attacker->type == 1)) {
            ((Thing *)attacker)->grabAnswer = 6;
        }
    }
    if (attacker != NULL) {
        t->hitWhere = (((func_00346C50(t->pos, attacker->pos) - t->rot[1]) & 0xFFFFU) + 0x4000 & 0xFFFFU) >> 15;
    } else {
        t->hitWhere = 0;
    }
    gHitEffects[t->hitKind](t, 0x3B);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(attacker);
    }
    death = Enemy_ApplyHitDamage(t, attacker, 1000);
    if (death == 2) {
        death = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    request_spatial_actor_sound_bank12(t, (s32)random_number(1) % 2 + 48, 0);
    if (t->act[0] == 2) {
        t->contactFlags |= 1;
        switch (t->act[1]) {
        case 1:
            if (t->act[2] < 5) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                    t->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                if (death) {
                    enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(t);
                } else {
                    enter_actor_6edec0_primary_three_and_classify_byte140_candidate(t);
                }
            } else if (death) {
                enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(t);
            } else {
                Knockback_StartRandomPair(
                    D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
            }
            break;
        default:
            if (death) {
                enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(t);
            } else {
                enter_actor_6edec0_primary_three_and_classify_byte140_candidate(t);
            }
            break;
        }
    } else if (t->act[0] == 3) {
        Knockback_StartRandomPair(
            D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
    } else if (t->act[0] == 4) {
        Knockback_StartRandomPair(
            D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
    } else if (death) {
        enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(t);
    } else {
        enter_actor_6edec0_primary_three_and_classify_byte140_candidate(t);
    }
    if (death == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(t, 0);
        gEnemySetsDead[t->set * 0x60] = 1;
    }
    return 1;
}
