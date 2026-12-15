/* FILE 2 ONLY | game > enemies > caterpillar > caterpillar_f2.c */
/* The giant caterpillar (enemy type 10), File 2's own version.
 *
 * a->act[0] is its action, a->act[1] the step of that action and a->act[2] where in the step it is (0xFF: just begun,
 * the other players are still to be told). Its actions (D_0073C5D0) and the steps that are in this file:
 *
 *   action 0  func_00698920
 *   action 1  func_006994A0, steps 3 and 4 func_0069AFA0
 *   action 2  func_0069CA00, steps 0 and 1 func_0069CA20, 4 func_0069D7C0, 5 and 6 func_0069CBC0
 *   action 3  step 0 func_0069DA20, 3 func_0069DBC0
 *   action 4  func_0069DFC0, dying
 *   action 6  func_00698D50
 *   action 7  func_0069E300, gliding to the pose another machine sent
 *   action 8  func_0069E1F0, hidden */

#include "common.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "options.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"
#include "actord.h"
#include "actorm.h"
#include "ver.h"
#include "zone.h"

extern void (*jtbl_249FB0)(Thing *t);
extern void (*jtbl_249FB8)(Thing *t);

extern EnemySet D_0071A030[];
extern u8 D_24B1D0;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_0069E9E0(ActorF2 *a, s32 x);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 func_0069F7A0(ActorF2 *a, f32 range);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorF2 *a, s32 action);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(f32 *out, s32 node);
extern void (*jtbl_0073C600[])(Thing *t);
extern void (*jtbl_0073C630[])(Thing *t);
extern ActorF2 *D_24B1F4;       /* its target */
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
extern ActorF2 *D_24B1F0;
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
void EvFlag_PutAsOurs(s32 id, s32 on);
void or_primary_animation_track_flags_82(ActorF2 *a);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(ActorF2 *a, s32 kind);
void Player_CountHit(ActorF2 *o);
void bind_cached_target(ActorF2 *a, u8 target);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(ActorF2 *a, u8 kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);

/* match: an identity inline, so that the divisor is read first, as in the original. */
static inline s16 S16Val(s16 v) {
    return v;
}
extern u8 D_00476DD0[];
extern s16 D_24B200;
extern u8 D_24B1F8;
extern s16 D_249FC8[4];
extern u8 D_0073C790[];
f32 Thing_MeasurePlayerDistance(ActorF2 *t, s8 p);
s32 func_0069F590(ActorF2 *a);
s32 func_00611900(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
s32 func_0069F620(ActorF2 *a);
s32 Thing_IsInView(ActorF2 *a, f32 *pos, s32 range);
extern u8 D_0073C8D0[][4];
extern u8 D_0073C893[];
extern u8 D_0073C890[][4];
extern s16 D_0073C524[];
extern u8 D_0073C928[];
void activate_actor_animation_track_banks(ActorF2 *a);
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(ActorF2 *a, s16 motion,
                                                                                         s32 blend, f32 start);
void apply_three_signed_angles_to_selected_model_node_matrix40(Thing *t, u8 node, s16 *ang);

/* An entry of a wait record: a flag at 0x24, a value at 0x25 and a timer at 0x26. */
typedef struct {
    u8 pad0[0x24];
    u8 active; /* 0x24 */
    u8 value; /* 0x25 */
    s8 timer; /* 0x26 */
} WaitRec;

/* Action 0: runs the step. */
void func_00698920(Thing *t) {
    (&jtbl_249FB0)[t->act[1]](t);
}

/* Action 6: runs the step. */
void func_00698D50(Thing *t) {
    (&jtbl_249FB8)[t->act[1]](t);
}

/* Waits until its set starts and then as many seconds as the set says, plays motion 0xA and then 0x10, and calls
   func_0069E9E0 when that ends or a player is within 400 from frame 24 on. A sub-step of 0xFF waits for the set and
   tells the other players; 0 skips that. */
void func_00698D70(ActorF2 *a) {
    a->unk546 = 7;
    a->unkCB0 |= 0x201;
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->unkD89 = 1;
    switch (a->act[2]) {
    case 0xFF:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (D_0071A030[a->unkBB0].unk2E != 0) {
            a->act[2] = 1;
            a->unkC = 0x3C / D_24B1D0 * D_0071A030[a->unkBB0].unk41;
            D_0071A030[a->unkBB0].unk2A = 0;
            a->unkC48 = 0;
            Nav_GetNodePos(a->unkC60, flGetHierarchySI(a->pos, -1) & 0xFF);
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x5A);
        }
        break;
    case 0:
        a->act[2]++;
        a->unkC = 0x3C / D_24B1D0 * D_0071A030[a->unkBB0].unk41;
        D_0071A030[a->unkBB0].unk2A = 0;
        a->unkC48 = 0;
        break;
    case 1:
        if (--a->unkC < 0) {
            a->act[2]++;
            func_0069F480(a, 0xA, 0, 0.0f, 10.0f);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            a->act[2]++;
            func_0069F480(a, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 24.0f) != 0) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}

/* Action 1: runs the step. */
void func_006994A0(Thing *t) {
    jtbl_0073C600[t->act[1]](t);
}

/* Whether it should let go of its target: a player or NPC that is out of the game, poisoned (status 8), has status
   0x400 or 0xA in byte 0x54B; with any other target, whether its own byte at 0xC4A is 0. */
s32 func_0069AE70(ActorF2 *a) {
    ActorF2 *player;

    player = D_24B1F4;
    switch (player->type) {
    case 0:
    case 1:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = D_24B1F4;
            if (!(player->unkBB8 & 0x400)) {
                if (player->unk54B != 0xA && !(player->unkBB8 & 8)) {
                    break;
                }
            }
        }
        return 1;
    default:
        if (a->unkC4A == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The opposite of func_0069AE70 for a player or NPC: 1 while the target is in the game and none of that holds. With
   any other target, the enemy's own byte at 0xC4A. */
u8 func_0069AF10(ActorF2 *a) {
    ActorF2 *player;

    player = D_24B1F4;
    switch (player->type) {
    case 0:
    case 1:
        if (Char_IsOutOfGame(player, 0) == 0) {
            player = D_24B1F4;
            if (!(player->unkBB8 & 0x400)) {
                if (player->unk54B != 0xA && !(player->unkBB8 & 8)) {
                    return 1;
                }
            }
        }
        break;
    default:
        return a->unkC4A;
    }
    return 0;
}

/* Action 1, steps 3 and 4. Finishes its motion, plays 0xE, 9 and 0x10 one after the other (it is put at height 400
   for the last) and goes on to action 1, step 8 when that ends or a player is within 400 from frame 24 on. */
void func_0069AFA0(ActorF2 *a) {
    a->unk546 = 7;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0xFF:
        a->unkC54 = 0x40;
    case 0:
        a->unkC9E = 1;
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            a->act[2] = 1;
            a->unk115 |= 1;
            or_primary_animation_track_flags_82(a);
            func_0069F480(a, 0xE, 0, 14.0f, 10.0f);
        }
        a->unkD87--;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (!(a->unk1E4 < 20.0f)) {
            a->act[2]++;
            func_0069F480(a, 9, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            a->act[2]++;
            a->pos[1] = 400.0f;
            func_0069F480(a, 0x10, 0, 0.0f, 0.0f);
        }
        if (!(a->unk1E4 < 26.0f)) {
            a->unkBBD = 1;
            a->unk546 = 1;
            a->unk32 = 0xFF;
        }
        break;
    case 3:
        a->unk32 = 0xFF;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 24.0f) != 0) {
            a->act[0] = 1;
            a->act[1] = 8;
            a->act[2] = 0xFF;
            a->act[3] = 0;
        }
        break;
    }
}

/* Starts action 1, step 4, facing the heading kept at 0xD78. */
void func_0069C590(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 4;
    a->act[2] = 0xFF;
    a->act[3] = 0;
    a->rot[1] = a->unkD78;
}

/* Whether its points at 0xD30 and 0xC60 are the same. */
u8 func_0069C5C0(ActorF2 *a) {
    if (((ActorAltF2 *)a)->unkD30[0] != a->unkC60[0]) {
        return 0;
    }
    if (((ActorAltF2 *)a)->unkD30[1] != a->unkC60[1]) {
        return 0;
    }
    return ((ActorAltF2 *)a)->unkD30[2] == a->unkC60[2];
}

/* Whether it faces within 0x2000 of the heading at 0xD78 and stands between z 1475 and 1505. */
s32 func_0069C620(ActorF2 *a) {
    u16 centre;
    u16 heading;
    f32 z;

    centre = a->unkD78;
    heading = a->rot[1];
    if (heading >= centre - 0x2000 && heading <= centre + 0x2000) {
        z = a->pos[2];
        if (!(z < 1475.0f) && z <= 1505.0f) {
            return 1;
        }
    }
    return 0;
}

/* Action 2: runs the step. */
void func_0069CA00(Thing *t) {
    jtbl_0073C630[t->act[1]](t);
}

/* Action 2, steps 0 and 1. An attack: plays motion 0xD or 0x12 until it ends or, from frame 56 on, a player is within
   400. With a player that near it calls func_0069E9E0 at once, otherwise it idles for a second first. */
void func_0069CA20(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->unk115 |= 1;
        func_0069F480(a, a->act[1] * 5 + 0xD, 0, 10.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 56.0f) != 0) {
            a->act[2]++;
            if (func_0069F7A0(a, 56.0f) != 0) {
                ((ActorAltF2 *)a)->unkD80 = 0x3C;
                func_0069E9E0(a, 1);
            } else {
                a->unkE = 0x3C / D_24B1D0;
                func_0069F480(a, 0, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            ((ActorAltF2 *)a)->unkD80 = 0x3C;
            func_0069E9E0(a, 1);
        }
        break;
    }
}

/* Action 2, steps 5 and 6. A double attack: plays motions 0xD and 0x12, step 6 the other way round, cutting each
   short when a player is within 400 from frame 50 or 54 on. It ends as steps 0 and 1 do. */
void func_0069CBC0(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->unk115 |= 1;
        func_0069F480(a, a->act[1] == 5 ? 0xD : 0x12, 0, 10.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 50.0f) != 0) {
            a->act[2]++;
            func_0069F480(a, a->act[1] == 6 ? 0xD : 0x12, 0, 12.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 54.0f) != 0) {
            a->act[2]++;
            if (func_0069F7A0(a, 54.0f) != 0) {
                ((ActorAltF2 *)a)->unkD80 = 0x3C;
                func_0069E9E0(a, 1);
            } else {
                a->unkE = 0x3C / D_24B1D0;
                func_0069F480(a, 0, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            ((ActorAltF2 *)a)->unkD80 = 0x3C;
            func_0069E9E0(a, 1);
        }
        break;
    }
}

/* Action 2, step 4. Plays motion 0xE for a frame, then 0xF. When byte 0xD82 was set meanwhile it goes to action 3,
   step 2 and may turn on the one who hit it; otherwise it plays motion 0x10 and goes to action 5 when that ends or a
   player is within 400 from frame 24 on. */
void func_0069D7C0(ActorF2 *a) {
    s16 left;

    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->unkD82 = 0;
        a->unkC = 1;
        func_0069F480(a, 0xE, 0, 0.0f, 10.0f);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        a->unk115 |= 1;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            a->act[2]++;
            func_0069F480(a, 0xF, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 2:
        a->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            if (a->unkD82 != 0) {
                a->act[0] = 3;
                a->act[1] = 2;
                a->act[2] = 0xFF;
                a->act[3] = 0;
                bind_cached_target(a, a->unkC41);
                a->unkD82 = 0;
            } else {
                a->act[2]++;
                func_0069F480(a, 0x10, 0, 0.0f, 0.0f);
                clear_active_byte_zero_for_both_actor_animation_track_banks(a);
            }
        }
        break;
    case 3:
        a->unk32 = 0xFF;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 24.0f) != 0) {
            a->act[0] = 5;
            a->act[1] = 0;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            a->unkD7E = 0x1E;
        }
        break;
    }
}

/* Action 3, step 0. Does nothing. */
void func_0069DA20(void) {
}

/* Action 3, step 3. Knocked down: plays motion 0x1A, lies in motion 0x17 for a time that depends on the difficulty,
   gets up with motion 0x18 and calls func_0069E9E0. */
void func_0069DBC0(ActorF2 *a) {
    a->unk546 |= 4;
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(a, a->kind);
    case 0xFF:
        or_primary_animation_track_flags_82(a);
        func_0069F480(a, 0x1A, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        a->unk10 = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(a, a->unkC47);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3E;
        }
        a->act[2] = 1;
        a->unkD7E = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            a->act[2]++;
            func_0069F480(a, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (--a->unk10 <= 0) {
            a->act[2]++;
            func_0069F480(a, 0x18, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            func_0069E9E0(a, 0);
        }
        break;
    }
}

/* Action 4. Dies: counts it for the player who hit it, marks its set dead and plays motions 0x16, 0x1B and 0x17.
   After a second the first variant raises event flag 0x3D. */
void func_0069DFC0(ActorF2 *a) {
    a->unk546 |= 4;
    a->unk32 = 0xFF;
    a->unk115 |= 1;
    a->unkCB0 |= 0x201;
    D_24B1F0 = (ActorF2 *)a->unk11C;
    switch (a->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(a, a->kind);
        Player_CountHit(D_24B1F0);
    case 0xFF:
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x46;
        }
        a->act[2] = 1;
        a->unkE = 0x3C / D_24B1D0;
        D_0071A030[a->unkBB0].hp = -1;
        D_0071A030[a->unkBB0].unk45 |= 1;
        func_0069F480(a, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (!(a->unk1E4 < 44.0f)) {
            a->act[2]++;
            func_0069F480(a, 0x1B, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        if (a->unk1F1 & 0x40) {
            a->act[2]++;
            func_0069F480(a, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    default:
        a->unk546 |= 1;
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
    if (--a->unkE <= 0) {
        a->unkE = 0x7530;
        if (a->unkBD2 == 0) {
            EvFlag_PutAsOurs(0x3D, 1);
        }
    }
}

/* Action 8. Hides the enemy and takes it out of play. */
void func_0069E1F0(ActorF2 *a) {
    a->visible = 0;
    a->unk546 = 0xF;
    a->unk32 = 0xFF;
    a->unkC55 = 0;
}

/* Starts action 7, the glide to the pose another machine sent. */
void func_0069E2E0(ActorF2 *a) {
    a->act[0] = 7;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Action 7. Glides to the pose another machine sent over 20 frames, then takes its position, heading, action and
   timers. */
void func_0069E300(ActorF2 *a) {
    s16 n;

    a->unk546 = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] = a->unkCC8[0] / (f32)a->unkCD4;
        a->unkCC8[1] = a->unkCC8[1] / (f32)a->unkCD4;
        a->unkCC8[2] = a->unkCC8[2] / (f32)a->unkCD4;
        a->unkCD8 = a->unkCD8 / S16Val(a->unkCD4);
        if (a->unkCE2 != 0) {
            func_0069F480(a, 3, 0, 0.0f, 10.0f);
        } else {
            func_0069F480(a, 2, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] = a->rot[1] + a->unkCD8;
        n = a->unkCD4 - 1;
        a->unkCD4 = n;
        if (n <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)a->unkCBC;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA[0];
            a->act[1] = a->unkCDA[1];
            a->act[2] = a->unkCDA[2];
            a->act[3] = a->unkCDA[3];
            a->unkC = a->unkCDE;
            a->unkE = a->unkCE0;
        }
        break;
    }
}

/* Whether it is in any action but 0 and 4. */
s32 func_0069E4B0(ActorF2 *a) {
    if (a->act[0] == 0) {
        return 0;
    }
    return a->act[0] != 4;
}

/* Looks for a player to catch: needs the timer at 0xD80 to be spent, the enemy to be ours to run and its target player
   within 200, whose place becomes its goal. Runs func_00611900 on the four players and returns its first answer with
   bit 0x8000, or 0xFFFF instead when the target's health is down to a third and a roll of 16 is below byte 0xBCD. 0
   when there is none. */
s32 func_0069E7B0(ActorF2 *a) {
    u8 *p = D_00476DD0;
    s32 res;
    ActorF2 *player;
    s16 hp;

    if (((ActorAltF2 *)a)->unkD80 != 0) {
        return 0;
    }
    if (D_24B1F4 == NULL) {
        return 0;
    }
    *(Vec3 *)a->unkC60 = *(Vec3 *)D_24B1F4->pos;
    if (!(func_0069F620(a) & 0xFF)) {
        return 0;
    }
    if (!(a->unkBEC < 200.0f)) {
        return 0;
    }
    for (D_24B200 = 0; D_24B200 < 4; D_24B200++, p += 0x1100) {
        res = func_00611900(a, (ActorF2 *)p, 0x4718, 0x16, 200.0f) & 0xFFFF;
        if (res & 0x8000) {
            player = D_24B1F4;
            hp = player->unk540;
            if (hp <= player->unk542 / 3) {
                D_24B1F8 = random_number(1) & 0xF;
                if (a->unkBCD > D_24B1F8) {
                    return 0xFFFF;
                }
            }
            return res;
        }
    }
    return 0;
}

/* When its target is in view (within 0x71C of straight ahead), starts action 1, step 2 with motion 3 (from frame 16
   when motion 0x6E was playing) and returns 1; otherwise returns 0. */
s32 func_0069E920(ActorF2 *a) {
    if (Thing_IsInView(a, D_24B1F4->pos, 0x71C)) {
        a->act[0] = 1;
        a->act[1] = 2;
        a->act[2] = 0xFF;
        a->act[3] = 0;
        or_primary_animation_track_flags_82(a);
        if (a->unk1F2 == 0x6E) {
            func_0069F480(a, 3, 0, 16.0f, 10.0f);
        } else {
            func_0069F480(a, 3, 0, 0.0f, 10.0f);
        }
        return 1;
    }
    return 0;
}

/* For an enemy that is ours to run, with the player within 200 and the halfword at 0xD7C set: 5 times in 16 starts
   action 2 step 7 when func_00611900 finds the player to one side (bit 0 of its answer) and step 8 when not. Returns 1
   when it did. */
s32 func_0069ED00(ActorF2 *a) {
    if (!(func_0069F620(a) & 0xFF)) {
        return 0;
    }
    if (!(a->unkBEC <= 200.0f)) {
        return 0;
    }
    if (a->unkD7C != 0) {
        D_24B1F8 = random_number(1) & 0xF;
        if (D_24B1F8 > 0xA) {
            a->act[0] = 2;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            if ((u16)func_00611900(a, D_24B1F4, 0x10000, 0x16, 200.0f) & 1) {
                a->act[1] = 7;
            } else {
                a->act[1] = 8;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Unless func_0069F590 is true, starts one of the sixteen moves of a pattern at random (D_0073C790: four action bytes,
   of which the third becomes 0xFF) with a random timer from D_249FC8 over D_24B1D0. */
void func_0069EDF0(ActorF2 *a, s32 pattern) {
    u8 *row;
    s32 i;

    if (func_0069F590(a) == 0) {
        D_24B1F8 = random_number(1) & 0xF;
        D_24B200 = 0;
        row = D_0073C790 + ((u8)pattern << 6);
        while ((i = D_24B200) < 4) {
            a->act[i] = (row + D_24B1F8 * 4)[i];
            D_24B200++;
        }
        a->act[2] = 0xFF;
        a->unkE = D_249FC8[random_number(1) & 3];
        a->unkE = a->unkE / D_24B1D0;
    }
}

/* Unless func_0069F590 is true, starts one of sixteen moves at random (D_0073C890: action, step and phase, where the
   phase then becomes 0xFF, and a flag for 0xD83) with a random timer from D_249FC8 over D_24B1D0. */
void func_0069EEE0(ActorF2 *a) {
    s32 i;
    u8 flag;

    if (func_0069F590(a) == 0) {
        D_24B1F8 = random_number(1) & 0xF;
        D_24B200 = 0;
        while ((i = D_24B200) < 3) {
            a->act[i] = D_0073C890[D_24B1F8][i];
            D_24B200++;
        }
        a->act[2] = 0xFF;
        a->act[3] = 0;
        flag = D_0073C893[D_24B1F8 * 4];
        a->unkD83 = flag;
        if (flag != 0) {
            ((ActorAltF2 *)a)->unkD6E = 0x1E;
        }
        a->unkE = D_249FC8[random_number(1) & 3];
        a->unkE = a->unkE / D_24B1D0;
    }
}

/* Starts one of sixteen moves at random like func_0069EEE0, from the table at D_0073C8D0; always returns 1. */
s32 func_0069EFE0(ActorF2 *a) {
    s32 i;
    u8 flag;

    D_24B1F8 = random_number(1) & 0xF;
    D_24B200 = 0;
    while ((i = D_24B200) < 3) {
        a->act[i] = D_0073C8D0[D_24B1F8][i];
        D_24B200++;
    }
    a->act[2] = 0xFF;
    a->act[3] = 0;
    /* @bug: the flag comes from the other table (D_0073C890) instead of this move's row. */
    flag = D_0073C893[D_24B1F8 * 4];
    a->unkD83 = flag;
    if (flag != 0) {
        ((ActorAltF2 *)a)->unkD6E = 0x1E;
    }
    a->unkE = D_249FC8[random_number(1) & 3];
    a->unkE = a->unkE / D_24B1D0;
    return 1;
}

/* Whether the enemy can go for the player at 0xC43: not when it is hardly aware of them (below 250 in the table at
   0xC00), and not while it is itself in action 0 or 3 or in action 1 step 5 or 6. */
s32 func_0069F3E0(ActorF2 *a) {
    u8 action;

    if (a->unkC00[a->unkC43] < 0xFA) {
        return 0;
    }
    action = a->act[0];
    if (action == 0 || action == 3) {
        return 0;
    }
    if (action == 1 && a->act[1] == 6) {
        return 0;
    }
    if (action == 1 && a->act[1] == 5) {
        return 0;
    }
    return 1;
}

/* Starts a motion (D_0073C524) with a start frame and a blend, after copying the layer bytes of set `set` (D_0073C928)
   to 0x1FF of each layer; when the actor already plays that motion it only plays on. While byte 0xD69 is set there is
   no blend, and motion 0x64 starts at frame 60. */
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend) {
    s16 id;
    u8 *row;
    s32 i;

    id = D_0073C524[motion * 3];
    if (a->unk1F2 != id) {
        row = D_0073C928 + set * 5;
        D_24B200 = 0;
        while ((i = D_24B200) < ((EnemyMotions *)a->unk51C)->per) {
            ((u8 *)a)[(i << 5) + 0x1FF] = row[i];
            D_24B200++;
        }
        if (a->unkD69 != 0) {
            if (id == 0x64) {
                start = 60.0f;
            }
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(a, (s16)motion, 0,
                                                                                                start);
            activate_actor_animation_track_banks(a);
            return;
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(a, (s16)motion, (s32)blend,
                                                                                            start);
        activate_actor_animation_track_banks(a);
    } else {
        tick_actor_animation_tracks_candidate(a, 1.0f);
    }
}

/* Whether a player is within 400 units, once the actor's motion has reached `frame`. */
s32 func_0069F7A0(ActorF2 *a, f32 frame) {
    s32 i;

    if (a->unk1E4 < frame) {
        return 0;
    }
    D_24B200 = 0;
    while ((i = D_24B200) < 4) {
        if (*(s8 *)(D_00476DD0 + i * 0x1100) != 0 && Thing_MeasurePlayerDistance(a, i) < 400.0f) {
            return 1;
        }
        D_24B200++;
    }
    return 0;
}

/* A value for motions 0x78 and 0x79 by their frame: limits at 32, 54 and 122 pick it; 0 for any other motion. */
s32 func_0069F850(ActorF2 *a) {
    f32 frame;

    switch (a->unk1F2) {
    case 0x78:
        frame = a->unk1E4;
        if (frame <= 32.0f) {
            return 0x64;
        }
        if (frame <= 54.0f) {
            return 0x76;
        }
        if (frame <= 122.0f) {
            return 0x4E;
        }
        return 0x64;
    case 0x79:
        frame = a->unk1E4;
        if (frame <= 32.0f) {
            return 0x16;
        }
        if (frame <= 54.0f) {
            return 0x28;
        }
        if (frame <= 122.0f) {
            return 0xAA;
        }
        return 0x16;
    default:
        return 0;
    }
}

/* A value for motion 0x6E by its frame, for kind 5 or 6: limits at 26, 54 and 126 pick it; 0 for any other motion or
   kind. */
s32 func_0069F940(ActorF2 *a, s32 kind) {
    f32 frame;

    if (a->unk1F2 != 0x6E) {
        return 0;
    }
    if (kind == 5) {
        frame = a->unk1E4;
        if (frame <= 26.0f) {
            return 0x60;
        }
        if (frame <= 54.0f) {
            return 0x6C;
        }
        if (frame <= 126.0f) {
            return 0;
        }
        return 0x60;
    }
    if (kind == 6) {
        frame = a->unk1E4;
        if (frame <= 26.0f) {
            return 0x1E;
        }
        if (frame <= 54.0f) {
            return 0x36;
        }
        if (frame <= 126.0f) {
            return 0x6E;
        }
        return 0x1E;
    }
    return 0;
}

/* While byte 0xD69 is 0, clears the first angles of both turns at 0xD44 and 0xD56 and the halfwords at 0xD4C and
   0xD5E; otherwise turns model bone 0xD55 by the three angles from 0xD44. */
void func_0069FA50(Thing *t) {
    if (FIELD(t, s8, 0xD69) == 0) {
        FIELD(t, s16, 0xD44) = 0;
        FIELD(t, s16, 0xD56) = 0;
        FIELD(t, s16, 0xD4C) = 0;
        FIELD(t, s16, 0xD5E) = 0;
    } else {
        apply_three_signed_angles_to_selected_model_node_matrix40(t, FIELD(t, u8, 0xD55), (s16 *)((u8 *)t + 0xD44));
    }
}

/* Picks one of four table values at random for a wait record and starts its timer of 2 ticks over D_24B1D0; a value of
   0xFF leaves the record off. */
void func_0069FA90(u8 *values, WaitRec *rec) {
    rec->value = values[(random_number(1) & 3) * 2];
    rec->active = 1;
    rec->timer = 2 / D_24B1D0;
    if (rec->value == 0xFF) {
        rec->active = 0;
    }
}
