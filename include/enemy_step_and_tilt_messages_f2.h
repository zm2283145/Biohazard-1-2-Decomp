/* FILE 2 ONLY | include > enemy_step_and_tilt_messages_f2.h */
#ifndef ENEMY_STEP_AND_TILT_MESSAGES_F2_H
#define ENEMY_STEP_AND_TILT_MESSAGES_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

/* The message of a step with both timers. */
typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timers[2];      /* 0x04 */
    s16 heading;        /* 0x08 */
    u8 pos[24];         /* 0x0A */
    u8 target;          /* 0x22 */
    u8 unk23;
} StepMsg2;

/* The message of a step and its part. */
typedef struct {
    u8 act[2];          /* 0x00 */
    u8 unk2;
    u8 part;            /* 0x03 */
    u8 unk4[2];
    s16 heading;        /* 0x06 */
    u8 pos[24];         /* 0x08 */
    u8 sub;             /* 0x20 */
    u8 target;          /* 0x21 */
    u8 unk22;
} PoseMsg2;

/* The message of a pose with a tilt. */
typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timer;          /* 0x04 */
    s16 heading;        /* 0x06 */
    s8 tilt[3];         /* 0x08 */
    u8 target;          /* 0x0B */
    u8 pos[14];         /* 0x0C */
    u8 unk1A;
} TiltMsg;

extern u8 gNetMsg[];
extern u8 D_00760610[];
extern u8 D_00760612[];
extern u8 D_00760611[];
extern u8 D_0076061D[];
extern u8 D_0076061E[];
extern s16 D_0071A00C[];
extern s16 D_0071A00E[];

u8 *decode_int_xyz();
u8 *read_low_order_integer_bits();
Thing *Enemy_FindActiveOfSet();
s32 Enemy_CanSlideToSavedPose();
void Enemy_StartSlideToSavedPose();
u8 *Enemy_UnpackInterest();
void Enemy_SetTargetByIdF2();
s32 Enemy_FollowPendingTargetF2();
u8 *encode_float_xyz();
u8 *append_low_order_integer_bits();
void EnemySet_ClearFollowFlag();
void Enemy_ApplyTiltAndMoveByType();

ActorF2 *EnemyMsg_ApplyStepAndTimers(NetRecord *r, StepMsg2 *m);
ActorF2 *EnemyMsg_ApplyStepAndPart(NetRecord *r, PoseMsg2 *m);
ActorF2 *EnemyMsg_ApplyStepAndTilt(NetRecord *r, TiltMsg *m);
void EnemyMsg_WriteHurtStep(ActorF2 *o, NetRecord *r);
void EnemyMsg_WriteHurtStepB(ActorF2 *o, NetRecord *r);

typedef struct {
    u8 act[2];          /* 0x00 */
    s16 timer[2];       /* 0x02 */
    u8 unk6[2];
    u8 packed[8];       /* 0x08 */
    u8 unk10;
    u8 target;          /* 0x11 */
} HoldStepMsg;

extern s16 D_0071A008[];
extern s16 D_0076060A[];
extern u8 D_00760628[];
extern s8 D_0076060D[];
extern u8 D_0071A00F[];

u8 *Enemy_PackInterest();
ActorF2 *Enemy_ApplyHoldStepMsg47(NetRecord *rec, HoldStepMsg *msg);
void Enemy_WritePlaceTiltMsg6(ActorF2 *o, NetRecord *rec);
void Enemy_WritePlaceTiltMsg7(ActorF2 *o, NetRecord *rec);

#endif
