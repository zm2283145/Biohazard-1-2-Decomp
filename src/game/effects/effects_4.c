/* BOTH GAMES | game > effects > effects_4.c */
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

/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define D_00343030 func_00343030
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate func_0057CC60
#endif

/* The scattering pose work's fields beyond the object: spin, acceleration and scale. */
typedef struct {
    u8 pad0[0x98];
    s16 spin[3];        /* 0x98 */
    u8 pad9E[0xCC - 0x9E];
    f32 accel[3];       /* 0xCC */
    u8 padD8[0x214 - 0xD8];
    f32 scale;          /* 0x214 */
} ScatterStepView;
extern u8 D_00341EB0[];
extern u8 D_00343030[];
extern Vec3 D_006D81C8;
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start,
                                                                              f32 blend);
void build_render_work_matrix_from_short_angles_and_position_candidate(DrawObjFull *o);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal,
                                                                s32 a, s32 b, s32 *kind);
f32 set_room_gated_effect_visibility(Obj250L *e);
void advance_room_gated_effect_channels_and_countdown_by_two_candidate(Obj250L *e);
void rotate_vector_by_low16_turn_angle_about_y_candidate(f32 *v, s16 angle);

/* One step of a scattering pose work: turns it by its spin, moves it by its speed (which accelerates), shrinks its
   scale once its time is up and ends it when the scale is gone or its path hits the room. */
void tick_scattered_pose_work(DrawObjFull *o) {
    ScatterStepView *v = (ScatterStepView *)o;
    f32 hit[3];
    f32 normal[3];
    s32 kind;

    o->unk90 += v->spin[0];
    o->unk92 += v->spin[1];
    o->unk94 += v->spin[2];
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    o->unk38[0] += o->unkC0[0];
    o->unk38[1] += o->unkC0[1];
    o->unk38[2] += o->unkC0[2];
    o->unkC0[0] += v->accel[0];
    o->unkC0[1] += v->accel[1];
    o->unkC0[2] += v->accel[2];
    if (--o->unkC < 0) {
        v->scale -= o->unkF0;
        if (v->scale < 0.0f) {
            v->scale = 0.0f;
            o->act[0] = 2;
            o->visible = 0;
        }
    }
    build_render_work_matrix_from_short_angles_and_position_candidate(o);
    if (
        query_grid_b_first_list_with_triangle_segment_hit_candidate(o->unk44, o->unk38, hit, normal, 0, 0,
                                                                    &kind) != 0) {
        o->act[0] = 2;
        o->visible = 0;
    }
}

/* Builds a room-gated effect that sits on a joint of the actor it follows: the offset from the table (z -10 and the
   effect turned half a circle for kind 1) is turned by the actor's heading and added to the joint's position, with
   the height the room gating returns, then it counts down its channels. */
void init_room_gated_effect_matrix(Obj250L *e) {
    Vec3 offset = D_006D81C8;
    f32 height;
    DrawObjFull *parent;
    u8 *joints;

    height = set_room_gated_effect_visibility(e);
    if (e->unk5 == 1) {
        e->unk23E = 2;
        e->unk92 = -0x8000;
        offset.z = -10.0f;
    }
    parent = e->target;
    joints = (u8 *)parent->model + 0x820;
    flmatInit(e->unk50.m[0]);
    func_00340210(0, parent->unk92, 0, &e->unk50);
    rotate_vector_by_low16_turn_angle_about_y_candidate(&offset.x, parent->unk92);
    e->unk50.m[3][0] = offset.x + (*(Mat44 **)(joints + e->unk4 * 4))->m[3][0];
    e->unk50.m[3][1] = parent->unk38[1] + height;
    e->unk50.m[3][2] = offset.z + (*(Mat44 **)(joints + e->unk4 * 4))->m[3][2];
    e->mtx = &e->unk50;
    e->draw = D_00343030;
    advance_room_gated_effect_channels_and_countdown_by_two_candidate(e);
}
