// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > targeting > player_choice_f1.c */
/* Angles, distances and choosing who to attack: picking a player target and scoring a visible target. */

#include "common.h"
#include "enemy_targeting_f1.h"

#define TARGET_PLAYERS ((DrawObjFull *)D_00476DD0)

/* Picks a player target in t->unkBB6 order, or locks onto a close unflagged player when unkC32 is 0. */
void Enemy_PickBestPlayer(Thing *t, s16 range) {
    s8 ok[4];
    s16 i;
    s16 j;
    DrawObjFull *player;
    f32 dist;

    for (i = 0; i < 4; i++) {
        ok[i] = 0;
    }
    if (t->unkC32 == 0) {
        for (i = 0; i < 4; i++) {
            ok[i] = func_00604690((DrawObjFull *)t, t->unkBB6[i]);
            player = &TARGET_PLAYERS[t->unkBB6[i]];
            if (ok[i] == 1) {
                dist = Thing_MeasurePlayerDistance(t, t->unkBB6[i]);
                dist -= (f32)(u32)D_006FB590[t->kind];
                if (!(100.0f < dist)) {
                    if (!(player->unkBA0 & 0x20000000)) {
                        D_0023BEEC = 0;
                        D_0023BEF0 = t->unkBB6[i];
                        for (j = 0; j < 4; j++) {
                            t->interest[0][j] = 0;
                        }
                        t->interest[0][D_0023BEF0] = 0x1FFF;
                        return;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (ok[i] != -1) {
            switch (ok[i]) {
            case 0:
                ok[i] = func_00604690((DrawObjFull *)t, t->unkBB6[i]);
                if (ok[i] == -1) {
                    break;
                }
                /* fallthrough */
            case 1:
            default:
                player = &TARGET_PLAYERS[t->unkBB6[i]];
                if (range < t->interest[0][t->unkBB6[i]]) {
                    D_0023BEE8 = player->unk38[1] - t->pos[1];
                    if (D_0023BEE8 < 0.0f) {
                        D_0023BEE8 = D_0023BEE8 * -1.0f;
                    }
                    if ((t->enemyFlags & 0x40) || D_0023BEE8 < 170.0f) {
                        D_0023BEEC = 0;
                        D_0023BEF0 = t->unkBB6[i];
                        return;
                    }
                }
                break;
            }
        }
    }
}

/* Updates t's interest in target from proximity, sight cone and close range, or decays it when unseen. */
void Enemy_ScoreTargetInView(Thing *t, Thing *target, f32 c, u32 a, f32 d, f32 *bonePos, u8 group, u8 slot) {
    f32 dist;
    s16 bonus;
    s16 ang;

    dist = Thing_MeasurePlayerDistance(t, target->kind);
    if (dist <= 800.0f) {
        if ((bonus = D_006DC770[((TargetBonusView *)target)->bonusRow]) != 0) {
            t->interest[group][slot] += bonus * D_0071A030[t->set].unk5B[1];
            if (t->interest[group][slot] > 0x1FFF) {
                t->interest[group][slot] = 0x1FFF;
            }
        }
    }
    if (read_cached_target_auxiliary_byte_unless_actor_flag10_candidate((DrawObjFull *)t, target->kind) == 0 &&
        !(c < dist) &&
        (u8)test_actor_category_two_substate_forty_one_candidate((DrawObjFull *)target) == 0 &&
        !(((DrawObjFull *)target)->unkBA0 & 0x20000000)) {
        ang = compute_signed_horizontal_bearing_to_float_target_via_normalized_dot_candidate(
            t, target->pos[0], target->pos[2]);
        if ((u16)((u16)ang + (u16)(a >> 1)) <= a) {
            func_00605140(t, (DrawObjFull *)target, (u32)dist, t->unkC89, group, slot, 1.0f);
            if ((u8)t->unkC23 & (group + 1)) {
                if (D_0023BF08 < target->hp) {
                    D_0023BF00 = group;
                    D_0023BEFC = slot;
                    D_0023BF08 = target->hp;
                }
                if (D_0023BF04 > target->hp) {
                    D_0023BEF8 = group;
                    D_0023BEF4 = slot;
                    D_0023BF04 = target->hp;
                }
            }
        } else if (!(d < dist)) {
            func_00605140(t, (DrawObjFull *)target, (u32)dist, t->unkC89, group, slot, 2.0f);
        } else {
            decay_group_slot_score_by_divisor_selected_step_candidate(t, (u32)dist, t->unkC8A, group, slot);
        }
    } else {
        decay_group_slot_score_by_divisor_selected_step_candidate(t, (u32)dist, t->unkC8A, group, slot);
    }
}
