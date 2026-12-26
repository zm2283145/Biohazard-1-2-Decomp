/* BOTH GAMES | include > place_actor_from_scene_record_decls.h */
#ifndef PLACE_ACTOR_FROM_SCENE_RECORD_DECLS_H
#define PLACE_ACTOR_FROM_SCENE_RECORD_DECLS_H

#include "common.h"

extern Vec3 D_006D5D90;
extern Vec3 D_006D5DA0;
void Effect_Spawn62AtPoint(f32 *pos);
extern Vec3 D_006D7720[];
extern Vec3 D_006D7780[];
extern ChildKinds D_0023A824; /* the kind of each child */
extern Vec3 D_00708320[];
extern s16 D_00708390[];
extern s32 D_007083B0[];
extern u8 D_0023B370[2];
extern u16 D_003065AC[];
void func_829640(f32 *out, DrawObjFull *o); /* copy_actor_destination_xyz, in SINGLE.BIN */

typedef struct CodeLockTask {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[7];
    s16 timer;          /* 0x0C */
    u8 unkE[4];
    s16 cursor;         /* 0x12 */
    s16 digits[4];      /* 0x14 */
    u8 unk1C[0x44];
    s32 flag;           /* 0x60 */
    s32 solved;         /* 0x64 */
    s32 unk68;
    s32 camera;         /* 0x6C */
    s32 text;           /* 0x70 */
} CodeLockTask;

extern u8 gRoomCamerasCurrent[];

extern u8 D_0048C019[];

extern u32 D_0048AC14[];

extern u8 D_00708220[][4];

extern s32 D_003063F8[];


extern s32 D_0048C020[];

#endif
