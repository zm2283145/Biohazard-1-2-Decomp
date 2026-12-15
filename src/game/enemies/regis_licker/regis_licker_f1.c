/* FILE 1 ONLY | game > enemies > regis licker > regis_licker_f1.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "gamedecl.h"
#include "thing.h"

/* An actor's three angles and the halfword after them, copied as one. */
typedef struct {
    s16 x, y, z, w;
} Angles4;

extern u32 D_0048AD90[];        /* the event flags */
extern void (*D_006D6490[])(Thing *t);
extern u8 D_006D64E0[];

void conditionally_encode_actor_action_and_flush_changed_record_candidate(void *t, s8 n);
s32 is_session_submode_1_or_2();
void EvFlag_PutAsOurs(s32 id, s32 on);
void activate_actor_animation_track_banks(Thing *t);
s32 tick_actor_animation_tracks_candidate(void *t, f32 speed);
void select_related_actor_motion_or_tick_when_already_selected_candidate(void *t, s32 motion, f32 start);
f32 Thing_UpdateTargetDistance(Thing *t, void *target);
s16 Thing_GetTargetAngle(Thing *t, void *target);
u8 apply_related_actor_damage_and_choose_reaction_action_candidate(Thing *t);
void initialize_related_actor_transition_counter_or_random_variant_candidate(Thing *t);
s32 try_related_actor_interaction_after_vertical_and_action_admission_candidate(Thing *t);
void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, u8 *a, u8 *b);
void set_related_actor_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);

/* match: the AND through a helper loads the table word and the bit in the original's order. */
static inline u32 MaskedBits(u32 set, u32 mask) {
    return set & mask;
}

/* Plays motion 0x14, then 0x11. In room 0x23 of scenario 2 the second one sets the enemy's event flag (byte 0xBAC). */
void related_actor_motion14_then11_and_scenario_bit_publish_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x14, 0.0f);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        if (D_003065AA[0] == 2 && D_003065AA[1] == 0x23) {
            u8 id = t->unkBAC[0];

            if (!MaskedBits(D_0048AD90[id >> 5], 1 << (id & 0x1F))) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* The Regis Licker's frame: keeps its old angles, looks at its target, answers a hit, runs the function of its current
   action, moves it and tells the others what it did. */
void service_related_actor_damage_admission_primary_state_and_pose_response_candidate(Thing *t) {
    s32 r;
    void *target;

    *(Angles4 *)t->prevRot = *(Angles4 *)t->rot;
    t->unk54A = 0x17;
    t->unkBA5 = 1;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    target = t->target;
    if (target != 0) {
        t->unkBD4 = Thing_UpdateTargetDistance(t, target);
        t->unkBD8 = Thing_GetTargetAngle(t, target);
    }
    if (t->unk13F != 0) {
        r = apply_related_actor_damage_and_choose_reaction_action_candidate(t);
        if (r != 0) {
            if (r == 1) {
                initialize_related_actor_transition_counter_or_random_variant_candidate(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x301;
    } else {
        t->unkC94 &= ~0x301;
    }
    t->unkC29 = t->unkBA3;
    if (try_related_actor_interaction_after_vertical_and_action_admission_candidate(t) == 0) {
        D_006D6490[t->act[0]](t);
    }
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006D64E0, t->unkCD8);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    if (is_session_submode_1_or_2() == 1) {   /* match: the compare stays with nothing left to skip */
        return;
    }
}

/* Plays motions 0x12, 0x13 and 0x10 in turn, the last one on the floor, then starts action 4, step 1. In room 0x23 of
   scenario 2 it first sets event flag 0x12E. */
void func_005802C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x12, 0.0f);
        if (D_003065AA[0] == 2 && D_003065AA[1] == 0x23 && !(D_0048AD90[9] & 0x4000)) {
            EvFlag_PutAsOurs(0x12E, 1);
        }
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x13, 0.0f);
        break;
    case 3:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->unk170;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x10, 0.0f);
        break;
    case 5:
        if ((s8)tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            set_related_actor_action_and_initialize_transition_candidate(t, 4, 1);
        }
        break;
    }
}
