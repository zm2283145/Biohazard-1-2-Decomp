/* FILE 2 ONLY | game > enemies > zombie > zombie_14_f2.c */
/* Zombie (type 1). */

#include "thing.h"
#include "common.h"
#include "zonerec.h"

f32 func_00341860(f32 x);

s16 func_00346C50(const f32 *from, const f32 *to);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    f32 v[3];
} V3;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x38 - 0xB];
    V3 pos;
    u8 pad44[0xC55 - 0x44];
    u8 flag;
    u8 padC38[0xC60 - 0xC56];
    V3 route;
    u8 padC50[0xCB6 - 0xC6C];
    u8 prevNode;
    u8 node;
    u8 padC9C[0xD84 - 0xCB8];
    V3 dest;
} RouteView;

/* Starts walking to the destination: the route point is the destination itself when the straight line is clear, else the next navigation point. */
void func_00667F80(Thing *t);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern Vec3 D_00726A90;
extern Vec3 D_00726AE0;
extern f32 D_2492E0;

/* match: the original leaves a second pointer in a1 when it calls flvecRotY, so this file declares it with one more
   argument and keeps its own declarations of the maths functions instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);

extern u8 D_00386310[];

void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act,
    s32 step);
void decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(Thing *t);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s32 error, s32 step);
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
typedef struct {
    u8 state;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;
extern u8 D_0048AEB0[];
extern Row60 D_0071A073[];
extern Row60 D_0071A075[];
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 n);

/* Where File 2 keeps the relocation try count. */
typedef struct {
    u8 pad0[0xD93];
    u8 tries; /* 0xD93 */
} ThingF2Tries;

typedef struct {
    u8 pad0[0x10];
    s16 publishTimer;
    u8 pad12[0x115 - 0x12];
    u8 unk115;
    u8 pad116[0xAB8 - 0x116];
    u8 unkAB8;
    u8 unkAB9;
    u8 padABA[0xAC8 - 0xABA];
    s32 heading;
    u8 padACC[0xBB0 - 0xACC];
    u8 slot;
    u8 padB99[0xC9E - 0xBB1];
    s8 unkC82;
    u8 padC83[0xD60 - 0xC9F];
    f32 anchor[3];
} PoseActor;

typedef struct {
    u8 pad[0x60];
} PlayerRow;

extern PlayerRow D_0071A054[];
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);

void func_00667F80(Thing *t) {
    RouteView *v = (RouteView *)t;
    s32 blocked;
    V3 hit;
    V3 normal;
    V3 off;
    V3 from;
    V3 to;
    f32 dx;
    f32 dz;
    s16 ang;

    v->step++;
    from = v->pos;
    to = v->dest;
    from.v[1] += 20.0f;
    to.v[1] += 20.0f;
    dx = to.v[0] - from.v[0];
    dz = to.v[2] - from.v[2];
    off.v[2] = func_00341860(dx * dx + dz * dz);
    off.v[0] = 0.0f;
    off.v[1] = 20.0f;
    ang = func_00346C50(from.v, to.v);
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off.v, ang, hit.v, normal.v) == 1 ||
        Coll_IsBlockedOnGrid0(from.v, to.v, 0x20FFFF, 0, &blocked) != 1) {
        v->route = v->dest;
    } else {
        v->prevNode = v->node;
        v->node = Nav_NextPoint(v->route.v, v->dest.v, v->pos.v);
    }
    func_00678E60(t, 3, 0);
    activate_actor_animation_track_banks(t);
    v->flag = 1;
}

/* Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E. */
void func_00679C40(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726A90;

    flvecRotY(D_2492E0 * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, 0x2E, 0);
    }
}

/* Snaps the actor to a spot beside its target while its animation plays, then starts motion 0x2E. */
void func_0067A520(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_00726AE0;

    flvecRotY(D_2492E0 * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->pos[0] + off.x;
    t->pos[2] = other->pos[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, 0x2E, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1C. */
void func_0067AEB0(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(t->layers[0].unk0 < 12.0f)) {
        t->act[2]++;
        func_00678E60(t, 0x1C, 0);
    }
}

/* Steps the animation and, from frame 12 on, moves to the next phase and starts motion 0x1A. */
void func_0067BE10(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (!(t->layers[0].unk0 < 12.0f)) {
        t->act[2]++;
        func_00678E60(t, 0x1A, 0);
    }
}

/* Steps the animation and turns the actor toward its saved facing, moving on when the turn is done. */
void func_0067BE80(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x10) - t->rot[1]), 0x800) != 0) {
        t->act[2]++;
    }
}

/* When the animation reaches its end, sets the actor's stop bit and picks its next action for the session mode. */
void func_0067BEE0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Steps the animation at 1.5 speed and turns the actor toward its saved facing, moving on when the turn is done. */
void func_0067C340(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.5f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(FIELD(t, s16, 0x10) - t->rot[1]), 0x800) != 0) {
        t->act[2]++;
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and picks its next action for
   the session mode. */
void func_0067C3A0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends. */
void f2_func_0067D8B0(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00679370(t, 0x14, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 90.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Flags the actor as relocating and hides it; when its roster row has no owner (0xFF) it looks up the room
   relocation record, restores position, heading and health from it and enters action 0xA with the record's state. */
void lookup_room_relocation(Thing *t) {
    RelocRecord *r;

    t->unk54A |= 1;
    t->visible = 0;
    if (D_00386310[t->set] == 0xFF) {
        r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(t->scenario, D_0048AEB0[t->scenario], t->unkBAC[9]);
        if (r != NULL) {
            D_0071A075[t->set].v = 0;
            D_0071A073[t->set].v = r->unk1;
            t->pos[0] = r->pos[0];
            t->pos[1] = r->pos[1];
            t->pos[2] = r->pos[2];
            t->rot[1] = r->yaw;
            t->hp = t->maxHp;
            ((ThingF2Tries *)t)->tries = 0;
            t->unkBA5 = 1;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 0xA, r->state);
        }
    }
}

/* Starts motion 0x14 and clears the actor's owner mark, then returns it to action 1 when the animation ends. */
void func_0067E430(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, 0x14, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 90.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends. */
void tick_interaction_pose_hold(Thing *t) {
    PoseActor *actor = (PoseActor *)t;
    s32 status;
    s16 left;

    actor->unkC82 = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    actor->unkAB8 = 0;
    actor->unkAB9 = 0;
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, *(u8 *)&D_0071A054[actor->slot], t);
    t->rot[1] = actor->heading;
    *(Vec3 *)t->pos = *(Vec3 *)actor->anchor;
    if (actor->publishTimer >= 0x3D) {
        actor->publishTimer = 0x3C;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) {
        actor->publishTimer = 0x3C;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x22);
    }
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(
        *(u8 *)&D_0071A054[actor->slot]);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++;
        actor->unk115 |= 1;
        func_00678E60(t, 0x34, 0);
        return;
    }
    if (actor->unkAB8 != 0) {
        switch (actor->unkAB9) {
        case 7:
            t->act[2]++;
            actor->unk115 |= 1;
            func_00678E60(t, 0x34, 0);
            break;
        }
    }
}
