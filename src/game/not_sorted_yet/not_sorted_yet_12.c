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

/* File 2's names for the same functions and data. */
#ifdef VERSION_F2
#define D_00341EB0 func_00341EB0
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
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
extern u8 gFrameStep;
extern f32 D_00239D74;
extern f32 D_00239D78;
extern f32 D_00239D7C;
/* On the US and PAL File 1 discs the falling pose work reads this value from a place of its own. */
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern f32 gFallingPoseAccel;
#else
#define gFallingPoseAccel D_00239D7C
#endif
extern Material gMaterials[];
extern f32 D_00239D14;
extern f32 D_00239D18;
extern s8 D_006D56E8[][5];
extern s8 D_006D56E9[][5];
extern s8 D_006D56EA[][5];
extern s16 gFreeShotCount;
extern u8 D_00341EB0[];
extern f32 D_00239D1C;
extern u8 Effect_DrawQueuedPart[];

s32 Polygon_ContainsPointInt();
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Zone *z);
u16 random_number(s32 n);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00542D00(Obj250L *e);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void add_rotated_local_velocity_to_pose_work_xyz(void *w);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);
void Effect_UpdateParentBoundFadeAndEmit(Obj250L *e);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void func_00554740(Obj250L *p, s32 k, s32 b, DrawObjFull *owner);
void set_three_model_instance_scale_fields(void *o, f32 x, f32 y, f32 z);
Obj250L *Effect_AllocForId(s16 id);
void func_00548520(s32 owner, void *w, s32 a, s32 b, s32 c);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(DrawObjFull *o, s32 motion, f32 start);
void update_effect_subrecords_candidate(Obj250L *p);
Shot *Shot_Alloc(s32 last);
void Shot_Update(Shot *s);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(DrawObjFull *o, s16 motion, f32 start,
                                                                              f32 blend);

f32 D_006D5520[4] = {
    2.2f, 0.0f, -2.0f, 1.2f,
};

f32 D_006D5530[4] = {
    -2.8f, 0.8f, -2.0f, 1.4f,
};

f32 D_006D5540[4] = {
    25.0f, 26.0f, 21.0f, 27.0f,
};

f32 D_006D5550[4] = {
    25.0f, 29.0f, 21.0f, 32.0f,
};

f32 D_006D5560[12] = {
    -10.0f, -4.0f, -6.0f, -8.0f, -7.0f, -2.0f, -1.0f, -2.0f, -1.5f, -3.0f, -1.2f, -0.9f,
};

f32 D_006D5590[12] = {
    -4.2f, -3.2f, -3.8f, -2.9f, -3.5f, -4.2f, -2.5f, -3.8f, -2.2f, -3.5f, 0.0f, 0.0f,
};

f32 D_006D55C0[12] = {
    -0.54f, -0.48f, -0.74f, -0.94f, -0.36f, -1.0f, -0.04f, -0.08f, -0.11f, -0.24f, -0.06f, -0.3f,
};

s32 D_006D5690[4] = {
    -5, -60, -25, 0,
};

#ifndef VERSION_F2
f32 D_006D7720[2][3] = {
    { 0.0f, 0.0f, 109.467f },
    { 0.0f, 0.0f, 118.56f },
};

f32 D_006D7780[2][3] = {
    { 0.0f, 0.0f, -50.0f },
    { 0.0f, 0.0f, -50.0f },
};
#endif

/* Finds the first live zone of kind 0x83 and the given sub-kind and, if the point is outside its outline, notes who
   set it off and runs its function; the search stops there either way.
   Both games. */
void dispatch_first_proxy_outside_polygon(const f32 *point, void *who, u8 subKind) {
    s32 xz[2];
    Zone *z;

    xz[0] = point[0];
    xz[1] = point[2];
    z = gZoneList;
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
        if (Polygon_ContainsPointInt(z, xz, 4) == 0) {
            z->who = who;
            dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(z);
        }
        break;
    }
}

/* Spawns three to six small effects (id 0xB9) at a point, each with a random start of 0 to 7 frames, hanging 5 units
   above the source's height and following the source.
   File 1 only. */
void spawn_effect_b9_burst(DrawObjFull *src, f32 *at) {
    Obj250L *e;
    s32 i;
    s32 count = (random_number(1) & 3) + 3;

    for (i = 0; i < count; i++) {
        e = Effect_Spawn(0, at, 0, 0xB9, 0, 0x1A193, func_00542D00);
        if (e != NULL) {
            e->kind = 0xB;
            e->unk4 = 0x80;
            e->unk5 = 3;
            e->visible = 0;
            e->unkE8 = 5.0f + src->pos[1];
            e->timer0 = random_number(1) & 7;
            e->target = src;
        }
    }
}

/* Lifts a pose work for 3 seconds (or until it is hit) with a growing speed, then releases it.
   Both games. */
void tick_rising_pose_work(RisingWork *w) {
    switch (w->state) {
    case 0:
        w->state++;
        w->visible = 1;
        w->speed = D_00239D50;
        w->accel = D_00239D58;
        w->timer = 0x3C / gFrameStep * 3;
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
   step) and returns 1; otherwise returns 0.
   File 1 only. */
s32 step_toward_point(const f32 *from, const f32 *to, f32 *out, f32 step, f32 slack) {
    f32 dir[3];

    if (step + slack < flAbs(flvecCalcDistance(from, to))) {
        return 0;
    }
    dir[0] = to[0] - from[0];
    dir[1] = to[1] - from[1];
    dir[2] = to[2] - from[2];
    flvecNormalize(dir);
#ifdef VERSION_F1_PAL
    /* SLES_515.89 gives the point reached, not the step to it. */
    out[0] = from[0] + dir[0] * step;
    out[1] = from[1] + dir[1] * step;
    out[2] = from[2] + dir[2] * step;
#else
    out[0] = dir[0] * step;
    out[1] = dir[1] * step;
    out[2] = dir[2] * step;
#endif
    return 1;
}

/* Throws a pose work out turned by its own number of quarter turns and lets it fall with a growing speed until it
   reaches the floor, where it settles and is released.
   Both games. */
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
   actor, and 0x72 and 0x73 unturned, numbered 0, 1 and 2, each with the same colour override.
   Both games. */
void spawn_linked_effects_72_73_74(DrawObjFull *o) {
    f32 at[3];
    Mat44 m;
    Obj250L *e;

    *(Vec3 *)at = *(Vec3 *)o->pos;
    at[1] += 5.0f;
    flmatInit(m.m[0]);
    func_00340310(0x4000, o->unk92, 0, &m);
    e = Effect_Spawn(
        &m, at, 0xFF, 0x74, 0, 0x1A193, Effect_UpdateParentBoundFadeAndEmit);
    if (e != NULL) {
        e->unk4 = 0;
        e->target = o;
        Effect_SetTint(e, D_00239D7C, 0.0f, 0.0f);
    }
    e = Effect_SpawnStandard(0, at, 0, 0x72, 0, 0x1A193);
    if (e != NULL) {
        e->unk4 = 1;
        Effect_SetTint(e, D_00239D7C, 0.0f, 0.0f);
    }
    e = Effect_SpawnStandard(0, at, 0, 0x73, 0, 0x1A193);
    if (e != NULL) {
        e->unk4 = 2;
        Effect_SetTint(e, D_00239D7C, 0.0f, 0.0f);
    }
}

/* Creates three effects on an actor (resources 0x70, 0x6E and 0x6F). The first gets the second colour of the model's
   first material and the step per frame that brings the model from its start colour to it in 120 frames; the model
   then takes the start colour.
   Both games. */
void create_three_model_works(DrawObjFull *o, s32 arg) {
    Obj250L *main;
    Obj250L *helper;
    Material *mat;

    if ((main = Effect_AllocForId(0x70)) != NULL) {
        if ((helper = Effect_AllocForId(0x6E)) != NULL) {
            func_00554740(helper, 1, arg, o);
        }
        if ((helper = Effect_AllocForId(0x6F)) != NULL) {
            func_00554740(helper, 2, arg, o);
        }
        func_00554740(main, 0, arg, o);
        mat = &gMaterials[((Slot1468 *)o->model)->ids[0]];
        main->velocity[0] = mat->col2[0];
        main->velocity[1] = mat->col2[1];
        main->velocity[2] = mat->col2[2];
        ((BurstStep *)main)->step[0] = (mat->col2[0] - D_00239D14) / 120.0f;
        ((BurstStep *)main)->step[1] = (mat->col2[1] - D_00239D18) / 120.0f;
        ((BurstStep *)main)->step[2] = (mat->col2[2] - D_00239D18) / 120.0f;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
        {
            /* match: read this way, the US and PAL builds load the first value first, as the discs do */
            f32 x = *(volatile f32 *)&D_00239D14;
            f32 yz = D_00239D18;

            set_three_model_instance_scale_fields(o, x, yz, yz);
        }
#else
        set_three_model_instance_scale_fields(o, D_00239D14, D_00239D18, D_00239D18);
#endif
    }
}

/* The second falling pose work: like the first but thrown more upward (4 and 8), and it tells its owner at the
   start.
   Both games. */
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
        w->accel[1] = gFallingPoseAccel;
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
   gets the zone's place and angle its facing turned half a circle. Returns 1 when the zone exists, else 0.
   Both games. */
s32 find_fixed_interaction_pose(s32 id, DrawObjFull *o, f32 *pos, s32 *angle) {
    Zone *z;
    Zone *found;

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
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

typedef struct {
    u8 pad0[0x820];
    Mat44 *bones[1];    /* 0x820 */
} BoneModel;

extern f32 D_00239D20;
extern f32 D_00239D24;
void integrate_local_effect_motion(Obj250L *e);

/* Step 0 of the coloured particle (Effect_SpawnRandomColourParticle): shortens its life by a random even amount,
   puts it within 15 units of its bone on the character (kind 3: within 7 of its offset), gives it a random turn and
   spin, a rise that grows with its kind and a slow drift, then moves it once (step 1 does so from then on).
   File 1 only. */
void Effect_StartColourParticle(Obj250L *e) {
    LocalMotionView *v = (LocalMotionView *)e;
    Mat44 *m;
    s16 r;

    e->act[0] = 1;
    e->visible = 1;
    r = random_number(1) & 0xE;
    if (r >= e->unk240) {
        r = 0;
    }
    e->timer1 -= r;
    e->timer2 = r;
    if (e->unk5 != 3) {
        m = ((BoneModel *)((DrawObjFull *)e->target)->model)->bones[e->unk32[0]];
        e->pos.x = m->m[3][0] + ((random_number(1) & 0x1F) - 0xF);
        e->pos.y = m->m[3][1] + ((random_number(1) & 0x1F) - 0xF);
        e->pos.z = m->m[3][2] + ((random_number(1) & 0x1F) - 0xF);
    } else {
        e->pos.x = e->ofs[0] + ((random_number(1) & 0xF) - 7);
        e->pos.y = e->ofs[1] + ((random_number(1) & 0xF) - 7);
        e->pos.z = e->ofs[2] + ((random_number(1) & 0xF) - 7);
    }
    v->angle = random_number(1);
    v->accel[0] = 0.0f;
    v->accel[1] = D_00239D20;
    v->accel[2] = 0.0f;
    v->angleZ = random_number(1);
    v->vel[0] = 0.0f;
    switch (e->unk5) {
    case 0:
        v->vel[1] = random_number(1) & 3;
        v->vel[2] = (random_number(1) & 3) / 10.0f;
        break;
    case 1:
        v->vel[1] = 1.0f + (random_number(1) & 3);
        v->vel[2] = (random_number(1) & 0xF) / 10.0f;
        break;
    case 2:
        v->vel[1] = 3.0f + (random_number(1) & 7);
        v->vel[2] = (random_number(1) & 0x1F) / 10.0f;
        break;
    case 3:
        v->vel[1] = 3.0f + (random_number(1) & 3);
        v->vel[2] = (random_number(1) & 0x1F) / 10.0f;
        break;
    }
    e->unkF0 = D_00239D24;
    integrate_local_effect_motion(e);
}

/* Moves an effect's local offset by its speed (which accelerates), places the effect at its position plus the offset
   turned by its own angle, and when it falls to the floor level puts it on it, turns it a quarter turn left or right
   at random and starts its 15-frame end.
   File 1 only. */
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
        e->timer3 = 0xF;
        e->act[0] = 2;
    }
    update_effect_subrecords_candidate(e);
}

/* Creates a shot of weapon `item` for an owner at a position, with the matrix it flies by and no end of life: its
   kind, one byte at 0x30 and the contact descriptor come from the weapon table.
   File 1 only. */
void create_pose_shot(DrawObjFull *owner, f32 *matrix, f32 *pos, s32 item) {
    Shot *s;

    if ((s = Shot_Alloc(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = D_006D56E8[(u8)item][0];
        s->unk30 = D_006D56E9[(u8)item][0];
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->unk31 = 0x40 - gFreeShotCount;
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
   there is none free.
   Both games. */
Shot *create_shot(DrawObjFull *owner, s32 mode, s32 kind, s32 item, f32 *matrix, f32 *pos, s32 life) {
    Shot *s;

    if ((s = Shot_Alloc(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = kind;
        s->unk30 = 0xFF;
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->unk31 = 0x40 - gFreeShotCount;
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

/* Both games. */
static inline s32 IdS32(s32 v) {
    return v;
}

/* Starts an effect bound to a joint (by its number) of the actor it follows: visible, step 1, with a copy of the
   joint's matrix, lifted by its table value less 0 to 5, scale 1, for 15 frames. Kinds 1 and 2 get flag 1, the
   others flags 0x21 and a height of 10.
   Both games. */
/* match: the joint table address goes through an identity inline so the index is added first. */
void init_model_bound_effect(Obj250L *e) {
    DrawObjFull *parent = e->target;
    ModelBoundView *v = (ModelBoundView *)e;
    f32 speed;

    e->visible = 1;
    e->act[0] = 1;
    e->act[2] = 0;
    e->act[3] = 0;
    if (e->unk32[0] == 0 || e->timer3 != -1) {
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
    e->velocity[2] = 1.0f;
    e->velocity[1] = 1.0f;
    e->velocity[0] = 1.0f;
    flmatCopy(e->mtxCopy.m[0], (*(Mat44 **)(IdS32((s32)parent->model) + (e->unk5 << 2) + 0x820))->m[0]);
    e->mtx = &e->mtxCopy;
    if (e->unk4 == 1 || e->unk4 == 2) {
        e->unk23E = 1;
    } else {
        e->unk23E = 0x21;
        v->height = 10.0f;
    }
    e->timer0 = 0xF;
    e->draw = Effect_DrawQueuedPart;
    e->owner = parent;
}

s32 Effect_UpdateOnJoint(Obj250L *e);
void release_room_gated_effect_resources(Obj250L *e);
void Effect_AdjustPartFade(Obj250L *e, f32 delta);


/* Steps one of the three model works create_three_model_works makes. The main one (kind 0, then 4) puts out a
   helper 0x6E every 15 frames while it follows its joint; kinds 1 to 3 just follow it. Once it is fading (act[1]),
   after its wait the main one goes to kind 4 and moves the model's scale one step toward its target each frame,
   and every fading work loses opacity until it hides.
   Both games. */
void Effect_UpdateModelWork(Obj250L *e) {
    Obj250L *p;
    DrawObjFull *owner = e->target;

    switch (e->unk4) {
    case 4:
    case 0:
        if (--e->timer0 == 0) {
            e->timer0 = 0xF;
            if ((p = Effect_AllocForId(0x6E)) != NULL) {
                func_00554740(p, 1, e->unk5, owner);
                if (e->unk32[0] != 0) {
                    p->unk32[0] = 1;
                    p->act[1] = 1;
                    p->timer3 = -1;
                    *(f32 *)&p->unk_C0 = *(f32 *)&e->unk_C0;
                    p->unk214 -= p->unkF0 * (f32)(u32)e->act[3];
                }
            }
        }
        Effect_UpdateOnJoint(e);
        break;
    case 1:
        if (Effect_UpdateOnJoint(e)) {
            e->act[0] = 3;
        }
        break;
    case 2:
        Effect_UpdateOnJoint(e);
        break;
    case 3:
        if (Effect_UpdateOnJoint(e)) {
            e->act[0] = 3;
        }
        break;
    default:
        release_room_gated_effect_resources(e);
        break;
    }
    if (e->act[1] != 0) {
        if (e->timer3 < 0) {
            switch (e->unk4) {
            case 0:
                if (e->act[2] == 0) {
                    e->act[2] = 1;
                } else {
                    e->unk4 = 4;
                }
                break;
            case 4:
                e->act[3]++;
                /* match: the base colour is read again for each argument, as the original does. */
                set_three_model_instance_scale_fields(owner, *(volatile f32 *)&D_00239D14 + ((BurstStep *)e)->step[0] * (f32)(u32)e->act[3],
                                                      *(volatile f32 *)&D_00239D18 + ((BurstStep *)e)->step[1] * (f32)(u32)e->act[3],
                                                      *(volatile f32 *)&D_00239D18 + ((BurstStep *)e)->step[2] * (f32)(u32)e->act[3]);
            case 1:
            case 2:
                e->unk214 -= e->unkF0;
                if (e->unk214 < 0.0f) {
                    e->unk214 = 0.0f;
                    e->visible = 0;
                    e->act[0] = 3;
                }
                Effect_AdjustPartFade(e, -*(f32 *)&e->unk_C0);
                *(f32 *)&e->unk_C0 += e->unkF0;
                break;
            }
        } else {
            e->timer3--;
        }
    }
}

#ifdef VERSION_F1
typedef struct Aot508A0 {
    s32 corner[4][2];
    s32 unk20[2];
    struct Aot508A0 *prev;
    struct Aot508A0 *next;
    u8 type;
    u8 unk31[0x40 - 0x31];
    s32 id;         /* 0x40 */
    s32 unk44;
    s32 unk48;
    Vec3 pos;       /* 0x4C */
    s32 angle;      /* 0x58 */
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 mode;       /* 0x6C */
    u32 speed;      /* 0x70 */
    s32 unk74;
    s32 model;      /* 0x78 */
} Aot508A0;

extern u8 D_006D6D70[];
extern f32 D_006D7720[][3];
extern f32 D_006D7780[][3];

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Actor_QueueReaction(DrawObjFull *o, s32 code);

/* Places an actor at the last kind-1 interaction zone matching id according to the actor's type and the zone's mode,
   applying any character offset and queuing reaction 0xB for mode 6.
   File 1 only. */
void Zone_PlaceActorAtKind1Pose(id, o)
    u8 id;
    DrawObjFull *o;
{
    Vec3 ofs;
    Mat44 m;
    Aot508A0 *found;
    Aot508A0 *z;

    if (gFreeZoneCount == 0x80) {
        return;
    }
    z = (Aot508A0 *)gZoneList;
    found = NULL;
    while (z != NULL) {
        if (z->type != 1) {
            z = z->prev;
            continue;
        }
        if (z->id != id) {
            z = z->prev;
            continue;
        }
        found = z;
        z = z->prev;
    }
    if (found == NULL) {
        return;
    }
    switch (o->type) {
    case 0:
        FIELD(o, u8, 0xAB9) = D_006D6D70[found->mode];
        switch (found->mode) {
        case 0:
        case 7:
            FIELD(o, s16, 0x92) = FIELD(o, s32, 0xAC8) = found->angle;
            *(Vec3 *)((u8 *)o + 0xABC) = found->pos;
            *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + 0xABC);
            FIELD(o, f32, 0xACC) = (f32)found->speed;
            break;
        case 1:
            FIELD(o, s16, 0x92) = FIELD(o, s32, 0xAC8) = found->angle - 0x8000;
            func_00340310(0, FIELD(o, s16, 0x92), 0, &m);
            flvecApplyMat33(&ofs.x, D_006D7720[FIELD(o, u8, CHR(0xB99))], (f32 *)&m);
            func_003404F0(o->pos, &found->pos.x, &ofs.x);
            *(Vec3 *)((u8 *)o + 0xABC) = *(Vec3 *)o->pos;
            FIELD(o, f32, 0xACC) = 0.0f;
            FIELD(o, u8, 0xABB) = found->model;
            break;
        case 2:
        case 4:
            FIELD(o, s16, 0x92) = FIELD(o, s32, 0xAC8) = found->angle;
            func_00340310(0, FIELD(o, s16, 0x92), 0, &m);
            flvecApplyMat33(&ofs.x, D_006D7780[FIELD(o, u8, CHR(0xB99))], (f32 *)&m);
            func_003404F0(o->pos, &found->pos.x, &ofs.x);
            *(Vec3 *)((u8 *)o + 0xABC) = *(Vec3 *)o->pos;
            FIELD(o, f32, 0xACC) = (f32)found->speed;
            break;
        case 3:
        case 5:
            FIELD(o, s16, 0x92) = FIELD(o, s32, 0xAC8) = found->angle;
            func_00340310(0, FIELD(o, s16, 0x92), 0, &m);
            flvecApplyMat33(&ofs.x, D_006D7780[FIELD(o, u8, CHR(0xB99))], (f32 *)&m);
            func_003404F0(o->pos, &found->pos.x, &ofs.x);
            *(Vec3 *)((u8 *)o + 0xABC) = *(Vec3 *)o->pos;
            FIELD(o, f32, 0xACC) = (f32)found->speed;
            break;
        case 6:
            FIELD(o, s16, 0x92) = FIELD(o, s32, 0xAC8) = found->angle;
            *(Vec3 *)((u8 *)o + 0xABC) = found->pos;
            *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + 0xABC);
            Actor_QueueReaction(o, 0xB);
            return;
        }
        break;
    case 1:
        switch (found->mode) {
        case 0:
        case 7:
            FIELD(o, s16, 0x92) = FIELD(o, s32, 0xAC8) = found->angle;
            *(Vec3 *)((u8 *)o + 0xABC) = found->pos;
            *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + 0xABC);
            break;
        }
        break;
    case 2:
        switch (found->mode) {
        case 0:
        case 7:
            FIELD(o, s16, 0x92) = FIELD(o, s32, 0xAC8) = found->angle;
            *(Vec3 *)((u8 *)o + 0xABC) = found->pos;
            *(Vec3 *)o->pos = *(Vec3 *)((u8 *)o + 0xABC);
            break;
        }
        break;
    }
    FIELD(o, u8, 0xAB8) = 1;
}
#endif

typedef struct {
    f32 x, y, z, w;
} Vec4L;

typedef struct {
    s8 active;
    s8 visible;
    u8 pad2[3];
    u8 turn;            /* 0x05 */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[2];
    u8 landedSpecial;   /* 0x0B */
    s16 timer;          /* 0x0C */
    u8 padE[0x28 - 0xE];
    DrawObjFull *owner; /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x90 - 0x44];
    s16 angleX;         /* 0x90 */
    s16 heading;        /* 0x92 */
    s16 angleZ;         /* 0x94 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0xC0 */
    f32 accel[3];       /* 0xCC */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 hit;             /* 0x116 */
    u8 pad117[0x170 - 0x117];
    f32 floor;          /* 0x170 */
    u8 pad174[0x1AC - 0x174];
    Vec4L boxA;         /* 0x1AC */
    Vec4L boxB;         /* 0x1BC */
} ThrownItemWork;

extern f32 D_006D5520[];
extern f32 D_006D5530[];
extern f32 D_006D5540[];
extern f32 D_006D5550[];
extern f32 D_006D5560[];
extern f32 D_006D5578[];
extern f32 D_006D5590[];
extern f32 D_006D55A4[];
extern f32 D_006D55C0[];
extern f32 D_006D55D8[];

/* Launches a thrown pose work along an arc chosen by its turn index (or its owner's counter when turn is 0xFF),
   attaches its contact descriptor, lands it on the floor (noting kind-0x81 surfaces) and releases it after a delay.
   Both games. */
void PoseWork_TickThrownArc(ThrownItemWork *w) {
    u8 kind;
    f32 probe[3];
    Mat44 unused;
    s32 r;

    flmatInit(unused.m[0]);
    switch (w->state) {
    case 0:
        w->state++;
        w->landedSpecial = 0;
        if (w->turn != 0xFF) {
            w->vel[0] = D_006D5520[(s32)w->turn % 4];
            w->vel[1] = D_006D5540[(s32)w->turn % 4];
            w->vel[2] = D_006D5560[(s32)w->turn % 6];
            w->accel[0] = 0.0f;
            w->accel[1] = D_006D5590[(s32)w->turn % 5];
            w->accel[2] = D_006D55C0[(s32)w->turn % 6];
            attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)w, 0x50, 1);
            w->heading = 0;
        } else {
            r = ((u8 *)w->owner)[VER(0xCF2, 0xD0A)];
            w->vel[0] = D_006D5530[r % 4];
            w->vel[1] = D_006D5550[r % 4];
            w->vel[2] = D_006D5578[r % 6];
            w->accel[0] = 0.0f;
            w->accel[1] = D_006D55A4[r % 5];
            w->accel[2] = D_006D55D8[r % 6];
            w->timer = 30 / gFrameStep;
            w->heading = 0;
        }
        w->angleX = 0;
        w->angleZ = 0;
        if (w->turn == 0 || w->turn == 0xFF) {
            func_00548520((s32)w->owner, w, 0, 0, 0);
        }
        func_00548520((s32)w->owner, w, 1, 0, 0);
        w->boxA.w = 50.0f;
        w->boxA.x = 0.0f;
        w->boxA.y = 0.0f;
        w->boxA.z = 0.0f;
        w->boxB = w->boxA;
        break;
    case 1:
        if (w->hit != 0) {
            w->state = 3;
            w->landedSpecial = 2;
            w->flags |= 1;
            break;
        }
        if (w->turn == 0xFF) {
            if (--w->timer <= 0) {
                attach_contact_descriptor_from_three_banks_to_owner_packet((DrawObjFull *)w, 0x50, 1);
                w->turn = 0;
            }
        }
        add_rotated_local_velocity_to_pose_work_xyz(w);
        w->vel[0] += w->accel[0];
        w->vel[1] += w->accel[1];
        w->vel[2] += w->accel[2];
        if (w->vel[1] <= 0.0f) {
            *(Vec3 *)probe = *(Vec3 *)w->pos;
            probe[1] += 200.0f;
            w->floor = Coll_GetFloorHeight(probe, &kind, 0x81);
            if (kind != 0x81) {
                w->floor = Coll_GetFloorHeight(probe, &kind, 0xFF);
            }
            if (w->pos[1] < w->floor) {
                w->state++;
                w->pos[1] = w->floor;
                w->timer = 180 / gFrameStep;
                func_00548520((s32)w->owner, w, 2, 0, 0);
                if (kind == 0x81) {
                    w->landedSpecial = 1;
                    func_00548520((s32)w->owner, w, 3, 0, 0);
                }
            }
        }
        break;
    case 2:
        if (--w->timer < 0) {
            w->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(w);
        }
        break;
    case 3:
        clear_pose_work_active_and_render_flags_then_return_pool_record(w);
        break;
    }
}


