#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > game_setup.h */
#ifndef GAME_SETUP_H
#define GAME_SETUP_H

#include "common.h"
#include "object.h"

/* Starting a game, loading a scenario and a room, and leaving a room (src/game/game_flow/game_setup/). */
void Game_ClearAllSubsystems(void);
void Game_InitSession(void);
void Players_SetUpFromBootInfo(void);
void Scenario_LoadData(void);
void Scenario_LoadAllResources(void);
void Scenario_LoadPlayerAndRoomAssets(void);
void Loading_ShowStatusOnce(void);
void Effects_LoadTextureLists(void);
void Room_ReloadResources(void);
void Room_FinishLoading(void);
void func_005BA2B0(void);
void func_005BB110(s32 mode, s32 a);
void Room_ClearForLeaving(void);
void Room_ReleaseModels(void);
void Room_ReleaseSpecialModels(void);
void Npcs_ReleaseModels(s32 keepOne);
void Players_RunTransition(void);
void Players_FinishFaces(void);

/* Functions and data of other parts that several of these files use. */
extern DrawObjFull gPlayers[];
extern u32 gCharacterCount;          /* how many players the game has */
void Players_AssignPads(void);
void Players_ResetAllProgress(void);
void Script_RunRoomRoutine1(void);
void Prompt_CachePromptStrings(void);
void load_scenario_message_binary(void);
void load_scenario_rtp_route_buffer(void);
void load_scenario_enemy_placement_epp(void);
s32 read_vblank_counter(void);
void func_006BA8C0(void);
s32 get_session_mode_byte(void);
s32 is_session_submode_1_or_2(void);
void NpcPool_Clear(void);
void set_background_colour(s32 i);
void Shot_ResetPool(void);
void SoundSlot_ResetPool(void);
void Zone_ResetPool(void);
void Room_ClearWork(void);
void init_in_game_menu(void);
void Effect_ResetPool(void);
void Task_ResetPool(void);
void Job_ClearLargeRecords(void);
void Room_LoadResourcesIfChanged(u8 room, u8 a, u8 b);
void Char_ClearRequestsAndPushWalls(void);
void Scenario_StartRenderWorkers(void);
void trim_model_part_arena_tail(void);
extern void (*D_006D8A70[16])(void);
s32 sprintf(char *buf, const char *fmt, ...);
void Char_SetupLegIk();
s32 start_named_AFS_member(s32 n, const char *name);
void Char_BindFaceMotionSlot(void *o, u16 a, u16 b, u16 c);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > game_setup.h */
#ifndef GAME_SETUP_H
#define GAME_SETUP_H

#include "common.h"
#include "object.h"

/* Starting a game, loading a scenario and a room, and leaving a room (src/game/game_flow/game_setup/). */
void Game_ClearAllSubsystems(void);
void Game_InitSession(void);
void Players_SetUpFromBootInfo(void);
void Scenario_LoadData(void);
void Scenario_LoadAllResources(void);
void Scenario_LoadPlayerAndRoomAssets(void);
void Loading_ShowStatusOnce(void);
void Effects_LoadTextureLists(void);
void Room_ReloadResources(void);
void Room_FinishLoading(void);
void func_005BA2B0(void);
void func_005BB110(s32 mode, s32 a);
void Room_ClearForLeaving(void);
void Room_ReleaseModels(void);
void Room_ReleaseSpecialModels(void);
void Npcs_ReleaseModels(s32 keepOne);
void Players_RunTransition(void);
void Players_FinishFaces(void);

/* Functions and data of other parts that several of these files use. */
extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;          /* how many players the game has */
void func_001AFBB0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void Script_RunRoomRoutine1(void);
void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void);
void load_scenario_message_binary(void);
void load_scenario_rtp_route_buffer(void);
void load_scenario_enemy_placement_epp(void);
s32 read_vblank_counter(void);
void func_006BA8C0(void);
s32 get_session_mode_byte(void);
s32 is_session_submode_1_or_2(void);
void func_00651040(void);
void set_background_colour(s32 i);
void Shot_ResetPool(void);
void SoundSlot_ResetPool(void);
void Zone_ResetPool(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void init_in_game_menu(void);
void Effect_ResetPool(void);
void Task_ResetPool(void);
void Job_ClearLargeRecords(void);
void Room_LoadResourcesIfChanged(u8 room, u8 a, u8 b);
void Char_ClearRequestsAndPushWalls(void);
void initialize_scene_texture_color_and_render_program_workers_candidate(void);
void trim_model_part_arena_tail(void);
extern void (*D_006D8A70[16])(void);
s32 sprintf(char *buf, const char *fmt, ...);
void func_005A5FC0();
s32 start_named_AFS_member(s32 n, const char *name);
void Char_BindFaceMotionSlot(void *o, u16 a, u16 b, u16 c);

#endif

#else
#ifndef GAME_SETUP_H
#define GAME_SETUP_H

#include "common.h"
#include "object.h"

/* Starting a game, loading a scenario and a room, and leaving a room (src/game/game_flow/game_setup/). */
void Game_ClearAllSubsystems(void);
void Game_InitSession(void);
void Players_SetUpFromBootInfo(void);
void Scenario_LoadData(void);
void Scenario_LoadAllResources(void);
void Scenario_LoadPlayerAndRoomAssets(void);
void Loading_ShowStatusOnce(void);
void Effects_LoadTextureLists(void);
void Room_ReloadResources(void);
void Room_FinishLoading(void);
void func_005BA2B0(void);
void func_005BB110(s32 mode, s32 a);
void Room_ClearForLeaving(void);
void Room_ReleaseModels(void);
void Room_ReleaseSpecialModels(void);
void Npcs_ReleaseModels(s32 keepOne);
void Players_RunTransition(void);
void Players_FinishFaces(void);

/* Functions and data of other parts that several of these files use. */
extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;          /* how many players the game has */
void func_001AFBB0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void Script_RunRoomRoutine1(void);
void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void);
void load_scenario_message_binary(void);
void load_scenario_rtp_route_buffer(void);
void load_scenario_enemy_placement_epp(void);
void read_vblank_counter(void);
void func_006BA8C0(void);
s32 get_session_mode_byte(void);
s32 is_session_submode_1_or_2(void);
void func_00651040(void);
void set_background_colour(s32 i);
void Shot_ResetPool(void);
void SoundSlot_ResetPool(void);
void Zone_ResetPool(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void init_in_game_menu(void);
void Effect_ResetPool(void);
void Task_ResetPool(void);
void Job_ClearLargeRecords(void);
void Room_LoadResourcesIfChanged(u8 room, u8 a, u8 b);
void Char_ClearRequestsAndPushWalls(void);
void initialize_scene_texture_color_and_render_program_workers_candidate(void);
void trim_model_part_arena_tail(void);
extern void (*D_006D8A70[16])(void);
s32 sprintf(char *buf, const char *fmt, ...);
void func_005A5FC0(void *o);
void start_named_AFS_member(s32 n, const char *name);
void Char_BindFaceMotionSlot(void *o, u16 a, u8 b, u16 c);

#endif

#endif
