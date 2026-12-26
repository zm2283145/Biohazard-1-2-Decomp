/* FILE 2 ONLY | include > model_curve_while_room_f2.h */
#ifndef MODEL_CURVE_WHILE_ROOM_F2_H
#define MODEL_CURVE_WHILE_ROOM_F2_H

#include "row_views_f2.h"
#include "clearbytes.h"
#include "common.h"
#include "caterpillar_init_f1.h"

/* A key: which value at which frame. */
typedef struct {
    f32 value;
    s32 frame;
} ModelCurveKey;

/* Where the keys of a curve are. */
typedef struct {
    s32 keyOffset;
    s32 unk4;
} CurveChannel;

/* A matrix that is copied at once. */
typedef struct {
    f32 m[16];
} RoomPose;

/* A task that moves a model of the room by curves. */
typedef struct {
    u8 unk0[4];
    u8 model;           /* 0x04 */
    u8 set;             /* 0x05 */
    u8 slot;            /* 0x06 */
    u8 unk7;
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    u8 unkE[0x16];
    CurveChannel *channels;/* 0x24 */
    u8 unk28[8];
    f32 mat[16];        /* 0x30 */
} CurveTask;

/* The room's file, as far as its models and curves. */
typedef struct {
    s32 unk0;
    s32 slots;          /* 0x04 */
    u8 unk8[8];
    s32 sets;           /* 0x10 */
} CurveFile;

extern RoomModelMats D_00470090;
extern u8 D_003B31F5[];
extern u8 *D_00313814[];
extern RoomPose D_00470BB0[];

void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);
void bind_model_slot_to_external_pose_and_copy_current_pose();

void ModelTask_MoveByCurvesHere(CurveTask *t);

#endif
