/* GAME.BIN: interaction turns, offsets and pose hold */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0x10];
    s16 publishTimer;
} PoseActor;

extern u8 D_0071A054[];
extern f32 D_00239E18;
extern Vec3 D_006E56B8;

void flvecRotY(f32 angle, f32 *v);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);

void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void func_00678E60(Thing *t, s32 motion, s8 mode);

/* Rotates a 40-unit sideways offset by the actor's interaction facing and stores it in the actor's vector. */
void rotate_local_forty_unit_x_offset(Thing *t) {
    Vec3 off = D_006E56B8;

    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0xAC8) / 65536.0f, &off.x);
    FIELD(t, Vec3, 0xCC) = off;
}

/* Turns the actor toward its interaction facing and, when it is there, moves to the next phase. */
void turn_to_interaction_yaw(Thing *t) {
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - t->rot[1], VER(0x80, 0x800)) != 0) {
        t->act[2]++;
        FIELD(t, Vec3, 0x38) = FIELD(t, Vec3, VER(0xD48, 0xD60));
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends. */
void tick_interaction_pose_hold(Thing *t) {
    PoseActor *actor = (PoseActor *)t;
    s32 status;
    s16 left;

    t->unkC82 = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    t->interactionActive = 0;
    t->interactionKind = 0;
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, D_0071A054[t->set * 0x60], t);
    t->rot[1] = t->interactionYaw;
    *(Vec3 *)t->pos = FIELD(t, Vec3, VER(0xD48, 0xD60));
    if (actor->publishTimer >= 61) {
        actor->publishTimer = 60;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) {
        actor->publishTimer = 60;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x22);
    }
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(
        D_0071A054[t->set * 0x60]);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++;
        FIELD(t, u8, 0x115) |= 1;
        func_00678E60(t, VER(0x59, 0x34), 0);
        return;
    }
    if (t->interactionActive != 0) {
        switch (t->interactionKind) {
        case 7:
            t->act[2]++;
            FIELD(t, u8, 0x115) |= 1;
            func_00678E60(t, VER(0x59, 0x34), 0);
            break;
        }
    }
}
