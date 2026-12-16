#ifndef QUEEN_LEECH_H
#define QUEEN_LEECH_H

#include "common.h"
#include "enemy.h"

typedef struct {
    s16 v[4];
} JointAngles;

typedef struct {
    u8 phase;
    s8 delay;
    JointAngles angles;
    JointAngles speed;
    JointAngles acceleration;
    u8 bone;
    u8 pad1B;
} JointSwing;

extern u8 D_0023BF7C;
extern u8 D_006FB960[16];
extern JointSwing D_00720130[16];

void init_joint_oscillators(Enemy *t);
void QueenLeech_StepJointSwing(Enemy *t, u8 index);

#endif
