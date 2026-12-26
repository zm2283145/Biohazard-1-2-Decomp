#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > room_object_push_f2.h */
#ifndef ROOM_OBJECT_PUSH_F2_H
#define ROOM_OBJECT_PUSH_F2_H

#include "common.h"
#include "item.h"
#include "vu0.h"

/* A room object (a row of gRoomObjects): its place on the objects' grid in tiles and half tiles, and the thing it
   carries. */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[0x15];
    s8 dx;              /* 0x16 */
    s8 dz;              /* 0x17 */
    u8 unk18[5];
    s8 hx;              /* 0x1D: how many tiles wide */
    u8 unk1E;
    s8 hz;              /* 0x1F: how many tiles deep */
    u8 unk20[0x2B - 0x20];
    u8 sides;           /* 0x2B: the sides one may be pushed off to, with the bits of Dir_ToBits */
    ItemObj *obj;       /* 0x2C */
} RoomObjectPlace;

extern u8 gRoomGrid[];
extern f32 D_00249320;  /* a way as good as none */
extern f32 D_002492C0;  /* what is taken instead of none */

s32 func_0063E440(RoomObjectPlace *r, Vec3 *out);
s32 func_0063E600(RoomObjectPlace *t, f32 *dir);
s32 func_0063E650(RoomObjectPlace *r, Vec3 *from, Vec3 *out);

#endif
#endif
