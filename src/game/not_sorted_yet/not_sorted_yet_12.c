/* BOTH GAMES | game > not sorted yet > not_sorted_yet_12.c */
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
#include "shot_pose.h"

/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define D_00343030 func_00343030
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate func_0057CC60
#endif

/* A pose work that rises: its height (pos y) grows by a speed that itself grows each frame. */
typedef struct {
    s8 active;
    s8 visible;
    u8 pad2[6];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 timer;          /* 0x0C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xC4 - 0x44];
    f32 speed;          /* 0xC4 */
    u8 padC8[0xD0 - 0xC8];
    f32 accel;          /* 0xD0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags;           /* 0x115 */
    u8 pad116[0x13F - 0x116];
    u8 hit;             /* 0x13F: set while it has a hit to answer */
} RisingWork;

/* A pose work that is thrown and falls: its velocity (x, y, z, one spare) and the acceleration added to the second
   and third each frame. */
typedef struct {
    s8 active;
    s8 visible;
    u8 pad2[3];
    u8 turn;            /* 0x05: quarter turns of its start heading */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[0x28 - 9];
    s32 owner;          /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 heading;        /* 0x92 */
    u8 pad94[0xC0 - 0x94];
    f32 vel[4];         /* 0xC0 */
    f32 accel[2];       /* 0xD0 */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} FallingWork;

/* The step an effect takes toward its target colour each frame, from 0xCC. */
typedef struct {
    u8 pad0[0xCC];
    f32 step[3];
} BurstStep;

/* The fixed interaction pose a kind 1 zone holds: where an actor stands (x, y, z) and the angle it faces. */
typedef struct {
    u8 pad0[0x4C];
    f32 pos[3];         /* 0x4C */
    s32 angle;          /* 0x58 */
} PoseZone;

/* The motion fields of an effect with a local offset. */
typedef struct {
    u8 pad0[0x94];
    s16 angleZ;         /* 0x94 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0xC0 */
    f32 accel[3];       /* 0xCC */
    f32 local[3];       /* 0xD8: offset turned by the effect's own angle */
    u8 padE4[4];
    f32 floor;          /* 0xE8 */
    u8 padEC[0x234 - 0xEC];
    s32 angle;          /* 0x234 */
} LocalMotionView;

/* The motion and look fields of a model-bound effect. */
typedef struct {
    u8 pad0[0x90];
    s16 angle[3];       /* 0x90 */
    u8 pad96[0xC0 - 0x96];
    f32 speed;          /* 0xC0 */
    u8 padC4[0xD8 - 0xC4];
    f32 local[3];       /* 0xD8 */
    u8 padE4[0xEC - 0xE4];
    f32 height;         /* 0xEC */
} ModelBoundView;

extern f32 D_00239D50;
extern f32 D_00239D58;
extern u8 D_0023BF7C;
extern f32 D_00239D74;
extern f32 D_00239D78;
extern f32 D_00239D7C;
extern Material D_004BEEF0[];
extern f32 D_00239D14;
extern f32 D_00239D18;
extern s8 D_006D56E8[][5];
extern s8 D_006D56E9[][5];
extern s8 D_006D56EA[][5];
extern s16 D_0023BDA4;
extern u8 D_00341EB0[];
extern s32 D_006D5690[];
extern f32 D_00239D1C;
extern u8 D_00343030[];

s32 func_00340940(Zone *z, s32 *xz, s32 n);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Zone *z);
u16 random_number(s32 n);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
                                                                       s32 variant, s32 flags, void *update);
void func_00542D00(Obj250L *e);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void add_rotated_local_velocity_to_pose_work_xyz(void *w);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id,
                                                                               s32 variant, s32 flags);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *p, f32 r, f32 g, f32 b);
void sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles(Obj250L *e);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void func_00554740(Obj250L *p, s32 k, s32 b, DrawObjFull *owner);
void set_three_model_instance_scale_fields(void *o, f32 x, f32 y, f32 z);
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id);
void func_00548520(s32 owner, void *w, s32 a, s32 b, s32 c);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void update_effect_subrecords_candidate(Obj250L *p);
Shot *func_00551E30(s32 last);
void Shot_Update(Shot *s);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start,
                                                                              f32 blend);

/* Finds the first live zone of kind 0x83 and the given sub-kind and, if the point is outside its outline, notes who
   set it off and runs its function; the search stops there either way. */
void dispatch_first_proxy_outside_polygon(const f32 *point, void *who, u8 subKind) {
    s32 xz[2];
    Zone *z;

    xz[0] = point[0];
    xz[1] = point[2];
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind != 0x83) {
            z = z->next;
            continue;
        }
        if (*(u8 *)&z->unk44 != subKind) {
            z = z->next;
            continue;
        }
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (func_00340940(z, xz, 4) == 0) {
            z->who = who;
            dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(z);
        }
        break;
    }
}

/* Spawns three to six small effects (id 0xB9) at a point, each with a random start of 0 to 7 frames, hanging 5 units
   above the source's height and following the source. */
void spawn_effect_b9_burst(DrawObjFull *src, f32 *at) {
    Obj250L *e;
    s32 i;
    s32 count = (random_number(1) & 3) + 3;

    for (i = 0; i < count; i++) {
        e = create_child_render_work_and_optional_parent_matrix_candidate(0, at, 0, 0xB9, 0, 0x1A193, func_00542D00);
        if (e != NULL) {
            e->kind = 0xB;
            e->unk4 = 0x80;
            e->unk5 = 3;
            e->unk1 = 0;
            e->unkE8 = 5.0f + src->unk38[1];
            e->unkC = random_number(1) & 7;
            e->target = src;
        }
    }
}

/* Lifts a pose work for 3 seconds (or until it is hit) with a growing speed, then releases it. */
void tick_rising_pose_work(RisingWork *w) {
    switch (w->state) {
    case 0:
        w->state++;
        w->visible = 1;
        w->speed = D_00239D50;
        w->accel = D_00239D58;
        w->timer = 0x3C / D_0023BF7C * 3;
    case 1:
        w->pos[1] += w->speed;
        w->speed += w->accel;
        if (w->hit != 0 || --w->timer <= 0) {
            w->state++;
            w->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(w);
        }
        return;
    }
}

/* When the target is within step + slack of the start, writes the step vector toward it (the unit direction times
   step) and returns 1; otherwise returns 0. */
s32 step_toward_point(const f32 *from, const f32 *to, f32 *out, f32 step, f32 slack) {
    f32 dir[3];

    if (step + slack < flAbs(flvecCalcDistance(from, to))) {
        return 0;
    }
    dir[0] = to[0] - from[0];
    dir[1] = to[1] - from[1];
    dir[2] = to[2] - from[2];
    flvecNormalize(dir);
    out[0] = dir[0] * step;
    out[1] = dir[1] * step;
    out[2] = dir[2] * step;
    return 1;
}

/* Throws a pose work out turned by its own number of quarter turns and lets it fall with a growing speed until it
   reaches the floor, where it settles and is released. */
void tick_falling_pose_work(FallingWork *w) {
    Mat44 unused;
    u8 kind;

    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->vel[0] = 0;
        w->vel[1] = 8.0f;
        w->vel[2] = -4.0f;
        w->vel[3] = 0;
        w->accel[0] = D_00239D74;
        w->accel[1] = D_00239D78;
        w->heading += (s16)(w->turn << 14);
        break;
    case 1:
        add_rotated_local_velocity_to_pose_work_xyz(w);
        w->vel[1] += w->accel[0];
        w->vel[2] += w->accel[1];
        w->floor = Coll_GetFloorHeight(w->pos, &kind, 0xFF);
        if (w->pos[1] <= w->floor) {
            w->state++;
            w->pos[1] = w->floor;
            w->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(w);
        }
        break;
    }
}

/* Puts three linked effects at 5 units above an actor: 0x74 turned a quarter turn from its heading and bound to the
   actor, and 0x72 and 0x73 unturned, numbered 0, 1 and 2, each with the same colour override. */
void spawn_linked_effects_72_73_74(DrawObjFull *o) {
    f32 at[3];
    Mat44 m;
    Obj250L *e;

    *(Vec3 *)at = *(Vec3 *)o->unk38;
    at[1] += 5.0f;
    flmatInit(m.m[0]);
    func_00340310(0x4000, o->unk92, 0, &m);
    e = create_child_render_work_and_optional_parent_matrix_candidate(
        &m, at, 0xFF, 0x74, 0, 0x1A193, sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles);
    if (e != NULL) {
        e->unk4 = 0;
        e->target = o;
        set_render_work_and_children_three_float_parameter_override_candidate(e, D_00239D7C, 0.0f, 0.0f);
    }
    e = create_child_render_work_with_default_callback_tail_adapter_candidate(0, at, 0, 0x72, 0, 0x1A193);
    if (e != NULL) {
        e->unk4 = 1;
        set_render_work_and_children_three_float_parameter_override_candidate(e, D_00239D7C, 0.0f, 0.0f);
    }
    e = create_child_render_work_with_default_callback_tail_adapter_candidate(0, at, 0, 0x73, 0, 0x1A193);
    if (e != NULL) {
        e->unk4 = 2;
        set_render_work_and_children_three_float_parameter_override_candidate(e, D_00239D7C, 0.0f, 0.0f);
    }
}

/* Creates three effects on an actor (resources 0x70, 0x6E and 0x6F). The first gets the second colour of the model's
   first material and the step per frame that brings the model from its start colour to it in 120 frames; the model
   then takes the start colour. */
void create_three_model_works(DrawObjFull *o, s32 arg) {
    Obj250L *main;
    Obj250L *helper;
    Material *mat;

    if ((main = create_render_work_for_resolved_resource_candidate(0x70)) != NULL) {
        if ((helper = create_render_work_for_resolved_resource_candidate(0x6E)) != NULL) {
            func_00554740(helper, 1, arg, o);
        }
        if ((helper = create_render_work_for_resolved_resource_candidate(0x6F)) != NULL) {
            func_00554740(helper, 2, arg, o);
        }
        func_00554740(main, 0, arg, o);
        mat = &D_004BEEF0[((Slot1468 *)o->model)->ids[0]];
        main->unkB4[0] = mat->col2[0];
        main->unkB4[1] = mat->col2[1];
        main->unkB4[2] = mat->col2[2];
        ((BurstStep *)main)->step[0] = (mat->col2[0] - D_00239D14) / 120.0f;
        ((BurstStep *)main)->step[1] = (mat->col2[1] - D_00239D18) / 120.0f;
        ((BurstStep *)main)->step[2] = (mat->col2[2] - D_00239D18) / 120.0f;
        set_three_model_instance_scale_fields(o, D_00239D14, D_00239D18, D_00239D18);
    }
}

/* The second falling pose work: like the first but thrown more upward (4 and 8), and it tells its owner at the
   start. */
void tick_upward_falling_pose_work(FallingWork *w) {
    Mat44 unused;
    u8 kind;

    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->vel[0] = 0;
        w->vel[1] = 4.0f;
        w->vel[2] = 8.0f;
        w->vel[3] = 0;
        w->accel[0] = D_00239D74;
        w->accel[1] = D_00239D7C;
        w->heading += (s16)(w->turn << 14);
        func_00548520(w->owner, w, 0, 0, 0);
        func_00548520(w->owner, w, 1, 0, 0);
        break;
    case 1:
        add_rotated_local_velocity_to_pose_work_xyz(w);
        w->vel[1] += w->accel[0];
        w->vel[2] += w->accel[1];
        w->floor = Coll_GetFloorHeight(w->pos, &kind, 0xFF);
        if (w->pos[1] <= w->floor) {
            w->state++;
            w->pos[1] = w->floor;
            w->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(w);
        }
        break;
    }
}

/* Looks up the last kind 1 zone with the given id. For a room thing (type 2) of a kind that uses fixed poses, pos
   gets the zone's place and angle its facing turned half a circle. Returns 1 when the zone exists, else 0. */
s32 find_fixed_interaction_pose(s32 id, DrawObjFull *o, f32 *pos, s32 *angle) {
    Zone *z;
    Zone *found;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    found = NULL;
    while (z != NULL) {
        if (z->kind != 1) {
            z = z->next;
            continue;
        }
        if (z->u.id != (u8)id) {
            z = z->next;
            continue;
        }
        found = z;
        z = z->next;
    }
    if (found == NULL) {
        return 0;
    }
    switch (o->type) {
    case 2:
        switch (o->kind) {
        case 1:
        case 0x16:
        case 0x29:
        case 0x2B:
#ifdef VERSION_F2
        case 0x2D:
#endif
            pos[0] = ((PoseZone *)found)->pos[0];
            pos[1] = ((PoseZone *)found)->pos[1];
            pos[2] = ((PoseZone *)found)->pos[2];
            *angle = (((PoseZone *)found)->angle - 0x8000) & 0xFFFF;
            break;
        }
        break;
    }
    return 1;
}

/* Moves an effect's local offset by its speed (which accelerates), places the effect at its position plus the offset
   turned by its own angle, and when it falls to the floor level puts it on it, turns it a quarter turn left or right
   at random and starts its 15-frame end. */
void integrate_local_effect_motion(Obj250L *e) {
    LocalMotionView *v = (LocalMotionView *)e;
    f32 turned[3];
    Mat44 m;

    flmatInit(m.m[0]);
    func_00340310(0, v->angle, 0, &m);
    flvecApplyMat33(turned, v->local, m.m[0]);
    e->ofs[0] = e->pos.x + turned[0];
    e->ofs[1] = e->pos.y + turned[1];
    e->ofs[2] = e->pos.z + turned[2];
    v->local[0] += v->vel[0];
    v->local[1] += v->vel[1];
    v->local[2] += v->vel[2];
    v->vel[0] += v->accel[0];
    v->vel[1] += v->accel[1];
    v->vel[2] += v->accel[2];
    if (e->ofs[1] <= v->floor) {
        e->ofs[1] = v->floor;
        v->angleZ = !(random_number(1) & 1) ? 0xC000 : 0x4000;
        e->unk12 = 0xF;
        e->unk8[0] = 2;
    }
    update_effect_subrecords_candidate(e);
}

/* Creates a shot of weapon `item` for an owner at a position, with the matrix it flies by and no end of life: its
   kind, one byte at 0x30 and the contact descriptor come from the weapon table. */
void create_pose_shot(DrawObjFull *owner, f32 *matrix, f32 *pos, s32 item) {
    Shot *s;

    if ((s = func_00551E30(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = D_006D56E8[(u8)item][0];
        s->unk30 = D_006D56E9[(u8)item][0];
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->unk31 = 0x40 - D_0023BDA4;
        s->life = -1;
        *(Vec3 *)s->pos = *(Vec3 *)pos;
        s->mtx = *(Mat44 *)matrix;
        s->unkC4 = 0;
        s->unkC0 = 0;
        s->unkC8 = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, D_006D56EA[(u8)item][0], 2);
    }
}

/* Creates a shot of the given kind and weapon item for an owner, with the optional position and matrix to start from
   and a life in frames, and attaches its contact descriptor (item) with the given mode; returns the shot, or 0 when
   there is none free. */
Shot *create_shot(DrawObjFull *owner, s32 mode, s32 kind, s32 item, f32 *matrix, f32 *pos, s32 life) {
    Shot *s;

    if ((s = func_00551E30(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = kind;
        s->unk30 = 0xFF;
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->unk31 = 0x40 - D_0023BDA4;
        s->life = life;
        if (pos != NULL) {
            *(Vec3 *)s->pos = *(Vec3 *)pos;
        }
        if (matrix != NULL) {
            s->mtx = *(Mat44 *)matrix;
        }
        attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)s, (u8)item, mode);
    }
    return s;
}

static inline s32 IdS32(s32 v) {
    return v;
}

/* Starts an effect bound to a joint (by its number) of the actor it follows: visible, step 1, with a copy of the
   joint's matrix, lifted by its table value less 0 to 5, scale 1, for 15 frames. Kinds 1 and 2 get flag 1, the
   others flags 0x21 and a height of 10. */
/* match: the joint table address goes through an identity inline so the index is added first. */
void init_model_bound_effect(Obj250L *e) {
    DrawObjFull *parent = e->target;
    ModelBoundView *v = (ModelBoundView *)e;
    f32 speed;

    e->unk1 = 1;
    e->unk8[0] = 1;
    e->unk8[2] = 0;
    e->unk8[3] = 0;
    if (e->unk32[0] == 0 || e->unk12 != -1) {
        speed = D_00239D1C;
        e->unkF0 = speed;
        v->speed = speed;
    }
    e->ofs[0] = 0;
    e->ofs[1] = 0;
    e->ofs[2] = 0;
    v->local[0] = 0;
    v->local[1] = D_006D5690[e->unk4] - random_number(1) % 6;
    v->local[2] = 0;
    v->angle[2] = 0;
    v->angle[1] = 0;
    v->angle[0] = 0;
    e->unkB4[2] = 1.0f;
    e->unkB4[1] = 1.0f;
    e->unkB4[0] = 1.0f;
    flmatCopy(e->unk50.m[0], (*(Mat44 **)(IdS32((s32)parent->model) + (e->unk5 << 2) + 0x820))->m[0]);
    e->mtx = &e->unk50;
    if (e->unk4 == 1 || e->unk4 == 2) {
        e->unk23E = 1;
    } else {
        e->unk23E = 0x21;
        v->height = 10.0f;
    }
    e->unkC = 0xF;
    e->draw = D_00343030;
    e->owner = parent;
}

/* Launches a shot's pose effect by its owner's action, steps its velocity, and frees it once it drops below floor. */
void Shot_StepDropBelowFloor(LaunchPoseWork *e) {
    Enemy *o = e->owner;
    u8 floorKind;

    switch (e->step) {
    case 0:
        e->step++;
        if (o->act[0] == 2 && o->act[1] == 0) {
            Vec3 local = D_006D5628;
            flvecApplyMat33(e->vel, &local, &o->mtx);
        } else if (o->act[0] == 2 && o->act[1] == 2) {
            e->vel[2] = 0.0f;
            e->vel[1] = 0.0f;
            e->vel[0] = 0.0f;
        } else {
            e->step = 0xFF;
            e->flags115 |= 1;
            e->timer3 = 1;
            return;
        }
        e->acc[1] = D_0030659C[0] != 0 ? -1.0f : -0.5f;
        func_00548520((s32)o, e, 0, 0, 0);
        func_00548520((s32)o, e, 1, 0, 0);
    case 1:
        func_003404F0(e->pos, e->pos, e->vel);
        e->vel[1] += e->acc[1];
        e->floorY = Coll_GetFloorHeight(e->pos, &floorKind, 0xFF);
        if (e->pos[1] < e->floorY) {
            request_spatial_actor_sound_bank12(o, 9, 0);
            e->step++;
            e->flags115 |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}
