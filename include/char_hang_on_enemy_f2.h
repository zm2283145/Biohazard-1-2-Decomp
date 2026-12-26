/* FILE 2 ONLY | include > char_hang_on_enemy_f2.h */
#ifndef CHAR_HANG_ON_ENEMY_F2_H
#define CHAR_HANG_ON_ENEMY_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "clearbytes.h"
#include "parts_model_f2.h"

/* A byte of an enemy set's row. */
typedef struct {
    u8 v[0x60];
} EnemyRowHold;

/* A character, as far as what it hangs on. */
typedef struct {
    u8 unk0[0xB35];
    u8 to;
} HangingActor;

extern EnemyRowHold D_00760631[];
extern Thing gEnemyPool[];

void Char_PlaceOnHoldingEnemy(ActorF2 *o);

#endif
