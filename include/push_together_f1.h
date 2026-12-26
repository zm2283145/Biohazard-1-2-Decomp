#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > push_together_f1.h */
#ifndef PUSH_TOGETHER_F1_H
#define PUSH_TOGETHER_F1_H

#include "common.h"
#include "object.h"

/* The body of an object of the room, where it stands. */
typedef struct {
    u8 unk0[0x200];
    f32 x;              /* 0x200 */
    f32 y;              /* 0x204 */
    f32 z;              /* 0x208 */
} PushedBody;

/* An object of the room that can be pushed. */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[7];
    f32 pos[3];         /* 0x08 */
    u8 unk14[0x24 - 0x14];
    u32 flags;          /* 0x24: bit 0 it can be pushed */
    PushedBody *body;   /* 0x28 */
    u8 unk2C[0x3C - 0x2C];
} PushedObject;

extern PushedObject gRoomObjects[];
extern DrawObjFull gPlayers[8];
extern u32 D_0023BE14;
extern u32 D_006DC380[4];   /* the motion of a push */

void Grid_CountPush(u8 id, u16 angle);
u8 Grid_GetPushSound(u8 id);
void request_bank2_sound_unremapped(f32 *pos, s32 id, s32 flag);
void Char_ClearStart(DrawObjFull *o);

#endif

#else
/* FILE 1 ONLY | include > push_together_f1.h */
#ifndef PUSH_TOGETHER_F1_H
#define PUSH_TOGETHER_F1_H

#include "common.h"
#include "object.h"

/* The body of an object of the room, where it stands. */
typedef struct {
    u8 unk0[0x200];
    f32 x;              /* 0x200 */
    f32 y;              /* 0x204 */
    f32 z;              /* 0x208 */
} PushedBody;

/* An object of the room that can be pushed. */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[7];
    f32 pos[3];         /* 0x08 */
    u8 unk14[0x24 - 0x14];
    u32 flags;          /* 0x24: bit 0 it can be pushed */
    PushedBody *body;   /* 0x28 */
    u8 unk2C[0x3C - 0x2C];
} PushedObject;

extern PushedObject gRoomObjects[];
extern DrawObjFull gPlayers[8];
extern u32 D_0023BE14;
extern u32 D_006DC380[4];   /* the motion of a push */

void accumulate_room_grid_object_primary_direction_request_candidate(u8 id, u16 angle);
u8 get_room_grid_object_type_param5(u8 id);
void request_bank2_sound_unremapped(f32 *pos, s32 id, s32 flag);
void Char_ClearStart(DrawObjFull *o);

#endif

#endif
