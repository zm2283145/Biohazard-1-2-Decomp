/* BOTH GAMES | game > enemies > licker > licker_11.c */
/* GAME.BIN: the heading of a target for an enemy that clings to surfaces, and its drop to the floor. */

#include "common.h"
#include "ver.h"
#include "object.h"

#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#endif

/* The members of a dropping actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xAC];
    f32 fallSpeed;
    u8 padB0[0xD0 - 0xB0];
    f32 gravity;
    u8 padD4[VER(0xBA3, 0xBBB) - 0xD4];
    s8 alignMode;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[VER(0xC40, 0xC5C) - VER(0xBA6, 0xBBE)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    u8 padD0C[VER(0xD2C, 0xD44) - VER(0xD0C, 0xD24)];
    f32 surfaceOfs;
} HopView;
extern f32 D_00239E80;
extern f32 D_00239E14;

void activate_actor_animation_track_banks(DrawObjFull *o);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(DrawObjFull *o, f32 *v);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion,
                                                                                     f32 start);
void set_ballistic_timer(DrawObjFull *o, f32 height, f32 speed);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 act, s32 step);

/* Drops the actor onto the floor: plays motion 0x26, then 0x27 while it falls, until its timer ends or it is at the
   floor's height, then enters action 4. */
void tick_surface_drop(DrawObjFull *o) {
    HopView *v = (HopView *)o;
    f32 height;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x26, 0.0f);
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            v->unkBA5 = 1;
            height = o->unk38[1] - (D_00239E80 + v->surfaceOfs);
            v->dropHeight = height;
            if (height == 0.0f) {
                v->dropHeight = D_00239E14;
            }
            v->alignMode = 0;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(o, v->refVec);
            set_ballistic_timer(o, v->dropHeight, -10.0f);
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x27, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        return;
    case 2:
        v->unkBA5 = 1;
        v->fallSpeed -= v->gravity;
        o->unk38[1] += v->fallSpeed;
        if (--o->unkE < 0 || o->unk38[1] <= D_00239E80 + v->surfaceOfs) {
            o->unk38[1] = D_00239E80 + v->surfaceOfs;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 0);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
