#ifndef NEPTUNE_SHARK_H
#define NEPTUNE_SHARK_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_angles.h"

extern f32 D_00239CF0;
extern f32 D_00239D14;
extern f32 D_00239E38;
extern void *D_0023B0B8[];
extern void *D_0023B0C0[];
extern Thing *D_0023BFAC;
extern s16 D_0023BFB0;

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
s32 Thing_TakeCandidateTarget(Thing *t);
u8 find_first_active_player_index_from_actor_bb6_slot_list_candidate(Thing *t);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, SeePos *pos, s32 a, u16 view,
                                                                                s8 frames);
void rotate_xyz_by_three_packed_signed16_angles_candidate(Angles16 ang, f32 *v, f32 *out);
void enqueue_work_pointer_with_tags2_7(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);

#ifdef VERSION_F1
s32 func_0069ABF0(Thing *t);
void reset_actor_6ce_route_shape(Thing *t);
void select_actor_6ce_primary_one_variant(Thing *t);
void select_actor_6ce_variant_primary_one(Thing *t);
s32 func_0069BBE0(Thing *t);
void forward_actor_6f18a0_transition_one(Thing *t);

void Neptune_Init(Thing *t);
void Neptune_LungeAndBite(Thing *t);
void Neptune_SwimAndSpotTarget(Thing *t);
void Neptune_DieAndFloat(Thing *t);
#endif

#endif
