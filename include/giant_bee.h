#ifndef GIANT_BEE_H
#define GIANT_BEE_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "enemy_hit.h"

typedef struct {
    u8 pad0[VER(0xCD8, 0xCF0)];
    u8 slots[0x28];          /* 0xCD8 / 0xCF0 */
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
    u8 padD48[0x10];
    s16 swoopTimer;          /* 0xD58 / 0xD70 */
} GiantBeeWork;

extern f32 D_00239D4C;
extern f32 D_00239E18;
extern f32 D_00239E48;
extern f32 D_00239E5C;
extern f32 D_00239E60;
extern u8 D_23B058[8];
extern u8 D_23B060[8];
extern void *D_0023B090[];
extern Vec3 D_006FC1F8;
extern f32 D_006FC200[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void attach_contact_descriptor_from_three_banks_to_owner_packet(void *owner, s32 id, u8 table);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
f32 func_003400C0(s16 angle);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *from, const f32 *to);
void func_006998C0(Thing *t, s8 step, s8 idx);
void integrate_actor_6c_rotated_oscillating_local_displacement_candidate(Thing *t);
u16 random_number(s32 n);
void refresh_actor_control_and_store_explicit_substate_candidate(DrawObjFull *o, s32 sub);
s16 S16_ClampAbs(s16 v, s16 lim);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void select_actor_6c_primary_one_variant_default_four_or_e_candidate(Thing *t);
void select_actor_6c_primary_three_special_alignment_reaction_candidate(Thing *t);
/* match: GiantBee_TakeHit passes t->hitStrength in a1 even though select_hit_reaction reads parts2[0] from t. */
void select_hit_reaction(Thing *t, u8 strength);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(Thing *t, Vec3 *normalOut,
                                                                               Vec3 *pointOut, s16 yawOffset, f32 len);
void turn_actor_6c_toward_fixed_point_for_variant_one_or_cached_bearing_candidate(Thing *t);

void GiantBee_TurnOnSurface(Thing *t);
void GiantBee_WanderInAir(Thing *t);
void GiantBee_SwoopAndBob(Thing *t);
void GiantBee_GlideStopAndGo(Thing *t);
void GiantBee_StingDive(Thing *t);
void GiantBee_DieInAir(Thing *t);
s32 GiantBee_TakeHit(Thing *t);

#endif
