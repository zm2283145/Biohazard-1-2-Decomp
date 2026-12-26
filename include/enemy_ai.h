#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > enemy_ai.h */
#ifndef ENEMY_AI_H
#define ENEMY_AI_H

/* What the enemies' actions call, declared once: the steps every enemy shares (changing its action, its motion, its
   route), the checks on its target and the vector helpers they use. Include this instead of declaring them in a .c
   file. The data tables the actions read are in gamedecl.h. */

#include "common.h"
#include "crowd_place.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "capcom/objhead.h"
#include "reloc_record.h"
#include "bee_tail.h"

/* The giant spider's own state past what Enemy names, from 0xD00 (File 2: 0xD18): the surface it clings to, as the
   bee's, then the heights it may climb between. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    Vec3 refVec;            /* 0xD00: the normal of the surface it clings to */
    Vec3 contact;           /* 0xD0C: where it touches that surface */
    f32 alignQuat[4];       /* 0xD18: its alignment to the surface */
    f32 upperHeight;        /* 0xD28: the highest point it may go to (the ceiling) */
    f32 lowerHeight;        /* 0xD2C: the lowest point it may go to (the floor) */
    s16 savedMotion;        /* 0xD30: the motion to restore after turning onto a surface */
} SpiderTail;

/* The queen leech's own state past what Enemy names, from 0xCD8 (File 2: 0xCF0): the height of the floor under it, the
   sound it is about to make, and the timers its steps keep. */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    f32 floorHeight;        /* 0xCD8 */
    u8 padCDC[0xCE8 - 0xCDC];
    s32 soundId;            /* 0xCE8: the sound to play when soundTimer runs out */
    s16 soundTimer;         /* 0xCEC */
    s16 step0Timer;         /* 0xCEE: frames until its step 0 may start again */
    s16 step2Timer;         /* 0xCF0: frames until its step 2 may start again */
    u8 effectCount;         /* 0xCF2: which of its spit effects comes next */
    s8 step3Phase;          /* 0xCF3 */
    u8 response;            /* 0xCF4: how it answers the hit it has taken */
    u8 randomAttack;        /* 0xCF5: 1 while an attack picked at random (QueenLeech_PickRandomAction) is under way */
} LeechTail;

/* The queen leech (type 0x13) */
extern DrawObjFull *gQueenLeechAttacker;     /* the player that hit the enemy being updated */
extern DrawObjFull *gQueenLeechTarget;     /* its target */
extern DrawObjFull *gQueenLeech;     /* the enemy being updated */
extern u8 gQueenLeechRandom;
extern s16 gQueenLeechLoop;              /* a loop counter shared by many functions */
extern void *D_0023AFF8[];          /* the shadow definitions */
extern void *D_0023B000[];          /* the hit shapes */
extern void *D_24A000[];             /* the same, in File 2 */
extern Vec4f **D_006F4CCC[];
extern void (*D_006FB870[])(Thing *t);
extern u8 D_006FB900[][8];
extern u8 D_0023AFD8[];
extern u8 D_0023AFE0[8];
extern f32 kPointEight;              /* 0.8 in both games */
extern DrawObjFull gPlayers[];    /* the players */
extern void (*gHitEffects[])(Thing *, u8);
typedef struct {
    s16 x, z;
} EffectOffset;
extern EffectOffset D_006FB8E0[];   /* where the death effects go, around the enemy */
typedef struct {
    s16 hp;
    u8 pad2[0x60 - 2];
} SetHealth;
extern SetHealth D_0071A04C[];      /* per enemy set: its health, kept for the room */
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused);
void set_push_wall(s8 kind, DrawObjFull **actor);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void QueenLeech_InitJointSwings(Enemy *t);
void Actor_StartFollowEffect(Thing *t, s8 n);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void Enemy_MoveByMotion(Thing *t);
void Model_SetBoneAngles(Actor *o, u8 node, s16 *ang);
void QueenLeech_SendActionOnline(Thing *t);
void QueenLeech_StepJointSwing(Enemy *t, u8 index);
void Enemy_RunHitReaction(Thing *t, s32 kind);
void Hive_SetRoomFlag(s32 kind, s32 flag);
void clear_push_wall(s8 kind);
void Effect_SpawnSurfaceEffectOnFloor(f32 *pos, f32 *scale, s32 kind);
s32 Enemy_TickEverySecond(Thing *t);
f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
s32 Char2_IsInMotion41(DrawObjFull *o);
s32 Char_ClassifyByteBCD(DrawObjFull *o);
void *Enemy_FindAttacker(Thing *t);
void Player_CountHit(DrawObjFull *o);
void Player_ClearFrameCounterD2C(DrawObjFull *o);
void QueenLeech_ShrugOffHitInPoses(Thing *t);
s32 QueenLeech_FindPlayerWithin(Thing *t, f32 limit);
void QueenLeech_ChooseStep(Thing *t);
s32 QueenLeech_AnswerHit(Thing *t);
s32 QueenLeech_TryAttack(Thing *t);
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 variant);
void Actor_SetTrackRestartMarks(DrawObjFull *o);

/* The four directions the bee looks along for a wall (gGiantBeeWallProbes). */
typedef struct {
    Vec3 offsets[4];
} WallProbes;

/* Data */
extern u8 gFrameStep;               /* frames per game frame (1, or 2 at 30 fps) */
extern f32 gEnemySpeeds[][3];         /* per speed row (Enemy.speedRow): its three speeds */
extern EnemySet gEnemySets[];       /* the scenario's enemy sets */
extern s32 D_0048FE74[];            /* (File 2) scene flags */
extern f32 kAlmostOne;
extern f32 D_00239E14;
extern f32 D_00239E58;
extern f32 D_00239D7C;
extern Vec3 D_006FD178;
extern f32 D_00239E60;
extern f32 D_00239E64;
extern f32 D_2492C0;                /* 0.1: File 2's own address of the gamedecl.h one */
extern WallProbes gGiantBeeWallProbes;
extern f32 D_00239CCC;
extern f32 D_00239E78;

/* Changing action */
void Enemy_EnterAction(Thing *t, s32 act,
                                                                                                  s32 step);

void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);

/* Step tables of actions (File 2's addresses) */
extern void (*jtbl_00726C20[])(Thing *t);
extern void (*jtbl_00726C40[])(Thing *t);

f32 Enemy_GetScale(Thing *t);

void Zombie_ShowBiteEffect(Thing *t);

/* The licker's choices: Licker_PickResponseAction says which kind of action fits (-1: none), and
   Licker_SetStepTimers sets the timers a step starts with. */
s32 Licker_PickResponseAction(Thing *t);
void Licker_SetStepTimers(Thing *t);

s32 Zombie_HasFinishedActionFourMotion(Thing *t);


/* What the room's enemy sets trigger */
extern u32 gEventFlags[];            /* the event flags */
extern u8 gRoomVariant[];             /* per room: the variant */
extern u16 gOptionsRoom[];            /* the room we are in */
extern u8 gEnemySetTimer[];             /* per enemy set: a timer (0xFF: off) */
extern Vec3 D_006E5680;
extern f32 gPushLimitShare;
extern f32 D_00239E74;

/* Four motion numbers: those an enemy picks from when it walks to a route point. */
typedef struct {
    u8 id[4];
} RouteMotions;
extern RouteMotions D_0023AE18;
extern void (*gSeveredArmsActions[])(Thing *t);    /* the severed arms' actions */

void EvFlag_PutAsOurs(s32 id, s32 on);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Nav_GetNodePos(f32 *out, s32 node);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);
void Char_StartDoorOrPose(u8 mode, s32 id, DrawObjFull *actor);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
void Enemy_ClearAndSendEvent(Thing *t, s32 flag);
void Enemy_SaveOldActionAndEnd(Thing *t);
u8 *Epp_LookUpRespawnPoint(u16 room, u16 variant, u16 slot);
#ifdef VERSION_F2
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
#endif

/* What every enemy does each frame */
void Enemy_UpdateTargetRelation(Thing *t, ActorHead *target);
void Enemy_DecayKnockDown(Thing *t);
void Enemy_AddToHittableList(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 code);
void Char_RotatedDisplacement(DrawObjFull *o);
s32 SeveredArms_TakeHit(Thing *t, s32 a);

/* The giant bee (type 0x6C) */
s16 GiantBee_GetYawToPoint(Thing *t, f32 *target);
void GiantBee_StartAction(Thing *t, s32 act, s32 step);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantBee_CommitMovement(Thing *t);
void GiantBee_ChooseAttack(Thing *t);
void GiantBee_TurnBy(Thing *t, s16 a);
void GiantBee_Bob(Thing *t, s8 mode, s8 idx);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normal, Vec3 *point,
                                                                               s16 pitch, f32 length);
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
void Quat_FromDirections(f32 *a, f32 *b, f32 *q);
s32 GiantBee_FindWall(Actor *t, f32 *normal, f32 *point);
s32 Enemy_ChooseAnswerToTarget(Thing *t, s32 range, s32 a, f32 far);
void GiantBee_SetStepTimers(Thing *t);
void GiantBee_ChooseIdle(Thing *t);
void GiantBee_PlayMotionNoBlend(Thing *t, s32 motion, f32 start);
s32 Enemy_PickTarget(Thing *t, s32 range);
s16 S16_ClampAbs(s16 v, s16 limit);

/* The giant spider (type 0x6D) */
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
void GiantSpider_PlayWalkOrStandMotion(Thing *t, s8 mode);
void GiantSpider_SnapToWall(Thing *t);
void GiantSpider_StartRandomIdle(Thing *t);
void GiantSpider_ChooseAction(Thing *t);
void GiantSpider_SetStepTimers(Thing *t);
void GiantSpider_SetFallTimer(Thing *t, f32 height, f32 speed);
s16 GiantSpider_GetYawToPoint(Thing *t, f32 *target);
void GiantSpider_ApplyMovement(Thing *t);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Enemy_ForgetTargets(Thing *t);

/* Vectors */
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

/* The target */
s8 Enemy_Notices(Thing *t, void *p, s32 range, s32 mode, f32 distance);
s8 Enemy_BothOnUnmarkedFloor(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > enemy_ai.h */
#ifndef ENEMY_AI_H
#define ENEMY_AI_H

/* What the enemies' actions call, declared once: the steps every enemy shares (changing its action, its motion, its
   route), the checks on its target and the vector helpers they use. Include this instead of declaring them in a .c
   file. The data tables the actions read are in gamedecl.h. */

#include "common.h"
#include "crowd_place.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "capcom/objhead.h"
#include "reloc_record.h"
#include "bee_tail.h"

/* The giant spider's own state past what Enemy names, from 0xD00 (File 2: 0xD18): the surface it clings to, as the
   bee's, then the heights it may climb between. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    Vec3 refVec;            /* 0xD00: the normal of the surface it clings to */
    Vec3 contact;           /* 0xD0C: where it touches that surface */
    f32 alignQuat[4];       /* 0xD18: its alignment to the surface */
    f32 upperHeight;        /* 0xD28: the highest point it may go to (the ceiling) */
    f32 lowerHeight;        /* 0xD2C: the lowest point it may go to (the floor) */
    s16 savedMotion;        /* 0xD30: the motion to restore after turning onto a surface */
} SpiderTail;

/* The queen leech's own state past what Enemy names, from 0xCD8 (File 2: 0xCF0): the height of the floor under it, the
   sound it is about to make, and the timers its steps keep. */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    f32 floorHeight;        /* 0xCD8 */
    u8 padCDC[0xCE8 - 0xCDC];
    s32 soundId;            /* 0xCE8: the sound to play when soundTimer runs out */
    s16 soundTimer;         /* 0xCEC */
    s16 step0Timer;         /* 0xCEE: frames until its step 0 may start again */
    s16 step2Timer;         /* 0xCF0: frames until its step 2 may start again */
    u8 effectCount;         /* 0xCF2: which of its spit effects comes next */
    s8 step3Phase;          /* 0xCF3 */
    u8 response;            /* 0xCF4: how it answers the hit it has taken */
    u8 randomAttack;        /* 0xCF5: 1 while an attack picked at random (QueenLeech_PickRandomAction) is under way */
} LeechTail;

/* The queen leech (type 0x13) */
extern DrawObjFull *D_0023BF88;     /* the player that hit the enemy being updated */
extern DrawObjFull *D_0023BF8C;     /* its target */
extern DrawObjFull *D_0023BF98;     /* the enemy being updated */
extern u8 D_0023BF90;
extern s16 D_0023BF94;              /* a loop counter shared by many functions */
extern void *D_0023AFF8[];          /* the shadow definitions */
extern void *D_0023B000[];          /* the hit shapes */
extern void *D_0023B000[];             /* the same, in File 2 */
extern Vec4f **D_006F4CCC[];
extern void (*D_006FB870[])(Thing *t);
extern u8 D_006FB900[][8];
extern u8 D_0023AFD8[];
extern u8 D_0023AFE0[8];
extern f32 D_00239D4C;              /* 0.8 in both games */
extern DrawObjFull gPlayers[];    /* the players */
extern void (*gHitEffects[])(Thing *, u8);
typedef struct {
    s16 x, z;
} EffectOffset;
extern EffectOffset D_006FB8E0[];   /* where the death effects go, around the enemy */
typedef struct {
    s16 hp;
    u8 pad2[0x60 - 2];
} SetHealth;
extern SetHealth D_0071A04C[];      /* per enemy set: its health, kept for the room */
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused);
void set_push_wall(s8 kind, DrawObjFull **actor);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void QueenLeech_InitTailSwing(Enemy *t);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void GMutant_MoveByMotionStep(Thing *t);
void apply_three_signed_angles_to_selected_model_node_matrix40(Actor *o, u8 node, s16 *ang);
void QueenLeech_SendActionOnline(Thing *t);
void QueenLeech_StepJointSwing(Enemy *t, u8 index);
void Enemy_RunHitReaction(Thing *t, s32 kind);
void Hive_SetRoomFlag(s32 kind, s32 flag);
void clear_push_wall(s8 kind);
void Effect_SpawnSurfaceEffectOnFloor(f32 *pos, f32 *scale, s32 kind);
s32 Enemy_TickEverySecond(Thing *t);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
s32 classify_substate_eighty_bcd_modes_into_one_two_three_candidate(DrawObjFull *o);
void *Enemy_FindAttacker(Thing *t);
void Player_CountHit(DrawObjFull *o);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void QueenLeech_ClearHitKind(Thing *t);
s32 QueenLeech_FindPlayerWithin(Thing *t, f32 limit);
void QueenLeech_ChooseStep(Thing *t);
s32 QueenLeech_AnswerHit(Thing *t);
s32 QueenLeech_TryAttack(Thing *t);
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 variant);
void activate_actor_animation_track_banks(DrawObjFull *o);

/* The four directions the bee looks along for a wall (D_006FC250). */
typedef struct {
    Vec3 offsets[4];
} WallProbes;

/* Data */
extern u8 gFrameStep;               /* frames per game frame (1, or 2 at 30 fps) */
extern f32 gEnemySpeeds[][3];         /* per speed row (Enemy.speedRow): its three speeds */
extern EnemySet gEnemySets[];       /* the scenario's enemy sets */
extern s32 D_0048FE74[];            /* (File 2) scene flags */
extern f32 D_00239E30;
extern f32 D_00239E14;
extern f32 D_00239E58;
extern f32 D_00239D7C;
extern Vec3 D_006FD178;
extern f32 D_00239E60;
extern f32 D_00239E64;
extern f32 D_2492C0;                /* 0.1: File 2's own address of the gamedecl.h one */
extern WallProbes D_006FC250;
extern f32 D_00239CCC;
extern f32 D_00239E78;

/* Changing action */
void Enemy_EnterState(Thing *t, s32 act,
                                                                                                  s32 step);

void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);

/* Step tables of actions (File 2's addresses) */
extern void (*jtbl_00726C20[])(Thing *t);
extern void (*jtbl_00726C40[])(Thing *t);

f32 read_category_resource_float_at_bba_index(Thing *t);

void Zombie_ShowBiteEffect(Thing *t);

/* The licker's choices: Licker_PickResponseAction says which kind of action fits (-1: none), and
   Licker_SetStepTimers sets the timers a step starts with. */
s32 Licker_PickResponseAction(Thing *t);
void Licker_SetStepTimers(Thing *t);

s32 Zombie_HasFinishedActionFourMotion(Thing *t);


/* What the room's enemy sets trigger */
extern u32 gEventFlags[];            /* the event flags */
extern u8 gRoomVariant[];             /* per room: the variant */
extern u16 gOptionsRoom[];            /* the room we are in */
extern u8 gEnemySetTimer[];             /* per enemy set: a timer (0xFF: off) */
extern Vec3 D_006E5680;
extern f32 D_00239E70;
extern f32 D_00239E74;

/* Four motion numbers: those an enemy picks from when it walks to a route point. */
typedef struct {
    u8 id[4];
} RouteMotions;
extern RouteMotions D_0023AE18;
extern void (*D_006FFED0[])(Thing *t);    /* the severed arms' actions */

void EvFlag_PutAsOurs(s32 id, s32 on);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Nav_GetNodePos(f32 *out, s32 node);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, DrawObjFull *actor);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
void Enemy_ClearAndSendEvent(Thing *t, s32 flag);
void Enemy_SaveStateAndEndAction(Thing *t);
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, u16 slot);
#ifdef VERSION_F2
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
#endif

/* What every enemy does each frame */
void Thing_UpdateTargetRelation(Thing *t, ActorHead *target);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 code);
void Char_RotatedDisplacement(DrawObjFull *o);
s32 SeveredArms_TakeHit(Thing *t, s32 a);

/* The giant bee (type 0x6C) */
s16 GiantBee_GetYawToPoint(Thing *t, f32 *target);
void GiantBee_StartAction(Thing *t, s32 act, s32 step);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantBee_CommitMovement(Thing *t);
void GiantBee_ChooseAttack(Thing *t);
void GiantBee_TurnBy(Thing *t, s16 a);
void GiantBee_Bob(Thing *t, s8 mode, s8 idx);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normal, Vec3 *point,
                                                                               s16 pitch, f32 length);
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
s32 GiantBee_FindWall(Actor *t, f32 *normal, f32 *point);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
void GiantBee_SetStepTimers(Thing *t);
void GiantBee_ChooseIdle(Thing *t);
void GiantBee_PlayMotionNoBlend(Thing *t, s32 motion, f32 start);
s32 Thing_PickTarget(Thing *t, s32 range);
s16 S16_ClampAbs(s16 v, s16 limit);

/* The giant spider (type 0x6D) */
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
void GiantSpider_PlayWalkOrStandMotion(Thing *t, s8 mode);
void GiantSpider_SnapToWall(Thing *t);
void GiantSpider_StartRandomIdle(Thing *t);
void GiantSpider_ChooseAction(Thing *t);
void GiantSpider_SetStepTimers(Thing *t);
void GiantSpider_SetFallTimer(Thing *t, f32 height, f32 speed);
s16 GiantSpider_GetYawToPoint(Thing *t, f32 *target);
void GiantSpider_ApplyMovement(Thing *t);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Enemy_ForgetTargets(Thing *t);

/* Vectors */
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

/* The target */
s8 Thing_Notices(Thing *t, void *p, s32 range, s32 mode, f32 distance);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

#endif

#else
#ifndef ENEMY_AI_H
#define ENEMY_AI_H

/* What the enemies' actions call, declared once: the steps every enemy shares (changing its action, its motion, its
   route), the checks on its target and the vector helpers they use. Include this instead of declaring them in a .c
   file. The data tables the actions read are in gamedecl.h. */

#include "common.h"
#include "crowd_place.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "capcom/objhead.h"
#include "reloc_record.h"

/* Giant bee (type 0x6C) and giant spider (0x6D): what they keep past the fields Enemy names, from 0xD00
   (File 2: 0xD18). They cling to floors, walls and ceilings: refVec is the normal of the surface they hold on to
   and contact where they touch it. Enemy has these bytes as unnamed fields of other types. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    Vec3 refVec;            /* 0xD00: the normal of the surface it clings to */
    Vec3 contact;           /* 0xD0C: where it touches that surface */
    f32 alignQuat[4];       /* 0xD18: its alignment to the surface */
    f32 lowerHeight;        /* 0xD28: the lowest point it may go to (the floor) */
    f32 upperHeight;        /* 0xD2C: the highest point it may go to (the ceiling) */
    Vec3 localOfs;          /* 0xD30 */
    f32 velocity;           /* 0xD3C: its speed up and down while it bobs */
    f32 acceleration;       /* 0xD40: how that speed changes; it reverses when bounceTimer runs out */
    s16 bounceTimer;        /* 0xD44 */
    s16 savedMotion;        /* 0xD46: the motion to restore after turning onto a surface */
    u8 padD48[0x10];
    s16 wobbleTimer;        /* 0xD58 */
} BeeTail;

/* The giant spider's own state past what Enemy names, from 0xD00 (File 2: 0xD18): the surface it clings to, as the
   bee's, then the heights it may climb between. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    Vec3 refVec;            /* 0xD00: the normal of the surface it clings to */
    Vec3 contact;           /* 0xD0C: where it touches that surface */
    f32 alignQuat[4];       /* 0xD18: its alignment to the surface */
    f32 upperHeight;        /* 0xD28: the highest point it may go to (the ceiling) */
    f32 lowerHeight;        /* 0xD2C: the lowest point it may go to (the floor) */
    s16 savedMotion;        /* 0xD30: the motion to restore after turning onto a surface */
} SpiderTail;

/* The queen leech's own state past what Enemy names, from 0xCD8 (File 2: 0xCF0): the height of the floor under it, the
   sound it is about to make, and the timers its steps keep. */
typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    f32 floorHeight;        /* 0xCD8 */
    u8 padCDC[0xCE8 - 0xCDC];
    s32 soundId;            /* 0xCE8: the sound to play when soundTimer runs out */
    s16 soundTimer;         /* 0xCEC */
    s16 step0Timer;         /* 0xCEE: frames until its step 0 may start again */
    s16 step2Timer;         /* 0xCF0: frames until its step 2 may start again */
    u8 effectCount;         /* 0xCF2: which of its spit effects comes next */
    s8 step3Phase;          /* 0xCF3 */
    u8 response;            /* 0xCF4: how it answers the hit it has taken */
    u8 unkCF5;              /* 0xCF5 */
} LeechTail;

/* The queen leech (type 0x13) */
extern DrawObjFull *D_0023BF88;     /* the player that hit the enemy being updated */
extern DrawObjFull *D_0023BF8C;     /* its target */
extern DrawObjFull *D_0023BF98;     /* the enemy being updated */
extern u8 D_0023BF90;
extern s16 D_0023BF94;              /* a loop counter shared by many functions */
extern void *D_0023AFF8[];          /* the shadow definitions */
extern void *D_0023B000[];          /* the hit shapes */
extern void *D_0023B000[];             /* the same, in File 2 */
extern Vec4f **D_006F4CCC[];
extern void (*D_006FB870[])(Thing *t);
extern u8 D_006FB900[][8];
extern u8 D_0023AFD8[];
extern u8 D_0023AFE0[8];
extern f32 D_00239D4C;              /* 0.8 in both games */
extern DrawObjFull gPlayers[];    /* the players */
extern void (*gHitEffects[])(Thing *, u8);
typedef struct {
    s16 x, z;
} EffectOffset;
extern EffectOffset D_006FB8E0[];   /* where the death effects go, around the enemy */
typedef struct {
    s16 hp;
    u8 pad2[0x60 - 2];
} SetHealth;
extern SetHealth D_0071A04C[];      /* per enemy set: its health, kept for the room */
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused);
void set_push_wall(s8 kind, DrawObjFull **actor);
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
f32 Coll_GetFloorHeight(const f32 *pos, u8 *kind, s32 want);
void QueenLeech_InitTailSwing(Thing *t);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void GMutant_MoveByMotionStep(Thing *t);
void apply_three_signed_angles_to_selected_model_node_matrix40(DrawObjFull *o, u8 node, s16 *ang);
void QueenLeech_SendActionOnline(Thing *t);
void QueenLeech_StepJointSwing(Thing *t, u8 index);
void Enemy_RunHitReaction(Thing *t, s32 kind);
void func_005457D0(s32 kind, s32 flag);
void clear_push_wall(s8 kind);
void Effect_SpawnSurfaceEffectOnFloor(f32 *pos, f32 *scale, s32 kind);
s32 Enemy_TickEverySecond(Thing *t);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o);
s32 classify_substate_eighty_bcd_modes_into_one_two_three_candidate(DrawObjFull *o);
void *Enemy_FindAttacker(Thing *t);
void Player_CountHit(DrawObjFull *o);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void QueenLeech_ClearHitKind(Thing *t);
s32 QueenLeech_FindPlayerWithin(Thing *t, f32 limit);
void QueenLeech_ChooseStep(Thing *t);
s32 QueenLeech_AnswerHit(Thing *t);
s32 QueenLeech_TryAttack(Thing *t);
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 variant);
void activate_actor_animation_track_banks(DrawObjFull *o);

/* The four directions the bee looks along for a wall (D_006FC250). */
typedef struct {
    Vec3 offsets[4];
} WallProbes;

/* Data */
extern u8 gFrameStep;               /* frames per game frame (1, or 2 at 30 fps) */
extern f32 gEnemySpeeds[][3];         /* per speed row (Enemy.speedRow): its three speeds */
extern EnemySet gEnemySets[];       /* the scenario's enemy sets */
extern s32 D_0048FE74[];            /* (File 2) scene flags */
extern f32 D_00239E30;
extern f32 D_00239E14;
extern f32 D_00239E58;
extern f32 D_00239D7C;
extern Vec3 D_006FD178;
extern f32 D_00239E60;
extern f32 D_00239E64;
extern f32 D_2492C0;                /* 0.1: File 2's own address of the gamedecl.h one */
extern WallProbes D_006FC250;
extern f32 D_00239CCC;
extern f32 D_00239E78;

/* Changing action */
void Enemy_EnterState(Thing *t, s32 act,
                                                                                                  s32 step);

void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);

/* Step tables of actions (File 2's addresses) */
extern void (*jtbl_00726C20[])(Thing *t);
extern void (*jtbl_00726C40[])(Thing *t);

f32 read_category_resource_float_at_bba_index(Thing *t);

void Zombie_ShowBiteEffect(Thing *t);

/* The licker's choices: Licker_PickResponseAction says which kind of action fits (-1: none), and
   Licker_SetStepTimersF2 sets the timers a step starts with. */
s32 Licker_PickResponseAction(Thing *t);
void Licker_SetStepTimersF2(Thing *t);   /* File 2 (File 1: Licker_SetStepTimers) */

s32 Zombie_HasFinishedActionFourMotion(Thing *t);


/* What the room's enemy sets trigger */
extern u32 gEventFlags[];            /* the event flags */
extern u8 gRoomVariant[];             /* per room: the variant */
extern u16 gOptionsRoom[];            /* the room we are in */
extern u8 gEnemySetTimer[];             /* per enemy set: a timer (0xFF: off) */
extern Vec3 D_006E5680;
extern f32 D_00239E70;
extern f32 D_00239E74;

/* Four motion numbers: those an enemy picks from when it walks to a route point. */
typedef struct {
    u8 id[4];
} RouteMotions;
extern RouteMotions D_0023AE18;
extern void (*D_006FFED0[])(Thing *t);    /* the severed arms' actions */

void EvFlag_PutAsOurs(s32 id, s32 on);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Nav_GetNodePos(f32 *out, s32 node);
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 step);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 mode, s32 id, DrawObjFull *actor);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);
void Enemy_ClearAndSendEvent(Thing *t, s32 flag);
void Enemy_SaveStateAndEndAction(Thing *t);
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, u16 slot);
#ifdef VERSION_F2
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
#endif

/* What every enemy does each frame */
void Thing_UpdateTargetRelation(Thing *t, ObjHead *target);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 code);
void Char_RotatedDisplacement(DrawObjFull *o);
s32 SeveredArms_TakeHit(Thing *t, s32 a);

/* The giant bee (type 0x6C) */
s16 GiantBee_GetYawToPoint(Thing *t, f32 *target);
void GiantBee_StartAction(Thing *t, s32 act, s32 step);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantBee_CommitMovement(Thing *t);
void GiantBee_ChooseAttack(Thing *t);
void GiantBee_TurnBy(Thing *t, s16 a);
void GiantBee_Bob(Thing *t, s8 mode, s8 idx);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normal, Vec3 *point,
                                                                               s16 pitch, f32 length);
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
s32 GiantBee_FindWall(Thing *t, f32 *normal, f32 *point);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
void GiantBee_SetStepTimers(Thing *t);
void GiantBee_ChooseIdle(Thing *t);
void GiantBee_PlayMotionNoBlend(Thing *t, s32 motion, f32 start);
s32 Thing_PickTarget(Thing *t, s32 range);
s16 S16_ClampAbs(s16 v, s16 limit);

/* The giant spider (type 0x6D) */
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantSpider_StartAction(Thing *t, s32 act, s32 step);
void GiantSpider_PlayWalkOrStandMotion(Thing *t, s8 mode);
void GiantSpider_SnapToWall(Thing *t);
void GiantSpider_StartRandomIdle(Thing *t);
void GiantSpider_ChooseAction(Thing *t);
void GiantSpider_SetStepTimers(Thing *t);
void GiantSpider_SetFallTimer(Thing *t, f32 height, f32 speed);
s16 GiantSpider_GetYawToPoint(Thing *t, f32 *target);
void GiantSpider_ApplyMovement(Thing *t);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Enemy_ForgetTargets(Thing *t);

/* Vectors */
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

/* The target */
s8 Thing_Notices(Thing *t, void *p, s32 range, s32 mode, f32 distance);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 Enemy_IsRunByThisMachine(Thing *t);

#endif

#endif
