/* BOTH GAMES | include > scissortail_update_f2_names.h */
#ifndef SCISSORTAIL_UPDATE_F2_NAMES_H
#define SCISSORTAIL_UPDATE_F2_NAMES_H

/* What File 2 has only in scissortail_update.c, or names differently there. */

#include "common.h"
#include "thing.h"

extern u8 D_249CD0[8];
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void *memset(void *p, s32 c, u32 n);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 step);

#endif
