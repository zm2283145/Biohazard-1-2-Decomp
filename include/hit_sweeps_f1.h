#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > hit_sweeps_f1.h */
#ifndef HIT_SWEEPS_F1_H
#define HIT_SWEEPS_F1_H

#include "common.h"
#include "object.h"
#include "collision_and_npc_movement_decls.h"
#include "contact_damage_f1.h"
#include "hit_sweep_f1.h"
#include "partner_ai.h"

extern HitTarget *D_003937A0[];     /* the targets that can be hit this frame */
extern u16 D_0023BE08;              /* how many */
extern u8 gTargetBitOfType[8];   /* by actor type: the bit of `targets` for it */
extern u8 gGameDifficulty[], D_0048C026[];
extern u16 gDamageRolls[][4][8], gStaggerRolls[][4][8];

s32 Coll_GetPairKind(HitHead *a, HitHead *b);
f32 Char_GetCritFactor(DrawObjFull *o, u8 *item);
void Hit_RecordActorPair(void *target, void *packet);
f32 flAbs(f32 x);
u16 random_number(s32 n);
s32 Vec3_StepTowardIfClose(const f32 *from, const f32 *to, f32 *out, f32 step, f32 slack);
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b, const f32 *center, f32 *out);
s32 find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(f32 r, const f32 *from,
        const f32 *to, const f32 *center, f32 *out, f32 margin);
s32 resolve_directed_angular_volume_contact_point_candidate(f32 radius, const f32 *center,
        const f32 *from, s32 a2, f32 arg2, f32 arg3, f32 *out);
void create_traced_surface_mark_with_forward_and_downward_fallback_candidate(f32 *pos, f32 *dir);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);

#endif

#else
/* FILE 1 ONLY | include > hit_sweeps_f1.h */
#ifndef HIT_SWEEPS_F1_H
#define HIT_SWEEPS_F1_H

#include "common.h"
#include "object.h"
#include "contact_damage_f1.h"
#include "hit_sweep_f1.h"
#include "partner_ai.h"

typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 2 an enemy */
    u8 unk3[0x141 - 0x3];
    u8 unk141;          /* 0x141: (a state) */
    u8 unk142;
    u8 unk143;          /* 0x143: flags */
} HitHead;

extern HitTarget *D_003937A0[];     /* the targets that can be hit this frame */
extern u16 D_0023BE08;              /* how many */
extern u8 D_0023A7CC[8];      /* by actor type: the bit of `targets` for it */
extern u8 gGameDifficulty[], D_0048C026[];
extern u16 D_006F7B60[][4][8], D_006F9120[][4][8];

void Hit_RollReactionFlag(HitHead *o, void *hit);
void Hit_ChangeReaction3To9(HitHead *o);
s32 Coll_GetPairKind(HitHead *a, HitHead *b);
f32 Char_GetCritFactor(DrawObjFull *o, u8 *item);
void Hit_RecordActorPair(void *target, void *packet);
f32 flAbs(f32 x);
u16 random_number(s32 n);
s32 step_toward_point(const f32 *from, const f32 *to, f32 *out, f32 step, f32 slack);
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b, const f32 *center, f32 *out);
s32 find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(f32 r, const f32 *from,
        const f32 *to, const f32 *center, f32 *out, f32 margin);
s32 resolve_directed_angular_volume_contact_point_candidate(f32 radius, const f32 *center,
        const f32 *from, s32 a2, f32 arg2, f32 arg3, f32 *out);
void create_traced_surface_mark_with_forward_and_downward_fallback_candidate(f32 *pos, f32 *dir);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);

#endif

#endif
