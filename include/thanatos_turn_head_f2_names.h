/* BOTH GAMES | include > thanatos_turn_head_f2_names.h */
#ifndef THANATOS_TURN_HEAD_F2_NAMES_H
#define THANATOS_TURN_HEAD_F2_NAMES_H

/* What File 2 has only in thanatos_turn_head.c, or names differently there. */

#include "common.h"
#include "thing.h"

#include "actor_f2.h"
#include "enums/actor_type.h"

/* A row of the table of poses that turn the head by themselves. */
typedef struct {
    u16 unk0;
    u16 unk2;
    s16 motion;             /* 0x04 */
} HeadPoseRow;

extern u16 D_007502C0[];
extern HeadPoseRow D_0071A0A0[];
extern ActorF2 *D_24B2C4;
extern ActorF2 *D_24B2EC;
extern s16 D_24B2D0;
extern s16 D_24B2F8;
/* match: Enemy_IsHiddenFromPlayer and Coll_IsBlockedOnGrid0 are not declared here: their answers are read as whole
   ints. */

#endif
