/* BOTH GAMES | game > enemies > licker > licker.c */
/* Licker (type 0), both games: it moves on the floor, the walls and the ceiling, and attacks players.
 *
 * t->posture says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling. One function runs each action (the table
 * D_006DBBA0) and calls the step in act[1] from that action's own table; act[2] is the phase inside a step and act[3]
 * the step's variant. File 1's steps are listed here and File 2's in licker_steps_f2.c.
 *   Action 1, moving (Licker_RunMovingAction): 0 Licker_IdleStep, 1 WalkRouteStep, 2 LookAroundStep, 3 SpinStep,
 *     4 TurnToFaceTargetStep, 5 and 6 chase its target (licker_5_f1.c), 7 SideStepTurnStep, 8 IdleThenChooseStep,
 *     9 SideStepOppositeStep, 10 TurnAwayStep, 11 BackAwayStep, 12 SideStepTurnRepeatStep, 13 CrouchWaitStep,
 *     14 JumpDownStep, 17 WalkOntoCeilingStep, 19 RestWhileFlagStep, 20 ReachForGoalStep.
 *   Action 2, attacking (Licker_RunAttackAction): 0 MeleeAttackStep, 1 ReachForTargetStep, 2 PounceStep,
 *     3 HoldTargetStep.
 *   Action 3, hurt (Licker_RunHurtAction): 0 Flinch, 1 RecoilStep, 2 RecoilFallStep, 3 KnockedOffSurfaceStep (a draft),
 *     4 FallFromSurfaceStep.
 *   Action 4, down or dead (Licker_RunDownAction): 0 FallDownStep, 3 LieStep, 4 LieDownStep, 7 LieOtherSideStep,
 *     8 FadeOutStep; steps 1, 2, 5 and 6 get up and lie down (licker_5_f1.c).
 *   Action 5, hidden until its enemy set may start (Licker_RunHiddenAction): 0 WaitToComeOutStep,
 *     1 ReturnFromHidingStep, 2 DropInStep, 3 WalkInStep, 4 HiddenSignalStep, 5 HideStep.
 * Where to look: choosing the next action and starting actions and motions is in licker_choose_and_start.c. The
 * routines that start an action and a motion, and Licker_ChooseNextAction, are used by other enemies too (alpha hunter,
 * tentacle tip, scissortail). This file holds the moving action's dispatcher and the steps that need no file of their
 * own. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "talkcond.h"
#include "zone.h"
#include "options.h"
#include "task.h"

s32 Thing_PickTarget(Thing *t, s32 a);
s32 S16_ClampAbs(s16 v, s16 lim);

extern u8 gEnemySetTimer[]; /* per enemy set: a timer (0xFF: off) */
extern u8 gFrameStep;

/* The licker's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[VER(0xD00, 0xD18) - 0xB0];
    f32 normal[3];           /* 0xD00 (File 2: 0xD18): the normal of the surface it holds on to */
    u8 padD0C[VER(0xD28, 0xD40) - VER(0xD0C, 0xD24)];
    f32 unkD28;              /* 0xD28 (File 2: 0xD40) */
} Licker;

s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* A character's motion layer (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} ObjLayer;

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} AnimRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    AnimRoot *root;     /* 0x4 */
} ObjAnim;

extern void (*D_006DBBC0[])(Thing *t);
extern Vec3 gEnemySpeedsColumn1[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void Licker_AfterHitStep(Thing *t);
void Licker_ChooseLieStepByHealth(Thing *t);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void activate_actor_animation_track_banks(Thing *t);
void Licker_PickIdleStep(Thing *t);
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChooseNextAction(Thing *t);
void Licker_SteerOffSurface(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s32 motion, f32 start,
                                                                              f32 blend);
void Enemy_ForgetTargets(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
s16 Enemy_RandomWaitFrames(void);
s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
void Licker_PickStepVariant(Thing *t);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);

#ifndef VERSION_F2
void Licker_BackAwayStep(Enemy *t);
void Licker_ChangeSurfaceStep();
void Licker_CrouchWaitStep();
void Licker_IdleStep();
void Licker_IdleThenChooseStep();
void Licker_JumpDownStep();
void Licker_LookAroundStep();
void Licker_ReachForGoalStep();
void Licker_RestWhileFlagStep();
void Licker_SideStepOppositeStep();
void Licker_SideStepTurnRepeatStep();
void Licker_SideStepTurnStep();
void Licker_TurnAwayStep();
void Licker_TurnToFaceTargetStep();
void Licker_TurnToSurface();
void Licker_WalkOntoCeilingStep(Enemy *t);
void Licker_WalkRouteStep();
void Licker_WalkToGoalStep();
void tick_actor_61c3e0_primary_one_motion7();
void tick_actor_61c3e0_primary_one_secondary();
void tick_actor_61c3e0_primary_one_secondary_twenty_one_twenty_step_snapshot_restore_candidate();
void tick_spin_in_place();
#endif

#ifndef VERSION_F2
/* Movement. */
void (*D_006DBBC0[22])(Enemy *t) = {
    (void (*)(Enemy *t))Licker_IdleStep, (void (*)(Enemy *t))Licker_WalkRouteStep,
    (void (*)(Enemy *t))Licker_LookAroundStep, (void (*)(Enemy *t))tick_spin_in_place,
    (void (*)(Enemy *t))Licker_TurnToFaceTargetStep, (void (*)(Enemy *t))tick_actor_61c3e0_primary_one_secondary,
    (void (*)(Enemy *t))tick_actor_61c3e0_primary_one_motion7, (void (*)(Enemy *t))Licker_SideStepTurnStep,
    (void (*)(Enemy *t))Licker_IdleThenChooseStep, (void (*)(Enemy *t))Licker_SideStepOppositeStep,
    (void (*)(Enemy *t))Licker_TurnAwayStep, (void (*)(Enemy *t))Licker_BackAwayStep,
    (void (*)(Enemy *t))Licker_SideStepTurnRepeatStep, (void (*)(Enemy *t))Licker_CrouchWaitStep,
    (void (*)(Enemy *t))Licker_JumpDownStep, (void (*)(Enemy *t))Licker_ChangeSurfaceStep,
    (void (*)(Enemy *t))Licker_TurnToSurface, (void (*)(Enemy *t))Licker_WalkOntoCeilingStep,
    (void (*)(Enemy *t))Licker_WalkToGoalStep, (void (*)(Enemy *t))Licker_RestWhileFlagStep,
    (void (*)(Enemy *t))Licker_ReachForGoalStep,
    (void (*)(Enemy *t))tick_actor_61c3e0_primary_one_secondary_twenty_one_twenty_step_snapshot_restore_candidate,
};
#endif

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_move_and_heading_f2.c. */
/* Action 1 (moving): looks for players and enemies (all round when it is on the ceiling), picks a target in steps 4
   to 14, shows the licker on a step's first frame and runs the step.
   File 1 only. */
void Licker_RunMovingAction(Thing *t) {
    f32 d;
    s32 a;
    s32 k;

    if (t->posture == 2) {
        d = 200.0f + ((Licker *)t)->unkD28;
        a = 0xFFFF;
    } else {
        d = t->unkBD0;
        a = t->sightAngle;
    }
    Enemy_UpdatePlayerInterest(t, t->sightRange, a, d, 0x10);
    if (t->act[1] >= 4 && t->act[1] < 15) {
        Thing_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DBBC0[t->act[1]](t);
    k = t->act[1];
    if ((k >= 0 && k <= 2) || k == 0xD) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* Action 1, step 11. Backs away from its target (motion 7), steering clear of edges and walls, until its wait is over,
   then picks the next action.
   File 1 only. */
void Licker_BackAwayStep(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            Licker_ChooseNextAction(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->targetAngle + 0x8000, t->turnSpeed2);
            Licker_SteerOffSurface(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn1[t->speedRow].x);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Action 1, step 17 (File 2: step 14). Walks on (motion 7) until it has reached the ceiling, then idles.
   File 1 only. */
void Licker_WalkOntoCeilingStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->posture == 2) {
            Licker_PickIdleStep(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn1[t->speedRow].x);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_move_and_heading_f2.c. */
/* Action 3, step 1. Plays the recoil (motion 0x22), then gets over the hit or goes down.
   File 1 only. */
void Licker_RecoilStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Licker_AfterHitStep(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Action 3, step 2. Plays the falling recoil (motion 0x23), then goes down (action 4).
   File 1 only. */
void Licker_RecoilFallStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 0);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4, step 3. Lies there (motion 0x2C) until its wait is over, then gets up (step 1). A dead one waits for
   its set's timer. From act[2] 5 it lies there at once.
   File 1 only. */
void Licker_LieStep(Thing *t) {
    s16 n;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0 || t->hp <= 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Action 4, step 4. Plays motion 0x2D (settling on the floor), then lies there or is dead, by its health.
   File 1 only. */
void Licker_LieDownStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2D, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Licker_ChooseLieStepByHealth(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4, step 7. Lies there (motion 0x30) until its wait is over, then gets up (step 5). A dead one waits for
   its set's timer. From act[2] 5 it lies there at once.
   File 1 only. */
void Licker_LieOtherSideStep(Thing *t) {
    s16 n;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x30, 0.0f);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0 || t->hp <= 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 5);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 5);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x30, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 5, step 5. Hides the licker and takes it out of play.
   File 1 only. */
void Licker_HideStep(Thing *t) {
    t->moveFlags |= 0x1F;
    t->noFloor = 1;
    t->unkC82 = 1;
    t->visible = 0;
}

/* Goes on from falling down (action 4, step 0 or 4): to step 2 or 6 when it has no health left, else to step 3 or 7.
   File 1 only. */
void Licker_ChooseLieStepByHealth(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 2);
        } else if (t->act[1] == 4) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 3);
        } else if (t->act[1] == 4) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 7);
        }
    }
}

/* Picks the variant of a step (act[3]): at random, by the side its target is on, or 2 in action 3 step 0 after one
   of six motions.
   File 2 has no steps 10 and 12 to pick for.
   Both games. */
/* match: the action-two and action-three seeds end in `return`, which makes the original's jump to the end (and its
   kept action byte). */
void Licker_PickStepVariant(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 3:
            t->act[3] = random_number(1) & 1;
            break;
        case 7:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 9:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
#ifndef VERSION_F2 /* File 2's lickers have no steps 10 and 12 to pick for */
        case 10:
            if (t->targetAngle > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 12:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
#endif
        }
    } else {
        if (t->act[0] == 2) {
            if (t->act[1] == 0) {
                t->act[3] = random_number(1) & 1;
                return;
            }
        }
        if (t->act[0] == 3) {
            if (t->act[1] == 0) {
                s32 m = t->motion;

                if (m == 4 || m == 5 || m == 0x1A || m == 0x1B || m == 0x1D || m == 0x1E) {
                    t->act[3] = 2;
                    return;
                }
                t->act[3] = random_number(1) & 1;
                return;
            }
        }
        if (t->act[0] == 4) {
            if (t->act[1] == 3 || t->act[1] == 7) {
                t->act[3] = random_number(1) & 7;
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/enemy_steps_and_timers_f2.c. */
/* Sets the timers a step starts with, then picks its variant. Lying down (action 4, steps 3 and 7) takes longer or
   shorter by the difficulty, and has no end (-1) for a dead licker.
   File 1 only. */
void Licker_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
        case 5:
            t->timer1 = (random_number(1) % 480 + 120) / gFrameStep;
            break;
        case 2:
            t->timer1 = (random_number(1) & 1) + 2;
            break;
        case 3:
            t->timer1 = (random_number(1) % 15 + 15) / gFrameStep;
            break;
        case 4:
        case 10:
            t->timer1 = (random_number(1) % 30 + 30) / gFrameStep;
            break;
        case 6:
        case 11:
        case 13:
            t->timer1 = (random_number(1) % 60 + 60) / gFrameStep;
            break;
        case 7:
        case 9:
        case 12:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 19:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 3 || t->act[1] == 7) {
            if (t->hp > 0) {
                t->timer1 = Enemy_ScaleDifficultyWait(
                    t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    }
    Licker_PickStepVariant(t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_move_and_heading_f2.c. */
/* Keeps the licker on its surface: looks 50 units out from it and 100 into it and moves the licker onto the point
   hit, when that is a floor, wall or ceiling that it may hold on to.
   File 1 only. */
void Licker_SnapToSurface(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    f32 from[3];
    Licker *licker = (Licker *)o;

    from[0] = o->pos[0] + 50.0f * licker->normal[0];
    from[1] = o->pos[1] + licker->normal[1];
    from[2] = o->pos[2] + 50.0f * licker->normal[2];
    to[0] = o->pos[0] - 100.0f * licker->normal[0];
    to[1] = o->pos[1] - licker->normal[1];
    to[2] = o->pos[2] - 100.0f * licker->normal[2];
    if (Grid_ShortenSegment(
            from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_003404F0(o->pos, hit, licker->normal);
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    }
}

/* Starts a fall: stores the fall speed and the gravity for one frame, and sets timer1 to the number of frames the
   fall of the given height takes.
   Both games. */
void Licker_StartFall(Thing *t, f32 height, f32 speed) {
    f32 accel = (f32)(u32)gFrameStep;

    ((Licker *)t)->fallSpeed = speed;
    t->unkD0 = accel;
    t->timer1 = (s32)((speed + Math_SafeSqrt(speed * speed + 2.0f * accel * height)) / accel);
    if (t->timer1 == 0) {
        t->timer1 = 1;
    }
}

/* Plays one frame of the licker's motion with two layers: both advance, layer 0 is mixed in by its blend position,
   and the model's root movement is used up. Returns layer 0's result.
   Both games. */
u8 Licker_TickBlendedMotion(DrawObjFull *o, f32 speed) {
    u8 r;

    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_actor_animation_track_and_extract_motion_candidate(o, 1, speed);
    r = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, ((ObjLayer *)&o->unk1E4)->blendPos,
                                                              1.0f - ((ObjLayer *)&o->unk1E4)->blendPos);
    consume_model_root_translation_delta(o, *(ObjAnim **)o->model);
    return r;
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_start_and_recoil_f2.c. */
/* Starts the motion of a licker that has just been set up: lying down in action 4 (0x2C in step 3, else 0x30), else
   motion 0.
   File 1 only. */
void Licker_StartFirstMotion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == 4) {
        if (t->act[1] == 3) {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x2C, z, z);
        } else {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x30, z, z);
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, z, z);
    }
    activate_actor_animation_track_banks(t);
}
