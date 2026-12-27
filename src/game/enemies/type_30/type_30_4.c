/* BOTH GAMES | game > enemies > type 30 > type_30_4.c */
/* GAME.BIN: action states of several enemy kinds, a motion layer's step and a fading effect. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "vu0.h"
extern f32 D_00239DFC;
extern u8 gFrameStep;
extern f32 kTwoPi;

void func_003404F0(f32 *out, f32 *a, f32 *b);
void pick_random_step(Thing *t);
u16 random_number(s32 n);
s32 Thing_PickTarget(); /* match: no prototype, as tick_spin_in_place leaves the range out */
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
void choose_actor_60bd20_target_approach_or_contact_state_candidate(Thing *t);
void update_swinging_turn(Thing *t, s16 yaw, s32 limit);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

Vec3 D_006DAD60 = {17.0f, 0.0f, 0.0f};

/* Runs at its target in swinging turns; picks the next state when the timer ends or the target is within 150.
   Both games. */
void tick_chase_turn(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 4);
        activate_actor_animation_track_banks(t);
        if (t->prevAct[1] != 6) {
            t->unk9A = 0;
            t->timer2 = 60 / gFrameStep;
            t->unkC37 = t->act[3];
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else {
            if (t->targetDist < 150.0f) {
                choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
            } else {
                update_swinging_turn(t, t->targetAngle, 0x638E);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_00239DFC);
        break;
    }
}

/* Stands with motion 0 until the timer ends; coming from action 4 step 1 it is first moved by a fixed offset turned
   to its heading.
   Both games. */
void start_chase_rotated(Thing *t) {
    Vec3 offset;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0);
        activate_actor_animation_track_banks(t);
        if (t->prevAct[0] == 4 && t->prevAct[1] == 1) {
            offset = D_006DAD60;
            flvecRotY((f32 *)&offset, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
            func_003404F0(t->pos, t->pos, (f32 *)&offset);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Roams in swinging turns around a random bias until the timer ends, unless a target comes within 250.
   Both games. */
void tick_roam(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 3);
        activate_actor_animation_track_banks(t);
        if (t->prevAct[1] != 3) {
            t->unk9A = 0;
            t->timer2 = 60 / gFrameStep;
            t->unkC37 = random_number(1) & 1;
        }
        t->act[3] = (random_number(1) & 0x1F) - 0xF;
        break;
    case 1:
        if (--t->timer1 < 0) {
            pick_random_step(t);
        } else {
            update_swinging_turn(t, t->act[3], 0x2AAB);
            if (Thing_PickTarget(t, 0xFA)) {
                choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_00239DFC);
        break;
    }
}
