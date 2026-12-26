/* BOTH GAMES | include > game_partner_ai_decls.h */
#ifndef GAME_PARTNER_AI_DECLS_H
#define GAME_PARTNER_AI_DECLS_H

#include "common.h"

void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id);
extern u8 D_0048C01D[];
extern u8 D_0023B900[4]; /* by unk106C */
void Partner_SendRoomMessage(DrawObjFull *obj, s8 v);
void Partner_RunGoal(DrawObjFull *);
void dispatch_actor_action_unless_paused(DrawObjFull *);
void dispatch_single_actor_off_room_action(DrawObjFull *);
extern u8 gEnemySetsDead[]; /* (GAME.BIN) per character, 0x60 bytes of flags */
extern s32 D_00839B10[];
extern s32 D_00839B14[];
extern u32 D_00839B20[][4];
extern u32 D_00839B24[][4];
extern u32 D_00839B28[][4];
s32 Enemy_IsInterestedInPlayerTarget();
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
extern s8 gRouteSearchMarks[0x80]; /* the search's places: 1 visited/closed, -1 open */
extern u16 gRoomState[][6];
s32 start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(DrawObjFull *obj);
extern u16 D_00838D80[];
s32 Partner_ShouldEndFightStep(DrawObjFull *obj, u32 mask);
void start_action_one_for_request(DrawObjFull *o, s32 request);
void func_006CCDA0(DrawObjFull *obj);
extern u8 gGameDifficulty[];
extern s8 D_0023B978[4]; /* by unk10A8: the step Char_ChangeHealthIfOurs counts */
void Player_RoomStartOwn(DrawObjFull *obj);
extern f32 D_006E6EE4[]; /* the share of the maximum health below which danger means healing */
s32 admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate(DrawObjFull *o, s32 slot);
s32 select_position_node_query_mode(DrawObjFull *obj, f32 *pos, s32 mode);
void copy_single_room_node_xyz(f32 *out, s32 room, s32 place);
s32 Partner_IsBusy(DrawObjFull *o);
s32 Item_CanTake(u16 who, u8 item);
s32 Char_GetItemRoom(DrawObjFull *obj);
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *obj, s32 item);
extern u8 D_00839D20[][5]; /* per character: the order plan_single_inventory_keep_or_replace gives items up in */
void Char_AddItem(DrawObjFull *obj, u8 slot);
void Char_AddExtraItem(DrawObjFull *obj, u8 slot);
void ItemSlot_UseUp(u8 slot);
s8 ItemSlot_PickUp(u8 i, u16 who);
s32 exchange_world_and_owned_resource_metadata_candidate(u8 item, u8 at);
extern u16 D_00389690[]; /* items given */
s32 Char_TakeOutItem(DrawObjFull *obj, u8 slot);
s32 Char_StartUseItem(DrawObjFull *obj, u8 item);
s32 combine_items(DrawObjFull *obj, u8 item, u8 at);
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 item, u8 other, s16 n);
u8 find_single_carried_item_id_by_type(DrawObjFull *o, u16 id);
s32 combine_inventory_pair(DrawObjFull *o, u8 item, u8 v);
void Partner_WalkToNearestPlace(DrawObjFull *o); /* SINGLE.BIN */
s32 execute_single_inventory_admission_result_candidate(DrawObjFull *o, u8 item, u8 at, s8 how);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 a);
void Partner_ResetBrain(DrawObjFull *obj);

#endif
