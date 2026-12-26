#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > giant_moth.h */
#ifndef GIANT_MOTH_H
#define GIANT_MOTH_H

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_hit.h"
#include "enemy_zone.h"

typedef struct {
    s16 v[4];
} Vec4s;

typedef struct {
    f32 x;
    f32 z;
} MothPoint2D;

typedef struct {
    f32 v[3][12];
} QuadSet;

typedef struct {
    Vec4f *unk0;
    Vec4f *unk4;
} ColorSource;

extern f32 D_00239D14;
extern f32 D_00239D54;
extern f32 D_00239D80;
extern f32 D_00239E50;
extern f32 D_00239E54;
extern u8 D_23A958[8];
extern u8 D_23A960[8];
extern void *D_0023AB50[];
extern void *D_0023AB58[];
extern void *D_0023AB5C[];
extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u8 D_006D8B50[];
extern void (*D_006D8B60[])(Thing *t);
extern void (*D_006D8B80[])(Thing *t);
extern MothPoint2D D_006D8BA0[];
extern u8 D_006D8C00[][2];
extern void (*jtbl_23A968)(Thing *t);
extern void (*jtbl_006D8C20[])(Thing *t);
extern void (*jtbl_23A96C)(Thing *t);
extern s32 D_006D8C40[];
extern QuadSet D_006D8C60;
extern ColorSource *D_006F4CA4[];

void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 func_003406C0(const f32 *a, const f32 *b, const f32 *c, f32 *n);
u8 func_00340AE0(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
void *memset(void *p, s32 c, u32 n);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 a, s32 b);
typedef struct SndOwner SndOwner;
void Thing_UpdateTargetRelation();
s32 Thing_PickTarget(Thing *t, s32 range);
void activate_actor_animation_track_banks(DrawObjFull *o);
void Char_RotatedDisplacement(DrawObjFull *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 a, s32 b, f32 range);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
void Effect_Spawn82Cluster(DrawObjFull *o, s32 mode);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_340560(f32 *out, f32 *a, f32 *b);
void func_3405D0(f32 *out, f32 *a, f32 s);
f32 func_341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *a, const f32 *b);
void Geom_PitchAndHeadingTo(s16 *ang, f32 *from, f32 *to);
void Shot_Create(DrawObjFull *t, f32 *mtx, f32 *pos, s16 *rot, s32 a, s32 b);
void Enemy_RunKnockbacks();
s16 Enemy_RandomWaitFrames(void);
void Enemy_UpdatePlayerInterest(Thing *t, f32 a, s32 b, f32 c, s32 d);
/* match: declared u32 so the comparison uses sltu without a 16-bit mask. */
u32 return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate(DrawObjFull *o, u8 *t);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 sub);
s16 S16_ClampAbs(s16 v, s16 lim);
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
s32 Enemy_HasTouchedCharacter(Thing *t);
/* match: declared s32 so Moth_SwoopAcrossPit checks its non-zero return. */
/* match: the function returns u8; this caller was built against an s32 declaration (u8 would mask the result). */
s32 Actor_TurnTowardPoint(DrawObjFull *o, f32 *to, s16 step);

s32 Moth_TakeHit(Thing *t);
s32 Moth_ProbeWall(Thing *t, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach);
void Moth_StayOutsideWalls(Thing *t);
void Moth_ChangeAction(Enemy *t);
void Moth_ChooseAction(Enemy *t);
void Moth_ChooseDeathStep(Thing *t);
s32 Moth_ChooseHurtStep(Thing *t);
void Moth_FinishIdle(void *t);
void Moth_KeepMotion(Thing *t, s32 motion);
void Moth_SetAction(Enemy *t, s32 act, s32 step);
void Moth_SetMotion(Thing *t, s32 motion);
void Moth_SideStep(Thing *t, s32 falling);
void Moth_StartTimers(Enemy *t);
void Moth_EmitEffectAndShot(Thing *t);
s32 Moth_HurtMotion(Thing *t);

#endif

#else
#ifndef GIANT_MOTH_H
#define GIANT_MOTH_H

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_hit.h"
#include "enemy_zone.h"

typedef struct {
    s16 v[4];
} Vec4s;

typedef struct {
    f32 x;
    f32 z;
} MothPoint2D;

typedef struct {
    f32 v[3][12];
} QuadSet;

typedef struct {
    Vec4f *unk0;
    Vec4f *unk4;
} ColorSource;

extern f32 D_00239D14;
extern f32 D_00239D54;
extern f32 D_00239D80;
extern f32 D_00239E50;
extern f32 D_00239E54;
extern u8 D_23A958[8];
extern u8 D_23A960[8];
extern void *D_0023AB50[];
extern void *D_0023AB58[];
extern void *D_0023AB5C[];
extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u8 D_006D8B50[];
extern void (*D_006D8B60[])(Thing *t);
extern void (*D_006D8B80[])(Thing *t);
extern MothPoint2D D_006D8BA0[];
extern u8 D_006D8C00[][2];
extern void (*jtbl_23A968)(Thing *t);
extern void (*jtbl_006D8C20[])(Thing *t);
extern void (*jtbl_23A96C)(Thing *t);
extern s32 D_006D8C40[];
extern QuadSet D_006D8C60;
extern ColorSource *D_006F4CA4[];

void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 func_003406C0(const f32 *a, const f32 *b, const f32 *c, f32 *n);
u8 func_00340AE0(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
void *memset(void *p, s32 c, u32 n);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Coll_IsLineBlocked(const f32 *from, const f32 *to, s32 a, s32 b);
typedef struct SndOwner SndOwner;
void Thing_UpdateTargetRelation();
s32 Thing_PickTarget(Thing *t, s32 range);
void activate_actor_animation_track_banks(DrawObjFull *o);
void Char_RotatedDisplacement(DrawObjFull *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void Enemy_DecayKnockDown(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 a, s32 b, f32 range);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
void Effect_Spawn82Cluster(DrawObjFull *o, s32 mode);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void func_340560(f32 *out, f32 *a, f32 *b);
void func_3405D0(f32 *out, f32 *a, f32 s);
f32 func_341860(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
s16 func_346C50(const f32 *from, const f32 *to);
void Geom_PitchAndHeadingTo(s16 *ang, f32 *from, f32 *to);
void Shot_Create(DrawObjFull *t, f32 *mtx, f32 *pos, s16 *rot, s32 a, s32 b);
void Enemy_RunKnockbacks();
s16 Enemy_RandomWaitFrames(void);
void Enemy_UpdatePlayerInterest(Thing *t, f32 a, s32 b, f32 c, s32 d);
/* match: declared u32 so the comparison uses sltu without a 16-bit mask. */
u32 return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate(DrawObjFull *o, u8 *t);
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, s32 sub);
s16 S16_ClampAbs(s16 v, s16 lim);
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table);
s32 Enemy_HasTouchedCharacter(Thing *t);
/* match: declared s32 so Moth_SwoopAcrossPit checks its non-zero return. */
s32 Actor_TurnTowardPoint(DrawObjFull *o, f32 *to, s16 step);

s32 Moth_TakeHit(Thing *t);
s32 Moth_ProbeWall(Thing *t, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach);
void Moth_StayOutsideWalls(Thing *t);
void Moth_ChangeAction(Enemy *t);
void Moth_ChooseAction(Enemy *t);
void Moth_ChooseDeathStep(Thing *t);
s32 Moth_ChooseHurtStep(Thing *t);
void Moth_FinishIdle(void *t);
void Moth_KeepMotion(Thing *t, s32 motion);
void Moth_SetAction(Enemy *t, s32 act, s32 step);
void Moth_SetMotion(Thing *t, s32 motion);
void Moth_SideStep(Thing *t, s32 falling);
void Moth_StartTimers(Enemy *t);
void Moth_EmitEffectAndShot(Thing *t);
s32 Moth_HurtMotion(Thing *t);

#endif

#endif
