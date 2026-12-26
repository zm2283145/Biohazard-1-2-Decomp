/* FILE 2 ONLY | include > enemy_hit_and_pose_messages_f2.h */
#ifndef ENEMY_HIT_AND_POSE_MESSAGES_F2_H
#define ENEMY_HIT_AND_POSE_MESSAGES_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

/* The message of a pose. */
typedef struct {
    u8 act[2];          /* 0x00 */
    u8 unk2;
    u8 part;            /* 0x03 */
    u8 unk4[2];
    s16 heading;        /* 0x06 */
    u8 pos[14];         /* 0x08 */
    u8 sub;             /* 0x16 */
    u8 target;          /* 0x17 */
    u8 unk18;
} EnemySetMsg;

extern u8 gNetMsg[];
extern u8 D_00760610[];
extern u8 D_00760612[];
extern u8 D_00760611[];
extern u8 D_0076061D[];
extern u8 D_0076061E[];
extern u8 D_0076061F[];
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

void Enemy_WriteHitMsg(ActorF2 *o, NetRecord *r);
ActorF2 *Enemy_ApplyPoseMsg(NetRecord *r, EnemySetMsg *m);

#endif
