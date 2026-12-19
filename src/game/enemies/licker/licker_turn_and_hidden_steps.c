/* BOTH GAMES | game > enemies > licker > licker_turn_and_hidden_steps.c */
/* Licker (type 0): the steps of turning away or on the spot, side stepping while turning, walking in, fading out
   when dead and
   waiting hidden for its enemy set's signal. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"

/* File 2 names these callees by its own addresses. */
#ifdef VERSION_F2
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 \
    select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define AlphaHunter_ChangeMotionNoBlend \
    AlphaHunter_ChangeMotionNoBlendF2
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#define AlphaHunter_ChangeMotion \
    AlphaHunter_ChangeMotionF2
#endif
extern u8 gFrameStep;
extern f32 gEnemySpeeds[][3];
extern EnemySet gEnemySets[];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void Licker_PickIdleStep(Thing *t, s32 a);
void Licker_ReactToTarget(Thing *t);
s32 Thing_PickTarget(); /* match: no prototype, as tick_spin_in_place leaves the range out */
s16 S16_ClampAbs(s16 v, s16 lim);

void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChooseNextAction(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);

/* Action 5, step 3. Walks in (motion 6) for five seconds, then tells its enemy set it is out and goes to action 1.
   File 1 only. */
void Licker_WalkInStep(Thing *t) {
    t->moveFlags |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer1 = 300 / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 1, step 12. Side steps (motion 0xA or 0xB, by act[3]) while turning toward the target, until the wait
   ends. The code is the same as step 7: the original has it twice.
   File 1 only. */
void Licker_SideStepTurnRepeatStep(Thing *t) {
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

/* Action 1, step 10. Turns its back on the target (motion 0xC or 0xD) until it faces away or the wait ends, then
   goes to step 11 (back away).
   File 1 only. */
void Licker_TurnAwayStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xD, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xC, 0.0f);
        }
        t->unk9A = gFrameStep * 585;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->timer1 < 0 || t->targetAngle > 0x7000 || t->targetAngle < -0x7000) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0xB);
        } else {
            t->rot[1] += S16_ClampAbs((s16)(u16)(t->targetAngle + 0x8000), t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 3. Turns on the spot to the side act[3] gives until the timer ends, then idles, unless a target
   comes within 250.
   Both games. */
void tick_spin_in_place(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = gFrameStep * 585;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xC, 0.0f);
        } else {
            t->unk9A = gFrameStep * -585;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xD, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->timer1 < 0) {
            Licker_PickIdleStep(t, 0xFA);
        } else {
            if (Thing_PickTarget(t)) {
                Licker_ReactToTarget(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_steps_f2.c. */
/* Action 4, step 8. Fades the dead licker out over one second, then marks its enemy set as hidden, tells the others
   and goes to action 5, step 1.
   File 1 only. */
void Licker_FadeOutStep(Thing *t) {
    s16 frames;
    u8 level;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        frames = 60 / gFrameStep;
        t->timer0 = frames;
        t->timer1 = frames;
        break;
    case 1:
        if (--t->timer1 <= 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 5, 1);
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 2;
            gEnemySets[t->set].hiddenStep = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        } else {
            level = t->timer1 * 255 / t->timer0;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = level;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 0.0f);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_hidden_and_react_f2.c. */
/* Action 5, step 4. Stays hidden until its enemy set is released, then shows (motion 6) for a number of seconds set
   by the room, tells the others and hides again.
   File 1 only. */
void Licker_HiddenSignalStep(Thing *t) {
    t->moveFlags |= 5;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->posture = 0;
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
            activate_actor_animation_track_banks(t);
            t->timer1 = t->params[5] * 60 / gFrameStep;
        }
        break;
    case 2:
        if (--t->timer1 < 0) {
            t->act[2]++;
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 6;
            gEnemySets[t->set].hiddenStep = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    }
}
