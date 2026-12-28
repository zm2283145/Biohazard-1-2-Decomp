/* FILE 2 ONLY | game > enemies > licker > licker_steps_f2.c */
/* Licker (type 0), File 2: the action dispatchers and the steps File 2 builds from its own copy of the code.
 *
 * File 2's steps (its action tables start at D_0071D860):
 *   Action 1, moving (Licker_RunMovingAction, in licker_move_and_heading_f2.c): 0 Licker_IdleStep, 2 LookAroundStep,
 *     3 SpinStep, 4 TurnToFaceTargetStep, 5 ChaseWalkStep, 6 ChaseRunStep, 7 SideStepTurnStep, 8 IdleThenChooseStep,
 *     9 SideStepTurnRepeatStep, 10 CrouchWaitStep, 11 JumpDownStep, 14 WalkOntoCeilingStep, 15 GlideToSavedPointStep.
 *   Action 2, attacking (Licker_RunAttackAction): 0 MeleeAttackStep, 1 ReachForTargetStep.
 *   Action 3, hurt (Licker_RunHurtAction): 0 Flinch, 1 RecoilStep, 2 RecoilFallStep, 4 FallFromSurfaceStep.
 *   Action 4, down or dead (Licker_RunDownAction): 0 FallDownStep, 1 ReviveStep, 3 LieStep, 4 LieDownStep,
 *     5 ReviveOtherSideStep, 7 LieOtherSideStep, 8 FadeOutStep.
 *   Action 5, hidden (Licker_RunHiddenAction): 0 to 3 do nothing, 4 HiddenSignalStep, 5 HideStep.
 * The licker's own opener, with File 1's numbers and the idea of the steps, is in licker.c. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "item.h"
#include "talkcond.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "vu0.h"

extern f32 gEnemySpeeds[][3];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(ActorD *a, s32 motion, f32 start);
void Licker_ChooseNextAction(ActorD *a);
void Licker_LeaveRestingPoseStep(ActorD *a);
void func_003404F0(f32 *out, f32 *a, f32 *b);

extern EnemySet gEnemySets[];
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorD *a, s32 x, s32 y);
void Licker_AfterHitStep(ActorD *a);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(ActorD *a, s32 x, s32 y);
void Enemy_ForgetTargets();
extern u8 gFrameStep;
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);

s16 S16_ClampAbs(s16 v, s16 limit);
extern f32 gEnemySpeedsColumn2[][3];
extern void (*jtbl_0071D8C0[])(ActorD *a);
extern void (*jtbl_0071D8D0[])(ActorD *a);
extern void (*jtbl_0071D8F0[])(ActorD *a);
extern void (*jtbl_0071D920[])(ActorD *a);
/* Action 1, step 7. Side steps (motion 0xA or 0xB, by act[3]) while turning toward the target until the timer ends,
   then picks the next action; steps 10 and 11 of act[2] run the motions 0x15 to 0x17 stages.
   File 2 only. */
void Licker_SideStepTurnStep(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Licker_ChooseNextAction(a);
        } else {
            a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(a);
        break;
    }
}

/* Action 1, step 9. The same code as step 7: the original has it twice.
   File 2 only. */
void Licker_SideStepTurnRepeatStep(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Licker_ChooseNextAction(a);
        } else {
            a->rot[1] += S16_ClampAbs(a->unkBF4, a->unkBF6);
        }
        tick_actor_animation_tracks_candidate(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(a);
        break;
    }
}

/* Action 1, step 15. Glides the licker to a stored point over 20 frames (motion 6 or 7), then restores the action
   it saved.
   File 2 only. */
void Licker_GlideToSavedPointStep(ActorD *a) {
    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 7, 0.0f);
            activate_actor_animation_track_banks(a);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 6, 0.0f);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        if (--a->unkCD4 <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)((SavedTargetThing *)a)->savedPos;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Action 2 (attacking): on the first frame shows the licker at full colour, then runs the step in act[1].
   File 2 only. */
void Licker_RunAttackAction(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->partShown[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8C0[a->act[1]](a);
}

/* Action 2, step 0. Plays its close attack (motion 0x18 or 0x19, by act[3]) with the matching contact box, then
   picks the next action.
   File 2 only. */
void Licker_MeleeAttackStep(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->contactFlags &= 0xFE;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x18, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 4, 1);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x19, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 5, 1);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, gEnemySpeedsColumn2[a->unkBB8.byte[1]][0]) > 0) {
            a->contactFlags |= 1;
            Licker_ChooseNextAction(a);
        }
        break;
    case 0xC:
        a->act[2] = 0;
        break;
    }
}

/* Action 3 (hurt): marks the licker unhittable when it has no health, marks its enemy set as hurt, on the first
   frame shows it at full colour, then runs the step in act[1].
   File 2 only. */
void Licker_RunHurtAction(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = 0xFF;
    }
    gEnemySets[a->unkBB0].dead |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->partShown[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8D0[a->act[1]](a);
}

/* Action 3, step 0. Plays a reaction motion (0x1F plus the variant in act[3]), then goes on by its health.
   File 2 only. */
void Licker_Flinch(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, a->act[3] + 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            Licker_AfterHitStep(a);
        }
        break;
    }
}

/* Action 4 (down or dead): marks it unhittable when it has no health, on the first frame shows it at full colour
   and sets it to hold on to the floor, then runs the step in act[1].
   File 2 only. */
void Licker_RunDownAction(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = 0xFF;
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkBB8.byte[3] = 0;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->partShown[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8F0[a->act[1]](a);
}

/* Action 4, step 0. Puts the licker at its surface height (turned half round after the falling recoil, motion
   0x23), plays motion 0x29, then lies down: step 3 alive, step 2 dead.
   File 2 only. */
void Licker_FallDownStep(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->motion == 0x23) {
            a->rot[1] += 0x8000;
        }
        a->pos[1] = *(f32 *)&a->unkD44;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (a->hp > 0) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 3);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 2);
            }
        }
        break;
    }
}

/* Action 4, step 3. Lies there (motion 0x2C) until its wait is over, then gets up (step 1). From act[2] 5 it lies
   there at once.
   File 2 only. */
void Licker_LieStep(ActorD *a) {
    s16 left;

    a->unkCB0 |= 0x201;
    a->moveFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x2C, 0.0f);
        activate_actor_animation_track_banks(a);
        Enemy_ForgetTargets(a);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 1);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x2C, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action 4, step 7. Lies there (motion 0x30) until its wait is over, then gets up (step 5).
   File 2 only. */
void Licker_LieOtherSideStep(ActorD *a) {
    s16 left;

    a->unkCB0 |= 0x201;
    a->moveFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x30, 0.0f);
        activate_actor_animation_track_banks(a);
        Enemy_ForgetTargets(a);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 5);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x30, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Action 4, step 8. Fades the dead licker out over one second, then marks its enemy set as hidden, tells the others
   and goes to action 5, step 1.
   File 2 only. */
void Licker_FadeOutStep(ActorD *a) {
    s16 span;
    u8 fade;

    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->hp = 0;
        span = 60 / gFrameStep;
        a->timer0 = span;
        a->timer1 = span;
        break;
    case 1:
        if (--a->timer1 <= 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 5, 1);
            a->unkC48 = 2;
            gEnemySets[a->unkBB0].hiddenStep = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
        } else {
            fade = a->timer1 * 255 / a->timer0;
            a->unkCE6 = fade;
            a->unkCE5 = fade;
            a->unkCE4 = fade;
            a->unkCE7 = fade;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 0.0f);
}

/* Action 5 (hidden): makes it unhittable, switches its floor handling off, on the first frame restores full colour,
   then runs the step in act[1].
   File 2 only. */
void Licker_RunHiddenAction(ActorD *a) {
    a->noHitTimer = 0xFF;
    a->unkBBC.byte[1] = 1;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->partShown[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D920[a->act[1]](a);
}

/* Action 5, step 0 (File 2): does nothing. File 1 uses this step to wait for the room to release the licker.
   File 2 only. */
void Licker_HiddenStepEmpty(ActorD *a) {
}

/* Action 5, step 1 (File 2): does nothing.
   File 2 only. */
void Licker_HiddenStepEmptyOne(void) {
}

/* Action 5, step 2 (File 2): does nothing.
   File 2 only. */
void Licker_HiddenStepEmptyTwo(void) {
}

/* Action 5, step 3 (File 2): does nothing.
   File 2 only. */
void Licker_HiddenStepEmptyThree(void) {
}

/* Action 5, step 5. Hides the licker and takes it out of play.
   File 2 only. */
void Licker_HideStep(ActorD *a) {
    a->moveFlags |= 0x1F;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    a->visible = 0;
}

#pragma push
/* match: common-subexpression removal off, so field addresses are not kept in saved registers (as in the shared
   copy). */
#pragma opt_common_subs off
/* Builds the licker's matrix from its rotation (and the tilt of the wall or ceiling it holds), moves it by its own
   movement and the outside push stored for this frame, and clears both.
   File 2 only. */
void Licker_BuildMatrixAndMove(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->posture) {
        flQuatCnv(&FIELD(t, f32, 0xD30), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &t->pushLocal[0], m);
    t->pos[0] += v[0] + t->pushWorld[0];
    t->pos[1] += v[1] + t->pushWorld[1];
    t->pos[2] += v[2] + t->pushWorld[2];
    t->pushLocal[2] = 0.0f;
    t->pushLocal[1] = 0.0f;
    t->pushLocal[0] = 0.0f;
    t->pushWorld[2] = 0.0f;
    t->pushWorld[1] = 0.0f;
    t->pushWorld[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* The same function again: the original program keeps two copies of it.
   File 2 only. */
void func_0062ECA0(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->posture) {
        flQuatCnv(&FIELD(t, f32, 0xD30), q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(v, &t->pushLocal[0], m);
    t->pos[0] += v[0] + t->pushWorld[0];
    t->pos[1] += v[1] + t->pushWorld[1];
    t->pos[2] += v[2] + t->pushWorld[2];
    t->pushLocal[2] = 0.0f;
    t->pushLocal[1] = 0.0f;
    t->pushLocal[0] = 0.0f;
    t->pushWorld[2] = 0.0f;
    t->pushWorld[1] = 0.0f;
    t->pushWorld[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}
#pragma pop

void Licker_ReachForTargetStep();
void Licker_PounceStep();
void Licker_HoldTargetStep();
void Licker_RecoilStep();
void Licker_RecoilFallStep();
void Licker_KnockedOffSurfaceStep();
void Licker_FallFromSurfaceStep();
void Licker_RecoilAndFall();
void Licker_ReviveStep();
void func_005FB5D0();
void Licker_LieDownStep();
void Licker_ReviveOtherSideStep();
void func_005FBA20();
void Licker_HiddenSignalStep();
void (*jtbl_0071D8C0[4])() = {
    (void (*)())Licker_MeleeAttackStep,
    (void (*)())Licker_ReachForTargetStep,
    (void (*)())Licker_PounceStep,
    (void (*)())Licker_HoldTargetStep,
};

void (*jtbl_0071D8D0[6])() = {
    (void (*)())Licker_Flinch,
    (void (*)())Licker_RecoilStep,
    (void (*)())Licker_RecoilFallStep,
    (void (*)())Licker_KnockedOffSurfaceStep,
    (void (*)())Licker_FallFromSurfaceStep,
    (void (*)())Licker_RecoilAndFall,
};

void (*jtbl_0071D8F0[9])() = {
    (void (*)())Licker_FallDownStep,
    (void (*)())Licker_ReviveStep,
    (void (*)())func_005FB5D0,
    (void (*)())Licker_LieStep,
    (void (*)())Licker_LieDownStep,
    (void (*)())Licker_ReviveOtherSideStep,
    (void (*)())func_005FBA20,
    (void (*)())Licker_LieOtherSideStep,
    (void (*)())Licker_FadeOutStep,
};

void (*jtbl_0071D920[6])() = {
    (void (*)())Licker_HiddenStepEmpty,
    (void (*)())Licker_HiddenStepEmptyOne,
    (void (*)())Licker_HiddenStepEmptyTwo,
    (void (*)())Licker_HiddenStepEmptyThree,
    (void (*)())Licker_HiddenSignalStep,
    (void (*)())Licker_HideStep,
};
