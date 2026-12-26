#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > g_mutant.h */
#ifndef G_MUTANT_H
#define G_MUTANT_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The G-Mutant's steps that other files of the G-Mutant call. */

/* from g_mutant.c */
s32 GMutant_IdleIfNotRoomOwner(Thing *t);
s32 GMutant_GetStaggerBlendFrames(Thing *t);
s32 GMutant_IsInStaggerMotion(Thing *t);
u8 GMutant_GetKeepChanceFromHealth(Thing *t);
void GMutant_StepPatternCursor(Thing *t);

/* from g_mutant_choose_next.c */
void GMutant_ChooseNext(Thing *t);

/* from g_mutant_f1.c */
s32 GMutant_GlideTestReturnsZero(void);

/* from g_mutant_hit_effect_f2.c */
void GMutant_RunHitEffect(Thing *t);

/* from g_mutant_hurt_and_glide_f1.c */
void GMutant_StartFollowPattern(Thing *t);

/* from g_mutant_pattern_choice.c */
void GMutant_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void GMutant_StartNextPatternStep(Thing *t);

#endif

#else
#ifndef G_MUTANT_H
#define G_MUTANT_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The G-Mutant's steps that other files of the G-Mutant call. */

/* from g_mutant.c */
s32 GMutant_IdleIfNotRoomOwner(Thing *t);
s32 GMutant_GetStaggerBlendFrames(Thing *t);
s32 GMutant_IsInStaggerMotion(Thing *t);
u8 GMutant_GetKeepChanceFromHealth(Thing *t);
void GMutant_StepPatternCursor(Thing *t);

/* from g_mutant_choose_next.c */
void GMutant_ChooseNext(Thing *t);

/* from g_mutant_f1.c */
s32 GMutant_GlideTestReturnsZero(void);

/* from g_mutant_hit_effect_f2.c */
void GMutant_RunHitEffect(Thing *t);

/* from g_mutant_hurt_and_glide_f1.c */
void GMutant_StartFollowPattern(Thing *t);

/* from g_mutant_pattern_choice.c */
void GMutant_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void GMutant_StartNextPatternStep(Thing *t);

#endif

#endif
