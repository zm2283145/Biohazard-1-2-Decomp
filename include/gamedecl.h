#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > gamedecl.h */
#ifndef GAMEDECL_H
#define GAMEDECL_H

/* Outside data and functions that several of GAME.BIN's files use, declared once. The files that declare one of
   these differently keep their own declaration (the difference is in the bytes they compile to). */

#include "uiscreen.h"
#include "common.h"
#include "boot_info.h"
#include "model.h"

/* Data, by address. */
extern f32 D_00239CA8;   /* 0.001 */
extern f32 kOneTenth;   /* 0.1 */
extern f32 D_00239D30;   /* 2 pi */
extern f32 kTwoPi;   /* 2 pi */
extern Vec3 gGuardAheadDir;   /* (0, 0, 1): straight ahead, turned to the hitter's heading by Char_GuardBlockFrontHit */
extern f32 kEpsilon;   /* how close to the axis counts as on it */
extern u8 D_0023A8F0[];   /* per door type: its first message */
#ifdef D_0023AE88_IS_ARRAY
extern s32 D_0023AE88[];    /* match: the original reads it here by its full address */
#else
extern s32 D_0023AE88;
#endif
extern s16 D_0023BB94;
extern s16 D_0023BB98;
extern s16 gMsgQueueWritePos;   /* a queue's read and write positions */
extern s16 gMsgQueueReadPos;
extern s16 gFreeZoneCount;   /* how many */
extern s16 D_0023BD94;   /* how many */
extern s16 gFreeShotCount;   /* shots free */
extern s16 D_0023BDB0;   /* how many */
extern s16 D_0023BDBC;   /* effect parts free */
extern s16 D_0023BDC0;   /* free */
extern s16 D_0023BDCC[2];   /* objects in each list */
extern s16 D_0023BDEC;   /* free */
extern s16 D_0023BDFC;   /* free */
extern s16 D_0023BE08;
extern s32 gObjectTriCount;   /* the objects' triangles in use */
extern s32 gNavNodeCount;   /* nodes */
extern s8 gGridHasFloors;   /* (the objects' grid has floors) */
extern s8 gRoomObjectsPlaced;   /* objects placed */
extern s8 D_0023BF54;   /* objects placed */
extern s32 D_0023BF5C;
extern u8 *D_0023BFC4;   /* the room's */
extern u8 D_002F88D0[];
extern s8 D_003062BD[];   /* the set in use (-1: none) */
extern f32 gCameraPos[3];   /* the camera */
extern u8 gOptionsHalfRate[];
extern u16 gOptionsScenario[];   /* the scenario */
extern u32 D_0048FFF4[];   /* the global event flags */
extern u8 D_00341EB0[];   /* the things' draw function */
extern u8 D_0036397C[];
extern u8 gItemCursor[0x10];
extern s32 D_003AEF6C[];
extern u8 D_00476DC5[];   /* per player */
extern s32 gScriptGlobalMask[];
extern u8 D_0048AEA0[];
extern u8 D_0048AEA9[];   /* (in gWorldState) how many of ids are set */
extern u8 gRoomVariant[];
extern u16 gRoomState[][6];   /* per room: [0] open, [1] seen, [2] locked, [3] ..., [5] ... */
extern u32 gEnemyGroupsGone[];
extern u8 gEventFlagOwners[];   /* per event flag: who set it + 1 */
extern s8 D_0048BF50[];
extern u8 gGamePlayerNo[];   /* our player number */
extern u8 D_0048BF7E[];
extern u8 gGameTimeF[];   /* counts frames */
extern u8 gGameDifficulty[];   /* the difficulty */
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004BBA40[];
extern u8 gEffectMasks[];   /* per effect: its mask */
extern u32 gVirusMax[];   /* per character: the virus count that is 100% */
extern f32 gCharacterScales[][3];   /* per character: its size */
extern s32 gObjectTriList[];   /* the objects' triangles */
extern u8 D_0070F8B0[0x848];   /* (the map marks) */
extern s8 gItemTypeById[600];
extern u32 gTimerRunningBits[];   /* the timers running (a bit each) */
extern u8 D_0071A005[];
extern s16 D_0071A006[];
extern u8 D_0071A074[];
extern u8 gEnemySetsDead[];

/* Functions, by address. */
s32 flFileRead(const char *name, void *buf, s32 size);
f32 flConvertStoR(u32 a);
f32 flArcTan2(f32 y, f32 x);
f32 flCos(f32 x);
s32 find_and_clear_animation_track_links(FlBone *anim, u16 layer);
void flReloadTexture(s32 n, u32 *tex);
s32 read_room_file(const char *name, void *buf);
void stop_three_stream_channels(void);
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid);
u16 random_number(s32 n);
void set_blend_mode(s32 a, s32 b);
void route_session_op_810AC0_or_812B80(void);
s32 is_session_up(void);
void route_session_op_two_zero_args(u8 player);
void announce_own_player_left_room(s32 player);
s32 test_first_room_owner_by_session_mode(s32 player);
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos);
void select_font6_reset_text_workspace(void);
void clear_message_queue(void);
s32 disabled_feature_query_zero(s32 flag);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void stop_pad0_vibration(void);
void start_pad0_vibration(s32 arg);
s32 LevelFade_FromColour(s16 frames, u32 color);
void Backdrop_Init(u32 color);
void Backdrop_UpdateColour(void);
void AreaFade_Start(s32 a);
void release_assets_by_key_range(s32 first, s32 n);
void load_single_player_script(void);
void load_scenario_dm_event_file(s32 mode);
void decode_npc_set_file_to_spawns(void);
void Mtx_RotAngles();
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);
f32 Math_SafeSqrt(f32 x);   /* square root */
void MessageScreen_Start(void);
void MessageScreen_StartForMessage(void);
void Camera_SetDefaults(void);
void Camera_SendToRenderer(void);
void Players_PoseSkeletons(void);
void Npcs_PoseSkeletons(void);
void Enemies_PoseSkeletons(void);
void Movie_SetFullScreenVram(void);
void Log_EventRecordWithValues();
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
void Actor_StartDoorModelProgram(void *actor, u8 model);
s32 Map_IsLevelShown(s32 n);
void RoomCounter_Decrease(u8 room, u8 bit, s32 value);
s32 Task_Free(void *t);
void func_005437C0(void);
void *create_callback_task(void *owner, void *fn);
void run_four_active_large_callbacks(void);
void Grid_ConstrainMove(f32 *to, f32 *from, f32 *out);
void ItemActor_ResetPool(void);
void func_00566D90(void);
void ItemSlot_ClearAllReservations(void);
void ItemSlot_PutAway(u8 slot);
void ItemSlot_UseUp(u8 slot);
s8 ItemSlot_GetWeapon(u8 item);
void Job_Unhook(s32 i);
void RoomCamera_UpdateOverride(void);
void RoomCam_ChooseAndUpdate(void);
void MsgCam_UpdateKeys(void);
void Room_UpdateDoorsAndSwitches(void);
void Attacks_UpdateInProgress(void);
void Effect_SpawnGlint(f32 *pos, s16 *wait);
void Msg_TickCue(void);
void ItemMenu_CloseStatus(void);
void GamePhase_Playing(void);
f32 Coll_GetFloorSubKind(const f32 *p, u8 *sub, s32 want);
s32 Coll_SweepSphereContacts(f32 *from, f32 *to, f32 *n, f32 r, f32 *push, f32 *q,
        u32 mask, u32 mask2, s32 thing);
void func_005E8600(void);
void Nav_ResetNodes(void);   /* (game/rooms/rooms.c) clears the nodes */
void Player_ForceDead(s32 a);
void Players_Update(void);
void Players_AfterUpdate(void);
#ifdef ROOM_ACTOR_ID_IS_INT
void Room_RegisterActor(u8 type, s32 id);     /* match: the id goes unextended */
#else
void Room_RegisterActor(u8 type, s16 id);
#endif
void Claim_SendChanges(void);
void clear_room_queue_counts(void);
void invalidate_registry_owner(u8 player);
void Npcs_RunFrame(void);
void Actors_UpdateInOurRoom(void);
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z);
void Script_SkipFalseIf(void);
void Grid_LoadPlacements(void);
void Grid_BuildGrid(void);
void Grid_BuildBlockedGrid(void);
void Grid_MoveChar(s8 now, s8 prev);
s8 Grid_AtCell(s8 x, s8 z);
f32 Grid_GetLift(u8 area);
void RoomLight_SetCurrent(u8 kind);
void Switch_StartFromZone(u8 n);
void Talk_Update(void);
void set_or_clear_auxiliary_spk_bit(s32 n, s32 on);
void Enemy_EmptyPool(void);
void Placement_LoadEnemyList(void);
void Placement_CreateRoomEnemies(void);
void Enemy_UpdateAll(void);
void Rel_UpdateAll(void);
void MenuPage_SetShown(s32 a);
void load_door_records(void);
void load_item_message_files(s32 a);
s32 func_006AC490(void);
void gameplay_ui_update_dispatch(void);
void show_virus_meter(void);
void Menu_Open();
void Ingame_StartDrawing(void);
void Effect_UpdateAll(void);
s32 flFileLength(const char *name);
void flCompact(void);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flGetMotionSetTime(s32 motion);
void flSndAllStop(void);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 is_session_offline(void);
void load_room_script(void);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
s32 rescache_lookup_current(s32 id);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > gamedecl.h */
#ifndef GAMEDECL_H
#define GAMEDECL_H

/* Outside data and functions that several of GAME.BIN's files use, declared once. The files that declare one of
   these differently keep their own declaration (the difference is in the bytes they compile to). */

#include "uiscreen.h"
#include "common.h"
#include "boot_info.h"
#include "model.h"

/* Data, by address. */
extern f32 D_00239CA8;   /* 0.001 */
extern f32 D_00239CD0;   /* 0.1 */
extern f32 D_00239D30;   /* 2 pi */
extern f32 kTwoPi;   /* 2 pi */
extern Vec3 gGuardAheadDir;   /* (0, 0, 1): straight ahead, turned to the hitter's heading by Char_GuardBlockFrontHit */
extern f32 D_00239E88;   /* how func_001149C8 to the axis counts as on it */
extern u8 D_0023A8F0[];   /* per door type: its first message */
#ifdef D_0023AE88_IS_ARRAY
extern s32 D_0023AE88[];    /* match: the original reads it here by its full address */
#else
extern s32 D_0023AE88;
#endif
extern s16 D_0023BB94;
extern s16 D_0023BB98;
extern s16 gMsgQueueWritePos;   /* a queue's read and write positions */
extern s16 gMsgQueueReadPos;
extern s16 gFreeZoneCount;   /* how many */
extern s16 D_0023BD94;   /* how many */
extern s16 gFreeShotCount;   /* shots free */
extern s16 D_0023BDB0;   /* how many */
extern s16 D_0023BDBC;   /* effect parts free */
extern s16 D_0023BDC0;   /* free */
extern s16 D_0023BDCC[2];   /* objects in each list */
extern s16 D_0023BDEC;   /* free */
extern s16 D_0023BDFC;   /* free */
extern s16 D_0023BE08;
extern s32 D_0023BEC4;   /* the objects' triangles in use */
extern s32 gNavNodeCount;   /* nodes */
extern s8 gGridHasFloors;   /* (the objects' grid has floors) */
extern s8 gRoomObjectsPlaced;   /* objects placed */
extern s8 D_0023BF54;   /* objects placed */
extern s32 D_0023BF5C;
extern u8 *D_0023BFC4;   /* the room's */
extern u8 D_002F88D0[];
extern s8 D_003062BD[];   /* the set in use (-1: none) */
extern f32 gCameraPos[3];   /* the camera */
extern u8 gOptionsHalfRate[];
extern u16 gOptionsScenario[];   /* the scenario */
extern u32 D_0048FFF4[];   /* the global event flags */
extern u8 D_00341EB0[];   /* the things' draw function */
extern u8 D_0036397C[];
extern u8 D_00389740[0x10];
extern s32 D_003AEF6C[];
extern u8 D_00476DC5[];   /* per player */
extern s32 gScriptGlobalMask[];
extern u8 D_0048AEA0[];
extern u8 D_0048AEA9[];   /* (in D_0048AC10) how many of ids are set */
extern u8 gRoomVariant[];
extern u16 gRoomState[][6];   /* per room: [0] open, [1] seen, [2] locked, [3] ..., [5] ... */
extern u32 D_0048BBC0[];
extern u8 gEventFlagOwners[];   /* per event flag: who set it + 1 */
extern s8 D_0048BF50[];
extern u8 gGamePlayerNo[];   /* our player number */
extern u8 D_0048BF7E[];
extern u8 D_0048BF93[];   /* counts frames */
extern u8 gGameDifficulty[];   /* the difficulty */
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004BBA40[];
extern u8 gEffectMasks[];   /* per effect: its mask */
extern u32 gVirusMax[];   /* per character: the virus count that is 100% */
extern f32 gCharacterScales[][3];   /* per character: its size */
extern s32 D_0070E6D0[];   /* the objects' triangles */
extern u8 D_0070F8B0[0x848];   /* (the map marks) */
extern s8 gItemTypeById[600];
extern u32 D_00719628[];   /* the timers running (a bit each) */
extern u8 D_0071A005[];
extern s16 D_0071A006[];
extern u8 D_0071A074[];
extern u8 gEnemySetsDead[];

/* Functions, by address. */
s32 flFileRead(const char *name, void *buf, s32 size);
f32 flConvertStoR(u32 a);
f32 flArcTan2(f32 y, f32 x);
f32 flCos(f32 x);
s32 find_and_clear_animation_track_links(FlBone *anim, u16 layer);
void flReloadTexture(s32 n, u32 *tex);
s32 read_room_file(const char *name, void *buf);
void stop_three_stream_channels(void);
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid);
u16 random_number(s32 n);
void set_blend_mode(s32 a, s32 b);
void route_session_op_810AC0_or_812B80(void);
s32 is_session_up(void);
void route_session_op_two_zero_args(u8 player);
void announce_own_player_left_room(s32 player);
s32 test_first_room_owner_by_session_mode(s32 player);
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos);
void select_font6_reset_text_workspace(void);
void clear_message_queue(void);
s32 disabled_feature_query_zero(s32 flag);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void stop_pad0_vibration(void);
void start_pad0_vibration(s32 arg);
s32 LevelFade_FromColour(s16 frames, u32 color);
void Backdrop_Init(u32 color);
void Backdrop_UpdateColour(void);
void AreaFade_Start(s32 a);
void release_assets_by_key_range(s32 first, s32 n);
void load_single_player_script(void);
void load_scenario_dm_event_file(s32 mode);
void decode_npc_set_file_to_spawns(void);
void Mtx_RotAngles();
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);
f32 Math_SafeSqrt(f32 x);   /* square root */
void func_00341B20(void);
void func_00341B50(void);
void Camera_SetDefaults(void);
void Camera_SendToRenderer(void);
void Players_PoseSkeletons(void);
void Npcs_PoseSkeletons(void);
void Enemies_PoseSkeletons(void);
void Movie_SetFullScreenVram(void);
void Log_EventRecordWithValues();
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
void Actor_StartDoorModelProgram(void *actor, u8 model);
s32 Map_IsLevelShown(s32 n);
void RoomCounter_Decrease(u8 room, u8 bit, s32 value);
s32 Task_Free(void *t);
void func_005437C0(void);
void *create_callback_task(void *owner, void *fn);
void run_four_active_large_callbacks(void);
void Grid_ConstrainMove(f32 *to, f32 *from, f32 *out);
void func_00560880(void);
void func_00566D90(void);
void ItemSlot_ClearAllReservations(void);
void ItemSlot_PutAway(u8 slot);
void ItemSlot_UseUp(u8 slot);
s8 func_00584800(u8 item);
void Job_Unhook(s32 i);
void RoomCamera_UpdateOverride(void);
void RoomCam_Choose(void);
void MsgCam_UpdateKeys(void);
void apply_model_style_override_and_advance_interaction_records_candidate(void);
void service_linked_contact_packets_dispatch(void);
void spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(f32 *pos, s16 *wait);
void Msg_TickCue(void);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void GamePhase_Playing(void);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
s32 query_swept_sphere_grid_and_collect_contacts_candidate(f32 *from, f32 *to, f32 *n, f32 r, f32 *push, f32 *q,
        u32 mask, u32 mask2, s32 thing);
void func_005E8600(void);
void reset_runtime_route_point_records_and_count_candidate(void);   /* (game/rooms/rooms.c) clears the nodes */
void Player_ForceDead(s32 a);
void Players_Update(void);
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
#ifdef ROOM_ACTOR_ID_IS_INT
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s32 id);     /* match: the id goes unextended */
#else
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id);
#endif
void service_room_entity_owner_changes_and_flush_queued_payloads(void);
void reset_room_entity_payload_and_owner_change_queue_counts(void);
void invalidate_registry_owner(u8 player);
void func_00651340(void);
void func_00651660(void);
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z);
void Script_SkipFalseIf(void);
void Grid_LoadPlacements(void);
void Grid_BuildGrid(void);
void RoomObj_BuildBlockedGrid(void);
void Grid_MoveChar(s8 now, s8 prev);
s8 Grid_AtCell(s8 x, s8 z);
f32 Grid_GetLift(u8 area);
void RoomLight_SetCurrent(u8 kind);
void commit_admitted_scene_program_terminal_first_segment_matrix_candidate(u8 n);
void Talk_Update(void);
void set_or_clear_auxiliary_spk_bit(s32 n, s32 on);
void func_00687E90(void);
void load_scenario_emd_records_and_expand_selected_spawn_group_candidate(void);
void Placement_CreateRoomEnemies(void);
void func_006897A0(void);
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void);
void set_item_icon_drawing(s32 a);
void load_door_records(void);
void load_item_message_files(s32 a);
s32 func_006AC490(void);
void gameplay_ui_update_dispatch(void);
void show_virus_meter(void);
void func_006AE420(s32 mode, u8 player);
void AdxDelete__Fv(void);
void Effect_UpdateAll(void);
s32 flFileLength(const char *name);
void flCompact(void);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flGetMotionSetTime(s32 motion);
void flSndAllStop(void);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 is_session_offline(void);
void load_room_script(void);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
s32 rescache_lookup_current(s32 id);

#endif

#else
#ifndef GAMEDECL_H
#define GAMEDECL_H

/* Outside data and functions that several of GAME.BIN's files use, declared once. The files that declare one of
   these differently keep their own declaration (the difference is in the bytes they compile to). */

#include "uiscreen.h"
#include "common.h"

/* Data, by address. */
extern f32 D_00239CA8;   /* 0.001 */
extern f32 D_00239CD0;   /* 0.1 */
extern f32 D_00239D30;   /* 2 pi */
extern f32 kTwoPi;   /* 2 pi */
extern Vec3 gGuardAheadDir;   /* (0, 0, 1): straight ahead, turned to the hitter's heading by Char_GuardBlockFrontHit */
extern f32 D_00239E88;   /* how close to the axis counts as on it */
extern u8 D_0023A8F0[];   /* per door type: its first message */
#ifdef D_0023AE88_IS_ARRAY
extern s32 D_0023AE88[];    /* match: the original reads it here by its full address */
#else
extern s32 D_0023AE88;
#endif
extern s16 D_0023BB94;
extern s16 D_0023BB98;
extern s16 gMsgQueueWritePos;   /* (pools.c) a queue's read and write positions */
extern s16 gMsgQueueReadPos;
extern s16 gFreeZoneCount;   /* how many */
extern s16 D_0023BD94;   /* how many */
extern s16 gFreeShotCount;   /* shots free */
extern s16 D_0023BDB0;   /* how many */
extern s16 D_0023BDBC;   /* effect parts free */
extern s16 D_0023BDC0;   /* free */
extern s16 D_0023BDCC[2];   /* objects in each list */
extern s16 D_0023BDEC;   /* free */
extern s16 D_0023BDFC;   /* free */
extern s16 D_0023BE08;
extern s32 D_0023BEC4;   /* the objects' triangles in use */
extern s32 gNavNodeCount;   /* nodes */
extern s8 D_0023BF48;   /* (the objects' grid has floors) */
extern s8 gRoomObjectsPlaced;   /* objects placed */
extern s8 D_0023BF54;   /* objects placed */
extern s32 D_0023BF5C;
extern u8 *D_0023BFC4;   /* the room's */
extern u8 gBootInfo[0x30];   /* how the game was started (title.c) */
extern u8 D_002F88D0[];
extern s8 D_003062BD[];   /* the set in use (-1: none) */
extern f32 gCameraPos[3];   /* the camera */
extern u8 gOptionsHalfRate[];
extern u16 gOptionsScenario[];   /* the scenario */
extern u32 D_0048FFF4[];   /* the global event flags */
extern u8 D_00341EB0[];   /* the things' draw function */
extern u8 D_0036397C[];
extern u8 D_00389740[0x10];
extern s32 D_003AEF6C[];
extern u8 D_00476DC5[];   /* per player */
extern s32 gScriptGlobalMask[];
extern u8 D_0048AEA0[];
extern u8 D_0048AEA9[];   /* (in D_0048AC10) how many of ids are set */
extern u8 gRoomVariant[];
extern u16 gRoomState[][6];   /* per room: [0] open, [1] seen, [2] locked, [3] ..., [5] ... */
extern u32 D_0048BBC0[];
extern u8 gEventFlagOwners[];   /* per event flag: who set it + 1 */
extern s8 D_0048BF50[];
extern u8 gGamePlayerNo[];   /* our player number */
extern u8 D_0048BF7E[];
extern u8 D_0048BF93[];   /* counts frames */
extern u8 gGameDifficulty[];   /* the difficulty */
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004BBA40[];
extern u8 gEffectMasks[];   /* per effect: its mask */
extern u32 gVirusMax[];   /* per character: the virus count that is 100% */
extern f32 gCharacterScales[][3];   /* per character: its size */
extern s32 D_0070E6D0[];   /* the objects' triangles (collgrid.c) */
extern u8 D_0070F8B0[0x848];   /* (the map marks) */
extern s8 gItemTypeById[600];
extern u32 D_00719628[];   /* the timers running (a bit each) */
extern u8 D_0071A005[];
extern s16 D_0071A006[];
extern u8 D_0071A074[];
extern u8 gEnemySetsDead[];

/* Functions, by address. */
s32 flFileRead(const char *name, void *buf, s32 size);
f32 flConvertStoR(u32 a);
f32 flArcTan2(f32 y, f32 x);
f32 flCos(f32 x);
void find_and_clear_animation_track_links(void *anim, u16 layer);
void flReloadTexture(s32 n, u32 *tex);
s32 read_room_file(const char *name, void *buf);
void stop_three_stream_channels(void);
void prepare_stream_channel_afs_start(s32 n, s32 byId, s32 file, s32 ptid);
u16 random_number(s32 n);
void set_blend_mode(s32 a, s32 b);
void route_session_op_810AC0_or_812B80(void);
s32 is_session_up(void);
void route_session_op_two_zero_args(u8 player);
void announce_own_player_left_room(s32 player);
s32 test_first_room_owner_by_session_mode(u8 player);
s32 DrawCb_AddByCameraDistance(void *fn, void *arg, f32 *pos);
void select_font6_reset_text_workspace(void);
void clear_message_queue(void);
s32 disabled_feature_query_zero(s32 flag);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void stop_pad0_vibration(void);
void start_pad0_vibration(s32 arg);
s32 LevelFade_FromColour(s16 frames, u32 color);
void Backdrop_Init(u32 color);
void Backdrop_UpdateColour(void);
void AreaFade_Start(s32 a);
void release_assets_by_key_range(s32 first, s32 n);
void load_single_player_script(void);
void load_scenario_dm_event_file(s32 mode);
void decode_npc_set_file_to_spawns(void);
void Mtx_RotAngles();
void Vec3_AddScaledDirection(f32 s, const f32 *dir, const f32 *p, f32 *out);
f32 Math_SafeSqrt(f32 x);   /* square root */
void func_00341B20(void);
void func_00341B50(void);
void Camera_SetDefaults(void);
void Camera_SendToRenderer(void);
void Players_PoseSkeletons(void);
void Npcs_PoseSkeletons(void);
void Enemies_PoseSkeletons(void);
void func_003478F0(void);
void Log_EventRecordWithValues();
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
void Actor_StartDoorModelProgram(void *actor, u8 model);
s32 Map_IsLevelShown(s32 n);
void RoomCounter_Decrease(u8 room, u8 bit, s32 value);
s32 Task_Free(void *t);
void func_005437C0(void);
void *create_callback_task(void *owner, void *fn);
void run_four_active_large_callbacks(void);
void constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate(f32 *to, f32 *from, f32 *out);
void func_00560880(void);
void func_00566D90(void);
void ItemSlot_ClearAllReservations(void);
void ItemSlot_PutAway(u8 slot);
void ItemSlot_UseUp(u8 slot);
s8 func_00584800(u8 item);
void Job_Unhook(s32 i);
void RoomCamera_UpdateOverride(void);
void RoomCam_Choose(void);
void MsgCam_UpdateKeys(void);
void apply_model_style_override_and_advance_interaction_records_candidate(void);
void service_linked_contact_packets_dispatch(void);
void spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(f32 *pos, s16 *wait);
void Msg_TickCue(void);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void GamePhase_Playing(void);
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);
s32 query_swept_sphere_grid_and_collect_contacts_candidate(f32 *from, f32 *to, f32 *n, f32 r, f32 *push, f32 *q, u32 mask, u32 mask2, s32 thing);
void func_005E8600(void);
void reset_runtime_route_point_records_and_count_candidate(void);   /* (pools.c) clears the nodes */
void force_player_terminal_state(s32 a);
void Players_Update(void);
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
#ifdef ROOM_ENTITY_ID_IS_INT
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s32 id);     /* match: the id goes unextended */
#else
void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id);
#endif
void service_room_entity_owner_changes_and_flush_queued_payloads(void);
void reset_room_entity_payload_and_owner_change_queue_counts(void);
void invalidate_registry_owner(u8 player);
void func_00651340(void);
void func_00651660(void);
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z);
void Script_SkipFalseIf(void);
void RoomObj_LoadPlacements(void);
void RoomObj_BuildGrid(void);
void RoomObj_BuildBlockedGrid(void);
void RoomObj_MoveChar(s8 now, s8 prev);
s8 RoomObj_AtCell(s8 x, s8 z);
f32 RoomObj_GetLift(u8 area);
void RoomLight_SetCurrent(u8 kind);
void commit_admitted_scene_program_terminal_first_segment_matrix_candidate(u8 n);
void Talk_Update(void);
void set_or_clear_auxiliary_spk_bit(s32 n, s32 on);
void func_00687E90(void);
void load_scenario_emd_records_and_expand_selected_spawn_group_candidate(void);
void Placement_CreateRoomEnemies(void);
void func_006897A0(void);
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void);
void set_item_icon_drawing(s32 a);
void load_door_records(void);
void load_item_message_files(s32 a);
s32 func_006AC490(void);
void gameplay_ui_update_dispatch(void);
void show_virus_meter(void);
void func_006AE420(s32 mode, u8 player);
void AdxDelete__Fv(void);
void Effect_UpdateAll(void);
s32 flFileLength(const char *name);
void flCompact(void);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flGetMotionSetTime(s32 motion);
void flSndAllStop(void);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 is_session_offline(void);
void load_room_script(void);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
s32 rescache_lookup_current(s32 id);

#endif

#endif
