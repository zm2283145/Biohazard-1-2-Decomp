/* FILE 1 ONLY | game > not sorted yet > variant_e_motion_chain_f1.c */
/* GAME.BIN: actor turns and waits, effects and shots an actor makes, room points and the release of the NPC models. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
void func_005B4600(DrawObjFull *o, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void set_variant_e_action_and_initialize_transition_candidate(DrawObjFull *o, s32 action, s32 a);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);
void func_3404F0(f32 *out, f32 *a, f32 *b);

/* A variant E actor's chain of three motions (0x11, 0x14, 0x17): each one starts the next when its animation ends,
   and the last one changes the actor's action to 4. */
void tick_variant_e_stand_sequence(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_005B4600(o, 0x11, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005B4600(o, 0x14, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            func_005B4600(o, 0x17, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_variant_e_action_and_initialize_transition_candidate(o, 4, 0);
        }
        break;
    }
}

/* Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder
   unless its first state byte is 2), moves the position by the local delta turned by the matrix plus the world
   delta, clears both deltas and writes the new position into the matrix. */
void apply_variant_e_deltas(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
    if (o->act[0] == 2) {
        func_00340210(o->unk90, o->unk92, o->unk94, m);
    } else {
        build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(o->unk90, o->unk92, o->unk94, m);
    }
    flvecApplyMat33(moved, o->unkD8, m->m[0]);
    o->unk38[0] += moved[0] + o->unkE4[0];
    o->unk38[1] += moved[1] + o->unkE4[1];
    o->unk38[2] += moved[2] + o->unkE4[2];
    o->unkD8[0] = o->unkD8[1] = o->unkD8[2] = 0;
    o->unkE4[0] = o->unkE4[1] = o->unkE4[2] = 0.0f;
    m->m[3][0] = o->unk38[0];
    m->m[3][1] = o->unk38[1];
    m->m[3][2] = o->unk38[2];
}

/* Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus
   yawOffset, against the room; when it hits, returns 1 with the surface normal in `normal` and the hit point in
   `hit`. */
s32 probe_variant_e_forward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length) {
    s32 kind;
    f32 point[3];
    f32 forward[3];
    f32 end[3];
    Mat44 m;
    s16 pitch = o->unk90;
    s16 yaw = o->unk92 + yawOffset;

    forward[2] = length;
    forward[1] = 0;
    forward[0] = 0;
    flmatInit(m.m[0]);
    func_00340210((s16)pitch, (s16)yaw, 0, &m);
    flvecApplyMat33(end, forward, m.m[0]);
    func_3404F0(end, end, o->unk38);
    if (
        shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, end, point,
                                                                                               forward, 0x20FFFF, 0,
                                                                                               &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)forward;
        *(Vec3 *)hit = *(Vec3 *)point;
        return 1;
    }
    return 0;
}
