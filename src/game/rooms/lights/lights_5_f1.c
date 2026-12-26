// cc: mwcps2-3.0b52-030722 -O4 -str readonly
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
#pragma pack(0)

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
    u8 pad0[1];
    s8 unk1;                /* 0x01 */
    u16 time;               /* 0x02 */
    s16 flags;              /* 0x04 */
    s16 list;               /* 0x06 */
    Vec3 pos;               /* 0x08 */
    Vec3 unk14;             /* 0x14 */
    f32 unk20;              /* 0x20 */
    u8 colorA[3];           /* 0x24 */
    u8 pad27[1];
    u8 colorB[3];           /* 0x28 */
    u8 pad2B[1];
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
extern u8 *D_0023BF58;
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);

/* Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours,
   radius and the last value in even steps), or fixed to the key when it is the last.
   File 1 only. */
void interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(s8 i) {
    LightStart *v;
    u8 **slot;
    LightKey *key = D_0035FE60[i][0];
    f32 steps;
    f32 t;
    f32 d1;
    f32 d2;

    if (key == NULL || D_0035FE60[i][1] == NULL) {
        return;
    }
    slot = &D_007122A0[i & 0x1F];
    if (*slot == NULL) {
        return;
    }
    v = (LightStart *)(*slot + 4);
    if (key[1].time == 0xFFFF) {
        *(Vec3 *)v->pos = key->pos;
        query_floor_height_and_return_class_with_local_scratch_candidate(v->pos, *slot + 1, 0xFF);
        v->unk20 = key->unk20;
        v->colorA[0] = (u32)key->colorA[0] / 255.0f;
        v->colorA[1] = (u32)key->colorA[1] / 255.0f;
        v->colorA[2] = (u32)key->colorA[2] / 255.0f;
        v->colorB[0] = (u32)key->colorB[0] / 255.0f;
        v->colorB[1] = (u32)key->colorB[1] / 255.0f;
        v->colorB[2] = (u32)key->colorB[2] / 255.0f;
        v->unk2C = key->unk2C;
    } else {
        steps = key[1].time - key->time;
        if (steps == 0.0f) {
            t = 1.0f;
        } else {
            t = (f32)(gMsgWork.frames - key->time) / steps;
        }
        bezier_point_xyz(t, &key->pos.x, &key->unk14.x, &key[1].pos.x, v->pos);
        query_floor_height_and_return_class_with_local_scratch_candidate(v->pos, *slot + 1, 0xFF);
        if (gOptionsHalfRate[0] != 0) {
            steps /= 2.0f;
        }
        if (steps > 1.0f) {
            v->unk20 += (key[1].unk20 - key->unk20) / steps;
            d1 = ((f32)(u32)key[1].colorA[1] - (f32)(u32)key->colorA[1]) / 255.0f / steps;
            d2 = ((f32)(u32)key[1].colorA[2] - (f32)(u32)key->colorA[2]) / 255.0f / steps;
            v->colorA[0] += ((f32)(u32)key[1].colorA[0] - (f32)(u32)key->colorA[0]) / 255.0f / steps;
            v->colorA[1] += d1;
            v->colorA[2] += d2;
            d1 = ((f32)(u32)key[1].colorB[1] - (f32)(u32)key->colorB[1]) / 255.0f / steps;
            d2 = ((f32)(u32)key[1].colorB[2] - (f32)(u32)key->colorB[2]) / 255.0f / steps;
            v->colorB[0] += ((f32)(u32)key[1].colorB[0] - (f32)(u32)key->colorB[0]) / 255.0f / steps;
            v->colorB[1] += d1;
            v->colorB[2] += d2;
            v->unk2C += (key[1].unk2C - key->unk2C) / steps;
        }
    }
    if ((*slot)[2] == 2) {
        D_0023BF58[1] = (*slot)[1];
        memcpy(D_0023BF58 + 4, v, 0x34);
    }
    if (D_0035FE60[i][1]->unk1 == 0) {
        v->unk2C = 0.0f;
    }
}
