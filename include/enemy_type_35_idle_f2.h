/* FILE 2 ONLY | include > enemy_type_35_idle_f2.h */
#ifndef ENEMY_TYPE_35_IDLE_F2_H
#define ENEMY_TYPE_35_IDLE_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"

/* Eight motions. */
typedef struct {
    s32 v[8];
} EightMotions;

/* Five frames. */
typedef struct {
    f32 v[5];
} FiveFrames;

/* Four motions, as bytes; copied a word at a time. */
typedef union {
    u8 v[4];
    s32 word;
} FourMotions;

extern u8 gFrameStep;
extern EightMotions D_00717F00;
extern FiveFrames D_00717EE0;
extern FourMotions D_00249768;
extern f32 D_002492DC, D_00249294;

void activate_actor_animation_track_banks();
void request_spatial_actor_sound_bank12();
void initialize_animation_channel(DrawObjFull *o, s32 motion, s32 layer, s32 d, f32 start);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *, u16, f32, f32);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *, u16, f32, s32);
void f2_func_0057A480();
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *, DrawObjFull *, u32, s32, f32);
s32 Thing_PickTarget();
u16 random_number(s32 n);

void Enemy35_StepIdle(ActorF2 *o);

#endif
