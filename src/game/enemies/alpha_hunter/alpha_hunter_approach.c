/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_approach.c */
/* The alpha hunter, MA-124 (enemy type 22): the approach to its target (action 1, step 4) and its delayed
   appearance (action 10, step 2). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "alpha_hunter.h"

#ifdef VERSION_F2
/* File 2's own versions of these. */
#define AlphaHunter_ChangeMotion AlphaHunter_ChangeMotionF2
#define AlphaHunter_ChangeMotionNoBlend AlphaHunter_ChangeMotionNoBlendF2
#define AlphaHunter_TryStartAttack func_005F1230
#endif

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);
void AlphaHunter_ClearAim(Thing *t);
s32 AlphaHunter_TryStartAttack(Thing *t);
void AlphaHunter_TurnTowardPoint(Thing *t, void *pos, s32 limit);
void AlphaHunter_AimBodyAtTarget(Thing *t, s32 a);
s32 Thing_PickTarget(Thing *t, s32 range);
void AlphaHunter_ChangeAction(Thing *t, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void AlphaHunter_StartIdleOrRoam(Thing *t);
s32 get_actor_weight(Thing *t);
void Effect_SpawnCeilingDebris(Thing *t);
extern EnemySet gEnemySets[];
extern u8 gFrameStep;

/* The fade of its appearance: a mode and an alpha, at 0xCA0 in File 1 and at 0xCBA in File 2. */
#define FADE_MODE(t) VER_LABEL((t)->unkCA0, (t)->unkCBA)
#define FADE_ALPHA(t) VER_LABEL((t)->unkCA1, (t)->unkCBB)

/* Action 1, step 4. Closes in on its target with motion 3, with a half turn first when the target is within 200 and
   almost behind it. Goes to step 0 when it loses the target and to step 3 when the timer runs out.
   File 2 also clears its byte at 0xBBD each frame and uses its own motion and attack routines.
   Both games. */
void AlphaHunter_ApproachTarget(Thing *t) {
    s32 frames;

#ifdef VERSION_F2
    ((u8 *)t)[0xBBD] = 0;   /* File 2 clears this byte every frame */
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Enemy_UpdateChaseGoal(t, 0);
        AlphaHunter_ChangeMotion(t, 3);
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
        AlphaHunter_TurnTowardPoint(t, (f32 *)t->unkC44, 0x200);
        AlphaHunter_AimBodyAtTarget(t, 1);
        if (!(Thing_PickTarget(t, 0xFA) & 0xFF)) {
            AlphaHunter_ChangeAction(t, 1, 0);
            break;
        }
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            AlphaHunter_ChangeAction(t, 1, 3);
            break;
        }
        if (t->targetDist <= 200.0f && (t->targetAngle >= 0x6000 || t->targetAngle < -0x5FFF)) {
            t->act[2]++;
            AlphaHunter_ChangeMotion(t, 0x1C);
            AlphaHunter_ClearAim(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 1;
            t->rot[1] = t->rot[1] - 0x8000;
            AlphaHunter_ChangeMotionNoBlend(t, 3);
            activate_actor_animation_track_banks(t);
            AlphaHunter_ClearAim(t);
        }
        break;
    }
}

/* Action 10, step 2. Waits until its set starts and then as many seconds as the set says, plays motion 0x19 and then
   0x18 while its alpha runs down from 0xFF, and chooses to idle or roam.
   File 2 keeps the fade in other bytes (0xCBA and 0xCBB) and does not call Effect_SpawnCeilingDebris.
   Both games. */
void AlphaHunter_AppearAfterDelay(Thing *t) {
    s32 frames;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->posture = 0;
        t->weight = 0x64;
        AlphaHunter_ChangeMotion(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            t->act[2]++;
            t->timer1 = 0x1E;
            FADE_MODE(t) = 1;
            FADE_ALPHA(t) = 0xFF;
            AlphaHunter_ChangeMotion(t, 0x19);
#ifndef VERSION_F2
            Effect_SpawnCeilingDebris(t);
#endif
        }
        break;
    case 3:
        if (FADE_ALPHA(t) >= 3) {
            FADE_ALPHA(t) -= 3;
        } else {
            FADE_ALPHA(t) = 0;
        }
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames <= 0) {
            t->act[2]++;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 5;
            t->parts[1] = 0;
            FADE_MODE(t) = -1;
            FADE_ALPHA(t) = 0xFF;
            AlphaHunter_ChangeMotion(t, 0x18);
        }
        break;
    case 4:
        if (FADE_ALPHA(t) >= 0x3C) {
            FADE_ALPHA(t) -= 0x3C;
        } else {
            FADE_ALPHA(t) = 0;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->parts[1] = 0;
            FADE_MODE(t) = -1;
            FADE_ALPHA(t) = 0xFF;
            AlphaHunter_ChangeMotion(t, 0x18);
            t->weight = get_actor_weight(t);
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}
