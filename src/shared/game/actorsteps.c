/* GAME.BIN: enemy motion steps and hit reactions. */

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad[0x1E4];
    f32 frame;
    f32 end;
} MotionView;

s32 test_frame_in_open_window(Thing *t);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
void func_00658520(Thing *t);
void func_006564A0(Thing *t);
void select_actor_state_five_pattern_and_random_route_hold(Thing *t);
void func_00657EE0(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
void choose_actor_6c_path_action(Thing *t);
void save_actor_6c_state(Thing *t);

/* Wait for motion 8 to finish before choosing the next pattern. */
void func_00656A00(Thing *t) {
    MotionView *motion = (MotionView *)t;
    u32 blend;

    switch (t->act[3]) {
    case 0:
        blend = test_frame_in_open_window(t) & 0xFF;
        if (blend != 0) {
            t->act[3]++;
            t->parts[33] = 0;
            func_00658760(t, 8, 0, 0.0f, (f32)blend);
        }
        break;
    case 1:
        if (!(motion->frame < motion->end)) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                select_actor_state_one_pattern_with_health_weighted_rejection(t);
                return;
            }
            func_00658520(t);
            return;
        }
        break;
    }
    FIELD(t, s16, 0xC) = 0x7FFF;
    func_006564A0(t);
}

/* State five also waits for the hold timer to expire. */
void func_00658420(Thing *t) {
    MotionView *motion = (MotionView *)t;
    u32 blend;
    s16 left;

    switch (t->act[3]) {
    case 0xFF:
    case 0:
        blend = test_frame_in_open_window(t) & 0xFF;
        if (blend != 0) {
            t->act[3]++;
            t->parts[33] = 0;
            func_00658760(t, 8, 0, 0.0f, (f32)blend);
        }
        break;
    case 1:
        left = FIELD(t, s16, 0xC) - 1;
        FIELD(t, s16, 0xC) = left;
        if (left <= 0 && !(motion->frame < motion->end)) {
            select_actor_state_five_pattern_and_random_route_hold(t);
        }
        break;
    }
    func_00657EE0(t);
}

/* Three-step tick (act[2] 0 to 2): starts a motion, lowers the actor while its timer runs, then picks a target and
   its next action when the animation ends. */
void func_00694B70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->pos[1] -= 10.0f;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                t->act[2]++;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x17, 0.0f);
            }
        }
        /* fall through */
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                choose_actor_6c_path_action(t);
            } else {
                save_actor_6c_state(t);
            }
        }
        break;
    }
}

/* Picks the hit reaction step of the 0x697F10 actor from its alignment mode and its class byte. */
void select_hit_reaction(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 0:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            break;
        }
        break;
    case 1:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 7;
            break;
        case 1:
            t->act[1] = 7;
            break;
        case 2:
            t->act[1] = 7;
            break;
        }
        break;
    case 2:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 8;
            break;
        case 1:
            t->act[1] = 8;
            break;
        case 2:
            t->act[1] = 8;
            break;
        }
        break;
    case 3:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 3;
            break;
        case 1:
            t->act[1] = 4;
            break;
        case 2:
            t->act[1] = 5;
            break;
        }
        break;
    }
}
