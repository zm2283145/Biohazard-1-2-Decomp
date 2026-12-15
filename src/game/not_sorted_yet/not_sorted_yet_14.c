/* BOTH GAMES | game > not sorted yet > not_sorted_yet_14.c */
/* GAME.BIN: saved targets, effects put on the floor, the sliding model, room items and other small services. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"

#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#endif

/* The parts of a sliding model's panel that follow it. */
typedef struct {
    u8 pad0[0x4C];
    f32 left;
    u8 pad50[8];
    f32 right;
} SliderPanel;

/* A model that slides along x (a door-like thing): its position, speed, acceleration, speed limit, and the offsets
   it keeps from an anchor. */
typedef struct {
    u8 pad0[9];
    s8 mode;
    u8 phase;
    u8 padB;
    s16 timer;
    u8 padE[0x38 - 0xE];
    f32 x;
    u8 pad3C[0xC0 - 0x3C];
    f32 speed;
    u8 padC4[8];
    f32 accel;
    u8 padD0[8];
    f32 offset;
    u8 padDC[0xF0 - 0xDC];
    f32 speedLimit;
    u8 padF4[0x508 - 0xF4];
    f32 anchorX;
    u8 pad50C[0xC37 - 0x50C];
    u8 shake;
    u8 padC38[0xC40 - 0xC38];
    SliderPanel *panel;
} Slider;
extern f32 D_006D75A0[];
extern f32 D_006D75D0[];
extern f32 D_00306338[];
extern f32 D_00306344[];
extern f32 D_006D5F38[];
extern u8 D_00341EB0[];
extern u8 D_00363950[];
extern Vec3 D_006D7DF0;
extern u8 D_006DE480[];
extern s16 D_006D7D08[][2];
extern s16 D_006D7D0A[][2];
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern f32 D_00239CCC;
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
                                                                       s32 variant, s32 flags, void *update);
void func_005BA250(Obj250L *p);
void update_effect_with_random_yaw(Obj250L *e);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *p, f32 r, f32 g, f32 b);
void update_sampled_effect_fade_out(Obj250L *e);
void request_bank2_sound_remapped(f32 *pos, s32 a);
s32 resolve_resource_byte_id_table16_00551650(s32 id);
void tick_flag_fade_effect(Obj250L *e);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(s16 a, u8 b, s16 c, f32 d);
void request_port0_vibration_gated(s32 pattern);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(void *o);
u16 random_number(s32 n);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
                                                                               s32 variant, s32 flags);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 test_actor_below_surface_type81_query(DrawObjFull *o);
s16 func_003426E0(s32 id);
f32 flConvertStoR(u16 a);
void tick_surface_mark(Obj250L *e);

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_28_f2.c. */
/* Puts effect 0x89 on the floor under a point when that floor, looked for from 300 units above, is of kind 0x81: 2
   units above it, with a random heading. */
void spawn_surface_effect89(const f32 *at) {
    f32 p[3];
    u8 kind;
    Obj250L *e;

    *(Vec3 *)p = *(Vec3 *)at;
    p[1] += 300.0f;
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        p[1] += 2.0f;
        e = create_child_render_work_and_optional_parent_matrix_candidate(0, p, 0xFF, 0x89, 0, 0x1A193,
                                                                          update_effect_with_random_yaw);
        if (e != NULL) {
            e->unk23E = 0x80;
            func_005BA250(e);
        }
    }
}

/* Puts effect 0x1E on the floor under a point when that floor, looked for from 200 units above, is of kind 0x81: 3
   units above it, with its own colour override and scale, for 300 frames before it fades. */
void spawn_surface_effect1e(void *unused, const f32 *at) {
    f32 p[3];
    u8 kind;
    Obj250L *e;

    *(Vec3 *)p = *(Vec3 *)at;
    p[1] += 200.0f;
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        p[1] += 3.0f;
        e = create_child_render_work_and_optional_parent_matrix_candidate(0, p, 0xFF, 0x1E, 0, 0x1A193,
                                                                          update_sampled_effect_fade_out);
        if (e != NULL) {
            set_render_work_and_children_three_float_parameter_override_candidate(e, D_00239CF0, 0.0f, 0.0f);
            e->scale = D_00239D80;
            e->unk23E |= 0x100;
            e->unkC = 0;
            e->unk12 = 0x12C;
            e->unkF0 = D_00239CCC;
        }
    }
}

/* Starts the effect the table D_006D7D08 names for index at a point, scaled unless scale is 1, and plays the sound
   beside it in the table (-1: none). */
void spawn_scaled_effect_by_table(f32 *pos, s32 index, f32 scale) {
    s16 effectId = D_006D7D08[index][0];
    s16 soundId = D_006D7D0A[index][0];
    Obj250L *e;

    e = create_child_render_work_and_optional_parent_matrix_candidate(0, pos, D_006DE480[effectId], effectId, 0,
                                                                      0x1A193, update_effect_with_random_yaw);
    if (e != NULL) {
        if (scale != 1.0f) {
            e->unkB4[2] = scale;
            e->unkB4[1] = scale;
            e->unkB4[0] = scale;
            e->unk23E = 4;
        }
    }
    if (soundId != -1) {
        request_bank2_sound_remapped(pos, soundId);
    }
}

/* Starts effect 0x51 at a fixed offset from a room model's matrix, to fade out once event flag `flag` is set, and
   plays its sound at that place. */
/* match: the model number reuses the id variable. */
void spawn_fade_effect51(s32 id, s16 flag) {
    Vec3 at = D_006D7DF0;
    Mat44 *pose;
    Obj250L *e;

    id = resolve_resource_byte_id_table16_00551650(id) & 0xFF;
    pose = &D_00470090.partMtx[id];
    flvecApplyMat33_2(&at.x, pose->m[0]);
    e = create_child_render_work_and_optional_parent_matrix_candidate(pose, &at.x, -1, 0x51, 0, 0x1A193,
                                                                      tick_flag_fade_effect);
    if (e != NULL) {
        e->unk1FF = 0;
        e->unk12 = flag;
        at.x += pose->m[3][0];
        at.y += pose->m[3][1];
        at.z += pose->m[3][2];
        request_bank2_sound_remapped(&at.x, 0xC3);
    }
}

/* One step of a sliding model: moves it by its speed, speeds it up by the acceleration up to the limit, and puts the
   panel's bounds half the distance from the anchor either side. */
void integrate_slider_velocity(Slider *s) {
    s->x += s->speed;
    s->speed += s->accel;
    if (s->accel < 0.0f) {
        if (s->speed < s->speedLimit) {
            s->speed = s->speedLimit;
        }
    } else if (s->speed > s->speedLimit) {
        s->speed = s->speedLimit;
    }
    s->offset = s->x - s->anchorX;
    s->panel->left = 50.0f + -s->offset / 2.0f;
    s->panel->right = D_006D5F38[0] - s->offset / 2.0f;
}

/* A sliding model brought to a stop: the first frame sets its speed limit and acceleration to 0, starts a 20-frame
   timer and a sound (with a camera shake and rumble if one was pending). It slides on until it reaches x 2255, the
   timer runs out or its speed is 0, then goes to mode 4 for 45 frames. */
void slide_door_to_stop(Slider *s) {
    s16 left;

    if (s->phase == 0) {
        s->phase = 1;
        s->speedLimit = 0;
        s->accel = 0;
        s->timer = 20;
        request_bank2_sound_remapped(&s->x, 0x7B);
        if (s->shake != 0) {
            queue_camera_mode_five_task_parameters_and_clear_phase_candidate(0, 0, 10, 5.0f);
            request_port0_vibration_gated(1);
            s->shake = 0;
        }
    }
    integrate_slider_velocity(s);
    apply_x_displacement_to_bound_pose_and_linked_entity_candidate(s);
    if (s->x <= (f32)0x8CF) {
        s->x = (f32)0x8CF;
        s->timer = -1;
    }
    left = s->timer - 1;
    s->timer = left;
    if (left < 0 || s->speed == s->speedLimit) {
        s->mode = 4;
        s->phase = 0;
        s->timer = 0x2D;
    }
}

/* 0 for a point behind the camera or nearer than `near`, 1 beyond `far`, and in between a ramp from 0 to 1 over the
   distance. */
f32 camera_halfspace_ramp(f32 *point, f32 far, f32 near) {
    f32 forward[4];
    f32 toPoint[4];
    f32 dist;

    func_00340410(forward, D_00306338, D_00306344);
    func_00340410(toPoint, D_00306338, point);
    if (flvecInnerProduct(forward, toPoint) < 0.0f) {
        return 0.0f;
    }
    dist = flvecCalcDistance(point, D_00306338);
    if (dist < near) {
        return 0.0f;
    }
    if (far < dist) {
        return 1.0f;
    }
    return (dist - near) / (far - near);
}

/* Puts three effects 2 units above an actor's position, turned to its heading: 0x72, 0x73, and 0x74, which is also
   turned a quarter turn about x and lasts 300 frames before it fades. */
void spawn_yaw_effects_72_73_74(DrawObjFull *o) {
    f32 at[3];
    Mat44 m;
    Obj250L *e;

    *(Vec3 *)at = *(Vec3 *)o->unk38;
    at[1] += 2.0f;
    flmatInit(m.m[0]);
    func_00340310(0, o->unk92, 0, &m);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, at, 0, 0x72, 0, 0x1A193);
    create_child_render_work_with_default_callback_tail_adapter_candidate(&m, at, 0, 0x73, 0, 0x1A193);
    func_00340310(0x4000, o->unk92, 0, &m);
    e = create_child_render_work_and_optional_parent_matrix_candidate(&m, at, 0xFF, 0x74, 0, 0x1A193,
                                                                      update_sampled_effect_fade_out);
    if (e != NULL) {
        e->unk12 = 0x12C;
        e->unkF0 = D_00239CCC;
    }
}

/* Lays a surface mark (resource 6) at an actor's position, turned by a random number of quarter turns, unless the
   actor is below a kind 0x81 surface. */
/* match: the angle function is declared with a u16 parameter, so the argument is masked at the call. */
void create_random_surface_mark(DrawObjFull *o) {
    Obj250L *e;

    if (test_actor_below_surface_type81_query(o) == 0) {
        if ((e = create_render_work_for_resolved_resource_candidate(6)) != NULL) {
            e->unk0 = 1;
            e->unk2 = 6;
            e->kind = 8;
            e->unk4 = 0xB;
            e->update = tick_surface_mark;
            e->draw = D_00341EB0;
            e->id = 6;
            e->unk23A = func_003426E0(e->id);
            e->unk30 = 0;
            e->unk1F4 = D_00363950;
            flmatInit(e->unk50.m[0]);
            flmatRotY33(&e->unk50, flConvertStoR((random_number(1) & 0xFFFF) & 0xC000));
            flmatSetTrans(&e->unk50, o->unk38[0], o->unk38[1], o->unk38[2]);
            e->mtx = &e->unk50;
            e->flags = 0x18193;
        }
    }
}

/* Sets the height (local y) of the model's bones 24 and 26 by mode: 0 and 3 the table's first value, 2 its third, 1
   halfway between; mode 3 also shows the second model part. Nothing when byte 0x54D is set. */
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode) {
    f32 *heights;
    FlBone **bones;

    if (o->unk54D == 0) {
        switch (o->unkB98) {
        case 0:
            heights = D_006D75A0;
            break;
        default:
            heights = D_006D75D0;
        }
        bones = (FlBone **)((u8 *)o->model + 0x820);
        switch (mode) {
        case 0:
            bones[24]->local[3][1] = heights[0];
            o->unkF4[1] = 0;
            break;
        case 1:
            bones[24]->local[3][1] = heights[2] + (heights[0] - heights[2]) / 2.0f;
            o->unkF4[1] = 0;
            break;
        case 2:
            bones[24]->local[3][1] = heights[2];
            o->unkF4[1] = 0;
            break;
        case 3:
            bones[24]->local[3][1] = heights[0];
            o->unkF4[1] = 1;
            break;
        }
        bones[26]->local[3][1] = bones[24]->local[3][1];
    }
}

/* The average of up to two points fixed to joints: each offset is turned by its joint's matrix and moved to the
   joint; joints below 0 are skipped. Returns how many joints were used (out is 0 for none). */
s32 average_joint_points(DrawObjFull *o, s8 *joints, f32 (*offsets)[3], f32 *out) {
    f32 point[3];
    s32 used = 0;
    s32 i;

    out[2] = 0.0f;
    out[1] = 0.0f;
    out[0] = 0.0f;
    for (i = 0; i < 2; i++, joints++, offsets++) {
        if (*joints >= 0) {
            flvecApplyMat33(point, *offsets, (*(FlBone **)((u8 *)o->model + (*joints << 2) + 0x820))->world[0]);
            func_3404F0(point, point, (*(FlBone **)((u8 *)o->model + (*joints << 2) + 0x820))->world[3]);
            func_3404F0(out, out, point);
            used++;
        }
    }
    if (used == 2) {
        out[0] /= 2.0f;
        out[1] /= 2.0f;
        out[2] /= 2.0f;
    }
    return used;
}
