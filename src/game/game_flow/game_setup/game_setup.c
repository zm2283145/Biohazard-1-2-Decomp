// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > game setup > game_setup.c */
/* How a game starts and a room loads: clearing everything for a new game, loading a scenario's data and a room's
   resources, and clearing a room when the players leave it. The messages that play between rooms are in
   game_flow/messages/. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

extern s8 D_0023BE28, D_0023BE29, D_0023BE30, D_0023BE31;
extern u8 gCharacterModelSlots[0xA340];
extern u8 D_003F3090[0xCC10];
extern u8 D_0042A2C0[0x3FC50];
extern u8 D_00469F10[0x6180];
extern u8 D_00389750[0xA048];
#ifdef VERSION_F2
extern u8 D_0039A3D0[0x15A70];
#else
extern u8 D_0039A3D0[0x129B0];
#endif
extern u8 D_004BDA30[0x60];
extern u8 D_004BD990[0xA0];
#ifdef VERSION_F2
extern u8 D_00470090[0x7550];
#else
extern u8 D_00470090[0x6D40];
#endif
extern u8 D_003BB520[0x2090];
extern u8 D_003B9490[0x2090];
extern u8 D_0070E4D0[0x14];
extern u8 *D_006D8630[];
void reset_packet_groups_in_use(void);
void reset_memory_handles_in_use(void);
void func_001B0230(void);
void func_001B02B0(void);
void zero_motion_stores_reset_id_map(void);
void DrawCb_Init(void);
void DrawCb_Reset(void);
void init_cached_render_mode(s32 i);
void clear_room_owned_entity_registry_and_pending_message_buffers(void);
void clear_all_eight_primary_actor_slots_8700_bytes_candidate(void);
void Job_RunAndCleanAll(void);
void func_0067ED70(void);
void RoomSound_ClearData(void);
void func_0067B520(void);
void Crowd_ClearFigures(void);
void clear_single_room_navigation_banks(void);
void clear_sixty_four_auxiliary_actor_persistent_descriptors(void);
void func_00651E10(s32 a);
void Msg_ClearQueue(void);
void clear_all_four_room_sound_work_records(void);
void load_voice_archive_slot(s32 player, u8 kind);
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);
void load_actor_voice_bank_slot4_plus(DrawObjFull *obj);
void initialize_scenario_resource_records_tables_and_actor_grants_candidate(void);
void func_0067B2C0(void);
void func_001D5200(void);
void clear_position_records(void);
void func_0060DE80(void);
void Loading_DrawPictureThrice(void);
void load_effect_texture_list(void);
void load_default_texture_list_at_key_2500(void);
s32 Character_LoadDataBlock(DrawObjFull *o, s8 table, s32 index);
void func_00347580(DrawObjFull *obj, u8 kind);
void load_common_player_motion_once(void);
void load_scenario_motion_table(u8 room);
void load_scenario_effects(void);
void load_room_object_textures(u16 room);
void load_room_object_model(u8 room);
void close_sound_bank_loader(void);
void Script_StartIdleThreads(void);
void refresh_spk_spm_resource_tables(void);
void CharModel_EnsureSlot(s32 slot, DrawObjFull *obj);
void reload_motion_banks_on_room_change(void);
void func_001B1E70(void);
void reconcile_enemy_asset_caches(void);
void load_room_npc_models(void);
void instantiate_enabled_auxiliary_actor_descriptors_for_room_policy(void);
void load_relocate_dispatch_room_sections(void);
void Player_RunPendingInteraction(void);
void Players_RoomStart(void);
void ItemObj_RemakeRoom(void);
void RoomObj_SetUpRoom(void);
void init_room_sound_records_and_cue(void);
void invoke_overlay_810F40_in_mode1(void);
#ifdef VERSION_F2
void mark_room_seen(u16 room);
#else
void mark_room_seen(u16 a);
#endif
void clear_text_queue_and_unregister(void);
void func_003419C0(void);
void Enemy_SaveRoomToSets(void);
void func_00652360(void);
void Room_ReleaseModelsForChange(s32 keep);
void clear_resource_selectors_reset_ids(void);
#ifdef VERSION_F2
void func_1B2B20(void);
void func_006965E0(void);
void func_00662DC0(void);
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void);
void func_006897A0(void);
void Players_RoomStart(void);
void func_00688AE0(void);
void func_00651340(void);
void Players_Update(void);
void Players_PoseSkeletons(void);
void Npcs_PoseSkeletons(void);
void Enemies_PoseSkeletons(void);
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
void func_00651660(void);
void func_34AC40(void);
void func_1B8E30(void);
void flCompact(void);
void load_item_message_files(s32 n);
void func_1DABC0(DrawObjFull *o);
#endif

#ifndef VERSION_F2
u32 D_006D85E0[4] = {
    0x00000123U, 0x00000123U, 0x00000123U, 0x00000123U,
};

u32 D_006D85F0[4] = {
    0x00000101U, 0x00000101U, 0x00000101U, 0x00000101U,
};

u32 D_006D8600[4] = {
    0x00001B02U, 0x00001B02U, 0x00001B02U, 0x00001B02U,
};

u32 D_006D8610[4] = {
    0x0000081CU, 0x0000081CU, 0x0000081CU, 0x0000081CU,
};

u32 D_006D8620[4] = {
    0x00001529U, 0x00001529U, 0x00001529U, 0x00001529U,
};

u8 *D_006D8630[8] = {
    (u8 *)D_006D85F0, (u8 *)D_006D85E0, (u8 *)D_006D8610, (u8 *)D_006D8600, (u8 *)D_006D8620, NULL, NULL, NULL,
};
#endif

/* Empties the game's data tables, clears every subsystem (actors, items, effects, scripts, routes, crowd, sound) and
   sets the three music numbers to -1.
   Both games. */
void Game_ClearAllSubsystems(void) {
    D_0023BE31 = 0;
    D_0023BE30 = 0;
    D_0023BE29 = 0;
    D_0023BE28 = 0;
    memset(gCharacterModelSlots, 0, sizeof(gCharacterModelSlots));
    memset(D_003F3090, 0, sizeof(D_003F3090));
    memset(D_0042A2C0, 0, sizeof(D_0042A2C0));
    memset(D_00469F10, 0, sizeof(D_00469F10));
    memset(D_00389750, 0, sizeof(D_00389750));
    memset(D_0039A3D0, 0, sizeof(D_0039A3D0));
    memset(D_004BDA30, 0, sizeof(D_004BDA30));
    memset(D_004BD990, 0, sizeof(D_004BD990));
    memset(D_00470090, 0, sizeof(D_00470090));
    memset(D_003BB520, 0, sizeof(D_003BB520));
    memset(D_003B9490, 0, sizeof(D_003B9490));
    clear_all_eight_primary_actor_slots_8700_bytes_candidate();
    func_00651040();
    func_00687E90();
    func_00560880();
    Shot_ResetPool();
    SoundSlot_ResetPool();
    Zone_ResetPool();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    init_in_game_menu();
    Effect_ResetPool();
    Task_ResetPool();
    Job_RunAndCleanAll();
    Job_ClearLargeRecords();
    func_0067ED70();
    reset_runtime_route_point_records_and_count_candidate();
    RoomSound_ClearData();
    func_0067B520();
    Crowd_ClearFigures();
    if (is_session_offline() == 1) {
        clear_single_room_navigation_banks();
    }
    clear_sixty_four_auxiliary_actor_persistent_descriptors();
    func_00651E10(0xFF);
    memset(D_0070E4D0, 0xFF, sizeof(D_0070E4D0));
    Msg_ClearQueue();
    clear_all_four_room_sound_work_records();
    gGame.bgm[2] = -1;
    gGame.bgm[1] = -1;
    gGame.bgm[0] = -1;
}

/* Clears the model and motion caches, the scenario and room numbers and the game state, then everything else, as a
   new game needs.
   Both games. */
void func_005BA2B0(void) {
    reset_packet_groups_in_use();
    reset_memory_handles_in_use();
    zero_motion_stores_reset_id_map();
    func_001B0230();
    func_001B02B0();
    DrawCb_Init();
    DrawCb_Reset();
    gOptions.unk18 = 0;
    gOptions.unk19 = 0;
    gOptions.scenario = 0;
    gOptions.room = 0;
    gOptions.roomVariant = 0;
    gOptions.unk20 = 0;
    gOptions.nextRoom = 0;
    gOptions.unk24 = 0;
    gOptions.unk26 = 0;
    gOptions.unk28 = 0;
    gOptions.unk29 = 0;
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    memset(&gGame, 0, 0xD4);
#else
    memset(&gGame, 0, sizeof(gGame));
#endif
    Game_ClearAllSubsystems();
    set_background_colour(0);
    init_cached_render_mode(0);
    flCompact();
    clear_room_owned_entity_registry_and_pending_message_buffers();
}

/* Sets the scenario from the boot information (what the menus chose) and the room to 0.
   Both games. */
void Scenario_SetFromBootInfo(GameState *g) {
    gOptions.room = 0;
    gOptions.scenario = gBootInfo[3];
}

/* NOT USED BY FILE 2: its own is in game/game_flow/game_setup/scenario_load_f2.c. */
/* File 1: loads what a scenario needs before it starts: the players' voices, models and motions, the scenario's
   enemy, route, message and door files and its scripts. File 2 has its own in scenario_load_f2.c.
   File 1 only. */
void Scenario_LoadAllResources(void) {
    s32 i;
    DrawObjFull *obj;

    gOptions.unk10[2] = 2;
    read_vblank_counter();
    for (i = 0, obj = gPlayers; i < (s32)D_0023BE14; i++, obj++) {
        load_voice_archive_slot(i, obj->character);
    }
    set_background_colour(0);
    Loading_ShowStatusOnce();
    for (i = 0, obj = gPlayers; i < (s32)D_0023BE14; i++, obj++) {
        obj->kind = i;
    }
    Effects_LoadTextureLists();
    Scenario_LoadPlayerAndRoomAssets();
    for (i = 0, obj = gPlayers; i < (s32)D_0023BE14; i++, obj++) {
        load_actor_weapon_sound_bank_sync(obj);
        load_actor_voice_bank_slot4_plus(obj);
    }
    func_001AFBB0();
    reset_actor_progression_modifiers_for_configured_actor_count_candidate();
    initialize_scenario_resource_records_tables_and_actor_grants_candidate();
    func_0067B2C0();
    decode_npc_set_file_to_spawns();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_room_script();
    Script_RunRoomRoutine1();
    load_single_player_script();
    cache_ten_localized_resource_strings_in_bounded_slots_candidate();
    load_scenario_message_binary();
    load_scenario_rtp_route_buffer();
    load_scenario_enemy_placement_epp();
    release_assets_by_key_range(0x2600, 2);
    func_001D5200();
    flCompact();
#ifdef VERSION_F1_PAL
    func_006BA8C0();    /* as File 2's scenario load does */
#endif
    load_door_records();
    clear_position_records();
    func_0060DE80();
    read_vblank_counter();
    gOptions.unk10[2] = 0;
    gOptions.unk3E = 0;
}

/* Draws the loading status sprite once; the flag is cleared again when the load ends.
   Both games. */
void Loading_ShowStatusOnce(void) {
    if (gOptions.unk3E == 0) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US_200)   /* SLUS_207.65 v2.00 clears the colour too */
        set_background_colour(0);
#endif
        Loading_DrawPictureThrice();
        gOptions.unk3E = 1;
    }
}

/* Loads the effect textures and the default textures, compacting memory before and after.
   Both games. */
void Effects_LoadTextureLists(void) {
    flCompact();
    load_effect_texture_list();
    load_default_texture_list_at_key_2500();
    flCompact();
}

/* Gives each player a model slot (and the room it starts in) and voice, then loads the common and
   scenario motions, the effects and the room's textures and model.
   File 1 only. */
void Scenario_LoadPlayerAndRoomAssets(void) {
    DrawObjFull *obj;
    s32 i;
    s32 mode = gGame.unk20[gGame.unk27];
    u8 *ids;

    if (is_session_submode_1_or_2() == 0) {
        ids = D_006D8630[mode];
        ids++;
    }
    for (obj = gPlayers, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        CharModel_EnsureSlot(i, obj);
        if (gOptions.useArchives == 0 && Character_LoadDataBlock(obj, 0, obj->character) != 0) {
            func_00347580(obj, obj->kind);
        }
        if (is_session_submode_1_or_2() == 1) {
            get_session_mode_byte();
            ids = D_006D8630[mode];
            if (mode == 3) {
                ids += (gPlayers[i].character & 1) * 4;
            } else {
                ids += i * 4;
            }
            ids++;
        }
        if (D_002F88D0[0] == 0) {
            obj->room = *ids;
        }
    }
    flCompact();
    load_common_player_motion_once();
    load_scenario_motion_table(gOptions.scenario);
    flCompact();
    load_scenario_effects();
    flCompact();
    load_room_object_textures(gOptions.scenario);
    load_room_object_model(gOptions.scenario);
    flCompact();
}

/* Loads a room's resources again (for the scenario, room and variant numbers) and gives each player a model slot.
   Both games. */
void Room_ReloadResources(void) {
    s32 i;
    DrawObjFull *obj;

    close_sound_bank_loader();
    read_vblank_counter();
    Loading_ShowStatusOnce();
    load_common_player_motion_once();
    Script_StartIdleThreads();
    Room_LoadResourcesIfChanged(gOptions.scenario, gOptions.room, gOptions.roomVariant);
    refresh_spk_spm_resource_tables();
    for (i = 0, obj = gPlayers; i < (s32)D_0023BE14; i++, obj++) {
        CharModel_EnsureSlot(i, obj);
    }
    read_vblank_counter();
}

/* Last step of loading a room: motions, enemy caches, NPC models, doors and items, players and sound, then the room's
   overlay and doors.
   Both games. */
void Room_FinishLoading(void) {
#ifdef VERSION_F2
    DrawObjFull *p;
    s32 i;

#endif
    read_vblank_counter();
    flCompact();
    reload_motion_banks_on_room_change();
    flCompact();
#ifdef VERSION_F2
    func_1B2B20();
#else
    func_001B1E70();
#endif
    reconcile_enemy_asset_caches();
#ifdef VERSION_F2
    func_006965E0();
#else
    Placement_CreateRoomEnemies();
#endif
    flCompact();
    load_room_npc_models();
#ifdef VERSION_F2
    func_00662DC0();
#else
    instantiate_enabled_auxiliary_actor_descriptors_for_room_policy();
#endif
    flCompact();
    rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate();
    Char_ClearRequestsAndPushWalls();
    func_006897A0();
    load_relocate_dispatch_room_sections();
    Player_RunPendingInteraction();
    flCompact();
#ifdef VERSION_F2
    Players_RoomStart();
#else
    Players_RoomStart();
#endif
    ItemObj_RemakeRoom();
#ifdef VERSION_F2
    func_00688AE0();
#else
    RoomObj_SetUpRoom();
#endif
    func_00651340();
    Players_Update();
    Players_PoseSkeletons();
    Npcs_PoseSkeletons();
    Enemies_PoseSkeletons();
    postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate();
    func_00651660();
#ifdef VERSION_F2
    func_34AC40();
#else
    func_003478F0();
#endif
    initialize_scene_texture_color_and_render_program_workers_candidate();
#ifdef VERSION_F2
    func_1B8E30();
    for (i = 0, p = gPlayers; i < 8; i++, p++) {
        if (p->active != 0) {
            func_1DABC0(p);
        }
    }
#else
    init_room_sound_records_and_cue();
#endif
    read_vblank_counter();
    invoke_overlay_810F40_in_mode1();
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    func_006BA8C0();    /* SLES_515.89 has File 2's call here */
#endif
    mark_room_seen(gOptions.room);
    load_item_message_files(-1);
    gOptions.unk3E = 0;
}

#ifdef VERSION_F1_PAL
void register_unique_render_callback_up(void (*fn)(void));
void draw_queued_messages(void);
#endif

/* Leaving a room: hides the players, saves the enemy sets and releases models, then clears the callbacks, routes, crowd
   and contacts. When D_0023BB98 is 1, or a message is to play (gGame.unk28), all the models go; otherwise one set of
   them is kept for the next room.
   Both games. */
void Room_ClearForLeaving(void) {
    s32 i;
    DrawObjFull *o;

    clear_text_queue_and_unregister();
    func_003419C0();
    for (i = 0, o = gPlayers; i < (s32)D_0023BE14; i++, o++) {
        o->visible = 0;
    }
    D_00470090[1] = 0;
    Enemy_SaveRoomToSets();
    func_00652360();
    if (D_0023BB98 == 1) {
        Room_ReleaseModels();
        Npcs_ReleaseModels(0);
        Room_ReleaseModelsForChange(0);
    } else {
        if ((s8)gGame.unk65 != 0) {
            Room_ReleaseModels();
        }
        if (gGame.unk28 != 0) {
            Room_ReleaseModelsForChange(0);
            clear_resource_selectors_reset_ids();
            Npcs_ReleaseModels(0);
        } else {
            Room_ReleaseModelsForChange(1);
            Npcs_ReleaseModels(1);
        }
    }
    trim_model_part_arena_tail();
    Shot_ResetPool();
    SoundSlot_ResetPool();
    Zone_ResetPool();
    Effect_ResetPool();
    Task_ResetPool();
    Job_RunAndCleanAll();
    Job_ClearLargeRecords();
    reset_runtime_route_point_records_and_count_candidate();
    RoomSound_ClearData();
    func_0067B520();
    Crowd_ClearFigures();
    Char_ClearRequestsAndPushWalls();
    if (is_session_offline() == 1) {
        clear_single_room_navigation_banks();
    }
    flCompact();
#ifdef VERSION_F1_PAL
    register_unique_render_callback_up(draw_queued_messages);   /* SLES_515.89 draws the queued text from here on */
#endif
}
