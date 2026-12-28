/* FILE 2 ONLY | game > rooms > lights > lights_f2.c */
/* Room lighting and fog. */

#include "common.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "zone.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "job.h"
extern u8 D_003062BE[];

#define D_003134CE (*(s8 *)D_003062BE)
#define D_003134CD (*(s8 *)&D_003062BD)
extern s8 D_3134E4[];
extern u8 D_3134E8[];
extern u8 gRoomLights[];
extern u8 D_007131A0[];
extern u8 D_007123A0[];
extern u8 D_3134A0[];
extern u8 D_3134AC[];
extern u8 D_003062B0[];
extern u8 D_003062A4[];
extern s32 D_007122A0[];
extern s32 D_24B1B4;
extern s8 D_24B1BC;
extern s8 D_24B1B8;
extern s32 D_0023BF58;
void *memset(void *p, s32 c, u32 n);

/* A light as the light records take it; only its position is set here. */
typedef struct {
    f32 head[8]; /* 0x00 */
    Vec3 pos; /* 0x20 */
    f32 tail[2]; /* 0x2C */
} LightDef;

/* The light tasks' records (a Job): the auxiliary light, or the actor the light belongs to, and the primary one. */
typedef struct {
    u8 pad0[0x24];
    void *aux; /* 0x24 */
    s32 primary; /* 0x28 */
} LightTask;

/* A list of gRoomLightSets: its id, how many entries it has and the entries of 0x34 bytes. */
typedef struct {
    s16 id; /* 0x00 */
    u16 count; /* 0x02 */
    u8 items[0x684]; /* 0x04 */
} ItemListF2;
extern ItemListF2 gRoomLightSets[];
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
void *allocate_lighting_auxiliary_record(LightDef *def, u8 group);
void func_005A8F20(void);
void *memcpy(void *dst, const void *src, u32 n);
void func_005A92B0(void);
void func_0068D570(void);
void func_005A90B0(void);

extern s8 D_0023BF64;

LightDef D_0072D980 = {
    {1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {0.01f, 200.0f},
};

LightDef D_0072DA40 = {
    {1.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {0.05f, 150.0f},
};

LightDef D_0072DA80 = {
    {0.7f, 0.7f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {0.001f, 700.0f},
};

LightDef D_0072DAC0 = {
    {0.7f, 0.7f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {0.05f, 700.0f},
};

/* Resets the queued slot tables and counters: zeroes the work tables, sets the four slot bytes at 0x3134E4 to -1 and
   their four flag bytes to 0.
   File 2 only. */
void func_0068D570(void) {
    s32 i;

    D_003134CE = -1;
    D_24B1B4 = 0;
    memset(gRoomLights, 0, 0x80);
    memset(D_007131A0, 0, 0xE00);
    D_24B1BC = 0;
    memset(D_007123A0, 0, 0xE00);
    D_003134CD = -1;
    D_24B1B8 = 0;
    memset(D_3134A0, 0, 8);
    memset(D_3134AC, 0, 8);
    memset(D_003062B0, 0, 0xC);
    memset(D_003062A4, 0, 0xC);
    for (i = 31; i >= 0; i--) {
        D_007122A0[i] = 0;
    }
    D_3134E4[3] = -1;
    D_0023BF58 = 0;
    D_3134E4[2] = -1;
    D_3134E4[1] = -1;
    D_3134E4[0] = -1;
    D_3134E8[3] = 0;
    D_3134E8[2] = 0;
    D_3134E8[1] = 0;
    D_3134E8[0] = 0;
}

/* Loads a block of item lists into gRoomLightSets: clears the table, copies each list's id, count and 0x34 byte entries
   when the block's type is 4, then resets the slot tables.
   File 2 only. */
void func_0068D6B0(s32 *data) {
    s32 i;
    s32 j;
    s32 count;
    s32 *offsets;
    u8 *src;
    ItemListF2 *list;

    list = gRoomLightSets;
    memset(list, 0, 0x1A20);
    count = data[1];
    offsets = data + 2;
    if (data[0] == 4) {
        for (i = 0; i < count; i++, list++, offsets++) {
            j = 0;
            src = (u8 *)data + *offsets;
            list->id = *(s32 *)src;
            list->count = *(s32 *)(src + 4);
            for (; j < list->count; j++) {
                memcpy(list->items + j * 0x34, src + j * 0x34 + 0x74, 0x34);
            }
        }
        func_0068D570();
    }
}

/* Starts a light task at the given position: unless feature 0xAE is off, with the preset D_0072D980 and a primary and
   an auxiliary light for the actor's group.
   File 2 only. */
void func_0068DCC0(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072D980;
    if (disabled_feature_query_zero(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A8F20)) != NULL) {
            task->primary = allocate_lighting_primary_record(&def, a->floorSubKind, 0);
            task->aux = allocate_lighting_auxiliary_record(&def, a->floorSubKind);
        }
    }
}

/* Starts a light task at the given position: unless feature 0xAE is off, with the preset D_0072DA40 and a primary light
   for the actor's group, and links it to the actor.
   File 2 only. */
void func_0068DF60(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072DA40;
    if (disabled_feature_query_zero(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A90B0)) != NULL) {
            task->primary = allocate_lighting_primary_record(&def, a->floorSubKind, 0);
            task->aux = a;
        }
    }
}

/* Starts a light at a position, unless feature 0xAE is switched off: a callback task with a primary and an auxiliary
   light record for the floor group there.
   File 2 only. */
void func_0068E020(Vec3 *pos) {
    LightDef def;
    LightTask *task;
    u8 group;

    def = D_0072DA80;
    if (disabled_feature_query_zero(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A8F20)) != NULL) {
            query_floor_height_and_return_class_with_local_scratch_candidate((f32 *)pos, &group, 0xFF);
            task->primary = allocate_lighting_primary_record(&def, group, 0);
            task->aux = allocate_lighting_auxiliary_record(&def, group);
        }
    }
}

/* Starts a light at a position for an actor in action 2 step 0x12, or for none: a callback task that keeps the actor
   and has a primary light record for the actor's floor group.
   File 2 only. */
void func_0068E100(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072DAC0;
    if (disabled_feature_query_zero(0xAE) == 0) {
        if (a != NULL) {
            if (a->act[0] == 2) {
                if (a->act[1] != 0x12) {
                    return;
                }
            } else {
                return;
            }
        }
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A92B0)) != NULL) {
            task->primary = allocate_lighting_primary_record(&def, a->floorSubKind, 0);
            task->aux = a;
        }
    }
}

/* Clears one 0x38-byte record and counts it off, when it exists and is in use.
   File 2 only. */
s32 func_0068E550(u8 *p) {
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
