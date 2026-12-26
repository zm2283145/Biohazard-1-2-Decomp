/* BOTH GAMES | include > func_005E30B0_f1_decls.h */
#ifndef FUNC_005E30B0_F1_DECLS_H
#define FUNC_005E30B0_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern void (*gHitEffects[])(Thing *, s32);

extern u8 D_0023AB40[8];
void *Enemy_FindAttacker(Thing *t);
void Knockback_StartRandomPair();

extern HunterWork *D_0023BEC0;

s16 func_00346C50(const f32 *from, const f32 *to);

void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);

s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);

void AlphaHunter_StartStrongHurt(Thing *t);

s32 AlphaHunter_StartHurt(Thing *t);

s32 AlphaHunter_IsInStrongHurt(Thing *t);

s32 AlphaHunter_IsDead(Thing *t);

void AlphaHunter_StartDown(Thing *t);

s32 AlphaHunter_IsGettingUpLate(Thing *t);

/* match: the original callers here pass the step as a byte; the definition takes an s32. */
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 step);

#endif
