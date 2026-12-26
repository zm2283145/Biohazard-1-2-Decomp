/* FILE 2 ONLY | include > enemy_goal_and_tilt_messages_f2.h */
#ifndef ENEMY_GOAL_AND_TILT_MESSAGES_F2_H
#define ENEMY_GOAL_AND_TILT_MESSAGES_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

/* The message of a pose with a tilt, and two interests. */
typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timer;          /* 0x04 */
    s16 heading;        /* 0x06 */
    s8 tilt[3];         /* 0x08 */
    u8 target;          /* 0x0B */
    u8 pos[24];         /* 0x0C */
    u8 unk24;
} TiltMsg2;

/* The message of a step with both timers, and one interest. */
typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timers[2];      /* 0x04 */
    s16 heading;        /* 0x08 */
    u8 pos[14];         /* 0x0A */
    u8 target;          /* 0x18 */
    u8 unk19;
} StepMsg3;

/* The message of a step and the point it goes to. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    s16 unk6;
    s16 goal[3];        /* 0x08 */
    s16 unkE;
    s16 heading;        /* 0x10 */
    s16 timer;          /* 0x12 */
    u8 act[2];          /* 0x14 */
    u8 unk16;
    u8 extra;           /* 0x17 */
    u16 interest[4];    /* 0x18 */
} GoalMsg;

u8 *decode_int_xyz();
u8 *read_low_order_integer_bits();
Thing *Enemy_FindActiveOfSet();
s32 Enemy_CanSlideToSavedPose();
void Enemy_StartSlideToSavedPose();
u8 *Enemy_UnpackInterest();
void Enemy_SetTargetByIdF2();
s32 Enemy_FollowPendingTargetF2();
void Enemy_ApplyTiltAndMoveByType();
void Enemy_UnpackInterestRows();

ActorF2 *EnemyMsg_ApplyStepOneInterest(NetRecord *r, StepMsg3 *m);
ActorF2 *EnemyMsg_ApplyStepAndTiltB(NetRecord *r, TiltMsg2 *m);
ActorF2 *EnemyMsg_ApplyStepAndGoal(NetRecord *r, GoalMsg *m);

#endif
