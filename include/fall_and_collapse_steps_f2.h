/* FILE 2 ONLY | include > fall_and_collapse_steps_f2.h */
#ifndef FALL_AND_COLLAPSE_STEPS_F2_H
#define FALL_AND_COLLAPSE_STEPS_F2_H

#include "char_step_helpers_f2.h"
#include "row_views_f2.h"
#include "motion_ref.h"

extern MotRef D_0071DD48[];
extern MotRef D_0071DD50[];
extern MotRef D_00718FF0[];
extern Vec3 D_00719130;
extern u32 gVirusMax[];

f32 flAbs(f32);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Char_DropHeldItems();
void serialize_actor_state_message_candidate();
void Effect_RecordHeight();
void Char_KnockDownF2();
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate();
s16 func_00346C50();
void *Char_Get();
void request_random_actor_sound_variant();
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which);
void Actor_PlayKindSound();
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate();
void set_head_node_height_by_mode();
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate();
f32 Player_GetVirusPercent(void);
void Char_EnterDownOrDead();

void Actor_StepFall(DrawObjFull *o);
void Char_DieFromBlowAhead(DrawObjFull *o);
void Char_StepCollapse(DrawObjFull *o);

#endif
