/* BOTH GAMES | include > g_mutant_swell_joints.h */
#ifndef G_MUTANT_SWELL_JOINTS_H
#define G_MUTANT_SWELL_JOINTS_H

#include "common.h"
#include "thing.h"
#include "model.h"
#include "gamedecl.h"

typedef struct {
    f32 scale;
    s16 duration;
    s8 last;
    u8 pad7;
} GMScaleKey;

typedef struct {
    u8 group;
    u8 joint;
} GMJointPair;

typedef struct {
    s16 frames[3];
    u8 stopFlag;
    u8 stepIdx;
    GMScaleKey *key[3];
    f32 scale[3];
    f32 change[3];
    f32 goal[3];
    u8 pad38;
    u8 joint;
    u8 group;
    u8 pad3B;
} GMJointScaleSlot;

typedef struct {
    u8 unk0[0x820];
    FlBone *bones[83];
} GMModelBones;

extern GMJointScaleSlot D_00710100[22];
extern GMJointPair D_006E06A0[22];
extern s8 D_006E06D0[22];
extern GMScaleKey *D_006DF170[];
void flmatScaleVector33(f32 *m, const f32 *s);

#endif
