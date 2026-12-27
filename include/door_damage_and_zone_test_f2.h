#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > door_damage_and_zone_test_f2.h */
#ifndef DOOR_DAMAGE_AND_ZONE_TEST_F2_H
#define DOOR_DAMAGE_AND_ZONE_TEST_F2_H

#include "common.h"
#include "vu0.h"
#include "row_views_f2.h"
#include "enemy_f2_steps.h"

typedef struct {
    s16 v;
    u8 unk2[0x5E];
} DoorShort;

/* A byte of a door (0x60 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x5F];
} DoorByteOpen;

/* A zone, as far as its door and the models that show it. */
typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0xF];
    s32 door;           /* 0x40 */
    s32 model;          /* 0x44 */
    u8 unk48[4];
    s32 panel;          /* 0x4C */
    u8 unk50[8];
    s32 how;            /* 0x58 */
} DoorZoneModels;

extern u16 gOptionsRoom[];
extern DoorBits D_0048AFB4[];
extern s16 D_004776E0[][0x20];
extern DoorByte D_47972B[];
extern DoorShort gDoorBroken[];
extern RoomModelMats D_00470090;
extern DoorByteOpen gDoorOpen[];

void Effect_StartNearMatrixTowardCamera();
void start_switch_motion_1d(u8 n);
void FlagWord_Clear(s32 row, s32 bit, s32 col);
s32 Polygon_ContainsPointInt();
s32 Polygon_IsPointInsideOrNear(DoorZoneModels *z, s32 *p, s32 n, f32 height);
s32 Zone_ItemAllows();
s32 Zone_IsForCharacter();
void *Zone_FindDoor(u8 id);

void Door_TakeDamage(u8 room, u8 slot, s32 amount);
s32 Zone_ContainsCharacter(ActorF2 *o, DoorZoneModels *z, Vec3 *at, f32 height);

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
s32 Ground_IntersectLines(f32 *out, const f32 *p, const f32 *d, const f32 *q, const f32 *e);
void Zone_GetCentre(s32 (*in)[2], f32 *out);

#endif
#else
/* FILE 2 ONLY | include > door_damage_and_zone_test_f2.h */
#ifndef DOOR_DAMAGE_AND_ZONE_TEST_F2_H
#define DOOR_DAMAGE_AND_ZONE_TEST_F2_H

#include "common.h"
#include "vu0.h"
#include "row_views_f2.h"
#include "enemy_f2_steps.h"

typedef struct {
    s16 v;
    u8 unk2[0x5E];
} DoorShort;

/* A byte of a door (0x60 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x5F];
} DoorByteOpen;

/* A zone, as far as its door and the models that show it. */
typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0xF];
    s32 door;           /* 0x40 */
    s32 model;          /* 0x44 */
    u8 unk48[4];
    s32 panel;          /* 0x4C */
    u8 unk50[8];
    s32 how;            /* 0x58 */
} DoorZoneModels;

extern u16 gOptionsRoom[];
extern DoorBits D_0048AFB4[];
extern s16 D_004776E0[][0x20];
extern DoorByte D_47972B[];
extern DoorShort D_00479736[];
extern RoomModelMats D_00470090;
extern DoorByteOpen D_004747C1[];

void Effect_StartNearMatrixTowardCamera();
void start_switch_anim_1d(u8 n);
void FlagWord_Clear(s32 row, s32 bit, s32 col);
s32 Polygon_ContainsPointInt();
s32 Polygon_IsPointInsideOrNear(DoorZoneModels *z, s32 *p, s32 n, f32 height);
s32 Zone_ItemAllows();
s32 func_00598D10();
void *Zone_FindDoor(u8 id);

void Door_TakeDamage(u8 room, u8 slot, s32 amount);
s32 Zone_ContainsCharacter(ActorF2 *o, DoorZoneModels *z, Vec3 *at, f32 height);

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
s32 Ground_IntersectLines(f32 *out, const f32 *p, const f32 *d, const f32 *q, const f32 *e);
void Zone_GetCentre(s32 (*in)[2], f32 *out);

#endif
#endif
