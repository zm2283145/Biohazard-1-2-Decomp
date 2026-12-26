/* FILE 2 ONLY | include > enemy_type_41_take_hit_f2.h */
#ifndef ENEMY_TYPE_41_TAKE_HIT_F2_H
#define ENEMY_TYPE_41_TAKE_HIT_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

extern u8 gFrameStep;
extern u32 gEventFlags[];
extern void (*gHitEffects[])();
extern ActorF2 *D_0024B2E8;    /* who hit it last */
extern u32 gGlobalFlags[];
extern ActorF2 *D_0024B2C0;    /* who hit it last */
extern s16 D_0071A128[];    /* the motion that turns it */

s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
void EvFlag_PutAsOurs(s32 id, s32 on);
s32 Enemy_ApplyHitDamage();
void func_00346DE0();
s32 Enemy_SwitchTargetToAttacker();
void *Enemy_FindAttacker();
void clear_class_zero_actor_d2c_word_candidate();
s32 Player_OwnsActorRoom();
s32 func_00701F00();

s32 Enemy41_TakeHit(ActorF2 *o);
s32 Enemy41_TakeHitB(ActorF2 *o);

#endif
