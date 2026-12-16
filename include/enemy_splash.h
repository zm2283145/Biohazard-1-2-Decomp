#ifndef ENEMY_SPLASH_H
#define ENEMY_SPLASH_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"

void Actor_SpawnFloorSplashOnFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);

#ifdef VERSION_F1
extern void *D_0023AB68[];
extern void *D_0023AB6C[];
extern Vec4f *D_0023AB70[];
extern void (*D_006D6230[])(Thing *t);
extern KnockDef D_006D62D8[];
extern EnemySet D_0071A030[];

void decrement_actor_c2e_timer(Thing *t);
s32 func_0057D920(Thing *t);
void func_0057D780(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
void query_actor_ground_and_upper_surface_then_select_collision_profile_candidate(Thing *t);
void apply_actor_family_root_delta_through_state_specific_scale_and_rotation_candidate(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, KnockDef *defs, Knock *ks);
s32 is_session_submode_1_or_2(void);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void select_actor_resume_motion(DrawObjFull *o);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n);

void GammaHunter_Update(Thing *t);
void GammaHunter_Init(Thing *t);
#endif

#endif
