#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_start_aim_pose_f2.h */
#ifndef CHAR_START_AIM_POSE_F2_H
#define CHAR_START_AIM_POSE_F2_H

#include "common.h"
#include "aim_pose_and_combo_f2.h"
#include "motion_ref.h"
#include "object.h"

typedef struct {
    u8 kind;
    u8 unk1[0x43];
} WeaponKindRow;

extern WeaponKindRow D_006E5945[];
extern u16 D_00732854[][16];
extern u16 D_0073285C[][16];
extern u16 D_007329F2[][3];
extern u16 D_007329F0[][3];
extern u16 D_006F17B0[][16];
extern u16 D_006F2250[][4];
extern MotRef D_006F2780[];

u16 random_number(s32 n);
s32 save_motion_layer_pose();
void *Char_GetMotionSet(DrawObjFull *o, s8 set);
MotRef *Char_GetMotionRef(DrawObjFull *o, s32 id);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void Actor_StartTrackOfBank(f32, DrawObjFull *, void *, s32, s32, s32);
void Char_ApplyMotionRefToLayers(DrawObjFull *o, MotRef *m, f32 a, f32 b, s32 slot);

void Char_StartAimPose(DrawObjFull *o, u8 step);
void Char_StartAimPoseWhileWalking(DrawObjFull *o, u8 step);

#endif
#endif
