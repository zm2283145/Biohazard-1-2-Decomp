/* FILE 2 ONLY | include > char_action_steps_f2.h */
#ifndef CHAR_ACTION_STEPS_F2_H
#define CHAR_ACTION_STEPS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "actor_f2.h"
#include "motion_ref.h"
#include "effect.h"

/* A motion and another one. */
typedef struct {
    MotRef m[2];
} MotionPair;

extern u8 gOptionsHalfRate[];
extern MotionPair D_00718F70[];    /* by motion group */
extern MotRef D_006DC220[];    /* by door action */
extern MotRef D_00719060[];    /* by motion group and character */
extern MotRef D_0071DD10[];

s16 func_00346C50(const f32 *a, const f32 *b);
s32 Char_TakeMotionChange();
void Char_SaveStart();
void or_primary_animation_track_flags_82();
void Char_StartMotion(DrawObjFull *o, s16 motion, f32 start, f32 blend);
void *Char_Get();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
void request_random_actor_sound_variant();
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate();
void Char_KnockDownF2();
void Door_EndInteractionAdapter();
void ItemSlot_PutAway();
void func_0060F7C0();
s32 Char_StepToDoorSpot();

void Char_StepHitTurned(DrawObjFull *o);
void align_then_play_descriptor399(DrawObjFull *c);
void finish_interaction_then_loop_ab9_pair(DrawObjFull *o);
void Char_StepStunned(DrawObjFull *c);
void Char_StepScriptedStand(DrawObjFull *o);

#endif
