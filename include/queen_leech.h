#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > queen_leech.h */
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

extern u8 gFrameStep;
extern u8 D_006FB960[16];
extern JointSwing D_00720130[16];

void QueenLeech_InitTailSwing(Enemy *t);
void QueenLeech_StepJointSwing(Enemy *t, u8 index);

#endif

#else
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

extern u8 gFrameStep;
extern u8 D_006FB960[16];
extern JointSwing D_00720130[16];

void QueenLeech_InitTailSwing(Enemy *t);
void QueenLeech_StepJointSwing(Enemy *t, u8 index);

#endif

#endif
