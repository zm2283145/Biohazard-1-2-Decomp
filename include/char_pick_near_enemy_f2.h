/* FILE 2 ONLY | include > char_pick_near_enemy_f2.h */
#ifndef CHAR_PICK_NEAR_ENEMY_F2_H
#define CHAR_PICK_NEAR_ENEMY_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "relation.h"
#include "parts_model_f2.h"

/* A character, as far as the enemy it was told to go for. */
typedef struct {
    u8 unk0[0x1084];
    ActorF2 *lock;
} TargetLock;

extern u16 D_00728FA0[];
extern Thing gEnemyPool[];

s32 is_session_offline(void);
f32 flAbs(f32 x);

ActorF2 *Char_PickEnemyInReach(ActorF2 *o, f32 range);

#endif
