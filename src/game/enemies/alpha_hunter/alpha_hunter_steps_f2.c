/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_steps_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own versions of its steps and of what they share. The steps of
   action 1 are in its move table, those of action 4 in its down table. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "actor_f2.h"
#include "job.h"
#include "rwork.h"
#include "gamecond.h"
#include "sce.h"
#include "alpha_hunter.h"

extern void (*D_0071CEB0[])(Thing *t);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Enemy_UpdateChaseGoal(Thing *t, s32 a);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
s16 Enemy_RandomWaitFrames(void);
s32 Thing_PickTarget(Thing *t, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void Licker_ChooseNextAction(Thing *t);
void Licker_PickIdleStep(Thing *t);

extern u8 gFrameStep;

void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ReactToTarget(Thing *t);
void AlphaHunter_TurnTowardPoint(Thing *t, f32 *to, s32 limit);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s16 Enemy_GetRandomLongWait();
s16 S16_ClampAbs(s16 v, s16 limit);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
s16 func_00346C50(const f32 *from, const f32 *to);
extern void (*jtbl_0071CF50[])(ActorD *a);
void AlphaHunter_ChangeMotionNoBlendF2();
void Enemy_SetFullColour();

extern EnemySet gEnemySets[];

/* Two turns the hunter's work block holds: three angles and the model node they turn. */
typedef struct AngleBlock {
    s16 angle[3]; /* 0x00 */
    u8 pad6[0x11 - 6];
    u8 node; /* 0x11 */
} AngleBlock;

typedef struct AngleBlocks {
    u8 pad0[0x60];
    AngleBlock blk[2]; /* 0x60 */
} AngleBlocks;
extern AngleBlocks *D_24B10C;
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(ActorD *a, u8 node, s16 *angle);

s32 Enemy_IsRunByThisMachine(Thing *t);
void AlphaHunter_SetStepTimers(Thing *t);

void Enemy_StartMotionLayers(Thing *t, s16 motion, f32 start, f32 blend);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 a);

/* AlphaHunter_AppearStep uses the low three bits of the set's start delay. */
s16 D_0071CFD0[8] = { 30, 32, 32, 33, 34, 36, 36, 37 };

extern unsigned char func_005EAFE0[];
extern unsigned char func_005EB2D0[];
void AlphaHunter_ApproachTarget();
void AlphaHunter_BackAwayStep();
void AlphaHunter_ChaseTarget();
void AlphaHunter_GlideToSentPose();
void AlphaHunter_IdleF2(Enemy *t);
void AlphaHunter_PlayMotion6ThenChoose();
void AlphaHunter_Roam();
void AlphaHunter_RunAfterTargetF2(Enemy *t);
void AlphaHunter_StandAndAimF2();
void AlphaHunter_WaitAndWatch();

/* Movement. */
void (*D_0071CEB0[12])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_IdleF2, (void (*)(Enemy *t))AlphaHunter_Roam,
    (void (*)(Enemy *t))AlphaHunter_StandAndAimF2, (void (*)(Enemy *t))AlphaHunter_ChaseTarget,
    (void (*)(Enemy *t))AlphaHunter_ApproachTarget, (void (*)(Enemy *t))AlphaHunter_RunAfterTargetF2,
    (void (*)(Enemy *t))func_005EAFE0, (void (*)(Enemy *t))func_005EB2D0,
    (void (*)(Enemy *t))AlphaHunter_BackAwayStep, (void (*)(Enemy *t))AlphaHunter_PlayMotion6ThenChoose,
    (void (*)(Enemy *t))AlphaHunter_WaitAndWatch, (void (*)(Enemy *t))AlphaHunter_GlideToSentPose,
};

void AlphaHunter_FadeOutAndRelocate();
void AlphaHunter_GetUpPosture1F2();
void AlphaHunter_GetUpPosture2F2();
void AlphaHunter_LieDownPosture1F2();
void AlphaHunter_LieDownPosture2F2();

/* Down. */
void (*gAlphaHunterDownStepsF2[5])(ActorD *a) = {
    (void (*)(ActorD *a))AlphaHunter_LieDownPosture2F2, (void (*)(ActorD *a))AlphaHunter_GetUpPosture2F2,
    (void (*)(ActorD *a))AlphaHunter_LieDownPosture1F2, (void (*)(ActorD *a))AlphaHunter_GetUpPosture1F2,
    (void (*)(ActorD *a))AlphaHunter_FadeOutAndRelocate,
};

u32 D_0071D0A0[108] = {
    0x00000002U, 0x00640064U, 0x00000002U, 0x00650065U, 0x00000002U, 0x00660066U, 0x00000002U, 0x00680068U,
    0x00000002U, 0x00960096U, 0x00000002U, 0x00A200A2U, 0x00000002U, 0x00970097U, 0x00000002U, 0x009B009BU,
    0x00000002U, 0x009C009CU, 0x00000002U, 0x00A500A5U, 0x00000002U, 0x00A600A6U, 0x00000002U, 0x009D009DU,
    0x00000002U, 0x009E009EU, 0x00000002U, 0x009F009FU, 0x00000002U, 0x00A300A3U, 0x00000002U, 0x00FA00FAU,
    0x00000002U, 0x00FB00FBU, 0x00000002U, 0x015E015EU, 0x00000002U, 0x015F015FU, 0x00000002U, 0x01610161U,
    0x00000002U, 0x01620162U, 0x00000002U, 0x01630163U, 0x00000002U, 0x012F012FU, 0x00000002U, 0x01310131U,
    0x00000002U, 0x01640164U, 0x00000002U, 0x01650165U, 0x00000002U, 0x01660166U, 0x00000002U, 0x01360136U,
    0x00000002U, 0x01380138U, 0x00000002U, 0x012C012CU, 0x00000002U, 0x012D012DU, 0x00000002U, 0x01410141U,
    0x00000002U, 0x01420142U, 0x00000002U, 0x012F012FU, 0x00000002U, 0x01300130U, 0x00000002U, 0x01360136U,
    0x00000002U, 0x01370137U, 0x00000002U, 0x01310131U, 0x00000002U, 0x01320132U, 0x00000002U, 0x01380138U,
    0x00000002U, 0x01390139U, 0x00000002U, 0x01350135U, 0x00000002U, 0x01430143U, 0x00000002U, 0x015F015FU,
    0x00000002U, 0x01330133U, 0x00000002U, 0x013D013DU, 0x00000002U, 0x013E013EU, 0x00000002U, 0x01340134U,
    0x00000002U, 0x013F013FU, 0x00000002U, 0x01400140U, 0x00000002U, 0x013A013AU, 0x00000002U, 0x013B013BU,
    0x00000002U, 0x013C013CU, 0x00000000U, 0x00000000U,
};

/* Action 1: looks for its target and runs the step.
   File 2 only. */
void AlphaHunter_RunMoveActionF2(Thing *t) {
    t->toldOthers = 1;
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    D_0071CEB0[t->act[1]](t);
}

/* Action 1, step 0. Idles for a while in one of two motions, picked at random, until it notices someone.
   File 2 only. */
void AlphaHunter_IdleF2(Thing *t) {
    t->noFloor = 0;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
        t->timer1 = Enemy_RandomWaitFrames();
        AlphaHunter_ChangeMotionF2(t,
            (random_number(1) & 1) ? 0U : 0x18U);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        AlphaHunter_IdleWatchForTarget(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->pickup);
        break;
    }
}

/* Action 1, step 5. Keeps up motion 2 and its route to its target.
   File 2 only. */
void AlphaHunter_RunAfterTargetF2(Thing *t) {
    t->noFloor = 0;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
        Enemy_UpdateChaseGoal(t, 0);
        AlphaHunter_ChangeMotionF2(t, 2);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        Enemy_UpdateChaseGoal(t, 1);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->pickup);
        break;
    }
}

/* How far a must turn to face target (0 without one).
   File 2 only. */
s16 AlphaHunter_GetTurnToTarget(ActorD *a, void *target) {
    if (target == NULL) {
        return 0;
    }
    return func_00346C50(a->pos, ((ActorD *)target)->pos) - a->rot[1];
}

/* A step of action 3. Plays motion 0xA or 0xB, then goes to action 4 when dead and back to its target (action 1, step
   3) when not.
   File 2 only. */
void AlphaHunter_RecoilThenRecoverOrDie(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotionF2(
            t, *(s16 *)t->unk10 == 1 ? 0xA : 0xB);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                AlphaHunter_ChangeAction(t, 4, 0);
            } else {
                AlphaHunter_StartChase(t);
            }
        }
        break;
    }
}

/* Goes back to its target: action 1, step 3.
   File 2 only. */
void AlphaHunter_ResumeChaseF2(Thing *t) {
    AlphaHunter_StartChase(t);
}

/* Action 4 (down): clears its state byte and runs the step.
   File 2 only. */
void AlphaHunter_RunDownActionF2(ActorD *a) {
    a->unkC4A = 0;
    jtbl_0071CF50[a->act[1]](a);
}

/* Empty function.
   File 2 only. */
void AlphaHunter_EntranceStep2F2(void) {
}

/* Shows the enemy and lets it walk on the spot for a time picked by its set from a table, then chooses to idle or
   roam.
   File 2 only. */
void AlphaHunter_AppearStep(Thing *t) {
    t->moveFlags = 0xD;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->timer1 = D_0071CFD0[gEnemySets[t->set].startDelay & 7];
        AlphaHunter_ChangeMotionNoBlendF2(t, 1);
        activate_actor_animation_track_banks(t);
        Enemy_SetFullColour(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}

/* Starts action 3: by the kind of hit step 0, 1 or 2, or in the air step 3 or 7. For step 2, its posture
   becomes 1, or 2 when the flag that makes it fall is clear, and 1 is returned; 0 otherwise.
   File 2 only. */
s32 AlphaHunter_StartHurtF2(ActorD *a) {
    s32 ret = 0;

    a->act[0] = 3;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unkBBC.byte[1] != 0) {
        if (a->hitStrength >= 2) {
            a->act[1] = 7;
        } else {
            a->act[1] = 3;
        }
    } else {
        switch (a->hitStrength) {
        case 0:
            a->act[1] = 0;
            break;
        case 1:
            a->act[1] = 1;
            break;
        case 2:
            a->act[1] = 2;
            if (a->unkB37 == 0) {
                a->unkBB8.byte[3] = 2;
            } else {
                a->unkBB8.byte[3] = 1;
            }
            ret = 1;
            break;
        }
    }
    return ret;
}

/* Whether a new hit is stronger than the one it is answering: the kind of hit against its step, 0 or 1, of action 3.

   File 2 only. */
s32 AlphaHunter_IsStrongerHit(ActorD *a) {
    u8 n;

    if (a->act[0] != 3) {
        return 0;
    }
    switch (a->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    if (a->hitStrength > n) {
        return 1;
    }
    return 0;
}

/* Goes for its target: action 1, step 3. An enemy that another machine runs idles instead (step 0).
   File 2 only. */
void AlphaHunter_StartChase(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!Enemy_IsRunByThisMachine(t)) {
        t->act[0] = 1;
        t->act[1] = 0;
        AlphaHunter_SetStepTimers(t);
    } else {
        t->act[0] = 1;
        t->act[1] = 3;
        AlphaHunter_SetStepTimers(t);
        t->tellOthers = 1;
    }
}

/* Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just
   runs on.
   File 2 only. */
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)gFrameStep;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            blend = 5.0f * (f32)(u32)gFrameStep;
        }
        Enemy_StartMotionLayers(t, motion, 0.0f, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Looks for a wall within reach of a, yawOffset to the side of its heading. When there is one, gives its normal and the
   point hit and returns 1.
   File 2 only. */
s32 AlphaHunter_ProbeForWall(DrawObjFull *a, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s16 yaw;
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];

    yaw = ((ActorD *)a)->rot[1] + yawOffset;
    to[0] = reach * func_003400C0(yaw);
    to[2] = reach * func_00340100(yaw);
    to[1] = 0.0f;
    func_003404F0(to, to, a->pos);
    if (Grid_ShortenSegment(a->pos, to, hit, normal,
                                                                                               0x20FFFF, 0, &kind)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Actions 6, 8 and 9. Do nothing.
   File 2 only. */
void AlphaHunter_UnusedActionF2(void) {
}

/* Clears the hidden step the enemy and its set keep and tells the other players: event 0x32, or with flag its nearest
   route point and event 0x1E.
   File 2 only. */
void AlphaHunter_SendHiddenState(Thing *t, s32 flag) {
    t->unkC2B = 0;
    gEnemySets[t->set].hiddenStep = 0;
    if (flag == 0) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    } else {
        Nav_GetNodePos(t->unkC44, flGetHierarchySI(t->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
    }
}

/* Turns the model nodes of the work block's two turns, and clears both unless the floor is of kind 1.
   File 2 only. */
void AlphaHunter_ApplyAimTurns(ActorD *a) {
    if (D_24B10C->blk[0].angle[0] != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(a, D_24B10C->blk[0].node,
                                                                            D_24B10C->blk[0].angle);
    }
    if (D_24B10C->blk[1].angle[0] != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(a, D_24B10C->blk[1].node,
                                                                            D_24B10C->blk[1].angle);
    }
    if (a->floorKind != 1) {
        D_24B10C->blk[0].angle[0] = 0;
        D_24B10C->blk[1].angle[0] = 0;
    }
}

/* Brings the first angle of both turns back toward 0, by 0x200 a frame.
   File 2 only. */
void AlphaHunter_EaseAimBack(ActorD *a) {
    s16 v = D_24B10C->blk[0].angle[0];

    if (v > 0) {
        D_24B10C->blk[0].angle[0] = v - 0x200;
        if (D_24B10C->blk[0].angle[0] < 0) {
            D_24B10C->blk[0].angle[0] = 0;
        }
    } else if (v < 0) {
        D_24B10C->blk[0].angle[0] = v + 0x200;
        if (D_24B10C->blk[0].angle[0] > 0) {
            D_24B10C->blk[0].angle[0] = 0;
        }
    }
    v = D_24B10C->blk[1].angle[0];
    if (v > 0) {
        D_24B10C->blk[1].angle[0] = v - 0x200;
        if (D_24B10C->blk[1].angle[0] < 0) {
            D_24B10C->blk[1].angle[0] = 0;
        }
    } else if (v < 0) {
        D_24B10C->blk[1].angle[0] = v + 0x200;
        if (D_24B10C->blk[1].angle[0] > 0) {
            D_24B10C->blk[1].angle[0] = 0;
        }
    }
}
