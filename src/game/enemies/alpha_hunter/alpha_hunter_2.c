/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_2.c */
/* The alpha hunter, MA-124 (enemy type 22): the steps of its move, turn, hurt, down and reset actions that
 * File 1 keeps in this file.
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] where in the step it is. Which function
 * runs each step here:
 *
 *   action 1, moving     step 1 AlphaHunter_Roam, 3 AlphaHunter_ChaseTarget, 4 AlphaHunter_ApproachTarget,
 *                        6 AlphaHunter_HopForward
 *   action 2, turning    step 1 AlphaHunter_TurnAroundStep1, 3 AlphaHunter_TurnAroundStep3,
 *                        5 AlphaHunter_TurnAroundStep5
 *   action 3, hurt       step 2 AlphaHunter_RecoverFromHit
 *   action 4, down       step 4 AlphaHunter_FadeOutAndRelocate
 *   action 10, reset     step 2 AlphaHunter_AppearAfterDelay, 3 AlphaHunter_WaitForEventFlag
 *
 * The steps of action 1 are in one table and those of the later actions in the tables after it. How it chooses a step
 * and changes its motion is in src/game/enemies/alpha_hunter/alpha_hunter_choose_and_aim.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "alpha_hunter.h"
#include "hit_shapes.h"

#ifdef VERSION_F2
/* File 2's own names for these. */
#define AlphaHunter_ChangeMotion AlphaHunter_ChangeMotionF2
#define AlphaHunter_TryStartAttack func_005F1230
#define AlphaHunter_ChangeMotionNoBlend AlphaHunter_ChangeMotionNoBlendF2
#define D_00239E18 kTwoPi
#endif

/* The speeds of a walk. */
typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

/* Where an enemy comes back after it died. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

/* A pose source: two pointers to four floats that are copied into the thing. */
typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} PoseSource;

extern u8 gFrameStep;           /* frames per game frame */
extern f32 D_00239E3C;          /* the pull of gravity on a hop */
extern u8 gEnemySetTimer[];         /* per enemy set: a timer (0xFF: off) */
extern u32 gEventFlags[];        /* the scene's flags */
extern u8 gRoomVariant[];         /* per room: its variant */
extern PoseSource *D_006F4CD8[];
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void Effect_SpawnCeilingDebris(Thing *t);
void AlphaHunter_ClearAim();
s32 AlphaHunter_TryStartAttack(Thing *t);
void Enemy_ForgetTargets(Thing *t);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void AlphaHunter_ChangeAction(Thing *t, s32 a, s32 b);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_TurnBy(Thing *t, s16 diff, s16 step);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void AlphaHunter_TurnTowardPoint(Thing *t, f32 *to, s32 limit);
void Actor_TurnTowardPoint(Thing *t, f32 *to, s16 step);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 func_003400C0(s32 angle);
f32 func_00340100(s32 angle);
void func_003404F0(f32 *out, f32 *a, f32 *b);

/* Whether flag `bit` of a word is set. match: passing the table word through a parameter keeps the compiler's operand
   order of the bit test.
   File 1 only. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

#ifdef VERSION_F1
/* Action 1, step 1. Walks along its route until its timer ends, then chooses to idle or roam again. When it notices
   someone it waits out a reaction time, and goes for them if they are still there.
   File 1 only. */
void AlphaHunter_Roam(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(t, 1);
        activate_actor_animation_track_banks(t);
        Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
        break;
    case 1:
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        } else {
            Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
            Actor_TurnTowardPoint(t, (f32 *)t->unkC44,
                    t->turnSpeed);
            if (Thing_PickTarget(t, 0xFA) != 0) {
                t->act[2]++;
                *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    case 2:
        frames = *(s16 *)t->unkC - 1;
        *(s16 *)t->unkC = frames;
        if ((s16)frames <= 0) {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                AlphaHunter_StartChase(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

#endif

/* Action 1, step 3. Closes in on its target, with motion 1 from more than 200 away and motion 2 nearer; it does not
   change between them in the first half second. Goes to step 0 when it loses the target and to step 4 when the timer
   runs out.
   File 2 also clears noFloor, and turns toward its goal only while in motion 1.
   Both games. */
void AlphaHunter_ChaseTarget(Thing *t) {
    s32 frames;

#ifdef VERSION_F2
    t->noFloor = 0;
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Enemy_UpdateChaseGoal(t, 0);
        *(s16 *)t->unk10 = 30 / gFrameStep;
        if (t->targetDist <= 200.0f) {
            AlphaHunter_ChangeMotion(t, 2);
            *(s16 *)t->pad098 = 1;
        } else {
            AlphaHunter_ChangeMotion(t, 1);
            *(s16 *)t->pad098 = 0;
        }
        activate_actor_animation_track_banks(t);
        AlphaHunter_ClearAim(t);
        break;
    case 1:
        if (*(s16 *)t->unkC != 0) {
            frames = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = frames;
            if ((s16)frames <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t) != 0) {
            AlphaHunter_ClearAim(t);
            break;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        Enemy_UpdateChaseGoal(t, 1);
#ifdef VERSION_F2
        if (t->motion == 1) /* File 2 turns only while it runs */
#endif
        AlphaHunter_TurnTowardPoint(t, (f32 *)t->unkC44, 0x200);
        AlphaHunter_AimBodyAtTarget(t, 1);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->pickup);
        if (*(s16 *)t->unk10 == 0) {
            if (*(s16 *)t->pad098 != 0) {
                if (!(t->targetDist <= 200.0f)) {
                    AlphaHunter_ChangeMotion(t, 1);
                    activate_actor_animation_track_banks(t);
                    *(s16 *)t->pad098 = 0;
                }
            } else if (t->targetDist <= 200.0f) {
                AlphaHunter_ChangeMotion(t, 2);
                activate_actor_animation_track_banks(t);
                *(s16 *)t->pad098 = 1;
            }
        } else {
            frames = *(s16 *)t->unk10 - 1;
            *(s16 *)t->unk10 = frames;
            if ((s16)frames <= 0) {
                *(s16 *)t->unk10 = 0;
            }
        }
        if (!(Thing_PickTarget(t, 0xFA) & 0xFF)) {
            AlphaHunter_ChangeAction(t, 1, 0);
            break;
        }
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            AlphaHunter_ChangeAction(t, 1, 4);
        }
        break;
    }
}

#ifdef VERSION_F1

/* Action 1, step 6. A hop: plays the take-off, leaves the ground on frame 18 at 20 a frame along its heading and 32
   up, falls until it lands, plays the landing and chooses what to do next.
   File 1 only. */
void AlphaHunter_HopForward(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(t, 4);
        t->noHitTimer = 0xFF;
        break;
    case 1:
        t->noHitTimer = 0xFF;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++;
            t->unkCC = 20.0f * func_003400C0(t->rot[1]);
            t->unkD0 = 32.0f;
            t->unkD4 = 20.0f * func_00340100(t->rot[1]);
            t->noFloor = 1;
        }
        break;
    case 2:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++;
        }
        break;
    case 3:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = floorY;
            t->noFloor = 0;
            AlphaHunter_ChangeMotion(t, 5);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 2, step 1. Turns to its target, with a half turn (motion 0x1C) first when the target is far behind, then
   plays motion 0x13 and chooses what to do next.
   File 1 only. */
void AlphaHunter_TurnAroundStep1(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
        if (t->targetAngle >= 0x5000 || t->targetAngle < -0x4FFF) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x1C);
        } else {
            t->act[2] += 2;
            AlphaHunter_ChangeMotion(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] = t->rot[1] - 0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x13);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 2, step 3. As step 1, but plays motion 0x15, which leaves it turned 0x5000 further.
   File 1 only. */
void AlphaHunter_TurnAroundStep3(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
        if (t->targetAngle >= 0x5000 || t->targetAngle < -0x4FFF) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x1C);
        } else {
            t->act[2] += 2;
            AlphaHunter_ChangeMotion(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] = t->rot[1] - 0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x15);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
            t->rot[1] = t->rot[1] + 0x5000;
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 2, step 5. As step 1, but plays motion 0x1F and then goes to action 1, step 2 (standing).
   File 1 only. */
void AlphaHunter_TurnAroundStep5(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
        if (t->targetAngle >= 0x5000 || t->targetAngle < -0x4FFF) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x1C);
        } else {
            t->act[2] += 2;
            AlphaHunter_ChangeMotion(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] = t->rot[1] - 0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x1F);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            AlphaHunter_ChangeAction(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 2. Plays motion 0xC, or 0xD when it is set to fall, then goes to action 4: to step 1 or 3 while it
   lives; when dead to step 0 or 2, or to 4 when its set is set to keep it dead.
   File 1 only. */
void AlphaHunter_RecoverFromHit(Thing *t) {
    u8 direction;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        direction = t->hitWhere;
        *(s16 *)t->unk10 = direction;
        AlphaHunter_ChangeMotion(t,
            (s16)direction != 0 ? 0xDU : 0xCU);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                if (*(s16 *)t->unk10 != 0) {
                    if (gEnemySets[t->set].unk43[1] == 1) {
                        AlphaHunter_ChangeAction(t, 4, 4);
                    } else {
                        AlphaHunter_ChangeAction(t, 4, 2);
                    }
                } else if (gEnemySets[t->set].unk43[1] == 1) {
                    AlphaHunter_ChangeAction(t, 4, 4);
                } else {
                    AlphaHunter_ChangeAction(t, 4, 0);
                }
            } else if (*(s16 *)t->unk10 != 0) {
                AlphaHunter_ChangeAction(t, 4, 3);
            } else {
                AlphaHunter_ChangeAction(t, 4, 1);
            }
        }
        break;
    }
}
#endif

extern f32 D_00239E18;
void flvecRotY(void *lpvec, f32 angle);
s32 flip_cached_target_bearing_half_turn_and_return_signed16_candidate(Thing *t, Thing *target);

/* Step 3 of the hurt action: turns to face whoever hit it (partner), or away from them when the hit landed behind
   (hitWhere), and hops away from them at 5 units a frame, backward or forward, with an upward speed of 12 (motion
   0x1A or 0x1B). It
   lands on the floor with motion 5 (File 2: with no blend) and then picks a target and its next action, or idles.
   Both games. */
void AlphaHunter_HopFromHit(Thing *t) {
    Thing *target = t->partner;
    s16 yaw;
    s32 motion;
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        t->act[2]++;
        yaw = flip_cached_target_bearing_half_turn_and_return_signed16_candidate(t, target);
        if (t->hitWhere != 0) {
            t->rot[1] = yaw ^ 0x8000;
            t->unkD4 = 5.0f;
            motion = 0x1B;
        } else {
            t->rot[1] = yaw;
            t->unkD4 = -5.0f;
            motion = 0x1A;
        }
        t->unkD0 = 0.0f;
        t->unkCC = 0.0f;
        flvecRotY(&t->unkCC, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
        t->unkD0 = 12.0f;
        *(s16 *)t->unk10 = 0;
        AlphaHunter_ChangeMotion(t, motion);
        break;
    case 1:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++;
            t->noFloor = 0;
            t->pos[1] = floorY;
            *(s16 *)t->unk10 = 1;
#ifdef VERSION_F2
            AlphaHunter_ChangeMotionNoBlend(t, 5); /* File 2 lands without the blend */
#else
            AlphaHunter_ChangeMotion(t, 5);
#endif
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                AlphaHunter_ChooseNextAction(t);
            } else {
                AlphaHunter_StartIdleOrRoam(t);
            }
        }
        break;
    }
}

#ifdef VERSION_F1
/* Step 7 of the hurt action: the same hop, kept from being hit again (enemyFlags bit 0), ending in step 5 of the
   hurt action (AlphaHunter_KnockedDown).
   File 1 only. */
void AlphaHunter_HopFromHitThenKnockDown(Thing *t) {
    Thing *target = t->partner;
    s16 yaw;
    s32 motion;
    f32 floorY;
    u8 kind;

    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        t->act[2]++;
        yaw = flip_cached_target_bearing_half_turn_and_return_signed16_candidate(t, target);
        if (t->hitWhere != 0) {
            t->rot[1] = yaw ^ 0x8000;
            t->unkD4 = 5.0f;
            motion = 0x1B;
        } else {
            t->rot[1] = yaw;
            t->unkD4 = -5.0f;
            motion = 0x1A;
        }
        t->unkD0 = 0.0f;
        t->unkCC = 0.0f;
        flvecRotY(&t->unkCC, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
        t->unkD0 = 12.0f;
        *(s16 *)t->unk10 = 0;
        AlphaHunter_ChangeMotion(t, motion);
        break;
    case 1:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++;
            t->noFloor = 0;
            t->pos[1] = floorY;
            *(s16 *)t->unk10 = 1;
            AlphaHunter_ChangeMotion(t, 5);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            AlphaHunter_ChangeAction(t, 3, 5);
        }
        break;
    }
}

#endif

#ifdef VERSION_F2
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionNoBlendF2(Thing *t, s32 motion);
#endif

/* Action 4, step 4. Dead: lies still, fades out and is hidden. Once its set's timer is off and there is a place for
   it to come back, it goes there with full health and starts action 10.
   File 2 starts the motion with no blend while timer0 runs.
   Both games. */
void AlphaHunter_FadeOutAndRelocate(Thing *t) {
    RelocRecord *record;
    u8 level;
    s32 frames;

    t->moveFlags = 4;
    t->enemyFlags |= 0x209;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
#ifdef VERSION_F2
        /* File 2 starts the motion with no blend while timer0 runs. */
        if (t->posture == 1) {
            if (t->timer0 == 0) {
                AlphaHunter_ChangeMotionF2(t, 0xE);
            } else {
                AlphaHunter_ChangeMotionNoBlendF2(t, 0xE);
            }
        } else if (t->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(t, 0xF);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(t, 0xF);
        }
#else
        if (t->posture == 1) {
            AlphaHunter_ChangeMotion(t, 0xE);
        } else {
            AlphaHunter_ChangeMotion(t, 0xF);
        }
#endif
        break;
    case 1:
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        level = t->color[0];
        t->color[3] = t->color[1] = t->color[2] = level;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->moveFlags |= 1;
        t->visible = 0;
        if (gEnemySetTimer[t->set] == 0xFF) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(t->scenario,
                gRoomVariant[t->scenario], t->params[9]);
            if (record != NULL) {
                gEnemySets[t->set].dead = 0;
                gEnemySets[t->set].unk43[0] = record->unk1;
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                t->hp = t->maxHp;
                t->noFloor = 1;
                AlphaHunter_ChangeAction(t, 0xA, record->unk0);
            }
        }
        break;
    }
}

#ifdef VERSION_F1

/* Action 10, step 3. Waits until its set starts, then until the scene flag in its parameters is set (0: none), then as
   many seconds as the set says, and chooses to idle or roam.
   File 1 only. */
void AlphaHunter_WaitForEventFlag(Thing *t) {
    u8 bit;
    s32 sbit;

    t->moveFlags = 5;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        AlphaHunter_ChangeMotionNoBlend(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gEnemySets[t->set].released != 0) {
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            sbit = t->params[5];
            if (sbit == 0 || BitSet(gEventFlags[(u8)sbit >> 5], (u8)sbit & 0x1F)) {
                t->act[2] = 3;
            } else {
                t->act[2]++;
            }
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        bit = t->params[5];
        if (BitSet(gEventFlags[bit >> 5], bit & 0x1F)) {
            t->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}
#endif

#ifndef VERSION_F2
#undef D_006DB930
u32 D_006DB930[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x41A00000U,
};
#endif

#ifndef VERSION_F2
#undef D_006DE970
Vec4f D_006DE970 = { { 0.0f,  90.0f,  0.0f, 85.0f } };
#endif

#ifndef VERSION_F2
#undef D_006DE9A0
u32 D_006DE9A0 = (u32)&D_006DE970;
#endif
