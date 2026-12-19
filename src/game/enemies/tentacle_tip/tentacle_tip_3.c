/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_3.c */
/* Severed tentacle tip (type 55). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */

s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, void *p, u32 range, s32 a, f32 far);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t);
void func_005B7E40(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void activate_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
u8 TentacleTip_PickNearestPlayer(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Starts motion from frame start, blending by 10 in action 1; the same motion just runs on.
   File 1 only. */
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            blend = 10.0f;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Picks what to do about its target. Without one it goes on as it was; when it knows the target too little (unkBF8
   under 250) it idles. It attacks (action 2) when it can hit the target and their heights are within 200; otherwise
   it waits or crawls (action 1, steps 3 to 5); instead of waiting it turns (step 6) when the target is off to the
   side.
   Both games. */
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t) {
    s8 next = 0;
    Thing *p = t->target;
    u16 r;
    s16 k;

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->unkC25][t->targetIndex] < 250) {
        choose_variant_f_random_primary_one_state_zero_to_two_candidate(t);
        return;
    }
    if (test_and_apply_related_actor_interaction_admission_candidate(t, p, 0x3FFC, 4, 100.0f)) {
        if (flAbs(p->pos[1] - t->pos[1]) < 200.0f) {
            next = 4;
        }
    } else if (!(t->targetDist <= 100.0f)) {
        next = 1;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    switch (next) {
    case 1:
        r = random_number(1);
        t->act[0] = 1;
        k = r & 0xF;
        if (k < 2) {
            t->act[1] = 3;
        } else if (k < 9) {
            t->act[1] = 4;
        } else {
            t->act[1] = 5;
        }
        break;
    case 4:
        t->act[0] = 2;
        t->act[1] = 0;
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == 1 && t->act[1] == 3 && (t->targetAngle < -0x800 || t->targetAngle > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 6;
    }
    func_005B7E40(t);
    t->tellOthers = 1;
}

/* Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36
   1).
   Both games. */
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B7E40(t);
    t->tellOthers = 1;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Idles: starts action 1 at a random step, 0 to 2.
   File 1 only. */
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->nextStep = random_number(1) % 3;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    func_005B7E40(t);
    t->tellOthers = 1;
}

/* Starts a jump or fall: from its upward speed v (0xD04), the height h to fall and the gravity step, works out how many
   frames it takes (unkE).
   Both games. */
void initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(Thing *t, f32 h, f32 v) {
    f32 step = gFrameStep;

    FIELD(t, f32, VER(0xD04, 0xD1C)) = v;
    t->unkD0 = step;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * step * h)) / step;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_30_f2.c. */
/* Looks for a target: one it knows well enough (250), and then the nearest player in danger, who comes first. Returns
   whether there is one.
   File 1 only. */
u8 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t) {
    u8 a = Thing_PickTarget(t, 0xFA);
    u8 b = TentacleTip_PickNearestPlayer(t);

    return a || b;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_30_f2.c. */
/* Starts motion 0xB from frame 50 (in action 4, dead), or motion 0 from its beginning.
   File 1 only. */
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t) {
    if (t->act[0] == 4) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0xB, 50.0f, 0.0f);
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}
