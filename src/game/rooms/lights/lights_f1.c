/* FILE 1 ONLY | game > rooms > lights > lights_f1.c */
/* Room lighting and fog. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "uiscreen.h"
#include "job.h"

typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;
extern LightDef D_006EC1B0;
void *create_callback_task(void *owner, void *fn);
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
void func_005A7D70(void);
extern LightDef D_006EC1F0;
s32 allocate_lighting_auxiliary_record(LightDef *def, u8 group);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
void func_005A7B30(void);
extern LightDef D_006EC130;
typedef struct {
    u8 pad[0x175];
    u8 group;
} GroupView;
extern LightDef D_006EC0F0;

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

/* Builds a light from the preset at D_006EC0F0 placed at pos and creates the callback task holding its primary and
   auxiliary records for the actor's surface group (byte 0x175).
   File 1 only. */
void construct_positioned_dual_pool_transient(Thing *t, f32 *pos) {
    LightDef l = D_006EC0F0;
    u8 *task;

    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, func_005A7B30)) != NULL) {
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
    if ((task = create_callback_task(0, func_005A7B30)) != NULL) {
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
    if ((task = create_callback_task(0, func_005A7B30)) != NULL) {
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
