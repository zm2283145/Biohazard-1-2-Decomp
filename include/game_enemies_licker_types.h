/* BOTH GAMES | include > game_enemies_licker_types.h */
#ifndef GAME_ENEMIES_LICKER_TYPES_H
#define GAME_ENEMIES_LICKER_TYPES_H

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 unk0[0x860];
    Mat44 *unk860;
    u8 unk864[0x870 - 0x864];
    Mat44 *unk870;
    u8 unk874[0x890 - 0x874];
    Mat44 *unk890;
} ModelBones;

typedef struct {
    u8 thing[0xA8];
    f32 fall[3];             /* 0xA8: its speed while it falls */
    u8 padB4[0xD8 - 0xB4];
    f32 move[3];             /* 0xD8: how far to move it this frame, as it is turned */
    f32 push[3];             /* 0xE4: the same, in the room's directions */
    u8 padF0[0x115 - 0xF0];
    u8 unk115;               /* 0x115 (flags) */
    u8 pad116[0x1E8 - 0x116];
    f32 unk1E8;              /* 0x1E8: the length of its motion */
    u8 pad1EC[VER(0xB99, 0xBB1) - 0x1EC];
    u8 unkB99;               /* 0xB99 (File 2: 0xBB1): part of the key of the place it comes back at */
    u8 padB9A[0xD00 - 0xB9A];
    f32 normal[3];           /* 0xD00 (File 2: 0xD18): the normal of the surface it holds on to */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to that surface */
    u8 padD28[0xD2C - 0xD28];
    f32 floorY;              /* 0xD2C: the height of the floor below it */
    s16 unkD30;              /* 0xD30: the motion it had when it started to change surface */
    s8 unkD32;               /* 0xD32: 0 from frame 18 of its hold on its target until it lets go */
} Licker;

#endif
