#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > partner_ai.h */
/* The computer-controlled partner (src/<whose>/game/partner_ai/): what its files share.

   Two machines run it. The goal (unkFF4) says what it is trying to do, and its thinking step runs each frame; the
   action (unkFF8) says how it moves, and its moving step runs after. A thinking step keeps its state in unkFFC[1..2],
   a sub-step in unkFFC[3] or unk1008; a sub-step returns 1 once it is done. */
#ifndef PARTNER_AI_H
#define PARTNER_AI_H
#include "common.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "sgl.h"
#include "item.h"
#include "vu0.h"

typedef struct {
    f32 v[3];
} F3;

extern s32 D_0023C264;
extern Zone *D_0084E0A0[];      /* the zones by the partner (collect_actor_current_or_forward_regions) */

#ifdef VERSION_F2   /* the partner status that rules out other rooms' links */
#define PARTNER_NO_LINKS 0x20
#else
#define PARTNER_NO_LINKS 0x80
#endif

#ifdef VERSION_F2   /* File 2: how 1 adds flag 2 */
s8 find_group_zero_node_with_segment_filter(f32 *pos, s32 id, s32 how);
s8 find_nearest_group_zero_room_node(f32 *pos, s32 id, s32 how);
#else
s8 find_group_zero_node_with_segment_filter(f32 *pos, s32 id);
s8 find_nearest_group_zero_room_node(f32 *pos, s32 id);
#endif

void memcpy(void *dst, const void *src, s32 n);
void *memset(void *p, s32 c, u32 n);
extern DrawObjFull gPlayers[8];   /* the players */
s32 Player_GetHealthLevel(s32 player);
s32 Player_GetVirusLevel(s32 player);
u16 random_number(s32 n);
extern u16 gOptionsRoom[];        /* the room we're in */
u8 *ItemSlot_GetInfo(u8 item);
s16 Item_GetCombineKind(u8 a, u8 b);
s32 ItemSlot_TestFlags(u8 item, s32 flag);

#ifdef VERSION_F2
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots, s32 max);
void mark_partner_watching_other(DrawObjFull *o);
s32 does_cure_help_partner(DrawObjFull *obj, u8 item);
s32 find_weapon_taking_ammo(DrawObjFull *obj, u8 item, u8 *x, u8 *y);
#else
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots);
#endif

/* An item the partner can take among the zones (kind 0x80 item spots) in our room: found gets
   its zone, the result classify_item_capacity_or_combine's (2: and then plan_single_inventory_keep_or_replace's). */
typedef struct {
    f32 chance;         /* (per character) the percent chance of ... */
    u8 unk4[0x34 - 4];
} PartnerOdds;

typedef struct {
    /* 0x00: percent chances by unk104C[4] (0x1050); the second row when the watched character faces us */
    f32 unk0[2][4];
    f32 lead;           /* 0x20: percent chance to take the lead */
    f32 near;           /* 0x24: to stay near */
    f32 nearer;         /* 0x28: to stay nearer (added to near) */
    u8 unk2C[0x34 - 0x2C];
} PartnerPlan;

extern PartnerPlan D_00839500[];
typedef s32 (*PartnerStep)(DrawObjFull *obj, s32 k);

extern PartnerStep jtbl_00839C10[];
extern PartnerStep jtbl_00839C70[];
extern PartnerStep jtbl_00839CA0[];
extern PartnerStep jtbl_00839CC0[];
extern PartnerStep jtbl_00839CF0[];

s32 Partner_StepFireWeapon(DrawObjFull *obj);
#ifdef VERSION_F2
s32 run_partner_go_to_place_step(DrawObjFull *obj);
#endif

extern u8 gRoomVariant[];

typedef struct {
    u32 flags;          /* 0x00: 0x10 needs to be loaded */
    u8 unk4[0x40];
} PartnerWeapon;        /* (gWeapons, 0x44 bytes) */

extern PartnerWeapon gWeapons[];   /* (GAME.BIN) per weapon */
s16 func_00346C50(const f32 *a, const f32 *b);
extern s8 D_00838D60[][4];      /* danger by enemy class: three distances (in 100s), priority */
extern u8 D_00839AB0[];         /* each enemy kind's class */
/* match: the function returns s8; its callers here were built against this declaration. */
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
u8 Char_FindItemSlot(DrawObjFull *obj, u16 a);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *obj, u8 slot);
s16 ItemSlot_GetFullCount(u8 slot);

typedef struct {
    s16 v[6];
} ItemIds6;

void Char_TidyItems(DrawObjFull *obj);

typedef struct {
    s8 hp;              /* when (Player_GetVirusPercent under) to heal */
    s8 pct;             /* healing below this share of the maximum health */
    u16 flags;          /* 1, 2, 4: try the lists from the end */
} PartnerHeal;

extern PartnerHeal D_0083A1B0[];
f32 Player_GetVirusPercent(void);

#ifdef VERSION_F2
#endif

u8 Char_GetItemPlace(DrawObjFull *obj, u8 slot);
void ItemSlot_PutAway(u8 slot);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
extern u16 D_0038968E[];        /* (file notes) items taken from others */
s8 func_00584800(u8 slot);
extern s16 gPartnerKeepRange[];         /* per character: the range to keep from its enemy */
extern s8 gPartnerReloadBelow[8];        /* per character: rounds below which to reload with the enemy near */
u16 get_yaw_between_points(const f32 *from, const f32 *to);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
s32 Char_StartPickUp(DrawObjFull *obj, u8 item);
extern Thing gEnemyPool[50];
extern ItemSlot gRoomItems[];

/* game/partner_ai/choosing_a_goal.c */
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);
void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v);
s32 Partner_IsBusy(DrawObjFull *obj);
s32 test_single_actor_goal_interruption_mask(DrawObjFull *obj, s32 mask);
s32 Partner_OtherIsBusy(s32 obj, DrawObjFull *other);
void Partner_ClearSubSteps(DrawObjFull *obj, u16 v);

/* game/partner_ai/helping_the_player.c */
s8 Partner_PickHealingItem(DrawObjFull *obj, DrawObjFull *player, u8 *item);

/* game/partner_ai/picking_up_items.c */
s32 select_item_partner_action(DrawObjFull *obj, u8 *item, u8 *at);
s32 admit_single_inventory_item(DrawObjFull *obj, u8 item, u8 *at);
s32 Partner_ServiceInventoryEvents(DrawObjFull *obj);

/* game/partner_ai/using_items.c */
u8 find_single_carried_item_id_by_type(DrawObjFull *obj, u16 id);
s32 combine_item_with_partner(DrawObjFull *obj, u8 item, u8 at);
void change_single_actor_current_item(DrawObjFull *obj, u8 item);
s32 apply_item_partner_operation(DrawObjFull *obj, u8 item);
s8 repeat_item_operation_bounded(DrawObjFull *obj, s32 n);
void service_inventory_auto_actions(DrawObjFull *obj);
void single_inventory_refresh_main_thunk(DrawObjFull *obj);

/* game/partner_ai/weapons.c */
u8 get_single_inventory_priority_byte(DrawObjFull *obj, u8 slot);
u8 get_item_priority_no_actor(u8 item);
s32 single_target_within_descriptor_reach(DrawObjFull *obj);
/* Ammunition for the weapon in slot w when it isn't full: the fullest other weapon of its kind
   (Item_GetCombineKind 12) with more in it, else the fullest box that loads it (1 or 0x16); 0 none. */
u8 Partner_FindReloadItem(DrawObjFull *obj, u8 w);
s32 Partner_ChooseWeapon(DrawObjFull *obj, u8 *item);
s8 get_single_item_signed_policy_score(u8 item);
s32 select_policy_task_random(DrawObjFull *obj, s32 mode);
s32 select_single_empty_record_fallback_task(DrawObjFull *obj);
s8 select_index_by_compat_priority(DrawObjFull *obj, u8 *items, s32 n);

/* game/partner_ai/finding_the_way.c */
s8 dispatch_single_room_route_policy(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode);
void clear_link_visits_and_occupancy(s32 n);
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place);
u8 *get_single_actor_cross_room_visit_mask(s32 n);
s32 admit_single_room_node_edge(DrawObjFull *obj, s32 place, s32 a, s32 id);
s32 resolve_actor_applicable_room_condition(DrawObjFull *obj, s32 n, s32 id);
s32 Partner_ListReachableLinks8(DrawObjFull *obj, s32 id, s32 variant, s32 place, u8 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths);
s8 select_actor_room_route(DrawObjFull *obj, s32 unused, s32 room);
SglLink *find_admitted_single_cross_room_link(DrawObjFull *obj, s32 room, s32 variant, s32 place);

/* game/partner_ai/places_and_zones.c */
s32 get_single_room_node_count(s32 id);
s8 choose_weighted_admitted_room_node(DrawObjFull *obj, s32 not, s32 room, s32 check);
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place);
s32 select_position_node_query_mode(DrawObjFull *obj, f32 *pos, s32 mode);
s32 room_node_has_action_twelve(DrawObjFull *obj, s32 id, s32 unused, s32 place);
s32 Dist_AtLeast(f32 r, f32 *pos, f32 *to);
s32 test_nav_segment_collision(f32 *from, f32 *to, u16 *hit);
Zone *Partner_FindChosenZone(DrawObjFull *obj, s32 n);
Zone *find_region_for_actor_condition(DrawObjFull *obj, Zone **zones, s32 n, s32 sw);
s32 collect_actor_current_or_forward_regions(DrawObjFull *obj, Zone **out);
u32 estimate_actor_travel_units(DrawObjFull *obj, s32 motion, const f32 *from, const f32 *to);
s32 find_chained_action_twelve_neighbor(DrawObjFull *obj, s32 room, s32 place);
s32 get_actor_destination_node(DrawObjFull *obj);
s8 find_clear_room_node_beyond_range(DrawObjFull *obj, const f32 *pos, s32 which);

/* game/partner_ai/walking.c */
s32 set_single_actor_navigation_destination(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation(DrawObjFull *obj);
s32 Partner_PickHeading(DrawObjFull *obj, s32 sw);
/* The partner's controls for this frame by how it should turn (Partner_PickHeading's: 0 walk the
   stick toward unk1038, 1/2 press, 3 turn, 4 turn and step; -1 nothing). */
void apply_actor_steering_flags(DrawObjFull *obj, s32 how);
void Partner_WalkToNearestPlace(DrawObjFull *obj);
void clear_substates_and_snap_to_node(DrawObjFull *obj);

/* game/partner_ai/going_to_other_rooms.c */
void Partner_SetActionForMoveStep2(DrawObjFull *obj);
s32 Partner_StartWalkToLink(DrawObjFull *obj, s32 v);

/* game/partner_ai/fighting_plans.c */
s32 Partner_ShouldEndFightStep(DrawObjFull *obj, u32 mask);
s32 Partner_IsReadyToAct(DrawObjFull *obj, s32 busy);

/* game/partner_ai/fighting_steps.c */
s32 dispatch_single_policy_condition_by_id(DrawObjFull *obj, s32 k);
s32 run_nested_cond13_0feee004(DrawObjFull *obj);
s32 run_nested_cond22_0efbd004(DrawObjFull *obj);
s32 run_nested_target_relation_conds(DrawObjFull *obj);
s32 run_nested_desc_random_tasks(DrawObjFull *obj);
s32 run_nested_desc_random_tasks_alt(DrawObjFull *obj);
s32 run_nested_alt_task2_random(DrawObjFull *obj);
s32 run_nested_alt_task1_random(DrawObjFull *obj);
s32 run_nested_cond1_0ef01004(DrawObjFull *obj);
s32 run_nested_cond2_0ef3d004(DrawObjFull *obj);
s32 run_nested_cond6_0efbd004(DrawObjFull *obj);
s32 run_nested_cond6_0ef3d004(DrawObjFull *obj);
s32 run_nested_cond6_0efff004(DrawObjFull *obj);
s32 run_nested_cond10_0ef31004(DrawObjFull *obj);
s32 run_nested_cond10_0ef31004_alt(DrawObjFull *obj);
s32 run_nested_cond21_0ef0d004(DrawObjFull *obj);
s32 run_nested_cond10_0ef31004_alt2(DrawObjFull *obj);
s32 run_nested_desc_cond3_1(DrawObjFull *obj);
s32 run_nested_random_cond12_16(DrawObjFull *obj);

/* game/partner_ai/aiming_and_keeping_distance.c */
s32 send_partner_near_enemy(DrawObjFull *obj, s32 kind);
s32 Partner_StepWalk(DrawObjFull *obj, s32 quick);

/* game/partner_ai/talking_f1.c */
void Partner_QueueAdLib(DrawObjFull *obj, u32 what);
s32 Partner_RollObeyAdLib(DrawObjFull *obj, DrawObjFull *player, s32 a);

#endif

#else
/* The computer-controlled partner (src/<whose>/game/partner_ai/): what its files share.

   Two machines run it. The goal (unkFF4) says what it is trying to do, and its thinking step runs each frame; the
   action (unkFF8) says how it moves, and its moving step runs after. A thinking step keeps its state in unkFFC[1..2],
   a sub-step in unkFFC[3] or unk1008; a sub-step returns 1 once it is done. */
#ifndef PARTNER_AI_H
#define PARTNER_AI_H
#include "common.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "sgl.h"
#include "item.h"
#include "vu0.h"

typedef struct {
    f32 v[3];
} F3;

extern s32 D_0023C264;
extern Zone *D_0084E0A0[];      /* the zones by the partner (collect_actor_current_or_forward_regions) */

#ifdef VERSION_F2   /* the partner status that rules out other rooms' links */
#define PARTNER_NO_LINKS 0x20
#else
#define PARTNER_NO_LINKS 0x80
#endif

#ifdef VERSION_F2   /* File 2: how 1 adds flag 2 */
s8 find_group_zero_node_with_segment_filter(f32 *pos, s32 id, s32 how);
s8 find_nearest_group_zero_room_node(f32 *pos, s32 id, s32 how);
#else
s8 find_group_zero_node_with_segment_filter(f32 *pos, s32 id);
s8 find_nearest_group_zero_room_node(f32 *pos, s32 id);
#endif

void memcpy(void *dst, const void *src, s32 n);
void *memset(void *p, s32 c, u32 n);
extern DrawObjFull gPlayers[8];   /* the players */
s32 Player_GetHealthLevel(s32 player);
s32 Player_GetVirusLevel(s32 player);
u16 random_number(s32 n);
extern u16 gOptionsRoom[];        /* the room we're in */
u8 *ItemSlot_GetInfo(u8 item);
s16 Item_GetCombineKind(u8 a, u8 b);
s32 ItemSlot_TestFlags(u8 item, s32 flag);

#ifdef VERSION_F2
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots, s32 max);
void mark_partner_watching_other(DrawObjFull *o);
s32 does_cure_help_partner(DrawObjFull *obj, u8 item);
s32 find_weapon_taking_ammo(DrawObjFull *obj, u8 item, u8 *x, u8 *y);
#else
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots);
#endif

/* An item the partner can take among the zones (kind 0x80 item spots) in our room: found gets
   its zone, the result classify_item_capacity_or_combine's (2: and then plan_single_inventory_keep_or_replace's). */
typedef struct {
    f32 chance;         /* (per character) the percent chance of ... */
    u8 unk4[0x34 - 4];
} PartnerOdds;

typedef struct {
    /* 0x00: percent chances by unk104C[4] (0x1050); the second row when the watched character faces us */
    f32 unk0[2][4];
    f32 lead;           /* 0x20: percent chance to take the lead */
    f32 near;           /* 0x24: to stay near */
    f32 nearer;         /* 0x28: to stay nearer (added to near) */
    u8 unk2C[0x34 - 0x2C];
} PartnerPlan;

extern PartnerPlan D_00839500[];
typedef s32 (*PartnerStep)(DrawObjFull *obj, s32 k);

extern PartnerStep jtbl_00839C10[];
extern PartnerStep jtbl_00839C70[];
extern PartnerStep jtbl_00839CA0[];
extern PartnerStep jtbl_00839CC0[];
extern PartnerStep jtbl_00839CF0[];

s32 run_control_400_trigger_repeat(DrawObjFull *obj);
#ifdef VERSION_F2
s32 run_partner_go_to_place_step(DrawObjFull *obj);
#endif

extern u8 gRoomVariant[];

typedef struct {
    u32 flags;          /* 0x00: 0x10 needs to be loaded */
    u8 unk4[0x40];
} PartnerWeapon;        /* (gWeapons, 0x44 bytes) */

extern PartnerWeapon gWeapons[];   /* (GAME.BIN) per weapon */
s16 func_00346C50(const f32 *a, const f32 *b);
extern s8 D_00838D60[][4];      /* danger by enemy class: three distances (in 100s), priority */
extern u8 D_00839AB0[];         /* each enemy kind's class */
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 Char_FindItemSlot(DrawObjFull *obj, u16 a);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *obj, u8 slot);
s16 ItemSlot_GetFullCount(u8 slot);

typedef struct {
    s16 v[6];
} ItemIds6;

void Char_TidyItems(DrawObjFull *obj);

typedef struct {
    s8 hp;              /* when (Player_GetVirusPercent under) to heal */
    s8 pct;             /* healing below this share of the maximum health */
    u16 flags;          /* 1, 2, 4: try the lists from the end */
} PartnerHeal;

extern PartnerHeal D_0083A1B0[];
f32 Player_GetVirusPercent(void);

#ifdef VERSION_F2
#endif

u8 Char_GetItemPlace(DrawObjFull *obj, u8 slot);
void ItemSlot_PutAway(u8 slot);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
extern u16 D_0038968E[];        /* (file notes) items taken from others */
s8 func_00584800(u8 slot);
extern s16 D_0083A1F0[];         /* per character: the range to keep from its enemy */
extern s8 D_0023B980[8];        /* per character: rounds below which to reload with the enemy near */
u16 get_yaw_between_points(const f32 *from, const f32 *to);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
s32 Char_StartPickUp(DrawObjFull *obj, u8 item);
extern Thing gEnemyPool[50];
extern ItemSlot gRoomItems[];

/* game/partner_ai/choosing_a_goal.c */
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);
void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v);
s32 test_single_actor_busy_state(DrawObjFull *obj);
s32 test_single_actor_goal_interruption_mask(DrawObjFull *obj, s32 mask);
s32 test_other_single_actor_busy_state(s32 obj, DrawObjFull *other);
void clear_single_actor_action_substates(DrawObjFull *obj, u16 v);

/* game/partner_ai/helping_the_player.c */
s8 select_single_character_seven_item_for_other_actor_candidate(DrawObjFull *obj, DrawObjFull *player, u8 *item);

/* game/partner_ai/picking_up_items.c */
s32 select_item_partner_action(DrawObjFull *obj, u8 *item, u8 *at);
s32 admit_single_inventory_item(DrawObjFull *obj, u8 item, u8 *at);
s32 service_inventory_event_mask(DrawObjFull *obj);

/* game/partner_ai/using_items.c */
u8 find_single_carried_item_id_by_type(DrawObjFull *obj, u16 id);
s32 combine_item_with_partner(DrawObjFull *obj, u8 item, u8 at);
void change_single_actor_current_item(DrawObjFull *obj, u8 item);
s32 apply_item_partner_operation(DrawObjFull *obj, u8 item);
s8 repeat_item_operation_bounded(DrawObjFull *obj, s32 n);
void service_inventory_auto_actions(DrawObjFull *obj);
void single_inventory_refresh_main_thunk(DrawObjFull *obj);

/* game/partner_ai/weapons.c */
u8 get_single_inventory_priority_byte(DrawObjFull *obj, u8 slot);
u8 get_item_priority_no_actor(u8 item);
s32 single_target_within_descriptor_reach(DrawObjFull *obj);
/* Ammunition for the weapon in slot w when it isn't full: the fullest other weapon of its kind
   (Item_GetCombineKind 12) with more in it, else the fullest box that loads it (1 or 0x16); 0 none. */
u8 find_compatible_partner_id(DrawObjFull *obj, u8 w);
s32 select_single_current_inventory_item(DrawObjFull *obj, u8 *item);
s8 get_single_item_signed_policy_score(u8 item);
s32 select_policy_task_random(DrawObjFull *obj, s32 mode);
s32 select_single_empty_record_fallback_task(DrawObjFull *obj);
s8 select_index_by_compat_priority(DrawObjFull *obj, u8 *items, s32 n);

/* game/partner_ai/finding_the_way.c */
s8 dispatch_single_room_route_policy(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode);
void clear_link_visits_and_occupancy(s32 n);
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place);
u8 *get_single_actor_cross_room_visit_mask(s32 n);
s32 admit_single_room_node_edge(DrawObjFull *obj, s32 place, s32 a, s32 id);
s32 resolve_actor_applicable_room_condition(DrawObjFull *obj, s32 n, s32 id);
s32 collect_sorted_room_link_bytes(DrawObjFull *obj, s32 id, s32 variant, s32 place, u8 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths);
s8 select_actor_room_route(DrawObjFull *obj, s32 unused, s32 room);
SglLink *find_admitted_single_cross_room_link(DrawObjFull *obj, s32 room, s32 variant, s32 place);

/* game/partner_ai/places_and_zones.c */
s32 get_single_room_node_count(s32 id);
s8 choose_weighted_admitted_room_node(DrawObjFull *obj, s32 not, s32 room, s32 check);
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place);
s32 select_position_node_query_mode(DrawObjFull *obj, f32 *pos, s32 mode);
s32 room_node_has_action_twelve(DrawObjFull *obj, s32 id, s32 unused, s32 place);
s32 positions_not_strictly_within_radius(f32 r, f32 *pos, f32 *to);
s32 test_nav_segment_collision(f32 *from, f32 *to, u16 *hit);
Zone *find_region_object_for_actor(DrawObjFull *obj, s32 n);
Zone *find_region_for_actor_condition(DrawObjFull *obj, Zone **zones, s32 n, s32 sw);
s32 collect_actor_current_or_forward_regions(DrawObjFull *obj, Zone **out);
u32 estimate_actor_travel_units(DrawObjFull *obj, s32 motion, const f32 *from, const f32 *to);
s32 find_chained_action_twelve_neighbor(DrawObjFull *obj, s32 room, s32 place);
s32 get_actor_destination_node(DrawObjFull *obj);
s8 find_clear_room_node_beyond_range(DrawObjFull *obj, const f32 *pos, s32 which);

/* game/partner_ai/walking.c */
s32 set_single_actor_navigation_destination(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation(DrawObjFull *obj);
s32 derive_actor_steering_mode(DrawObjFull *obj, s32 sw);
/* The partner's controls for this frame by how it should turn (derive_actor_steering_mode's: 0 walk the
   stick toward unk1038, 1/2 press, 3 turn, 4 turn and step; -1 nothing). */
void apply_actor_steering_flags(DrawObjFull *obj, s32 how);
void relocate_single_actor_to_admitted_plain_node_candidate(DrawObjFull *obj);
void clear_substates_and_snap_to_node(DrawObjFull *obj);

/* game/partner_ai/going_to_other_rooms.c */
void synthesize_off_room_state_code(DrawObjFull *obj);
s32 start_route_to_unvisited_link(DrawObjFull *obj, s32 v);

/* game/partner_ai/fighting_plans.c */
s32 evaluate_single_policy_interruption_mask(DrawObjFull *obj, u32 mask);
s32 single_actor_ready_for_policy_action_candidate(DrawObjFull *obj, s32 busy);

/* game/partner_ai/fighting_steps.c */
s32 dispatch_single_policy_condition_by_id(DrawObjFull *obj, s32 k);
s32 run_nested_cond13_0feee004(DrawObjFull *obj);
s32 run_nested_cond22_0efbd004(DrawObjFull *obj);
s32 run_nested_target_relation_conds(DrawObjFull *obj);
s32 run_nested_desc_random_tasks(DrawObjFull *obj);
s32 run_nested_desc_random_tasks_alt(DrawObjFull *obj);
s32 run_nested_alt_task2_random(DrawObjFull *obj);
s32 run_nested_alt_task1_random(DrawObjFull *obj);
s32 run_nested_cond1_0ef01004(DrawObjFull *obj);
s32 run_nested_cond2_0ef3d004(DrawObjFull *obj);
s32 run_nested_cond6_0efbd004(DrawObjFull *obj);
s32 run_nested_cond6_0ef3d004(DrawObjFull *obj);
s32 run_nested_cond6_0efff004(DrawObjFull *obj);
s32 run_nested_cond10_0ef31004(DrawObjFull *obj);
s32 run_nested_cond10_0ef31004_alt(DrawObjFull *obj);
s32 run_nested_cond21_0ef0d004(DrawObjFull *obj);
s32 run_nested_cond10_0ef31004_alt2(DrawObjFull *obj);
s32 run_nested_desc_cond3_1(DrawObjFull *obj);
s32 run_nested_random_cond12_16(DrawObjFull *obj);

/* game/partner_ai/aiming_and_keeping_distance.c */
s32 send_partner_near_enemy(DrawObjFull *obj, s32 kind);
s32 poll_navigation_status(DrawObjFull *obj, s32 quick);

/* game/partner_ai/talking_f1.c */
void Partner_QueueAdLib(DrawObjFull *obj, u32 what);
s32 Partner_RollObeyAdLib(DrawObjFull *obj, DrawObjFull *player, s32 a);

#endif

#endif
