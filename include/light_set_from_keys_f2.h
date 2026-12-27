#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > light_set_from_keys_f2.h */
#ifndef LIGHT_SET_FROM_KEYS_F2_H
#define LIGHT_SET_FROM_KEYS_F2_H

#include "common.h"

/* A point or a colour of a light. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LightPoint;

/* How a light is at a time. */
typedef struct {
    s8 unk0;
    s8 lit;             /* 0x01 */
    u16 time;           /* 0x02 */
    u8 unk4[4];
    LightPoint pos;             /* 0x0C */
    LightPoint bend;            /* 0x18 */
    f32 range;          /* 0x24 */
    u8 col[4];          /* 0x28 */
    u8 glow[4];         /* 0x2C */
    f32 power;          /* 0x30 */
} MovedLightKey;

/* How a light is now. */
typedef struct {
    LightPoint col;             /* 0x00 */
    f32 unkC;
    LightPoint glow;            /* 0x18 */
    f32 unk1C;
    LightPoint pos;             /* 0x30 */
    f32 power;          /* 0x3C */
    f32 range;          /* 0x40 */
} LightNow;

/* A light that keys move. */
typedef struct {
    u8 unk0;
    u8 sub;             /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 unk3;
    LightNow d;        /* 0x44 */
} MovedLight;

/* The keys of a light. */
typedef struct {
    MovedLightKey *k;
    s32 unk4;
} LightKeyRow;

extern LightKeyRow D_0035FE60[];
extern MovedLight *D_007122A0[];
extern s32 D_3617E8[];
extern u8 D_003137AC[];
extern MovedLight *D_0023BF58;

f32 Coll_GetFloorSubKind();
void bezier_point_xyz(f32, f32 *, f32 *, f32 *, f32 *);
void *memcpy(void *, const void *, u32);

void Light_SetFromKeys(s8 n);

#endif
#endif
