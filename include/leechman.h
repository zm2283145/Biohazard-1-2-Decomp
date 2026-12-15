#ifndef LEECHMAN_H
#define LEECHMAN_H

#include "common.h"
#include "item.h"
#include "object.h"
#include "thing.h"

typedef struct SndOwner SndOwner;
typedef struct Knock Knock;

typedef struct {
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad0[0xB36];
#else
    u8 pad0[0xB1E];
#endif
    u8 grabAnswer;      /* 0xB1E / PAL 0xB36: the two actors pass the grab state here */
    u8 hitWhere;        /* 0xB1F / PAL 0xB37: hit half or quadrant from the attacker's angle */
    u8 padB20[0xCD8 - 0xB20];
    u8 hitSlots[0x28];  /* 0xCD8 / 0xCF0: two 20-byte knockback slots */
    Vec3 itemPos;       /* 0xD00 / 0xD18: position of the floor item it goes for */
    Vec3 pointPos;      /* 0xD0C / 0xD24: room point it walks to */
    Vec3 delta;         /* 0xD18 / PAL 0xD30: how far it moves per frame to reach the target */
    f32 phaseA;         /* 0xD24 / 0xD3C */
    f32 phaseB;         /* 0xD28 / 0xD40 */
    s16 wait;           /* 0xD2C / 0xD44: frames before it leaves its room */
    s16 chaseTime;      /* 0xD2E / 0xD46: frames spent waiting or chasing in this room */
    u8 timedItem;       /* 0xD30 / 0xD48: floor item slot whose minute timer is running */
    u8 status2Mask;     /* 0xD31 / 0xD49: bit mask of active players with status 2 */
    s8 rememberedSlot;  /* 0xD32 / 0xD4A: last player to get status 2 (-1: none) */
    u8 unkD33;          /* 0xD33 / 0xD4B */
} LeechmanGrab;

typedef struct {
    f32 speed;
    u8 pad4[8];
} LeechmanSpeed;

typedef struct {
    s16 frames[3];
} ReenterDelays;

extern u8 D_0023A898[8];
extern ReenterDelays D_0023A8A0;
extern ReenterDelays D_0023A8A8;
extern void (*D_006D6F40[])(Thing *t);
extern Vec3 D_006D6FD8;
extern Vec3 D_006D6FE8;
extern Vec3 D_006D6FF8;
extern LeechmanSpeed D_006F4DC0[];
extern void (*D_006F74F0[])(Thing *t, u8 enemyType);
extern EnemySet D_0071A030[];

s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void activate_actor_animation_track_banks(DrawObjFull *o);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(Thing *t, s32 motion, f32 start);
void save_actor_primary_state_replace_it_and_initialize_new_state_timer(Thing *t, s32 act, s32 step);
void choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(Thing *t);
void choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
s32 probe_forward_interaction_for_numeric_scenario_28_room_32_and_resource_one(DrawObjFull *o);
s16 func_00346C50(const f32 *a, const f32 *b);
s16 S16_ClampAbs(s16 v, s16 lim);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
s8 find_nearest_room_point(DrawObjFull *o, f32 *out);
s32 test_entity_reference_descriptor_resolves_to_object_candidate(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
s8 admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate(s8 room, s8 other);
void func_00542390(Thing *t);
s32 copy_room_position_candidate_when_signed_index_in_range_candidate(f32 *out, u8 room, s8 index);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(void *o, u8 model);
u16 Thing_GetPlayerBackAngle(Thing *t, s8 p);
u16 Thing_GetPlayerAngle(Thing *t, s8 p);
void *Thing_GetHeldObject(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s32 apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(Thing *t, void *p, s16 lim);
u8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(DrawObjFull *obj);
void Net_ReportHit(DrawObjFull *o);
void initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(u8 *args, Knock *ks);

void Leechman_RunAction1(Thing *t);
void Leechman_ChaseTarget(Thing *t);
void Leechman_ChaseItem(Thing *t);
void Leechman_ReachItem(Thing *t);
void Leechman_WalkToPoint(Thing *t);
void Leechman_UseDoorAction29(DrawObjFull *o);
void Leechman_StrikeDoor(DrawObjFull *o);
void Leechman_SwipeTarget(Thing *t);
void Leechman_EnterAtPlace(Thing *t);
s32 Leechman_TakeHit(Thing *t);

#endif
