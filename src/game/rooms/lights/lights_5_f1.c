/* FILE 1 ONLY | game > rooms > lights > lights_5_f1.c */
/* Room lighting and fog. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"

/* A light preset: colours, position and reach. */
typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;

/* The task that holds a light record with the actor it follows. */
typedef struct {
    u8 pad0[0x24];
    Thing *owner; /* 0x24 */
    s32 light;    /* 0x28 */
} LightTask;

/* The surface group byte of an actor. */
typedef struct {
    u8 pad0[0x175];
    u8 surfaceGroup; /* 0x175 */
} SurfaceGroupView;

extern LightDef D_006EC170;
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
void func_005A7D30(void);

extern u8 gOptionsHalfRate[];
void *memcpy(void *dst, const void *src, u32 n);

/* A cutscene light's key record, and the block of values its light work starts from (0x34 bytes). */
typedef struct {
    u8 pad0[0x1 - 0x0];
    u8 unk1;                /* 0x1 */
    u16 time;               /* 0x2 */
    s16 flags;              /* 0x4 */
    s16 list;               /* 0x6 */
    Vec3 pos;               /* 0x8 */
    Vec3 unk14;             /* 0x14 */
    f32 unk20;              /* 0x20 */
    u8 colorA[3];           /* 0x24 */
    u8 pad27[0x28 - 0x27];
    u8 colorB[3];           /* 0x28 */
    u8 pad2B[0x2C - 0x2B];
    f32 unk2C;              /* 0x2C */
} LightKey;

typedef struct {
    f32 colorA[4];
    f32 colorB[4];
    f32 pos[3];
    f32 unk2C;
    f32 unk20;
} LightStart;

extern LightKey *D_0035FE60[][2];       /* per light: the key record of each of its two lists */
extern u8 *D_007122A0[32];              /* the light works */

/* The light work: the floor class and kind, then the block of values (see LightStart). */
typedef struct {
    u8 unk0;
    u8 floorClass;      /* 0x01 */
    u8 kind;            /* 0x02: 2 mirrors the block into D_0023BF58's work */
    u8 unk3;
    LightStart v;       /* 0x04 */
} LightWork;

extern LightWork *D_0023BF58;
extern u8 gOptionsHalfRate[];
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);

/* Builds a light from the preset at D_006EC170 placed at pos, binds it to the actor's surface group and starts the task
   that holds it with the actor; an actor that is not in step 0xB of its action 2 gets no light.
   File 1 only. */
void create_orange_light_task(Thing *t, f32 *pos) {
    LightDef l = D_006EC170;
    LightTask *task;

    if (t != NULL && (t->act[0] != 2 || t->act[1] != 0xB)) {
        return;
    }
    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7D30)) != NULL) {
        task->light = allocate_lighting_primary_record(&l, ((SurfaceGroupView *)t)->surfaceGroup, 0);
        task->owner = t;
    }
}

/* Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours,
   radius and the last value in even steps), or fixed to the key when it is the last.
   File 1 only. */
#ifdef NON_MATCHING /* draft, same behaviour: register choice and float order differ (431 against 473 instructions) */
void interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(s8 i) {
    LightKey *key = D_0035FE60[i][0];
    LightKey *next;
    LightWork *work;
    LightStart *v;
    f32 steps;
    f32 t;

    if ((key == NULL) || (D_0035FE60[i][1] == NULL)) {
        return;
    }
    work = (LightWork *)D_007122A0[i & 0x1F];
    if (work == NULL) {
        return;
    }
    v = &work->v;
    next = key + 1;
    if (next->time == 0xFFFF) {
        v->pos[0] = key->pos.x;
        v->pos[1] = key->pos.y;
        v->pos[2] = key->pos.z;
        query_floor_height_and_return_class_with_local_scratch_candidate(v->pos, &work->floorClass, 0xFF);
        v->unk20 = key->unk20;
        v->colorA[0] = key->colorA[0] / 255.0f;
        v->colorA[1] = key->colorA[1] / 255.0f;
        v->colorA[2] = key->colorA[2] / 255.0f;
        v->colorB[0] = key->colorB[0] / 255.0f;
        v->colorB[1] = key->colorB[1] / 255.0f;
        v->colorB[2] = key->colorB[2] / 255.0f;
        v->unk2C = key->unk2C;
    } else {
        steps = next->time - key->time;
        if (steps == 0.0f) {
            t = 1.0f;
        } else {
            t = (f32)(gMsgWork.frames - key->time) / steps;
        }
        bezier_point_xyz(t, &key->pos.x, &key->unk14.x, &next->pos.x, v->pos);
        query_floor_height_and_return_class_with_local_scratch_candidate(v->pos, &work->floorClass, 0xFF);
        if (gOptionsHalfRate[0] != 0) {
            steps /= 2.0f;
        }
        if (steps > 1.0f) {
            v->unk20 += (next->unk20 - key->unk20) / steps;
            v->colorA[0] += ((f32)next->colorA[0] - (f32)key->colorA[0]) / 255.0f / steps;
            v->colorA[1] += ((f32)next->colorA[1] - (f32)key->colorA[1]) / 255.0f / steps;
            v->colorA[2] += ((f32)next->colorA[2] - (f32)key->colorA[2]) / 255.0f / steps;
            v->colorB[0] += ((f32)next->colorB[0] - (f32)key->colorB[0]) / 255.0f / steps;
            v->colorB[1] += ((f32)next->colorB[1] - (f32)key->colorB[1]) / 255.0f / steps;
            v->colorB[2] += ((f32)next->colorB[2] - (f32)key->colorB[2]) / 255.0f / steps;
            v->unk2C += (next->unk2C - key->unk2C) / steps;
        }
    }
    if (work->kind == 2) {
        D_0023BF58->floorClass = work->floorClass;
        memcpy(&D_0023BF58->v, v, 0x34);
    }
    if (D_0035FE60[i][1]->unk1 == 0) {
        v->unk2C = 0.0f;
    }
}
#endif
