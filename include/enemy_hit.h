#ifndef ENEMY_HIT_H
#define ENEMY_HIT_H

#include "common.h"
#include "object.h"
#include "thing.h"

typedef struct Knock Knock;

extern void (*gHitEffects[])(Thing *t, u8 enemyType);
extern EnemySet gEnemySets[];

void Enemy_ShowHitEffect(Thing *t, u8 enemyType);
void Enemy_NoHitEffect(Thing *t, u8 enemyType);
void dispatch_actor_contact_effect_type_to_bounded_emission_helpers_candidate(s32 a, Mat44 *m, f32 *pos, s32 b);

u16 Thing_GetPlayerAngleFromFacing(Thing *t, s8 p);
void *Enemy_FindAttacker(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);
void Net_ReportHit(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *args, Knock *ks);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();

#endif
