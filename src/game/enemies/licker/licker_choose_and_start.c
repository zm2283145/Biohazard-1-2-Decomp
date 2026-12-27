/* BOTH GAMES | game > enemies > licker > licker_choose_and_start.c */
/* Licker (type 0): choosing its next action (Licker_ChooseNextAction), starting an action
   (transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0) or a motion
   (request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810), picking an idle step, and the
   stages that leave and take up its resting crouch. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "licker_leap.h"

s8 Licker_PickResponseAction(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

s32 start_room23_mask_action(Thing *t);
void Licker_PickIdleStep(Thing *t);
void Licker_SetStepTimers(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
void Licker_ChooseNextAction(Thing *t);

Vec3 D_006DBD60 = { 0.0f, 1.0f, 0.0f };

Vec3 D_006DBD70 = { 0.0f, 50.0f, 0.0f };

/* Picks the next action toward its target when a step has finished, unless scenario 2 wants it elsewhere. It idles
   when the target interests it too little, leaves or takes up its resting motions first, and turns first (step 4)
   when a target within 130 is behind it.
   Both games. */
void Licker_ChooseNextAction(Thing *t) {
#ifndef VERSION_F2
    if (start_room23_mask_action(t)) {
        return;
    }
#endif
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->unkC25][t->targetIndex] < 250) {
        Licker_PickIdleStep(t);
        return;
    }
    if (Licker_PickResponseAction(t) < 0) {
        return;
    }
    if (t->act[0] == 1 && t->act[1] != 2 && t->act[1] != VER(13, 10) && (t->motion == 4 || t->motion == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == 2 && (t->act[1] == 1 || t->act[1] == 2) && t->motion != 4 && t->motion != 5) {
        t->act[2] = 12;
    } else if (t->act[0] == 1) {
        if (t->targetDist < 130.0f && (t->targetAngle < -0x4000 || t->targetAngle > 0x4000)) {
            t->act[3] = t->act[1];
            t->act[1] = 4;
        }
    }
#ifdef VERSION_F2
    Licker_SetStepTimersF2(t);
#else
    Licker_SetStepTimers(t);
#endif
    t->tellOthers = 7;
}

/* Starts an action at a step: remembers the old action, clears act[2] and act[3], sets the step's timers and tells
   the others.
   File 1 only. */
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Starts a motion from a frame, blending -6 into motions 0x15 to 0x17 and 10 frames in action 1 (not from a few
   motions); a motion that is playing already plays on.
   File 1 only. */
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (motion == 0x15 || motion == 0x16 || motion == 0x17) {
            blend = -6.0f;
        } else if (t->act[0] == 1 && cur != 8 && cur != 9 && cur != 0xE && cur != 0xF && cur != 0x10 && cur != 0x11 &&
                   cur != 0x26 && cur != 0x13) {
            blend = 10.0f;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

#ifdef VERSION_F2
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion,
                                                                                     f32 start);
#endif
/* Each game has its own function that starts a licker's motion. */
#define START_MOTION VER_LABEL(request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810, \
                               request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40)

/* Scales the licker's leap distance toward goal and starts motion 0x1A, motion 0x1B, or a pitch-weighted blend of the
   two across its active motion tracks.
   Both games. */
void Licker_StartPitchBlendedLeap(LickerLeapView *t, f32 *goal) {
    s16 pitch = 0;
    s16 ang[4];
    Vec3 targetPos;
    Vec3 dir;
    Vec3 up = D_006DBD60;
    Vec3 off = D_006DBD70;
    Vec3 zero = { 0 };
    f32 q[4];
    f32 m[16];
    f32 dist;
    f32 w;
    s16 i;

    switch (t->e.posture) {
    case 0:
        func_003404F0(&targetPos.x, t->e.pos, &off.x);
        break;
    case 1:
        Vec3_Scale(&off.x, t->normal, 50.0f);
        func_003404F0(&targetPos.x, t->e.pos, &off.x);
        break;
    case 2:
        Vec3_Sub(&targetPos.x, t->e.pos, &off.x);
        break;
    }
    Geom_PitchAndHeadingTo(ang, goal, &targetPos.x);
    dist = flvecCalcDistance(goal, &targetPos.x);
    PointToPoint(&dir.x, goal, &targetPos.x);
    dist += 100.0f;
    if (dist > 600.0f) {
        t->leapScale = D_00239E84;
    } else {
        t->leapScale = dist / 450.0f;
    }
    switch (t->e.posture) {
    case 0:
        pitch = ang[0] - t->e.rot[0];
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(t->normal, &up.x, q);
        flQuatCnv(q, m);
        flvecApplyMat33_2(&dir.x, m);
        Geom_PitchAndHeadingTo(ang, &dir.x, &zero.x);
        pitch = ang[0];
        break;
    case 2:
        pitch = -ang[0];
        break;
    }
    if (pitch == -0x4000) {
        START_MOTION((Thing *)t, 0x1B, 0.0f);
        return;
    } else if (pitch == 0) {
        START_MOTION((Thing *)t, 0x1A, 0.0f);
        return;
    } else if (pitch > -0x4000 && pitch < 0) {
        s32 idx;

        w = 1.0f - (f32)(-pitch) / 16384.0f;
        START_MOTION((Thing *)t, 0x1A, 0.0f);
        for (i = 0; (idx = i) < (u8)t->e.layerCount; i++) {
            t->savedRootMove = *(Vec3 *)t->e.rootMove;
            t->tracks[idx].event |= 8;
            t->tracks[idx].blendKind = 2;
            t->tracks[idx].blendStep = 0;
            t->tracks[idx].weight = w;
        }
        initialize_animation_channel(0.0f, (DrawObjFull *)t, 0xFD, 0, 1);
        blend_actor_primary_and_secondary_channel_nodes_candidate(
            (DrawObjFull *)t, 0, t->tracks[0].weight, 1.0f - t->tracks[0].weight);
        t->e.act[2] = 2;
        return;
    }
    if (t->e.posture == 2) {
        START_MOTION((Thing *)t, 0x1B, 0.0f);
    } else {
        START_MOTION((Thing *)t, 0x1A, 0.0f);
    }
    t->leapScale = 1.0f;
}

/* Stages 10 to 13 of act[2] that several steps share: motion 0x15 leaves the resting crouch, and motion 0x16 (0x17
   on the ceiling) takes it up again, then the step itself starts.
   Both games. */
void Licker_LeaveRestingPoseStep(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++;
        START_MOTION(t, 0x15, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 12:
        t->act[2]++;
        switch (t->posture) {
        case 0:
            START_MOTION(t, 0x16, 0.0f);
            break;
        case 1:
            START_MOTION(t, 0x16, 0.0f);
            break;
        case 2:
            START_MOTION(t, 0x17, 0.0f);
            break;
        }
        break;
    case 13:
        if (t->layers[0].frame == 22.0f) {
            t->act[2] = 0;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_hidden_and_react_f2.c. */
/* Starts an idle step of action 1: from the plain idle it picks at random one of four idle steps (0 to 3), leaving
   its resting crouch first, then sets the step's timers and tells the others.
   File 1 only. */
void Licker_PickIdleStep(Thing *t) {
    if (start_room23_mask_action(t)) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        switch (random_number(1) & 7) {
        case 0:
        case 1:
        case 2:
            t->nextStep = 1;
            break;
        case 3:
            t->nextStep = 2;
            break;
        case 4:
        case 5:
            t->nextStep = 3;
            break;
        default:
            t->nextStep = 0;
            break;
        }
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    if (t->motion == 4 || t->motion == 5) {
        t->act[2] = 10;
    }
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Clears the numbers the look-around step keeps between frames.
   Both games. */
void Licker_ClearLookHistory(Thing *t) {
    FIELD(t, s16, VER(0xD3A, 0xD52)) = FIELD(t, s16, VER(0xD3C, 0xD54)) = FIELD(t, s16, VER(0xD3E, 0xD56)) =
        FIELD(t, s16, VER(0xD40, 0xD58)) = FIELD(t, s16, VER(0xD36, 0xD4E)) = FIELD(t, s16, VER(0xD38, 0xD50)) =
            FIELD(t, u8, VER(0xD33, 0xD4B)) = 0;
}

#ifdef VERSION_F2
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
#endif

/* Goes on after a hit. Without health, or when the knock-down is 1000, it goes down (action 4, step 4); after
   motion 0x21 it crouches (action 1, step 13, File 2 step 10); else it picks its next action.
   Both games. */
void Licker_AfterHitStep(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        VER_LABEL(transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0,
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950)(t, 4, 4);
    } else if (t->motion == 0x21) {
        VER_LABEL(transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0,
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950)(t, 1, VER(0xD, 0xA));
    } else {
        Licker_ChooseNextAction(t);
    }
}
