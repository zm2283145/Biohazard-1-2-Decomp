/* FILE 2 ONLY | include > enemy_type_updates_f2.h */
#ifndef ENEMY_TYPE_UPDATES_F2_H
#define ENEMY_TYPE_UPDATES_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "vu0.h"
#include "thing.h"
#include "actor_f2.h"
#include "player_head_look_f2.h"

/* A byte of an enemy set's row (0x60 bytes). */
typedef struct {
    u8 v;
    u8 unk1[0x5F];
} EnemySetByte;

typedef struct {
    s16 v[4];
} TurnF2;

/* The health kept for an enemy set. */
typedef struct {
    s16 v;
    u8 unk1[0x5E];
} EnemySetHp;

typedef struct {
    s8 v[3][4];
} Seats;

extern u8 gFrameStep;
extern EnemySetByte gEnemySetsDead[];
extern void (*D_00717D40[])(ActorF2 *);    /* type 12: by action */
extern u8 D_00717D58[];    /* type 12: its pushes */
extern void (*D_00717E50[])(ActorF2 *);    /* type 35: by action */
extern u8 D_00717E78[];    /* type 35: its pushes */
extern BodySphere *D_24A608[];    /* its body sphere */
extern void (*D_007507F0[])(ActorF2 *);
extern s32 D_00750390[];
extern ActorF2 *gEnemyList;
extern f32 D_00726D10[];
extern void (*D_0074E920[])(ActorF2 *);    /* type 48: by action */
extern EnemySetHp D_0071A04C[];    /* the health kept for the set */
extern DrawObjFull *D_0023BFF0;    /* the player who hit it */
extern SpeedRow gEnemySpeedsColumn1[];
extern const Seats D_007200F0;
extern const Seats D_00720100;
extern EnemySetByte D_0071A074[];
extern EnemySetByte D_0071A05A[];

f32 Enemy_MeasureTargetDistance();
s16 Thing_GetTargetAngle();
s32 Enemy_ReactToHitAndRelease();
void func_0056A380();
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void Enemy_RunKnockbacks();
s32 Enemy35_TakeHit();
void Enemy_DecayKnockDown();
void Enemy_InitDifficultyTimer();
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget();
s32 get_first_room_owner(s32 room);
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Enemy_EnterState();
void Thing_UpdateTargetRelation();
s32 Enemy48_TakeHit();
void Enemy_ResetTimersForAction();
void Char_RotatedDisplacement();
void enqueue_work_pointer_with_tags2_7();
void Enemy44_PickMotion();
s32 Enemy44_HurtSecondPart();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void func_0070DE40();
void Enemy_ForgetTargets();
s32 Enemy_CheckDeathOrHit();
void Zombie_TurnHeadBy();
void Enemy_RunHitReaction();
void Player_CountHit();
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void clear_active_byte_zero_for_both_actor_animation_track_banks();
void func_0057A6E0();
void request_spatial_actor_sound_bank12();
void f2_func_0057A480();
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionIfNew(DrawObjFull *o, s32 id, f32 start);
void activate_actor_animation_track_banks();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
void func_0058DBF0();
void func_0058D5F0();
s32 Enemy_TakeCachedTarget();
void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Enemy_FallAndLand();
void hand_actor_over_to_target();
void func_005B8020();
void func_005B7DE0();
s32 Enemy_HasTouchedCharacter();
void Crow_StartActionF2();
s32 Crow_ProbeForward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length);
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Actor_CheckSpecialFloor();
void Actor_BeginSlide();
s32 Actor_ProbeForward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Enemy_EnterActionStep();
f32 read_category_resource_float_at_bba_index();
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void set_variant_f_action_state_and_initialize_counters_candidate();

void Enemy12_Update(ActorF2 *o);
void Enemy35_Update(ActorF2 *o);
void Enemy48_Update(ActorF2 *o);
void Enemy35_StepLieDown(ActorF2 *o);
void Enemy16_StepWaitForGrab(ActorF2 *o);
void Enemy16_StayAtWaterSurface(ActorF2 *o);
void Enemy_PlaceFourOfKind63(ActorF2 *o);
void Enemy_LinkToKind44(ActorF2 *o);
void Enemy_RunStepAndCountDown(ActorF2 *o);
void Enemy_StepGetUpAgain(ActorF2 *o);
void Thanatos_StepDie(ActorF2 *o);
void Enemy_StepDropToFloor(ActorF2 *o);
void Crow_CheckDiveEnd(ActorF2 *o);
void Enemy_CheckDiveEnd(ActorF2 *o);
void TentacleTip_Respawn();
void TentacleTip_MoveByRoot(ActorF2 *o);
void Zombie_StepLunge(ActorF2 *o);
void Zombie_PickHeadTurn(ActorF2 *o, s32 track);

#endif
