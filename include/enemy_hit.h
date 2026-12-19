#ifndef ENEMY_HIT_H
#define ENEMY_HIT_H

#include "common.h"
#include "object.h"
#include "thing.h"

typedef struct Knock Knock;

extern void (*gHitEffects[])(Thing *t, u8 enemyType);
extern EnemySet gEnemySets[];

u16 Thing_GetPlayerAngleFromFacing(Thing *t, s8 p);
void *Enemy_FindAttacker(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);
void Net_ReportHit(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *args, Knock *ks);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();

#endif
