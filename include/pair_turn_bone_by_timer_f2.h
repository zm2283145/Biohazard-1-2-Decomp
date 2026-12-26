#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > pair_turn_bone_by_timer_f2.h */
#ifndef PAIR_TURN_BONE_BY_TIMER_F2_H
#define PAIR_TURN_BONE_BY_TIMER_F2_H

#include "common.h"
#include "object.h"
#include "options.h"
#include "actor_f2.h"

/* A character, as far as its size and what its hands do. */
typedef struct {
    u8 unk0[0xBB1];
    u8 bodyKind;        /* 0xBB1 */
    u8 unkBB2[0x16];
    u16 layerBusy;      /* 0xBC8 */
} PairView;



DrawObjFull *Char_GetLinked(DrawObjFull *o);
void Model_SetPartRotation(DrawObjFull *t, u8 arg, s16 *k);

void Pair_TurnBoneByTimer(DrawObjFull *o);

#endif
#endif
