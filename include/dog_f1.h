#ifndef DOG_F1_H
#define DOG_F1_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_knock.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x828];
    Mat44 *jointMtx;
} DogModelBones;

typedef struct {
    u8 pad0[0xBA0];
    u32 targetFlags;
} DogTargetFlags;

typedef struct {
    u8 pad0[0xCD8];
    u8 knockBuf[0x34];
    f32 recoilVel[3];   /* 0xD0C */
} DogRecoilView;

extern f32 D_00239E14;
extern f32 D_00239E18;
extern u8 D_0023AB10[8];
extern u8 D_0023BF7C;
extern u8 D_00386310[];
extern Vec3 D_006DA988;
extern void (*D_006F74F0[])(Thing *, s32);
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(DrawObjFull *o);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *src, s16 cap);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void func_00340410(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 *out, const f32 *v, f32 s);
void func_006050D0(Thing *t);
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
u16 random_number(s32 n);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);
void set_ballistic_timer_scaled(Thing *t, f32 height, f32 speed);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 blend);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 test_and_apply_related_actor_interaction_admission_candidate(
    Thing *t, DrawObjFull *target, u32 cone, s32 mode, f32 dist);
void *Thing_GetHeldObject(Thing *t);
u16 Thing_GetPlayerBackAngle(Thing *t, s8 player);
u16 Thing_GetPlayerDirection(Thing *t, s8 player);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void Dog_BiteHeldTarget(Thing *t);
void Dog_StepBallisticRecoil(Thing *t);
void Dog_LieDownAndTwitch(Thing *t);
void Dog_ChooseTargetAction(Thing *t);
s32 Dog_TakeHit(Thing *t);

#endif
