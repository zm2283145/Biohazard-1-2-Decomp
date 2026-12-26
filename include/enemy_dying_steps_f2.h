/* FILE 2 ONLY | include > enemy_dying_steps_f2.h */
#ifndef ENEMY_DYING_STEPS_F2_H
#define ENEMY_DYING_STEPS_F2_H

#include "common.h"
#include "game.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"

extern u8 gFrameStep;
extern EnemyRowByte D_0071A074[];
extern EnemyRowByte D_0071A05A[];

void spawn_linked_effects_72_73_74();
void request_spatial_actor_sound_bank12();
void set_variant_f_action_state_and_initialize_counters_candidate();
void AlphaHunter_ChangeMotionF2();
void AlphaHunter_ChangeAction();
void AlphaHunter_LeanWithFloor();
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, u8 act, u8 step);
void Enemy_ForgetTargets();
s32 get_first_room_owner();
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
void GammaHunter_StartAction();
void GammaHunter_AlignToFloor();

void GammaHunter_StepFallAndLie(ActorF2 *o);
void Licker_StepFallAndLie(ActorF2 *o);
void Licker_StepFallAndLieOtherSide(ActorF2 *o);
void AlphaHunter_StepFallAndLie(ActorF2 *o);
void TentacleTip_StepShrinkAway(ActorF2 *o);

#endif
