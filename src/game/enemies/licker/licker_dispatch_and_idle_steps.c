/* BOTH GAMES | game > enemies > licker > licker_dispatch_and_idle_steps.c */
/* Licker (type 0), File 1: the dispatchers of actions 2 to 5 and the steps of idling, side stepping, turning,
   falling down
   and waiting to come out. Which function runs each step is listed in licker.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

extern u8 gEnemySetsDead[];

extern void (*jtbl_006DBC20[])(Thing *t);
extern void (*jtbl_006DBC30[])(Thing *t);
extern void (*jtbl_006DBC50[])(Thing *t);
extern void (*jtbl_006DBC80[])(Thing *t);

#ifndef VERSION_F2
void Licker_DropInStep();
void Licker_FadeOutStep();
void Licker_FallDownStep(Enemy *t);
void Licker_FallFromSurfaceStep();
void Licker_Flinch(Enemy *t);
void Licker_HiddenSignalStep();
void Licker_HideStep();
void Licker_HoldTargetStep();
void Licker_KnockedOffSurfaceStep();
void Licker_LieDownStep();
void Licker_LieOtherSideStep();
void Licker_LieStep();
void Licker_MeleeAttackStep(Enemy *t);
void Licker_PounceStep();
void Licker_ReachForTargetStep();
void Licker_RecoilAndFall();
void Licker_RecoilFallStep();
void Licker_RecoilStep();
void Licker_ReturnFromHidingStep();
void Licker_WaitToComeOutStep(Enemy *t);
void Licker_WalkInStep();
void tick_actor_61c3e0_primary_four_motion2a();
void tick_actor_61c3e0_primary_four_motion2b();
void tick_actor_61c3e0_primary_four_motion2e();
void tick_actor_61c3e0_primary_four_motion2f();
#endif

#ifndef VERSION_F2
/* Attacks. */
void (*jtbl_006DBC20[4])(Enemy *t) = {
    (void (*)(Enemy *t))Licker_MeleeAttackStep, (void (*)(Enemy *t))Licker_ReachForTargetStep,
    (void (*)(Enemy *t))Licker_PounceStep, (void (*)(Enemy *t))Licker_HoldTargetStep,
};

/* After a hit. */
void (*jtbl_006DBC30[6])(Enemy *t) = {
    (void (*)(Enemy *t))Licker_Flinch, (void (*)(Enemy *t))Licker_RecoilStep,
    (void (*)(Enemy *t))Licker_RecoilFallStep, (void (*)(Enemy *t))Licker_KnockedOffSurfaceStep,
    (void (*)(Enemy *t))Licker_FallFromSurfaceStep, (void (*)(Enemy *t))Licker_RecoilAndFall,
};

/* Down. */
void (*jtbl_006DBC50[9])(Enemy *t) = {
    (void (*)(Enemy *t))Licker_FallDownStep, (void (*)(Enemy *t))tick_actor_61c3e0_primary_four_motion2a,
    (void (*)(Enemy *t))tick_actor_61c3e0_primary_four_motion2b, (void (*)(Enemy *t))Licker_LieStep,
    (void (*)(Enemy *t))Licker_LieDownStep, (void (*)(Enemy *t))tick_actor_61c3e0_primary_four_motion2e,
    (void (*)(Enemy *t))tick_actor_61c3e0_primary_four_motion2f, (void (*)(Enemy *t))Licker_LieOtherSideStep,
    (void (*)(Enemy *t))Licker_FadeOutStep,
};

/* Hidden. */
void (*jtbl_006DBC80[6])(Enemy *t) = {
    (void (*)(Enemy *t))Licker_WaitToComeOutStep, (void (*)(Enemy *t))Licker_ReturnFromHidingStep,
    (void (*)(Enemy *t))Licker_DropInStep, (void (*)(Enemy *t))Licker_WalkInStep,
    (void (*)(Enemy *t))Licker_HiddenSignalStep, (void (*)(Enemy *t))Licker_HideStep,
};
#endif

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 2 (attacking): shows the licker at full colour on its first frame and runs the step in act[1].
   File 1 only. */
void Licker_RunAttackAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DBC20[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4 (down or dead): on its first frame shows it at full colour and sets it to hold on to the floor, then
   runs the step in act[1].
   File 1 only. */
void Licker_RunDownAction(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->posture = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DBC50[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 3 (hurt): marks its enemy set as hurt, on the first frame shows it at full colour, then runs the step in
   act[1].
   File 1 only. */
void Licker_RunHurtAction(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DBC30[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 5 (hidden): makes it unhittable, switches its floor handling off, on the first frame restores full colour,
   then runs the step in act[1].
   File 1 only. */
void Licker_RunHiddenAction(Thing *t) {
    t->noHitTimer = 0xFF;
    t->noFloor = 1;
    t->enemyFlags |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DBC80[t->act[1]](t);
}
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);

#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#endif
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
void Licker_ChooseNextAction(Thing *t);
extern f32 gEnemySpeedsColumn2[][3];

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 2, step 0. Plays its close attack (motion 0x18 or 0x19, by act[3]) with the matching contact box, then
   picks the next action.
   File 1 only. */
void Licker_MeleeAttackStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x18, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 4, 1);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x19, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 5, 1);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            t->parts[33] |= 1;
            Licker_ChooseNextAction(t);
        }
        break;
    case 0xC:
        t->act[2] = 0;
        break;
    }
}
s32 get_first_room_owner(u16 room);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void Licker_PickIdleStep(Thing *t);
void Licker_ChooseLieStepByHealth(Thing *t);
extern u8 D_0071A05A[];
extern u8 gEnemySetsReleased[];

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4, step 0. Puts the licker at its surface height (turned half round after the falling recoil, motion
   0x23), plays motion 0x29, then lies down: step 3 alive, step 2 dead.
   File 1 only. */
void Licker_FallDownStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x23) {
            t->rot[1] += -0x8000;
        }
        t->pos[1] = FIELD(t, f32, VER(0xD2C, 0xD2C));
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Licker_ChooseLieStepByHealth(t);
        }
        break;
    }
}

/* Waits in its idle motion until its set record is released (gEnemySetsReleased), then, on the console that owns the
   room,
   tells the others and starts idling.
   File 1 only. */
void Licker_WaitToComeOutStep(Thing *t) {
    t->moveFlags |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        switch (t->posture) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (gGame.playerNo == get_first_room_owner(t->scenario)) {
            if (gEnemySetsReleased[t->set * 0x60] != 0) {
                t->unkC2B = 0;
                D_0071A05A[t->set * 0x60] = 0;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                Licker_PickIdleStep(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
void Licker_AfterHitStep(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 3, step 0. Plays a reaction motion (0x1F plus the variant in act[3]), then goes on by its health.
   File 1 only. */
void Licker_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, t->act[3] + 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Licker_AfterHitStep(t);
        }
        break;
    }
}
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

extern u8 gFrameStep;

void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ReactToTarget(Thing *t);
extern f32 gEnemySpeeds[][3];

/* Action 1, step 8. Plays its idle motion once (the ceiling one on the ceiling), then picks the next action.
   Both games. */
void Licker_IdleThenChooseStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (t->posture) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Licker_ChooseNextAction(t);
        }
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 9. Side steps (motion 0xB or 0xA, by act[3]) until the wait ends, then picks the next action.
   File 1 only. */
void Licker_SideStepOppositeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Licker_ChooseNextAction(t);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 0. Idles until the wait, counted in loops of the motion, ends, then picks an idle step; goes for a
   target that comes within 250.
   Both games. */
void Licker_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (t->posture) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                Licker_PickIdleStep(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            Licker_ReactToTarget(t);
        }
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}
s16 S16_ClampAbs(s16 v, s16 limit);

void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 1, step 7. Side steps (motion 0xA or 0xB, by act[3]) while turning toward the target, until the wait ends,
   then picks the next action.
   File 1 only. */
void Licker_SideStepTurnStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Licker_ChooseNextAction(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 4. Turns on the spot (motion 0xC or 0xD) until it nearly faces its target or the wait ends, then
   goes on to the step saved in act[3].
   Both games. */
void Licker_TurnToFaceTargetStep(Thing *t) {
    s16 n;

    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->targetAngle < 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xD, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xC, 0.0f);
        }
        t->unk9A = gFrameStep * 585;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}
