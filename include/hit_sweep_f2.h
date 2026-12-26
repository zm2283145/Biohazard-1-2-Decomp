/* FILE 2 ONLY | include > hit_sweep_f2.h */
#ifndef HIT_SWEEP_F2_H
#define HIT_SWEEP_F2_H

#include "common.h"
#include "hit_sweep_types.h"
#include "object.h"
#include "thing.h"

/* What File 2's sweeps of a swing or a shot use. */

extern HitTarget *D_003937A0[];     /* the targets of this frame */
extern u16 D_0023BE08;              /* how many */
extern u8 D_0048C026[];

s32 Shot_MayHit();
f32 Hit_AddDamage(HitTarget *t, HitSweep *h, u8 *strength);
void Hit_RollReactionFlag();
void Hit_ChangeReaction3To9();
void Hit_RecordActorPair(void *target, void *packet);
f32 flAbs(f32 x);
s32 Math_PointTowardIfInReach(f32 *a, f32 *b, f32 *out, f32 r1, f32 r2);
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b, const f32 *center, f32 *out);
s32 find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(f32 r, const f32 *from, const f32 *to, const f32 *center, f32 *out, f32 margin);
s32 resolve_directed_angular_volume_contact_point_candidate(f32 radius, const f32 *center, const f32 *from, s32 a2,
                                                            f32 arg2, f32 arg3, f32 *out);
void func_00544990(f32 *pos, f32 *dir);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 get_session_mode_byte(void);
s32 Coll_GetPairKind();
f32 Weapon_RollBonus();
s16 Attack_CalcEnemyDamage(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult);
s16 Attack_CalcPlainDamage(Thing *a, DrawObjFull *b, u8 *rec, u8 *out, f32 mult);
s32 Hit_RollDamage();

#endif
