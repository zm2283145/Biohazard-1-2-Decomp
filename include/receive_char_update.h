#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > receive_char_update.h */
#ifndef RECEIVE_CHAR_UPDATE_H
#define RECEIVE_CHAR_UPDATE_H

#include "char_update_msg.h"
#include "send_char_update.h"
#include "item.h"

s32 classify_actor_action_A2();
void func_0065DE20(s32 from, CharUpdateMsg *msg, s32 own);
s32 actor_gauge_threshold_adapter_for_zero_fifty_eighty_ninety_percent_candidate(DrawObjFull *o, u8 level);
u32 get_actor_d90_unsigned_halfword(DrawObjFull *o);
void set_actor_d90_target_xyz();
void request_off_room_actor_numeric_channel_mode_zero_or_action_two_pair_candidate(DrawObjFull *o, u8 mode);
void ItemSlot_Release(u8 i, u8 who);
void route_session_op_two_zero_args(u8 player);
void Effect_SpawnPlayerFollowers(DrawObjFull *player);
s32 assign_resource_owner_then_remove_previous_owner_references_candidate(DrawObjFull *o, u8 mode, s32 owner, s32 item);
s8 exchange_world_resource_with_actor_owned_resource_and_journal_candidate(DrawObjFull *o, u8 kind, u8 item, u8 held);
s8 swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate(DrawObjFull *o, u8 kind, u8 owner,
                                                                                   u8 item, u8 other);
s8 apply_owned_resource_quantity_policy();
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *p);
s16 Item_GetCombineKind(u8 ia, u8 ib);
s8 Item_Combine(u8 ia, u8 ib);
s8 apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate();
void func_005C9740(DrawObjFull *o, s32 a);
void consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(DrawObjFull *o, s32 a);
s32 remove_item_object_for_actor(DrawObjFull *o, u8 mode, s32 slot);
s32 remove_bank_item();
s8 apply_owned_resource_effect_by_exact_template_mask_candidate(s32 slot, DrawObjFull *o);
s32 remap_item_content();
void remember_far_player_position(s32 p);
void apply_type_D_resource_notification_only(s32 unused, u8 *m);
void ItemSlot_PutAway(u8 i);
ItemObj *ItemSlot_ShowInHand(u8 i);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s16 holder);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
#ifdef VERSION_F2
extern u32 D_0023BE14;
extern u16 gRoomItemId[][30];

s32 printf(const char *fmt, ...);
void func_00638950(DrawObjFull *o, f32 *pos, s32 frames);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 ItemSlot_TestFlags(u8 i, s32 mask);
s8 get_resource_template_signed_byte(u8 item);
void FlagBank_Set(u32 n);
void func_0068BBD0(u8 object);
s8 ItemSlot_UseUpShots(u8 slot, DrawObjFull *o, s16 shots);
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
#endif

#endif

#else
/* BOTH GAMES | include > receive_char_update.h */
#ifndef RECEIVE_CHAR_UPDATE_H
#define RECEIVE_CHAR_UPDATE_H

#include "char_update_msg.h"
#include "send_char_update.h"
#include "item.h"

#define Char_ReceiveUpdate VER_LABEL(func_0064D140, func_0065DE20)
#ifdef VERSION_F2
#define classify_actor_action_A2 func_00661080
#define Actor_StartPushTo func_00638950
#define ItemSlot_UseUpShots func_00586650
#define Item_UseOne apply_owned_resource_quantity_policy
#define Char_ThrowHeldItem func_005C9740
#define Grid_MarkFlag80 func_0068BBD0
#define gCharacterCount D_0023BE14
#else
#define Item_UseOne func_00581A00
#define Char_ThrowHeldItem consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate
#endif
#define Virus_PointsForLevel actor_gauge_threshold_adapter_for_zero_fifty_eighty_ninety_percent_candidate
#define Player_PlayOffRoomSound request_off_room_actor_numeric_channel_mode_zero_or_action_two_pair_candidate
#define Item_PickUpFromRoom assign_resource_owner_then_remove_previous_owner_references_candidate
#define Item_SwapRoomItemAndLog exchange_world_resource_with_actor_owned_resource_and_journal_candidate
#define Item_UseOnCharacter apply_owned_resource_effect_by_exact_template_mask_candidate
#define Item_CombineRoomAndHeld apply_resource_pair_quantity_operation_then_acquire_or_detach_owner_candidate
#define Item_RemoveFromRoomForActor remove_item_object_for_actor
#define Item_ShowNoticeFromMessage apply_type_D_resource_notification_only

s32 classify_actor_action_A2();
void Char_ReceiveUpdate(s32 from, CharUpdateMsg *msg, s32 own);
s32 Virus_PointsForLevel(DrawObjFull *o, u8 level);
u32 get_actor_d90_unsigned_halfword(DrawObjFull *o);
void set_actor_d90_target_xyz();
void Player_PlayOffRoomSound(DrawObjFull *o, u8 mode);
void ItemSlot_Release(u8 i, u8 who);
void route_session_op_two_zero_args(u8 player);
void Effect_SpawnPlayerFollowers(DrawObjFull *player);
s32 Item_PickUpFromRoom(DrawObjFull *o, u8 mode, s32 owner, s32 item);
s8 Item_SwapRoomItemAndLog(DrawObjFull *o, u8 kind, u8 item, u8 held);
s8 swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate(DrawObjFull *o, u8 kind, u8 owner,
                                                                                   u8 item, u8 other);
s8 Item_UseOne();
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *p);
s16 Item_GetCombineKind(u8 ia, u8 ib);
s8 Item_Combine(u8 ia, u8 ib);
s8 Item_CombineRoomAndHeld();
void Char_ThrowHeldItem(DrawObjFull *o, s32 a);
void consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(DrawObjFull *o, s32 a);
s32 Item_RemoveFromRoomForActor(DrawObjFull *o, u8 mode, s32 slot);
s32 remove_bank_item();
s8 Item_UseOnCharacter(s32 slot, DrawObjFull *o);
s32 remap_item_content();
void remember_far_player_position(s32 p);
void Item_ShowNoticeFromMessage(s32 unused, u8 *m);
void ItemSlot_PutAway(u8 i);
ItemObj *ItemSlot_ShowInHand(u8 i);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s16 holder);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
#ifdef VERSION_F2
extern u32 gCharacterCount;
extern u16 gRoomItemId[][30];

s32 printf(const char *fmt, ...);
void Actor_StartPushTo(DrawObjFull *o, f32 *pos, s32 frames);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 ItemSlot_TestFlags(u8 i, s32 mask);
s8 get_resource_template_signed_byte(u8 item);
void FlagBank_Set(u32 n);
void Grid_MarkFlag80(u8 object);
void ItemSlot_UseUpShots(u8 item, DrawObjFull *o, s16 n);
f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
#endif

#endif

#endif
