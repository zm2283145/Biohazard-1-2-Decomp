/* BOTH GAMES | include > game_game_flow_game_setup_decls.h */
#ifndef GAME_GAME_FLOW_GAME_SETUP_DECLS_H
#define GAME_GAME_FLOW_GAME_SETUP_DECLS_H

#include "common.h"
#include "game.h"
#include "object.h"

extern u8 D_004700F0[];
void * MsgPlay_GetModelNode(s32 idx, s32 node, s32 flag);
void Msg_RunFrame(void);
void Msg_StartCuePlayback(void);
void Npc_LoadModelSlot(u8 slot, u8 model, u8 a, u8 b);
void Player_RunPendingInteraction(void);
void Room_ReleaseModelsForChange(s32 a);
void Scenario_SetFromBootInfo(GameState *g);
extern u8 D_00469F10[0x6180];
extern u8 D_004BDA30[0x60];
extern u8 D_004BD990[0xA0];
void clear_room_owned_entity_registry_and_pending_message_buffers(void);
void clear_all_eight_primary_actor_slots_8700_bytes_candidate(void);
void Job_RunAndCleanAll(void);
void RoomSound_ClearData(void);
void clear_sixty_four_auxiliary_actor_persistent_descriptors(void);
void func_00651E10(u8 i);
void Msg_ClearQueue(void);
void load_actor_voice_bank_slot4_plus(DrawObjFull *obj);
void Scenario_ReloadItemSlots(void);
void func_0060DE80(void);
void Loading_DrawPictureThrice(void);
void load_common_player_motion_once(void);
void CharModel_EnsureSlot(s32 slot, DrawObjFull *obj);
s32 Npc_PlaceFromScenario(void);
void Players_RoomStart(void);
void ItemObj_RemakeRoom(void);
void func_003419C0(void);
void func_00652360(void);
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind);
void select_actor_texture_list(DrawObjFull *obj, u8 kind, u8 costume);
void load_character_model(DrawObjFull *obj, u8 kind, u8 costume);
void load_character_motion_set_if_empty(u8 kind);
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj);
void load_room_texture_list(u8 room, u8 a, u8 b);
void load_room_objects(u8 room, u8 a, u8 b);
void load_room_effects(u8 room, u8 a, u8 b);
void room_collision_load_adapter(u8 room, u8 a, u8 b);
void release_motion_store_pairs(void);
void load_slot_character_model(u8 slot, u8 model, u8 a, u8 b);
void release_auxiliary_actor_attachment_slot(u8 i);
extern u8 D_0070E4D1[];
extern u8 D_0070E4D2[];
/* Character slot's model, let go. */
extern u8 D_0070E4D4[]; /* D_0070E4D0.slot */
void destroy_model_nodes_and_parts(Slot1468 *m);
void Talk_ResetTables(void);
void initialize_claim_owner_arrays(void);
void func_0064A530(DrawObjFull *o);
void Character_PoseSkeleton(DrawObjFull *o);

#endif
