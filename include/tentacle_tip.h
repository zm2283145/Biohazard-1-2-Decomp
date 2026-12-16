#ifndef TENTACLE_TIP_H
#define TENTACLE_TIP_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    u8 pad0[3328];
    f32 fallVel[3];     /* 0xD00: horizontal and vertical velocity during a drop or fall */
} TentacleTipActor;

extern void *D_0023ABF8[];
extern void *D_0023ABFC[];
extern ThingVec4 *D_0023AC00[];
extern u8 D_0023BF7C;
extern u16 D_003065AA[];
extern u16 D_003065AC[];
extern f32 D_003967D8[][15];
extern f32 D_006F4DC0[][3];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *from, const f32 *to);
void func_005B7E40(Thing *t);
void func_006050D0(Thing *t);
void initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(Thing *t, f32 h, f32 v);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void *memset(void *p, s32 c, u32 n);
f32 read_category_resource_float_at_bba_index(Thing *t);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
void reset_variant_f_base_motion_with_action4_special_case_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
void spawn_linked_effects_72_73_74(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void TentacleTip_Init(Thing *t);
void TentacleTip_SeekItem(Thing *t);
void TentacleTip_FallDead(Thing *t);
void TentacleTip_ClimbOutAndDrop(Thing *t);
void TentacleTip_DropFromCeiling(Thing *t);
void TentacleTip_DropAndEnterRoom(Thing *t);
void TentacleTip_ApplyRootMotion(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);

#endif
