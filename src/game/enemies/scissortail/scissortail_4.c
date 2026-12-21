/* BOTH GAMES | game > enemies > scissortail > scissortail_4.c */
/* Scissortail (type 36). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void activate_actor_animation_track_banks(Thing *t);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void Scissortail_SetStepTimers(Thing *t);
#ifdef VERSION_F2
void func_0062E560(Thing *t);
#endif
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
s32 choose_state_from_response(Thing *t);
s32 enter_probe_state_by_distance(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Starts action act at step step, keeping the old pair in unkBE8, with that step's timers, and tells the others (unkC36
   7).
   Both games. */
void Scissortail_SetAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
#ifdef VERSION_F2
    func_0062E560(t);
#else
    Scissortail_SetStepTimers(t);
#endif
    t->tellOthers = 7;
}

/* Builds its matrix from its angles, and from the quaternion at 0xD18 when it clings to a surface, and moves it by this
   frame's pushes: 0xD8 in its own frame, 0xE4 in the world's. Both are used up. */
#pragma push

/* match: common-subexpression removal off, so field addresses are not kept in saved registers. */
#pragma opt_common_subs off

/* File 1 only. */
void Scissortail_BuildMatrixAndMove(Thing *t) {
    f32 *m = t->mtx;
    f32 v[4];
    f32 q[16];

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->posture) {
        flQuatCnv(&FIELD(t, f32, VER(0xD18, 0xD18)), q);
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

#ifdef VERSION_F2
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
#endif

/* Mot_ChangeBlend: motion change blend.
   The frames to blend into motion over, from the motion being left (blend when none applies).
   Both games. */
static inline f32 Mot_ChangeBlend(Thing *t, s32 motion, s32 cur, f32 blend) {
    if (t->prevAct[0] == 0) {
        return blend;
    }
    if (t->act[0] == 1) {
        if (cur == 0x15 || cur == 0x10 || cur == 0x11) {
            blend = 20.0f;
        } else if (cur == 10 || cur == 11 || cur == 12 || cur == 13 || cur == 14 || cur == 0xF) {
            blend = 0.0f;
        } else if (cur != 0x29 && motion != 0x29 && cur != 0x2A && motion != 0x2A && motion != 0x2C &&
                   motion != 0x2D && motion != 0x2E) {
            blend = 10.0f;
        }
    } else if (t->act[0] == 2) {
        if (motion == 0x13) {
            blend = 20.0f;
        }
    }
    return blend;
}

/* Starts motion with the blend and start frame that suit the change; the same motion just runs on.
   Both games. */
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion) {
    f32 start;
    f32 blend;
    s32 cur = t->motion;

    blend = start = 0.0f;
    if (cur != motion) {
        blend = Mot_ChangeBlend(t, motion, cur, blend);
        if (motion == 3 && ((cur >= 3 && cur <= 5) || cur == 0x1E || cur == 0x1F || cur == 0x12)) {
            start = 68.0f;
        } else if (motion == 0x1A) {
            start = t->unkC40;
            t->unkC40 = 0.0f;
        }

#ifdef VERSION_F2 /* File 2's own version of the function */
        func_0057CC60(t, motion, start, blend);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
#endif
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Sub-steps 10 and 11: motion 6 to its end, then back to sub-step 0.
   Both games. */
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 6);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

#ifdef VERSION_F2
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_45_f2.c. */
/* Picks what to do about its target. Without one it goes on as it was; when it knows the target too little (unkBF8
   under 250) it idles. Otherwise choose_state_from_response picks; after that it runs (action 1 step 5) before an
   attack, turns (step 8) when the target is well off to the side, and ends the run with sub-step 10.
   File 1 only. */
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->unkC25][t->targetIndex] <= 249) {
        select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
        return;
    }
    if ((s8)choose_state_from_response(t) < 0) {
        return;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && !(t->prevAct[0] == 1 && t->prevAct[1] == 5)) {
        t->act[0] = 1;
        t->act[1] = 5;
        t->act[2] = 5;
    } else if (t->act[0] == 1 && t->act[1] == 5) {
        if (t->targetAngle < -0x800 || t->targetAngle > 0x800) {
            t->act[0] = 1;
            t->act[3] = t->act[1];
            t->act[1] = 8;
            t->act[2] = 0;
        }
    } else if (t->prevAct[0] == 1 && t->prevAct[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[2] = 10;
    }
    Scissortail_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Idles: action 1 at step 0 or, when it was already idling, at random step 0, 1, 3 or (mostly) 2; coming from a run
   (step 5) it starts at sub-step 10. In room 0x12 of scenario 1 a probe point it has reached comes first.
   File 1 only. */
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t) {
    if (gOptions.scenario == 1 && gOptions.room == 0x12 && (s8)enter_probe_state_by_distance(t)) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] >= 0 && t->act[1] < 4) {
        switch (random_number(1) & 0xF) {
        case 0:
            t->nextStep = 0;
            break;
        case 1:
            t->nextStep = 1;
            break;
        case 2:
            t->nextStep = 3;
            break;
        default:
            t->nextStep = 2;
            break;
        }
    } else {
        t->nextStep = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    if (t->prevAct[0] == 1 && t->prevAct[1] == 5) {
        t->act[2] = 10;
    }
    Scissortail_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Starts a jump or fall: from its upward speed v (0xAC), the height h to fall and the gravity step, works out how many
   frames it takes (unkE).
   Both games. */
void derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    t->forward[1] = v;
    t->unkD0 = step;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* NOT USED BY FILE 2: its own is in game/player/player_28_f2.c. */
/* Starts motion 8 (k 2, 6, 10 or 0x10), 9 (k 7 or 0xB) or 0 from its beginning.
   File 1 only. */
void map_signed_response_kind_to_motion8_9_or_zero_and_activate(Thing *t, s8 k) {
    switch (k) {
    case 2:
    case 6:
    case 10:
    case 0x10:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        break;
    case 7:
    case 0xB:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 9);
        break;
    default:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0);
        break;
    }
    activate_actor_animation_track_banks(t);
}
