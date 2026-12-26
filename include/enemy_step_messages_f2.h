/* FILE 2 ONLY | include > enemy_step_messages_f2.h */
#ifndef ENEMY_STEP_MESSAGES_F2_H
#define ENEMY_STEP_MESSAGES_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"

/* Messages 43 and 44: an enemy's step and who it is interested in. */
typedef struct {
    u8 act[2];          /* 0x00 */
    s16 timer[2];       /* 0x02 */
    u8 unk6[2];
    u8 packed[0xE];     /* 0x08 */
    u8 step;            /* 0x16 */
    u8 target;          /* 0x17 */
    u8 unk18;
    u8 unk19[7];
    u8 step44;          /* 0x20 */
    u8 target44;        /* 0x21 */
    u8 unk22;
} InterestStepMsg;

/* Message 17: the hit an enemy took. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 unk6[2];
    s16 timer;          /* 0x08 */
    s16 unkA;
    s16 yaw;            /* 0x0C */
    s16 hp;             /* 0x0E */
    s16 unk10;
    u8 step;            /* 0x12 */
    u8 strength;        /* 0x13 */
    u8 hitterType;      /* 0x14 */
    u8 hitterIndex;     /* 0x15 */
    u8 ownerType;       /* 0x16 */
    u8 ownerIndex;      /* 0x17 */
    u8 kind;            /* 0x18 */
    u8 unk19;
    u8 motion;          /* 0x1A */
    u8 unk1B;
    u8 unk1C;
    u8 target;          /* 0x1D */
} HurtMsg;

/* Message 71: the door an enemy goes through and its place there. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 unk6[2];
    s16 yaw;            /* 0x08 */
    u8 action;          /* 0x0A */
    u8 door;            /* 0x0B */
} SlideMsg;

/* An enemy's action and step, with a wait and its place there. */
typedef struct {
    s16 pos[3];         /* 0x00 */
    u8 unk6[2];
    s16 yaw;            /* 0x08 */
    s16 wait;           /* 0x0A */
    u8 action;          /* 0x0C */
    u8 step;            /* 0x0D */
} SlideStepMsg;

/* The same as it is written, after the 4 bytes every message starts with. */
typedef struct {
    u8 head[4];
    InterestStepMsg body;
} NetInterestMsg;

/* Messages 16 and 32: an enemy's actions, timers and place. */
typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timer[2];       /* 0x04 */
    s16 yaw;            /* 0x08 */
    s16 hp;             /* 0x0A */
    u8 packed[8];       /* 0x0C */
    u8 unk14;
    u8 unk15;
} PlaceStepMsg;

extern u8 gNetMsg[];
extern u8 D_0071A00C[];
extern s16 D_0076060A[];
extern u8 D_0076061A[];
extern u8 D_0076061B[];
extern u8 D_0076061C[];
extern s16 D_0071A004[];
extern s16 D_0071A006[];
extern s16 D_0071A008[];
extern s16 D_0071A00E[];
extern s16 D_00760610[];
extern s16 D_00760614[];
extern s16 D_00760616[];
extern s16 D_00760618[];
extern u8 D_00760622[];
extern u8 D_00760623[];
extern u8 D_00760624[];
extern u8 D_00760625[];
extern u8 D_00760626[];
extern u8 D_00760627[];

u8 *decode_int_xyz();
u8 *read_low_order_integer_bits();
Thing *Enemy_FindActiveOfSet();
u8 *Enemy_UnpackInterest();
void Enemy_SetTargetByIdF2();
s32 Enemy_FollowPendingTargetF2();
s32 Enemy_CanSlideToSavedPose();
void Enemy_StartSlideToSavedPose();
u8 *encode_float_xyz();
u8 *append_low_order_integer_bits();
u8 *Enemy_PackInterest();
void EnemySet_ClearFollowFlag();
void func_006F04C0();

ActorF2 *Enemy_ApplyPlaceStepMsg16(NetRecord *rec, PlaceStepMsg *msg);
ActorF2 *Enemy_ApplyPlaceStepMsg32(NetRecord *rec, PlaceStepMsg *msg);
ActorF2 *Enemy_ApplyHurtMsg17(NetRecord *rec, HurtMsg *m);
void Enemy_WriteInterestStepMsg43(ActorF2 *o, NetRecord *rec);
ActorF2 *Enemy_ApplyInterestStepMsg43(NetRecord *rec, InterestStepMsg *msg);
ActorF2 *Enemy_ApplyInterestStepMsg44(NetRecord *rec, InterestStepMsg *msg);
ActorF2 *Enemy_ApplySlideMsg71(NetRecord *rec, SlideMsg *m);
void Enemy_WriteGoalStepMsg(ActorF2 *o, NetRecord *rec);

#endif
