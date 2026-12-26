/* FILE 2 ONLY | include > enemy_stretch_on_target_f2.h */
#ifndef ENEMY_STRETCH_ON_TARGET_F2_H
#define ENEMY_STRETCH_ON_TARGET_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "parts_model_f2.h"

/* A colour, as it is copied. */
typedef struct {
    f32 v[4];
} TintRow __attribute__((aligned(16)));

extern u8 gFrameStep;
extern f32 D_00249210;
extern TintRow D_00750330;

s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *, u8, f32, f32);
s8 Enemy_AdvanceTracksAndLoop(DrawObjFull *, f32);
void func_00709C60(Thing *, s32, f32);
void request_spatial_actor_sound_bank12();
void Effect_StartScaledAndTinted(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint);

void Enemy44_StepShrinkAndGrow(ActorF2 *o);

#endif
