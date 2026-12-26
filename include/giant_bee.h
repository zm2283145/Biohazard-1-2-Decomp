#ifdef UPSTREAM_F2_PORT
#ifndef GIANT_BEE_H
#define GIANT_BEE_H

#include "common.h"
#include "enemy_knock.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_hit.h"
#include "bee_tail.h"

typedef struct {
    s16 x, y, z, w;
} BeeRot4;

typedef struct {
    ThingVec4 *src;
} BeePoseSource;

typedef struct {
    u8 pad0[VER(3288, 3312)];
    u8 slots[16];            /* 0xCD8 / 0xCF0 */
    u8 unkCE8;               /* 0xCE8 / 0xD00 */
    u8 padCE9[19];
    u8 unkCFC;               /* 0xCFC / 0xD14 */
    u8 padCFD[3];
    f32 normal[3];           /* 0xD00 / 0xD18 */
    f32 point[3];            /* 0xD0C / 0xD24 */
    f32 tilt[4];             /* 0xD18 / 0xD30 */
    f32 floorY;              /* 0xD28 / 0xD40 */
    f32 ceilingY;            /* 0xD2C / 0xD44 */
    Vec3 swoop;              /* 0xD30 / 0xD48 */
    f32 bobSpeed;            /* 0xD3C / 0xD54 */
    f32 bobAccel;            /* 0xD40 / 0xD58 */
    s16 bobTimer;            /* 0xD44 / 0xD5C */
    u16 oldMotion;           /* 0xD46 / 0xD5E */
    u8 padD48[16];
    s16 swoopTimer;          /* 0xD58 / 0xD70 */
    u8 unkD5A;               /* 0xD5A / 0xD72 */
} GiantBeeWork;

extern f32 D_00239D4C;
extern f32 kTwoPi;
extern f32 D_00239E48;
extern f32 D_00239E5C;
extern f32 D_00239E60;
extern u8 D_23B058[8];
extern u8 D_23B060[8];
extern void *D_0023B090[];
extern u8 D_0023BFA0[8];
extern u16 gOptionsScenario[];
extern f32 D_0047092C[];
extern BeePoseSource *D_006F4C98[];
extern f32 D_006FC1EC[];
extern Vec3 D_006FC1F8;
extern f32 D_006FC200[];
extern void (*D_006FC210[])(Thing *t);
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
typedef struct SndOwner SndOwner;
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void Char_FindFloor(DrawObjFull *o, f32 *p, s32 want);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void GiantBee_CommitMovement(Thing *t);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void GiantBee_TurnOntoWall(Enemy *t);
s32 GiantBee_FindWall(Enemy *t, Vec3 *normal, Vec3 *point);
/* match: s16 truncates summed angles to 16 bits before calling func_003400C0. */
f32 func_003400C0(s16 angle);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *mtx);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *from, const f32 *to);
void Enemy_RunKnockbacks();
void GiantBee_Bob(Thing *t, s8 step, s8 idx);
void GiantBee_SetStepTimers(Thing *t);
void GiantBee_MoveInSwoop(Thing *t);
void *memset(void *p, s32 c, u32 n);
u16 random_number(s32 n);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 sub);
void GiantBee_FollowSurfaceEdge(Enemy *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void GiantBee_StartAction(Thing *t, s32 act, s32 step);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantBee_FlyOn(Thing *t);
void GiantBee_ChooseHitStep(Thing *t);
/* match: GiantBee_TakeHit passes t->hitStrength in a1 even though GiantBee_StartHitReaction reads parts2[0] from t. */
void GiantBee_StartHitReaction();
s32 Thing_PickTarget(Thing *t, s32 range);
void Thing_UpdateTargetRelation();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut,
                                                                               Vec3 *pointOut, s16 yawOffset, f32 len);
void GiantBee_MoveByMotion(Enemy *t);
void GiantBee_TurnTowardTarget(Thing *t);

void GiantBee_Update(Thing *t);
void GiantBee_Init(Thing *t);

void GiantBee_ChangeSurfaceStep(Thing *t);
void GiantBee_WanderInAir(Thing *t);
void GiantBee_SwoopAndBob(Thing *t);
void GiantBee_GlideStopAndGo(Thing *t);
void GiantBee_StingDive(Thing *t);
void GiantBee_DieInAir(Thing *t);
s32 GiantBee_TakeHit(Thing *t);

#endif

#else
#ifndef GIANT_BEE_H
#define GIANT_BEE_H

#include "common.h"
#include "enemy_knock.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_hit.h"

typedef struct {
    s16 x, y, z, w;
} BeeRot4;

typedef struct {
    ThingVec4 *src;
} BeePoseSource;

typedef struct {
    u8 pad0[VER(3288, 3312)];
    u8 slots[16];            /* 0xCD8 / 0xCF0 */
    u8 unkCE8;               /* 0xCE8 / 0xD00 */
    u8 padCE9[19];
    u8 unkCFC;               /* 0xCFC / 0xD14 */
    u8 padCFD[3];
    f32 normal[3];           /* 0xD00 / 0xD18 */
    f32 point[3];            /* 0xD0C / 0xD24 */
    f32 tilt[4];             /* 0xD18 / 0xD30 */
    f32 floorY;              /* 0xD28 / 0xD40 */
    f32 ceilingY;            /* 0xD2C / 0xD44 */
    Vec3 swoop;              /* 0xD30 / 0xD48 */
    f32 bobSpeed;            /* 0xD3C / 0xD54 */
    f32 bobAccel;            /* 0xD40 / 0xD58 */
    s16 bobTimer;            /* 0xD44 / 0xD5C */
    u16 oldMotion;           /* 0xD46 / 0xD5E */
    u8 padD48[16];
    s16 swoopTimer;          /* 0xD58 / 0xD70 */
    u8 unkD5A;               /* 0xD5A / 0xD72 */
} GiantBeeWork;

extern f32 D_00239D4C;
extern f32 kTwoPi;
extern f32 D_00239E48;
extern f32 D_00239E5C;
extern f32 D_00239E60;
extern u8 D_23B058[8];
extern u8 D_23B060[8];
extern void *D_0023B090[];
extern u8 D_0023BFA0[8];
extern u16 gOptionsScenario[];
extern f32 D_0047092C[];
extern BeePoseSource *D_006F4C98[];
extern f32 D_006FC1EC[];
extern Vec3 D_006FC1F8;
extern f32 D_006FC200[];
extern void (*D_006FC210[])(Thing *t);
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *o);
typedef struct SndOwner SndOwner;
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void Char_FindFloor(DrawObjFull *o, f32 *p, s32 want);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void GiantBee_CommitMovement(Thing *t);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void GiantBee_TurnOntoWall(Enemy *t);
s32 GiantBee_FindWall(Enemy *t, Vec3 *normal, Vec3 *point);
/* match: s16 truncates summed angles to 16 bits before calling func_003400C0. */
f32 func_003400C0(s16 angle);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *mtx);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *from, const f32 *to);
void Enemy_RunKnockbacks();
void GiantBee_Bob(Thing *t, s8 step, s8 idx);
void GiantBee_SetStepTimers(Thing *t);
void GiantBee_MoveInSwoop(Thing *t);
void *memset(void *p, s32 c, u32 n);
u16 random_number(s32 n);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 sub);
void GiantBee_FollowSurfaceEdge(Enemy *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void GiantBee_StartAction(Thing *t, s32 act, s32 step);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
void GiantBee_FlyOn(Thing *t);
void GiantBee_ChooseHitStep(Thing *t);
/* match: GiantBee_TakeHit passes t->hitStrength in a1 even though GiantBee_StartHitReaction reads parts2[0] from t. */
void GiantBee_StartHitReaction();
s32 Thing_PickTarget(Thing *t, s32 range);
void Thing_UpdateTargetRelation();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut,
                                                                               Vec3 *pointOut, s16 yawOffset, f32 len);
void GiantBee_MoveByMotion(Enemy *t);
void GiantBee_TurnTowardTarget(Thing *t);

void GiantBee_Update(Thing *t);
void GiantBee_Init(Thing *t);

void GiantBee_ChangeSurfaceStep(Thing *t);
void GiantBee_WanderInAir(Thing *t);
void GiantBee_SwoopAndBob(Thing *t);
void GiantBee_GlideStopAndGo(Thing *t);
void GiantBee_StingDive(Thing *t);
void GiantBee_DieInAir(Thing *t);
s32 GiantBee_TakeHit(Thing *t);

#endif

#endif
