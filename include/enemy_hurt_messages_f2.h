/* FILE 2 ONLY | include > enemy_hurt_messages_f2.h */
#ifndef ENEMY_HURT_MESSAGES_F2_H
#define ENEMY_HURT_MESSAGES_F2_H

#include "common.h"
#include "enemy_step_messages_f2.h"

/* Message 31: an enemy's actions, timers and place, with three bytes for its set. */
typedef struct {
    u8 act[4];          /* 0x00 */
    s16 timer[2];       /* 0x04 */
    s16 yaw;            /* 0x08 */
    s16 hp;             /* 0x0A */
    u8 packed[8];       /* 0x0C */
    u8 unk14;
    u8 unk15;
    u8 unk16;
} PlaceStepMsg31;

/* Message 46: an enemy's step and the character it grabs. */
typedef struct {
    u8 act[2];          /* 0x00 */
    s16 timer[2];       /* 0x02 */
    s16 yaw;            /* 0x06 */
    u8 packed[8];       /* 0x08 */
    u8 unk10;
    u8 target;          /* 0x11 */
} GrabStepMsg;

extern s16 D_00760612[];
extern u8 D_00760617[];
extern u8 D_00760619[];
extern u8 D_0076061D[];
extern u8 D_0076061E[];
extern u8 D_0076061F[];
extern u8 D_00760620[];
extern u8 D_00760621[];

void Enemy_WriteHurtMsg17(ActorF2 *o, NetRecord *rec);
ActorF2 *Enemy_ApplyPlaceStepMsg31(NetRecord *rec, PlaceStepMsg31 *msg);
void Enemy_WriteInterestStepMsg44(ActorF2 *o, NetRecord *rec);
ActorF2 *Enemy_ApplyGrabStepMsg46(NetRecord *rec, GrabStepMsg *msg);

#endif
