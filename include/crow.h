#ifndef CROW_H
#define CROW_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_knock.h"

typedef struct {
    u8 pad0[VER(3328, 3352)];
    f32 speedX;              /* 0xD00 / 0xD18 */
    f32 speedY;              /* 0xD04 / 0xD1C */
    f32 speedZ;              /* 0xD08 / 0xD20 */
    s16 glideYaw;            /* 0xD0C / 0xD24 */
    s16 padD0E;
    f32 groundY;             /* 0xD10 / 0xD28 */
} CrowWork;

extern f32 D_00239D4C;
extern f32 D_00239E48;
extern u8 D_0023A928[8];
extern void *D_0023AC68[];
extern void (*D_006F74F0[])(Thing *, s32);
extern u8 D_0023BF7C;
extern u32 D_0048AD90[];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_variant_e_state7_or_rotate_followup_candidate(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
s8 flGetHierarchySI(f32 *pos, s8 prev);
/* match: empty parameter list preserves C89 s16 sign-extension while agreeing with geom.c. */
f32 func_003400C0();
f32 func_00340100();
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_005B4600(Thing *t, s32 motion, f32 start);
void Nav_GetNodePos(f32 *out, s32 node);
u16 random_number(s32 n);
void rotate_variant_e_followup_state_using_category_cycle_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void set_variant_e_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step);
void SetVector(Vec3 *v, f32 x, f32 y, f32 z);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

#ifdef VERSION_F1
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *src, s16 cap);
#endif
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s32 flip_cached_target_bearing_half_turn_and_return_signed16_candidate(Thing *t, Thing *target);
void func_005B4530(Thing *t, u8 k);
void func_005B45C0(Thing *t);
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 keep);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void spawn_actor_effect_c6_with_random_mode_count_candidate(Thing *t, s32 mode);
void *Thing_GetHeldObject(Thing *t);

void Crow_IdlePeckOrLook(Thing *t);
void Crow_DiveAndLand(Thing *t);
s32 Crow_TakeHit(Thing *t);
void Crow_DescendAndLand(Thing *t);
void Crow_DropAndTakeOff(Thing *t);
void Crow_RecoilAndFlyOff(Thing *t);
void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out);
void func_00340560(f32 *out, const f32 *a, const f32 *b);

void Crow_WaitReleaseTakeOff(Thing *t);
void Crow_PeckGrabbedPlayer(Thing *t);

#endif
