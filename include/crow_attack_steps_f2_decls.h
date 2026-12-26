/* BOTH GAMES | include > crow_attack_steps_f2_decls.h */
#ifndef CROW_ATTACK_STEPS_F2_DECLS_H
#define CROW_ATTACK_STEPS_F2_DECLS_H

#include "common.h"
void Crow_AttackSetUp(Thing *t);
void activate_actor_animation_track_banks(DrawObjFull *o);
void Crow_ChooseNextMoveStep(Thing *t);
void Vec3_Scale(f32 *out, const f32 *v, f32 scale);

extern void (*D_0071A2C0[])(Thing *t);  /* File 2's */
void TentacleTip_MoveByRoot();

extern void *D_0023ABF8[];

extern void *D_0023ABFC[];

extern Vec4f *D_0023AC00[];

#define TIP_GONE VER(8, 0)   /* the substate of action 5 for a tip already cut off */

f32 read_category_resource_float_at_bba_index(Thing *t);

void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t);

#define CROW_PECK_DONE(t) ((t)->enemyFlags &= ~0x2000)

void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out);

f32 func_003400C0();

f32 func_00340100();

void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

void Crow_SpawnFeatherBurst();

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

f32 Enemy_MeasureTargetDistance();

s16 Thing_GetTargetAngle();

s32 TentacleTip_HandleHit(Thing *t);

void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

void Crow_StartActionF2(Thing *t, s32 act, s32 step);



#endif
