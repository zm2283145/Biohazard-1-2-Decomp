/* GAME.BIN: the 6EDEC0 actor update and the 6D actor's landing response. */

#include "common.h"
#include "thing.h"

#ifdef VERSION_F2
#define func_006BBBD0 func_006CBA10
#endif

typedef struct {
    s16 v[4];
} Rot4;

extern u8 D_0023BF7C;
extern f32 D_006F4DC8[][3];
extern void (*D_006FFED0[])(Thing *);
extern u8 D_006FFEE8[];

void Thing_UpdateTargetRelation(Thing *t, void *target);
void decrement_actor_c2e_timer(Thing *t);
s32 func_006BBC80(Thing *t, s32 a);
void func_006BBBD0(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 code);
void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, void *defs, void *ks);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 id, s32 bank);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);

/* Save the previous pose, handle a hit, then run the current action and update the joints. */
void tick_actor_6edec0_snapshot_response_primary_dispatch_and_joint_slots_candidate(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F && func_006BBC80(t, 0)) {
        func_006BBBD0(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->unkBA3;
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC94 &= ~8;
    D_006FFED0[t->act[0]](t);
    t->unk54A |= 0x25;
    t->unkBA5 = 1;
    if (!t->unkC82) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006FFEE8, t->unkD1C);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Motion 10 keeps playing during the fall. Settle on the floor when it finishes. */
void advance_actor_6d_descriptor_ten_response_with_vertical_settle_candidate(Thing *t) {
    f32 floor = t->unk170;
    f32 velocity;

    if (!t->target) {
        return;
    }
    t->unk54A |= 8;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 10, 0.0f);
        t->parts[0x21] &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x51, 1);
        break;
    case 2:
        velocity = (FIELD(t, f32, 0xAC) -= t->unkD0);
        t->pos[1] += velocity;
        if (t->pos[1] < floor) {
            t->act[2] = 1;
        }
        /* fall through */
    case 1:
        floor = t->unk170;
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
            t->unkBA5 = 0;
            t->pos[1] = floor;
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            t->unk12 = 300 / D_0023BF7C;
        }
        if (t->unk174 != 0xFF) {
            if (t->pos[1] < floor) {
                t->unkBA5 = 0;
            }
            if (t->act[2] == 1 && t->pos[1] > floor + 50.0f) {
                t->act[2]++;
                FIELD(t, f32, 0xAC) = 0.0f;
                t->unkD0 = D_0023BF7C;
            }
        }
        break;
    }
}
