/* FILE 1 ONLY | game > rooms > lights > lights_f1.c */
/* Room lighting and fog. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"
#include "job.h"
#include "clearbytes.h"

typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;
void *create_callback_task(void *owner, void *fn);
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
void func_005A7D70(void);
s32 allocate_lighting_auxiliary_record(LightDef *def, u8 group);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
struct LightFadeTask;
void Task_FadeOutRoomLights(struct LightFadeTask *task);
typedef struct {
    u8 pad[0x175];
    u8 group;
} GroupView;

extern s8 D_0023BF64;
void *memset(void *dst, s32 c, u32 n);

/* A cutscene light's key record, and the block of values its light work starts from (0x34 bytes). */
typedef struct {
    u8 pad0;
    u8 unk1;                /* 0x1 */
    u16 time;               /* 0x2 */
    s16 flags;              /* 0x4 */
    s16 list;               /* 0x6 */
    Vec3 pos;               /* 0x8 */
    Vec3 unk14;             /* 0x14 */
    f32 unk20;              /* 0x20 */
    u8 colorA[3];           /* 0x24 */
    u8 pad27;
    u8 colorB[3];           /* 0x28 */
    u8 pad2B;
    f32 unk2C;              /* 0x2C */
} LightKey;

typedef struct {
    f32 colorA[4];
    f32 colorB[4];
    Vec3 pos;
    f32 unk2C;
    f32 unk20;
} LightStart;

extern LightKey *D_0035FE60[][2];       /* per light: the key record of each of its two lists */
extern u8 *D_007122A0[32];              /* the light works */
void *memcpy(void *dst, const void *src, u32 n);

LightDef D_006EC0F0 = {
    {1.0f, 1.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 0.001f, 700.0f,
};

LightDef D_006EC130 = {
    {1.0f, 1.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 0.001f, 700.0f,
};

LightDef D_006EC1B0 = {
    {1.0f, 0.5f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 0.05f, 150.0f,
};

LightDef D_006EC1F0 = {
    {0.7f, 0.7f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 0.001f, 700.0f,
};

/* Builds a light from the preset at D_006EC0F0 placed at pos and creates the callback task holding its primary and
   auxiliary records for the actor's surface group (byte 0x175).
   File 1 only. */
void construct_positioned_dual_pool_transient(Thing *t, f32 *pos) {
    LightDef l = D_006EC0F0;
    u8 *task;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, Task_FadeOutRoomLights)) != NULL) {
        /* match: the group is read through two forms; one form for both is loaded only once */
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, ((GroupView *)t)->group, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, t->floorSubKind);
    }
}

/* Same as the blue variant with the preset at D_006EC130.
   File 1 only. */
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos) {
    LightDef l = D_006EC130;
    u8 *task;
    u8 sub;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, Task_FadeOutRoomLights)) != NULL) {
        query_floor_height_and_return_class_with_local_scratch_candidate(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}

/* Builds a light from the preset at D_006EC1B0 placed at pos, binds it to the actor's surface group (byte 0x175)
   and creates the callback task that holds the light record and the actor.
   File 1 only. */
void construct_actor_surface_tagged_orange(Thing *t, f32 *pos) {
    LightDef l = D_006EC1B0;
    u8 *task;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7D70)) != NULL) {
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, t->floorSubKind, 0);
        *(Thing **)(task + 0x24) = t;
    }
}

/* Builds a light from the preset at D_006EC1F0 placed at pos, looks up the surface class under pos and creates the
   callback task holding its primary and auxiliary records.
   File 1 only. */
void construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(f32 *pos) {
    LightDef l = D_006EC1F0;
    u8 *task;
    u8 sub;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, Task_FadeOutRoomLights)) != NULL) {
        query_floor_height_and_return_class_with_local_scratch_candidate(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}

/* Clears one 0x38-byte record and counts it off, when it exists and is in use.
   File 1 only. */
s32 func_006808F0(u8 *p) {
    if (D_0023BF64 <= 0) {
        return 0;
    }
    if (p != NULL && *p != 0) {
        memset(p, 0, 0x38);
        D_0023BF64--;
        return 1;
    }
    return 0;
}

/* Binds a light's key record in list 0 (or just remembers it for list 1): the colours as 0 to 1 values, the position,
   the floor class under it and a kind chosen by the record's low bit.
   File 1 only. */
void bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(LightKey *m, s8 i) {
    LightStart start;
    u8 floorClass;
    u8 **slot;

    if (m->list == 0) {
        D_0035FE60[i][0] = m;
        if (m != NULL && D_007122A0 != NULL) {
            start.colorA[0] = m->colorA[0] / 255.0f;
            start.colorA[1] = m->colorA[1] / 255.0f;
            start.colorA[2] = m->colorA[2] / 255.0f;
            start.colorA[3] = 0.0f;
            start.colorB[0] = m->colorB[0] / 255.0f;
            start.colorB[1] = m->colorB[1] / 255.0f;
            start.colorB[2] = m->colorB[2] / 255.0f;
            start.colorB[3] = 0.0f;
            start.pos = m->pos;
            start.unk20 = m->unk20;
            start.unk2C = m->unk2C;
            query_floor_height_and_return_class_with_local_scratch_candidate(&start.pos.x, &floorClass, 0xFF);
            slot = &D_007122A0[i & 0x1F];
            memcpy(*slot + 4, &start, 0x34);
            (*slot)[1] = floorClass;
            (*slot)[2] = (m->flags & 1) + 2;
        }
    } else {
        D_0035FE60[i][1] = m;
    }
}

/* The task that fades out its two room lights: a light's falloff (0x30). */
typedef struct {
    u8 pad0[0x30];
    f32 range;          /* 0x30 */
} FadeLight;

typedef struct LightFadeTask {
    u8 pad0[8];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 timeA;          /* 0x0C */
    s16 timeB;          /* 0x0E */
    u8 pad10[0x24 - 0x10];
    FadeLight *aux;     /* 0x24: from the second set's auxiliary records */
    FadeLight *primary; /* 0x28 */
} LightFadeTask;

typedef struct {
    f32 v[2];
} Point2;

extern f32 D_00239CA8;
extern Point2 D_0023A8F8;
extern Point2 D_0023A900;
/* The resident copies of bezier_point_xz and Angle_SinEighthTurns, as this file links them. */
void func_341740(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
#define bezier_point_xz func_341740
s32 func_00680CA0(void *l);
s32 Task_Free(void *p);

/* The task the transient lights above make: it fades its two lights (primary at 0x28, auxiliary at 0x24) over three
   frames along a curve (bezier_point_xz through D_0023A8F8 and D_0023A900), frees each one when its time is up, and
   ends when both are gone.
   File 1 only. */
void Task_FadeOutRoomLights(LightFadeTask *task) {
    FadeLight *primary = task->primary;
    FadeLight *aux = task->aux;
    f32 start[2];
    Point2 mid;
    Point2 end;
    f32 at[2];

    ClearBytes(start, 8);
    mid = D_0023A8F8;
    end = D_0023A900;
    switch (task->state) {
    case 0:
        task->timeA = 3;
        task->timeB = 3;
        task->state++;
        /* fall through */
    case 1:
        if (primary != NULL) {
            if (--task->timeA > 0) {
                bezier_point_xz((f32)(3 - task->timeA) / 3.0f, start, mid.v, end.v, at);
                primary->range = D_00239CA8 + at[1];
            } else {
                func_00680CA0(primary);
                task->primary = NULL;
                primary = NULL;
            }
        }
        if (aux != NULL) {
            if (--task->timeB > 0) {
                bezier_point_xz((f32)(3 - task->timeB) / 3.0f, start, mid.v, end.v, at);
                aux->range = D_00239CA8 + at[1];
            } else {
                func_006808F0((u8 *)aux);
                task->aux = NULL;
                aux = NULL;
            }
        }
        if (primary == NULL && aux == NULL) {
            task->state++;
        }
        break;
    case 2:
        Task_Free(task);
        break;
    }
}

/* The task of a flickering light: its light record (0x28) and the colour it fades out from (0x80). */
typedef struct {
    u8 pad0[4];
    f32 color[4];       /* 0x04 */
} FlickerLight;

typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x08 */
    u8 pad9[3];
    s16 flickerTime;    /* 0x0C */
    s16 phase;          /* 0x0E */
    s16 fadeLeft;       /* 0x10 */
    s16 fadeTime;       /* 0x12 */
    u8 pad14[0x28 - 0x14];
    FlickerLight *light; /* 0x28 */
    u8 pad2C[0x80 - 0x2C];
    f32 from[2];        /* 0x80 */
} FlickerTask;

#include "options.h"
extern f32 D_00239CF0;
extern f32 D_00239CF4;
extern f32 D_00239CF8;
f32 func_340080(s8 a);
#define Angle_SinEighthTurns func_340080

/* The task of a flickering light (the one func_005A7D30 and func_005A7D70 pass on to): for 44 frames (22 at half
   rate) its red and green swing with a sine of the phase around D_00239CF4 and D_00239CF8, then they fade to
   nothing over 20 frames (10), and the light is freed and the task ends.
   File 1 only. */
void Task_FlickerThenFadeLight(FlickerTask *task) {
    FlickerLight *l = task->light;
    f32 *from = task->from;

    switch (task->state) {
    case 0:
        task->state++;
        task->flickerTime = gOptions.halfRate ? 0x16 : 0x2C;
        task->phase = gOptions.halfRate ? 0xF : 0x1E;
        task->fadeLeft = gOptions.halfRate ? 0xA : 0x14;
        task->fadeTime = task->fadeLeft;
        /* fall through */
    case 1:
        if (--task->phase < 0) {
            task->phase = gOptions.halfRate ? 0xF : 0x1E;
        }
        l->color[0] = D_00239CF4 + D_00239CF0 * Angle_SinEighthTurns(task->phase & 7);
        l->color[1] = D_00239CF8 + D_00239CF0 * Angle_SinEighthTurns(task->phase & 7);
        if (--task->flickerTime < 0) {
            from[0] = l->color[0];
            from[1] = l->color[1];
            task->state++;
        }
        break;
    case 2:
        if (--task->fadeLeft < 0) {
            task->state++;
            break;
        }
        l->color[0] = from[0] * ((f32)task->fadeLeft / (f32)task->fadeTime);
        l->color[1] = from[1] * ((f32)task->fadeLeft / (f32)task->fadeTime);
        break;
    case 3:
        func_00680CA0(l);
        Task_Free(task);
        break;
    }
}
