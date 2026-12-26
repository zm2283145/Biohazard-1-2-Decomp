/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_motion_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* The alpha hunter, MA-124 (enemy type 22): File 2's own copy of changing its motion without a blend, with the helper
   it calls. File 1 has the same code once, at other addresses.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"

#include "object.h"
#include "effect.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
extern HunterStepSet gAlphaHunterMidRangePicks;
#include "alpha_hunter.h"
#include "enemy_target_scoring.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "actor_f2.h"
#include "enums/act_alpha_hunter.h"
#include "enums/scenario.h"
void Enemy_StartMotionLayers(void *t, s16 motion, f32 start, f32 blend);

/* File 2: starts a new motion for the hunter with no easing: it snaps straight into the new pose instead of blending
   from the old one; when it is already in that motion, the motion just runs on one frame. File 2's steps call it
   after a half-turn, on landings and when they need an instant change.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void AlphaHunter_ChangeMotionNoBlendF2(DrawObjFull *o, s32 motion) {
    if (o->motion != motion) {
        Enemy_StartMotionLayers(o, motion, 0.0f, 0.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f); /* move the animation on by one frame */
    }
}
#endif

/* Starts an attack on its target when it may: by how far that one is, how much health it has left and which attack
   still has to wait; a leap from its run when it faces the target. Returns 1 when it did.
   Runs when AlphaHunter_ApproachTarget, AlphaHunter_ChaseTarget, AlphaHunter_ChooseNextAction and 1 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 AlphaHunter_TryStartAttackF2(Thing *t) {
    ActorF2 *p = (ActorF2 *)t->target;
    HunterStepSet steps = gAlphaHunterMidRangePicks;
    f32 far;
    s16 turn;

    if (Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    if (p == NULL) {
        return 0;
    }
    if ((u8)t->targetIsNpc == 2) {
        if (t->interest[(u8)t->targetIsNpc][0] < 250) {
            return 0;
        }
        if (p->unkC4A == 0) {
            return 0;
        }
    } else {
        if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250) {
            return 0;
        }
        if (p->unkBB8 & 0x8DC8) {
            return 0;
        }
    }
    if (Enemy_IsHiddenFromPlayer((Actor *)t, p->kind)) {
        return 0;
    }
    if (t->act[0] == ALPHA_HUNTER_ACT_RUN_ATTACK_ACTION_F2) {
        return 0;
    }
    if ((u8)t->targetIsNpc == 2) {
        far = flvecCalcDistance(t->pos, p->pos);
        turn = AlphaHunter_GetTurnToTarget((ActorD *)t, p);
        if (far <= 100.0f) {
            if (p->hp <= p->maxHp / 4) {
                AlphaHunter_ChangeAction(t, 2, 0);
            } else {
                AlphaHunter_ChangeAction(t, 2, 5);
            }
            AlphaHunter_ClearAim(t);
            AlphaHunter_AimBodyAtTarget(t, 0);
            return 1;
        }
        if (D_0023BEC0->midCooldown <= 0 && far <= 150.0f) {
            D_0023BEC0->midCooldown = 180 / gFrameStep;
            random_number(1);
            AlphaHunter_ChangeAction(t, 2, steps.v[random_number(1) & 3]);
            AlphaHunter_ClearAim(t);
            AlphaHunter_AimBodyAtTarget(t, 0);
            return 1;
        }
        if (gOptions.scenario != SCENARIO_BELOW_FREEZING_POINT || gOptions.room != 0x18) {
            if (!(turn >= 0x1000 || turn <= -0x1000)) {
                if (t->act[0] == ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2 && t->act[1] == 4) {
                    if (t->unkE <= 240 / gFrameStep) {
                        AlphaHunter_ChangeAction(t, 2, 4);
                        AlphaHunter_ClearAim(t);
                        AlphaHunter_AimBodyAtTarget(t, 0);
                        return 1;
                    }
                } else if (t->prevAct[0] == 3 && t->prevAct[1] == 0 && !(far < 150.0f)) {
                    AlphaHunter_ChangeAction(t, 2, 4);
                    AlphaHunter_ClearAim(t);
                    AlphaHunter_AimBodyAtTarget(t, 0);
                    return 1;
                }
            }
        }
        return 0;
    }
    if (t->targetDist <= 100.0f) {
        if (p->hp <= p->maxHp / 4) {
            AlphaHunter_ChangeAction(t, 2, 0);
        } else {
            AlphaHunter_ChangeAction(t, 2, 5);
        }
        AlphaHunter_ClearAim(t);
        AlphaHunter_AimBodyAtTarget(t, 0);
        return 1;
    }
    if (D_0023BEC0->midCooldown <= 0 && t->targetDist <= 150.0f) {
        D_0023BEC0->midCooldown = 180 / gFrameStep;
        if (p->motionKind == 0x80) {
            AlphaHunter_ChangeAction(t, 2, 3);
        } else {
            random_number(1);
            AlphaHunter_ChangeAction(t, 2, steps.v[random_number(1) & 3]);
        }
        AlphaHunter_ClearAim(t);
        AlphaHunter_AimBodyAtTarget(t, 0);
        return 1;
    }
    if (D_0023BEC0->wideCooldown <= 0 && (t->hp <= t->maxHp / 3 || p->hp <= p->maxHp / 4) && t->targetDist <= 200.0f) {
        D_0023BEC0->wideCooldown = 300 / gFrameStep;
        AlphaHunter_ChangeAction(t, 2, 2);
        AlphaHunter_ClearAim(t);
        AlphaHunter_AimBodyAtTarget(t, 0);
        return 1;
    }
    if (gOptions.scenario != SCENARIO_BELOW_FREEZING_POINT || gOptions.room != 0x18) {
        if (!(t->targetAngle >= 0x1000 || t->targetAngle <= -0x1000)) {
            if (t->act[0] == ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2 && t->act[1] == 4) {
                if (t->unkE <= 240 / gFrameStep) {
                    AlphaHunter_ChangeAction(t, 2, 4);
                    AlphaHunter_ClearAim(t);
                    AlphaHunter_AimBodyAtTarget(t, 0);
                    return 1;
                }
            } else if (t->prevAct[0] == 3 && t->prevAct[1] == 0 && !(t->targetDist < 150.0f)) {
                AlphaHunter_ChangeAction(t, 2, 4);
                AlphaHunter_ClearAim(t);
                AlphaHunter_AimBodyAtTarget(t, 0);
                return 1;
            }
        }
    }
    return 0;
}
