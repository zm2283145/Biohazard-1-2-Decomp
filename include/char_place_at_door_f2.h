/* FILE 2 ONLY | include > char_place_at_door_f2.h */
#ifndef CHAR_PLACE_AT_DOOR_F2_H
#define CHAR_PLACE_AT_DOOR_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "effect.h"

/* A door's zone. */
typedef struct DoorSpotZone {
    u8 unk0[0x28];
    struct DoorSpotZone *next;/* 0x28 */
    u8 unk2C[4];
    u8 kind;            /* 0x30 */
    u8 unk31[0xF];
    s32 id;             /* 0x40 */
    u8 unk44[8];
    s32 bone;           /* 0x4C */
    s32 side;           /* 0x50 */
    u8 unk54[4];
    s32 heading;        /* 0x58 */
    u8 unk5C[4];
    s32 way;            /* 0x60 */
} DoorSpotZone;

extern u16 gOptionsRoom[];
extern DoorBits D_0048AFB4[];
extern RoomModelMats D_00470090;
extern s16 gFreeZoneCount;
extern DoorSpotZone *gZoneList;
extern u8 D_0023A8F0[];
extern Vec3 D_006D7630[];
extern Vec3 D_006D7600[];

void func_003404F0();

void Char_PlaceAtDoor(DrawObjFull *o, u8 door, u8 how);

#endif
