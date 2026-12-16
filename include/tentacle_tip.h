#ifndef TENTACLE_TIP_H
#define TENTACLE_TIP_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"

extern u16 D_003065AA[];
extern f32 D_003967D8[][15];
extern f32 D_006F4DC0[][3];

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void TentacleTip_SeekItem(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);

#endif
