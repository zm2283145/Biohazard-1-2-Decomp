// cc: mwcps2-3.0b38-030307 -O4 -str readonly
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
    u8 pad50C[VER(0xC37, 0xC37) - VER(0x50C, 0x50C)];
    u8 shake;
    u8 padC38[0xC40 - 0xC38];
    SliderPanel *panel;
} Slider;
extern f32 D_006D75A0[];
extern f32 D_006D75D0[];
extern f32 gCameraPos[];
extern f32 gCameraTarget[];
extern f32 D_006D5F38[];
extern u8 D_00341EB0[];
extern u8 D_00363950[];
extern Vec3 D_006D7DF0;
extern u8 gEffectMasks[];
extern s16 D_006D7D08[][2];
extern s16 D_006D7D0A[][2];
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern f32 D_00239CCC;
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_SetDefaultTint(Obj250L *p);
void Effect_UpdateSimple(Obj250L *e);
void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);
void Effect_UpdateThenFadeOut(Obj250L *e);
void request_bank2_sound_remapped(f32 *pos, s32 a);
s32 resolve_resource_byte_id_table16_00551650(s32 id);
void Effect_UpdateThenFadeOnEventFlag(Obj250L *e);
Obj250L *Effect_AllocForId(s16 id);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(s16 a, u8 b, s16 c, f32 d);
void start_pad0_vibration(s32 pattern);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(void *o);
u16 random_number(s32 n);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 test_actor_below_surface_type81_query(DrawObjFull *o);
s16 Effect_FindModelIndex(s32 id);
f32 flConvertStoR(u16 a);
void tick_surface_mark(Obj250L *e);

#ifdef VERSION_F2
s16 D_006D7D08[4][2] = {
    { 96, 406 },
    { 80, 128 },
    { 70, -1 },
    { 80, -1 },
};
#else
Vec3 D_006D7DE0 = {
    50.0f, 50.0f, 0.0f,
};

Vec3 D_006D7DF0 = {
    50.0f, 0.0f, 0.0f,
};
#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_28_f2.c. */
/* Puts effect 0x89 on the floor under a point when that floor, looked for from 300 units above, is of kind 0x81: 2
   units above it, with a random heading.
   File 1 only. */
void spawn_surface_effect89(const f32 *at) {
    f32 p[3];
    u8 kind;
    Obj250L *e;

    *(Vec3 *)p = *(Vec3 *)at;
    p[1] += 300.0f;
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        p[1] += 2.0f;
        e = Effect_Spawn(0, p, 0xFF, 0x89, 0, 0x1A193,
                                                                          Effect_UpdateSimple);
        if (e != NULL) {
            e->unk23E = 0x80;
            Effect_SetDefaultTint(e);
        }
    }
}

/* Puts effect 0x1E on the floor under a point when that floor, looked for from 200 units above, is of kind 0x81: 3
   units above it, with its own colour override and scale, for 300 frames before it fades.
   File 1 only. */
void spawn_surface_effect1e(void *unused, const f32 *at) {
    f32 p[3];
    u8 kind;
    Obj250L *e;

    *(Vec3 *)p = *(Vec3 *)at;
    p[1] += 200.0f;
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        p[1] += 3.0f;
        e = Effect_Spawn(0, p, 0xFF, 0x1E, 0, 0x1A193,
                                                                          Effect_UpdateThenFadeOut);
        if (e != NULL) {
            Effect_SetTint(e, D_00239CF0, 0.0f, 0.0f);
            e->scale = D_00239D80;
            e->unk23E |= 0x100;
            e->timer0 = 0;
            e->timer3 = 0x12C;
            e->unkF0 = D_00239CCC;
        }
    }
}

/* Starts the effect the table D_006D7D08 names for index at a point, scaled unless scale is 1, and plays the sound
   beside it in the table (-1: none).
   Both games. */
void spawn_scaled_effect_by_table(f32 *pos, s32 index, f32 scale) {
    s16 effectId = D_006D7D08[index][0];
    s16 soundId = D_006D7D0A[index][0];
    Obj250L *e;

    e = Effect_Spawn(0, pos, gEffectMasks[effectId], effectId, 0,
                                                                      0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        if (scale != 1.0f) {
            e->velocity[2] = scale;
            e->velocity[1] = scale;
            e->velocity[0] = scale;
            e->unk23E = 4;
        }
    }
    if (soundId != -1) {
        request_bank2_sound_remapped(pos, soundId);
    }
}

extern Vec3 D_006D7DE0;
void Eff_StepFacingParts(Obj250L *e);

/* A door breaking: on the room model's matrix, effect 0x54 at D_006D7DE0 (turned with it), effect 0x52 100 up with
   its sound 0xBC there, and ten pieces of effect 0x53 at random places in front of it, each starting at a random
   time.
   match: the pointers to at.y and at.z, and the locals in this order, give the original's registers.
   File 1 only. */
void Effect_SpawnDoorBreak(u8 model) {
    Vec3 at = D_006D7DE0;
    Mat44 *pose;
    Obj250L *e;
    s32 i;
    f32 *py;
    f32 *pz;

    pose = &D_00470090.partMtx[model];
    flvecApplyMat33_2(&at.x, pose->m[0]);
    Effect_Spawn(pose, &at.x, 0, 0x54, 0, 0x1A193, Eff_StepFacingParts);
    py = &at.y;
    *py = 100.0f;
    Effect_SpawnStandard(pose, &at.x, 1, 0x52, 0, 0x1A193);
    pz = &at.z;
    at.x += pose->m[3][0];
    *py += pose->m[3][1];
    *pz += pose->m[3][2];
    request_bank2_sound_remapped(&at.x, 0xBC);
    for (i = 0; i < 10; i++) {
        at.x = random_number(1) % 100;
        *py = random_number(1) % 200;
        *pz = random_number(1) % 100 - 30;
        flvecApplyMat33_2(&at.x, pose->m[0]);
        e = Effect_SpawnStandard(pose, &at.x, 0, 0x53, 0, 0x1A193);
        if (e != NULL) {
            e->timer0 = random_number(1) & 0xF;
        }
    }
}

typedef struct {
    s32 kind;
    s32 node;
    s32 count;
} CloudKind;

typedef struct {
    f32 v[6][2];
} CloudScales;

extern CloudKind D_006D7E10[];
extern CloudScales D_006D7E60;
void Effect_WaitThenStart(Obj250L *e);
void construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(f32 *pos);

/* File 1 only. */
static inline u32 Cloud_NextSeed(u32 k) {
    u32 r;

    if (k == 0) {
        r = 0xB0;
    } else {
        r = k * 176 % 0xFF53u;
    }
    return r;
}

/* A smoke cloud on a character: effect 0x8F at model node 10 (kind 0 owners) or the node D_006D7E10 gives its kind
   (kind 2, at that entry's size), with a light there, and a number of puffs of effect 0x90 at random places within
   70 of it (scaled by the size), drawn from a seed that steps like random_number's, each starting at a random time.
   File 1 only. */
void spawn_category_selected_effect8f_and_seeded90_cloud_candidate(DrawObjFull *o) {
    CloudScales sc = D_006D7E60;
    Vec3 p;
    Vec3 at;
    Obj250L *e;
    f32 *node;
    f32 scale;
    f32 size;
    u32 seed;
    s32 count;
    s32 n;
    s32 i;

    if (o != NULL) {
        if (FIELD(o, u8, 2) == 0) {
            scale = 1.0f;
            n = 10;
            count = 8;
        } else if (FIELD(o, u8, 2) == 2) {
            i = 0;
            n = -1;
            do {
                if (o->kind == D_006D7E10[i].kind) {
                    n = D_006D7E10[i].node;
                    count = D_006D7E10[i].count;
                    scale = sc.v[i][0];
                    break;
                }
                i++;
            } while (D_006D7E10[i].kind != -1);
        }
    }
    if (n == -1) {
        return;
    }
    size = 50.0f * scale;
    node = ((f32 **)((u8 *)o->model + 0x820))[n];
    at = *(Vec3 *)&node[12];
    e = Effect_Spawn(NULL, &at.x, 0, 0x8F, 0, 0x1A193, Effect_UpdateSimple);
    construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(&at.x);
    if (e == NULL) {
        return;
    }
    e->unk23E = 0x24;
    FIELD(e, f32, 0xEC) = size;
    e->velocity[2] = scale;
    e->velocity[1] = scale;
    e->velocity[0] = scale;
    seed = random_number(1);
    i = 0;
    for (; i < count; i++) {
        p.x = at.x + ((f32)(seed % 140) - 70.0f) * scale;
        seed = Cloud_NextSeed(seed);
        p.y = at.y + ((f32)(seed % 140) - 70.0f) * scale;
        seed = Cloud_NextSeed(seed);
        p.z = at.z + ((f32)(seed % 140) - 70.0f) * scale;
        e = Effect_Spawn(NULL, &p.x, 0, 0x90, -1, 0x1A193, Effect_WaitThenStart);
        if (e == NULL) {
            return;
        }
        seed = Cloud_NextSeed(seed);
        e->timer0 = seed & 0xF;
        e->unk23E = 0x26;
        FIELD(e, s16, 0x94) = seed;
        FIELD(e, f32, 0xEC) = size;
        e->velocity[2] = scale;
        e->velocity[1] = scale;
        e->velocity[0] = scale;
    }
}


/* Starts effect 0x51 at a fixed offset from a room model's matrix, to fade out once event flag `flag` is set, and
   plays its sound at that place.
   File 1 only. */
/* match: the model number reuses the id variable. */
void spawn_fade_effect51(s32 id, s16 flag) {
    Vec3 at = D_006D7DF0;
    Mat44 *pose;
    Obj250L *e;

    id = resolve_resource_byte_id_table16_00551650(id) & 0xFF;
    pose = &D_00470090.partMtx[id];
    flvecApplyMat33_2(&at.x, pose->m[0]);
    e = Effect_Spawn(pose, &at.x, -1, 0x51, 0, 0x1A193,
                                                                      Effect_UpdateThenFadeOnEventFlag);
    if (e != NULL) {
        e->unk1FF = 0;
        e->timer3 = flag;
        at.x += pose->m[3][0];
        at.y += pose->m[3][1];
        at.z += pose->m[3][2];
        request_bank2_sound_remapped(&at.x, 0xC3);
    }
}

/* One step of a sliding model: moves it by its speed, speeds it up by the acceleration up to the limit, and puts the
   panel's bounds half the distance from the anchor either side.
   File 1 only. */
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
   timer runs out or its speed is 0, then goes to mode 4 for 45 frames.
   File 1 only. */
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
            start_pad0_vibration(1);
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
   distance.
   Both games. */
f32 camera_halfspace_ramp(f32 *point, f32 far, f32 near) {
    f32 forward[4];
    f32 toPoint[4];
    f32 dist;

    PointToPoint(forward, gCameraPos, gCameraTarget);
    PointToPoint(toPoint, gCameraPos, point);
    if (flvecInnerProduct(forward, toPoint) < 0.0f) {
        return 0.0f;
    }
    dist = flvecCalcDistance(point, gCameraPos);
    if (dist < near) {
        return 0.0f;
    }
    if (far < dist) {
        return 1.0f;
    }
    return (dist - near) / (far - near);
}

/* Puts three effects 2 units above an actor's position, turned to its heading: 0x72, 0x73, and 0x74, which is also
   turned a quarter turn about x and lasts 300 frames before it fades.
   File 1 only. */
void spawn_yaw_effects_72_73_74(DrawObjFull *o) {
    f32 at[3];
    Mat44 m;
    Obj250L *e;

    *(Vec3 *)at = *(Vec3 *)o->pos;
    at[1] += 2.0f;
    flmatInit(m.m[0]);
    func_00340310(0, o->unk92, 0, &m);
    Effect_SpawnStandard(&m, at, 0, 0x72, 0, 0x1A193);
    Effect_SpawnStandard(&m, at, 0, 0x73, 0, 0x1A193);
    func_00340310(0x4000, o->unk92, 0, &m);
    e = Effect_Spawn(&m, at, 0xFF, 0x74, 0, 0x1A193,
                                                                      Effect_UpdateThenFadeOut);
    if (e != NULL) {
        e->timer3 = 0x12C;
        e->unkF0 = D_00239CCC;
    }
}

/* Lays a surface mark (resource 6) at an actor's position, turned by a random number of quarter turns, unless the
   actor is below a kind 0x81 surface.
   Both games. */
/* match: the angle function is declared with a u16 parameter, so the argument is masked at the call. */
void create_random_surface_mark(DrawObjFull *o) {
    Obj250L *e;

    if (test_actor_below_surface_type81_query(o) == 0) {
        if ((e = Effect_AllocForId(6)) != NULL) {
            e->active = 1;
            e->unk2 = 6;
            e->kind = 8;
            e->unk4 = 0xB;
            e->update = tick_surface_mark;
            e->draw = D_00341EB0;
            e->id = 6;
            e->unk23A = Effect_FindModelIndex(e->id);
            e->unk30 = 0;
            e->unk1F4 = D_00363950;
            flmatInit(e->mtxCopy.m[0]);
            flmatRotY33(&e->mtxCopy, flConvertStoR((random_number(1) & 0xFFFF) & 0xC000));
            flmatSetTrans(&e->mtxCopy, o->pos[0], o->pos[1], o->pos[2]);
            e->mtx = &e->mtxCopy;
            e->flags = 0x18193;
        }
    }
}

/* Sets the height (local y) of the model's bones 24 and 26 by mode: 0 and 3 the table's first value, 2 its third, 1
   halfway between; mode 3 also shows the second model part. Nothing when byte 0x54D is set.
   Both games. */
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode) {
    f32 *heights;
    FlBone **bones;

    if (o->form == 0) {
        switch (o->character) {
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
   joint; joints below 0 are skipped. Returns how many joints were used (out is 0 for none).
   File 1 only. */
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
            func_003404F0(point, point, (*(FlBone **)((u8 *)o->model + (*joints << 2) + 0x820))->world[3]);
            func_003404F0(out, out, point);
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

#ifdef VERSION_F1
/* What the falling pieces below use of an effect: its speed and what it gains a frame. */
typedef struct {
    u8 pad0[0xC0];
    f32 vel[3];         /* 0xC0 */
    f32 acc[3];         /* 0xCC */
} PieceView;

extern f32 D_00239D20;
extern f32 D_00239E40;
void Effect_UpdateDelayed(Obj250L *e);
void Effect_UpdateTumblingFragment(Obj250L *e);
void Effect_SelectVariant(Obj250L *e, s16 id, s32 variant);

/* The debris an alpha hunter brings down as it drops into the room: effect 0x7D 100 units above it after a delay,
   and 8 pieces of 0x7E, each 120 units above it give or take 32, that wait 30 to 37 frames, then tumble out and
   fall (Effect_UpdateTumblingFragment).
   File 1 only. */
void Effect_SpawnCeilingDebris(DrawObjFull *o) {
    Obj250L *e;
    s32 n;
    f32 at[3];

    at[0] = o->pos[0];
    at[1] = 100.0f + o->pos[1];
    at[2] = o->pos[2];
    if ((e = Effect_Spawn(NULL, at, 0xC, 0x7D, 0, 0x1A193, Effect_UpdateDelayed)) != NULL) {
        e->timer0 = 0;
        e->unkF0 = 80.0f;
    }
    n = 8;
    do {
        if ((e = Effect_AllocForId(0x7E)) != NULL) {
            PieceView *v = (PieceView *)e;

            Effect_SelectVariant(e, 0x7E, 0);
            e->active = 1;
            e->visible = 0;
            e->update = Effect_UpdateTumblingFragment;
            e->draw = D_00341EB0;
            e->kind = 0x24;
            e->mtx = NULL;
            e->flags = 0x8193;
            e->unk1F4 = D_00363950;
            e->unk30 = 0;
            e->pos.x = o->pos[0] + (f32)(random_number(1) & 0x3F) - 32.0f;
            e->pos.y = 120.0f + (o->pos[1] + (f32)(random_number(1) & 0x3F) - 32.0f);
            e->pos.z = o->pos[2] + (f32)(random_number(1) & 0x3F) - 32.0f;
            v->vel[1] = 3.0f + (f32)(random_number(1) & 3);
            v->vel[2] = (f32)(random_number(1) & 0x3F) / 10.0f;
            v->acc[1] = D_00239D20;
            e->timer0 = (random_number(1) & 7) + 0x1E;
            e->timer3 = 3;
            e->unkF0 = D_00239E40;
        }
    } while (--n != 0 && e != NULL);
}
#endif

#ifdef VERSION_F1
typedef struct { u16 a; u16 b; DrawObjFull *o; } PushActorRec;
typedef struct { s16 kind; s16 radius; s8 jointsA[2]; s8 jointsB[2]; Vec3 offsA[2]; Vec3 offsB[2]; } PushShape64;
typedef struct { u8 pad0[0x4C]; f32 offX, offY, offZ, halfX, halfY, halfZ; } SlidingRectDef;
extern s16 D_0023BD94;
extern PushActorRec D_00386650[];

/* File 1 only. */
void push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(DrawObjFull *t) {
    PushShape64 sdef;
    f32 pts[2][3];
    SlidingRectDef *box = *(SlidingRectDef **)((u8 *)t + ENM(0xC40));
    f32 sx, sz, r, cx, cz, hx, hz;
    PushActorRec *rec;
    DrawObjFull *o;
    s32 n;
    s32 used;

    n = D_0023BD94;
    cx = t->pos[0] + box->offX;
    cz = t->pos[2] + box->offZ;
    hx = box->halfX;
    hz = box->halfZ;
    if (n == 0) return;
    rec = D_00386650;
    do {
        if (rec->a != 0 && (rec->b & 3) != 0) {
            o = rec->o;
            sdef = *(PushShape64 *)o->shadowDef;
            used = average_joint_points(o, sdef.jointsA, (f32 (*)[3])&sdef.offsA, pts[0]);
            r = sdef.radius;
            if (r > 0.0f && used != 0) {
                sz = 1.0f;
                sx = sz;
                if (sdef.kind == 0) {
                    f32 dx = pts[0][0] - cx;
                    f32 dz;
                    if (dx < 0.0f) { sx = -1.0f; dx *= sx; }
                    dx = (hx + r) - dx;
                    if (dx < 0.0f) dx = 0.0f;
                    dz = pts[0][2] - cz;
                    if (dz < 0.0f) { sz = -1.0f; dz *= sz; }
                    dz = (hz + r) - dz;
                    if (dz < 0.0f) dz = 0.0f;
                    if (dx > 0.0f && dz > 0.0f) {
                        if (dz > dx) o->pos[0] += dx * sx;
                        else o->pos[2] += dz * sz;
                    }
                } else if (sdef.kind == 1) {
                    if (average_joint_points(o, sdef.jointsB, (f32 (*)[3])&sdef.offsB, pts[1]) != 0) {
                        f32 dx, dz;
                        pts[0][0] = (pts[0][0] + pts[1][0]) / 2.0f;
                        pts[0][2] = (pts[0][2] + pts[1][2]) / 2.0f;
                        dx = pts[0][0] - cx;
                        if (dx < 0.0f) { sx = -1.0f; dx *= sx; }
                        dx = (hx + r) - dx;
                        if (dx < 0.0f) dx = 0.0f;
                        dz = pts[0][2] - cz;
                        if (dz < 0.0f) { sz = -1.0f; dz *= sz; }
                        dz = (hz + r) - dz;
                        if (dz < 0.0f) dz = 0.0f;
                        if (dx > 0.0f && dz > 0.0f) {
                            if (dz > dx) o->pos[0] += dx * sx;
                            else o->pos[2] += dz * sz;
                        }
                    }
                }
            }
        }
        n--;
        rec++;
    } while (n != 0);
}
#endif

#pragma pack(0)

typedef struct {
    u8 pad0[VER(0x544, 0x540)];
    s16 hp;
    s16 maxHp;
    u8 pad548[VER(0x54F, 0x54B) - VER(0x544, 0x540) - 4];
    s8 motionKind;
    u8 pad550[CHR_VER(0xB9B, 0xBB2) - VER(0x54F, 0x54B) - 1];
    u8 unkB9B;
} VictimPolicyView;

typedef struct {
    u8 pad0[8];
    u8 act0;
    u8 pad9[0x24 - 9];
    VictimPolicyView *target;
    u8 pad28[ENM_VER(0xBD4, 0xBEC) - 0x28];
    f32 unkBD4;
    u8 padBD8[ENM_VER(0xC27, 0xC44) - ENM_VER(0xBD4, 0xBEC) - 4];
    u8 unkC27;
    u8 padC28[ENM_VER(0xC3C, 0xC58) - ENM_VER(0xC27, 0xC44) - 1];
    f32 unkC3C;
} ActorPolicyView;

/* match: float parameter precedes trailing integer parameter so $f12 is scheduled before $a3. */
s32 test_and_apply_related_actor_interaction_admission_candidate(void *t, void *p, u32 range, f32 far, s32 a);
s32 Thing_Notices(void *t, void *p, u32 range, f32 far, s32 a);

/* Chooses an enemy's reaction code (0..5) toward its target from policy mode unkC27 (0..9), distance and sight checks.
   Both games. */
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(ActorPolicyView *t, u32 range, s32 a, f32 far) {
    s32 result = 0;
    VictimPolicyView *p = t->target;
    u16 r1;
    u16 r2;

    if (t == NULL) {
        return 0;
    }
    switch (t->unkC27) {
    case 0:
        if (test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if (t->unkBD4 > far) {
            result = 1;
        } else {
            result = 3;
        }
        break;
    case 2:
        if (t->unkBD4 > 500.0f) {
            result = 1;
            break;
        }
        if ((random_number(1) & 1) != 0 &&
            test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0 &&
            Thing_Notices(p, t, 0x8000, far, a) != 0) {
            result = 4;
            break;
        }
        if (t->unkBD4 < t->unkC3C && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
            result = 2;
        } else {
            result = 3;
        }
        break;
    case 3:
        if (t->unkBD4 > 500.0f) {
            result = 1;
            break;
        }
        if ((random_number(1) & 1) != 0 &&
            test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0) {
            if (p->unkB9B == 2 || Thing_Notices(p, t, 0x8000, far, a) != 0) {
                result = 4;
                break;
            }
        }
        if (t->unkBD4 < t->unkC3C && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
            result = 2;
        } else {
            result = 3;
        }
        break;
    case 4:
        r1 = random_number(1) % 10;
        r2 = (random_number(1) & 3) + 3;
        if (test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if ((t->act0 == 3 || t->act0 == 4) && r1 < r2) {
            result = 2;
        }
        break;
    case 5:
        r1 = random_number(1) % 10;
        r2 = (random_number(1) & 3) + 3;
        if (t->unkBD4 > 500.0f) {
            result = 1;
            break;
        }
        if (test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if ((t->act0 == 3 || t->act0 == 4) && r1 < r2) {
            result = 2;
        } else {
            result = 3;
        }
        break;
    case 6:
        r1 = random_number(1) % 10;
        r2 = (random_number(1) & 3) + 3;
        if (test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if ((t->act0 == 3 || t->act0 == 4) && r1 < r2) {
            result = 2;
        }
        break;
    case 7:
        if (t->unkBD4 > 500.0f) {
            result = 1;
            break;
        }
        if ((random_number(1) & 1) != 0 &&
            test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0 &&
            Thing_Notices(p, t, 0x8000, far, a) != 0) {
            result = 4;
            break;
        }
        if (t->unkBD4 < t->unkC3C && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
            result = 2;
            break;
        }
        if ((u8)p->motionKind == 0x80) {
            result = 5;
        } else {
            result = 3;
        }
        break;
    case 8:
        if (t->unkBD4 > 500.0f) {
            result = 1;
            break;
        }
        if ((random_number(1) & 1) != 0 &&
            test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0) {
            if (p->unkB9B == 2 || Thing_Notices(p, t, 0x8000, far, a) != 0) {
                result = 4;
                break;
            }
        }
        if (t->unkBD4 < t->unkC3C && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
            result = 2;
            break;
        }
        if ((u8)p->motionKind == 0x80) {
            result = 5;
        } else {
            result = 3;
        }
        break;
    case 9:
        if ((f32)p->hp < 0.5f * (f32)p->maxHp) {
            if ((random_number(1) & 1) != 0 &&
                test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0 &&
                Thing_Notices(p, t, 0x8000, far, a) != 0) {
                result = 4;
                break;
            }
            if ((u8)p->motionKind == 0x80) {
                result = 5;
            } else {
                result = 3;
            }
        } else {
            if (t->unkBD4 > 500.0f) {
                result = 1;
                break;
            }
            if (t->unkBD4 < t->unkC3C && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
                result = 2;
                break;
            }
            if ((random_number(1) & 1) != 0) {
                result = 1;
            } else {
                result = 2;
            }
        }
        break;
    case 1:
    default:
        if (test_and_apply_related_actor_interaction_admission_candidate(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if (t->unkBD4 > far) {
            result = 1;
        }
        break;
    }
    return result;
}

#ifdef VERSION_F1
s8 trace_contact_surface(f32 *start, f32 *end, f32 *hit, Mat44 *basis);
s32 Grid_FirstTriangleHit(f32 *start, f32 *end, f32 *hit, f32 *normal, s32 a, s32 b, s32 *triKind);
void Coll_PutOnFloor(f32 *normal, Mat44 *m, s32 mask);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s32 func_00340140(f32 *a, f32 *b);

/* Traces 300 units along dir from pos (or 300 units straight down from the end point when nothing is hit) and spawns
   a surface mark (effect 3 on walls, 4 on floors unless floor kind 0x81 is above it) oriented to the hit surface.
   File 1 only. */
void create_traced_surface_mark_with_forward_and_downward_fallback_candidate(f32 *pos, f32 *dir) {
    u8 floorKind;
    s32 triKind;
    Vec3 hit;
    Vec3 step;
    Vec3 normal;
    Vec3 start;
    Vec3 end;
    Vec3 jitter;
    Mat44 basis;
    s32 mode;
    Obj250L *e;
    s32 id;
    f32 s;
    f32 c;

    start = *(Vec3 *)pos;
    end = *(Vec3 *)dir;
    ((f32 *)&step)[0] = 300.0f * ((f32 *)&end)[0];
    ((f32 *)&step)[1] = 300.0f * ((f32 *)&end)[1];
    ((f32 *)&step)[2] = 300.0f * ((f32 *)&end)[2];
    ((f32 *)&end)[0] = ((f32 *)&step)[0] + ((f32 *)&start)[0];
    ((f32 *)&end)[1] = ((f32 *)&step)[1] + ((f32 *)&start)[1];
    ((f32 *)&end)[2] = ((f32 *)&step)[2] + ((f32 *)&start)[2];
    mode = (u8)trace_contact_surface(&start.x, &end.x, &hit.x, &basis);
    if (mode == 0) {
        step.x = 0.0f;
        step.y = -1.0f;
        step.z = 0.0f;
        ((f32 *)&normal)[0] = 300.0f * ((f32 *)&step)[0];
        ((f32 *)&normal)[1] = 300.0f * ((f32 *)&step)[1];
        ((f32 *)&normal)[2] = 300.0f * ((f32 *)&step)[2];
        ((f32 *)&start)[0] = ((f32 *)&normal)[0] + ((f32 *)&end)[0];
        ((f32 *)&start)[1] = ((f32 *)&normal)[1] + ((f32 *)&end)[1];
        ((f32 *)&start)[2] = ((f32 *)&normal)[2] + ((f32 *)&end)[2];
        if (Grid_FirstTriangleHit(&end.x, &start.x, &hit.x, &normal.x, 0, 0, &triKind) != 0) {
            flmatInit(&basis);
            Coll_PutOnFloor(&step.x, &basis, 0xFF);
            flmatSetTrans(&basis, 0.0f, 0.0f, 0.0f);
            mode = 2;
        } else {
            return;
        }
    }
    if (mode == 1) {
        id = 3;
    } else {
        end = hit;
        id = 4;
        end.y += 100.0f;
        Coll_GetFloorHeight(&end.x, &floorKind, 0x81);
        if (floorKind == 0x81) {
            return;
        }
    }
    if ((e = Effect_AllocForId(id)) == NULL) {
        return;
    }
    e->active = 1;
    e->kind = 8;
    e->unk4 = mode;
    e->update = tick_surface_mark;
    e->draw = D_00341EB0;
    e->id = id;
    e->unk23A = Effect_FindModelIndex(id);
    e->unk30 = 0;
    e->unk1F4 = D_00363950;
    s = func_003400C0(random_number(1));
    c = func_00340100(random_number(1));
    if (mode == 2) {
        flmatInit(&basis);
        flmatRotY33(&basis, flConvertStoR(func_00340140(&hit.x, pos)));
        hit.x += 50.0f * c;
        hit.z += 50.0f * s;
    } else {
        *(s16 *)((u8 *)e + 0x94) = random_number(1);
        jitter.y = 0.0f;
        jitter.x = 10.0f * c;
        jitter.z = 1.0f;
        flvecApplyMat33_2(&jitter, &basis);
        hit.x -= jitter.x;
        hit.y += 10.0f * s;
        hit.z += jitter.z;
    }
    flmatCopy(e->mtxCopy.m[0], &basis);
    flmatSetTrans(&e->mtxCopy, hit.x, hit.y, hit.z);
    e->mtx = &e->mtxCopy;
    e->flags = 0x18193;
}
#endif

#ifndef VERSION_F2
CloudKind D_006D7E10[6] = {
    { 0, 3, 8 },
    { 1, 10, 8 },
    { 5, 2, 5 },
    { 20, 20, 8 },
    { 43, 4, 12 },
    { -1, -1, -1 },
};
#endif

#ifndef VERSION_F2
CloudScales D_006D7E60 = {
    { { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 0.5f, 1.0f }, { 1.0f, 1.0f }, { 1.3f, 1.0f }, { 1.0f, 1.0f } },
};
#endif
