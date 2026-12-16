#ifndef ROOM_MODEL_TASK_H
#define ROOM_MODEL_TASK_H

#include "model_slot_curve.h"
#include "thing.h"
#include "zone.h"

/* A keyframe of a room model animation curve: value v at frame t (negative t ends the list). */
typedef struct {
    f32 v;
    s32 t;
} SwitchKey;

/* Unit corner offsets of a static prop's 100x100 trigger zone. */
typedef struct {
    f32 c[4][2];
} QuadUnitCorners;

extern u8 D_00470090[0x6D40];
extern SwitchKey *D_0023AB00;
extern SwitchKey *D_0023AB04;
extern SwitchKey *D_0023AAF0[2];
extern SwitchKey *D_0023AAF8[2];
#ifdef VERSION_F2
extern QuadUnitCorners D_0071E2E0;
extern u32 D_0071E2A0[];
#else
extern QuadUnitCorners D_006DC750;
extern u32 D_006DC710[];
#endif

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);
void unbind_model_slot_and_clear_external_pose_pointer(u8 k);
Zone *allocate_type86_quad_record(void *src, s32 b, s32 c);

void animate_z_rotation_child_using_split_curve_and_time_tables_candidate(TurnTask *t);
void StaticProp_InitZoneAndQueue(Thing *t);

#endif
