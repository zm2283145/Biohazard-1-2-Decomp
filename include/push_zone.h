#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > push_zone.h */
#ifndef PUSH_ZONE_H
#define PUSH_ZONE_H

#include "character.h"
#include "item.h"
#include "enemy.h"
#include "zone.h"

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
f32 func_00340100(s16 a);
s32 RoomObj_IsAtPushSide(Character *o, u8 item);

#ifdef VERSION_F1
s32 Grid_HasCapacity(u8 id);
#else
s32 Grid_CanStartPush(s32 id, f32 *pos, s32 slot);
#endif

s32 choose_forward_xz_rectangle_exit_side_and_inset_target_candidate(f32 *pos, s16 yaw, Zone *zone, f32 *out);
#ifdef VERSION_F1
s32 Grid_IsPushPathFree(s32 id, s32 dir);
#else
s32 Grid_CanPushFromCell(f32 *pos, s32 dir);
#endif

#endif

#else
#ifndef PUSH_ZONE_H
#define PUSH_ZONE_H

#include "character.h"
#include "item.h"
#include "enemy.h"
#include "zone.h"

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
f32 func_00340100(u16 a);
s32 RoomObj_IsAtPushSide(Character *o, u8 item);

#ifdef VERSION_F1
s32 test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(u8 id);
#else
s32 Grid_CanStartPush(s32 id, f32 *pos, s32 slot);
#endif

u8 choose_forward_xz_rectangle_exit_side_and_inset_target_candidate(f32 *pos, s32 yaw, Zone *zone, f32 *out);
#ifdef VERSION_F1
s32 test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(s32 id, s32 dir);
#else
s32 Grid_CanPushFromCell(f32 *pos, s32 dir);
#endif

#endif

#endif
