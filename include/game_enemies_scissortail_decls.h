/* BOTH GAMES | include > game_enemies_scissortail_decls.h */
#ifndef GAME_ENEMIES_SCISSORTAIL_DECLS_H
#define GAME_ENEMIES_SCISSORTAIL_DECLS_H

#include "common.h"
#include "object.h"
#include "thing.h"

void Scissortail_PlayMotionEvents(Thing *t, f32 speed);
void Scissortail_PickVariant(Thing *t);

extern u16 D_006E7810[];    /* per character: how far off its heading an enemy can be */
void Scissortail_MaybeHide(Thing *t);
extern Vec3 D_006DE7E0;
extern void (*D_006DE5E0[])(Thing *t);
extern f32 gEnemySpeedsColumn2[][3];
extern u8 D_0071A05A[];
extern void (*jtbl_006DE630[])(Thing *t);
extern void (*jtbl_006DE640[])(Thing *t);
extern void (*jtbl_006DE660[])(Thing *t);
extern void (*jtbl_006DE680[])(Thing *t);
void Scissortail_SetStepTimers(Thing *t);
extern void (*D_006DE5C0[])(Thing *t);  /* its actions */
extern s32 D_0038965C[];
extern Vec3 D_006DE7B0;
extern f32 D_006DE6C8[];
s32 Scissortail_TakeHit(Thing *t);
void Scissortail_StepOntoWall(Thing *t);
void Scissortail_FollowSurfaceEdge(Thing *t);
void Scissortail_KeepHidden(Thing *t);
f32 Enemy_MeasureTargetDistance();
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 n);
s32 Scissortail_ChooseActionFromResponse(Thing *t);
s32 Scissortail_StartProbeStep(Thing *t);

#endif
