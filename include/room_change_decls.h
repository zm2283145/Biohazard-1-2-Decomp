#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > room_change_decls.h */
#ifndef ROOM_CHANGE_DECLS_H
#define ROOM_CHANGE_DECLS_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

extern s32 D_0023BE98;
extern DrawObjFull gPlayers[];
extern u32 *gResultWork;
extern s8 D_0048BF88[];
extern u8 D_0035FFFB[];         /* (the next room's) */
extern u8 D_0035FFFF[];
void set_background_colour(s32 i);
void Room_ClearWork(void);
void Effect_ResetPool(void);
void route_session_op_810200_or_811DE0(void);
void route_session_op_810840_or_812920(void);
void advance_queued_text_lifetimes(void);
void GamePhase_LeaveGame(void);
void GamePhase_ReturnToRoom(void);
void GamePhase_ChangeRoom(void);
void GamePhase_BeforeOnlineWait(void);
void GamePhase_WaitForExitRequest(void);
void GamePhase_WaitForOnlinePlayers(void);
void func_005CECA0(void);
void GamePhase_ShowResults(void);
void GamePhase_ScenarioIntro(void);
void func_001B69A0();
void set_session_byte_3243CD(void);
void Game_InitSession(void);
void Scenario_LoadData(void);
void Scenario_LoadAllResources(void);
void restore_saved_players(void);
#include "capcom/render_state.h" /* flSetRenderState */
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);
void close_sound_bank_loader(void);
void RoomSounds_EndAndClear(void);
void configure_stream_channel_level_ramp(s32 n, s32 a, s32 b);
s32 LevelFade_ToColour(s16 frames, u32 color);
void run_pending_player_resets(void);
s32 LevelFade_IsDone(void);
s32 pause_ADXT_channel(s32 n);
s32 stop_stream_channel(s32 n);
void Game_UpdateFrame(void);
void func_00348DA0(void);
s32 func_005BDA70(void);
void MsgPlay_UpdateActors(u8 a);
void Face_UpdateMotion(void);
void Players_RunTransition(void);
void Players_FinishFaces(void);
void Actor_UpdateActiveBank(void);
void MsgPlay_End(void);
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);
void release_motion_family0(void);
void Room_Reload(void);
void Room_ReloadResources(void);
void Room_FinishLoading(void);
void Room_ClearForLeaving(void);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > room_change_decls.h */
#ifndef ROOM_CHANGE_DECLS_H
#define ROOM_CHANGE_DECLS_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

extern s32 D_0023BE98;
extern DrawObjFull gPlayers[];
extern u32 *gResultWork;
extern s8 D_0048BF88[];
extern u8 D_0035FFFB[];         /* (the next room's) */
extern u8 D_0035FFFF[];
void set_background_colour(s32 i);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void Effect_ResetPool(void);
void route_session_op_810200_or_811DE0(void);
void route_session_op_810840_or_812920(void);
void advance_queued_text_lifetimes(void);
void GamePhase_LeaveGame(void);
void GamePhase_ReturnToRoom(void);
void GamePhase_ChangeRoom(void);
void GamePhase_BeforeOnlineWait(void);
void GamePhase_WaitForExitRequest(void);
void GamePhase_WaitForOnlinePlayers(void);
void func_005CECA0(void);
void GamePhase_ShowResults(void);
void GamePhase_ScenarioIntro(void);
void func_001B69A0();
void set_session_byte_3243CD(void);
void Game_InitSession(void);
void Scenario_LoadData(void);
void Scenario_LoadAllResources(void);
void restore_saved_players(void);
#include "capcom/render_state.h" /* flSetRenderState */
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);
void close_sound_bank_loader(void);
void RoomSounds_EndAndClear(void);
void configure_stream_channel_level_ramp(s32 n, s32 a, s32 b);
s32 LevelFade_ToColour(s16 frames, u32 color);
void run_pending_player_resets(void);
s32 LevelFade_IsDone(void);
void pause_ADXT_channel(s32 n);
s32 stop_stream_channel(s32 n);
void Game_UpdateFrame(void);
void func_00348DA0(void);
s32 func_005BDA70(void);
void MsgPlay_UpdateActors(u8 a);
void Face_UpdateMotion(void);
void Players_RunTransition(void);
void Players_FinishFaces(void);
void service_active_category_ten_model_records_in_fixed_sixteen_slot_bank(void);
void MsgPlay_End(void);
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);
void release_motion_family0(void);
void Room_Reload(void);
void Room_ReloadResources(void);
void Room_FinishLoading(void);
void Room_ClearForLeaving(void);

#endif

#else
/* BOTH GAMES | include > room_change_decls.h */
#ifndef ROOM_CHANGE_DECLS_H
#define ROOM_CHANGE_DECLS_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

extern s32 D_0023BE98;
extern DrawObjFull gPlayers[];
extern u32 *gResultWork;
extern s8 D_0048BF88[];
extern u8 D_0035FFFB[];         /* (the next room's) */
extern u8 D_0035FFFF[];
void set_background_colour(s32 i);
void Room_ClearWork(void);
void Effect_ResetPool(void);
void route_session_op_810200_or_811DE0(void);
void route_session_op_810840_or_812920(void);
void advance_queued_text_lifetimes(void);
void GamePhase_LeaveGame(void);
void GamePhase_ReturnToRoom(void);
void GamePhase_ChangeRoom(void);
void GamePhase_BeforeOnlineWait(void);
void GamePhase_WaitForExitRequest(void);
void GamePhase_WaitForOnlinePlayers(void);
void GamePhase_ScenarioEnd(void);
void GamePhase_ShowResults(void);
void GamePhase_ScenarioIntro(void);
void func_001B69A0();
void set_session_byte_3243CD(void);
void Game_InitSession(void);
void Scenario_LoadData(void);
void Scenario_LoadAllResources(void);
void restore_saved_players(void);
void flSetRenderState(int state, u32 value);
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);
void close_sound_bank_loader(void);
void RoomSounds_EndAndClear(void);
void configure_stream_channel_level_ramp(s32 n, s32 a, s32 b);
s32 LevelFade_ToColour(s16 frames, u32 color);
void run_pending_player_resets(void);
s32 LevelFade_IsDone(void);
void pause_ADXT_channel(s32 n);
s32 stop_stream_channel(s32 n);
void Game_UpdateFrame(void);
void func_00348DA0(void);
s32 func_005BDA70(void);
void MsgPlay_UpdateActors(u8 a);
void Face_UpdateMotion(void);
void Players_RunTransition(void);
void Players_FinishFaces(void);
void Actor_UpdateActiveBank(void);
void MsgPlay_End(void);
void CharModel_ClearSlot(s32 slot, DrawObjFull *obj);
void release_motion_family0(void);
void Room_Reload(void);
void Room_ReloadResources(void);
void Room_FinishLoading(void);
void Room_ClearForLeaving(void);

#endif

#endif
