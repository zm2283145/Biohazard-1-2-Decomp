// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > game setup > game_setup.c */
/* GAME.BIN: the game's main task (slot 4) and its top-level states. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"

/* After the event: the pools are reset and each character gets its player's id (offline, all of
   them get ours); Options.unk1E is the table entry for our id. */

typedef struct {
    u8 unk0[0x280];
    u8 players[4][3];   /* 0x280: (byte 1) the player's id */
} ScenePlayers;

/* The loaded messages' scene table (0x10 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 scene;          /* 0x04 */
    u8 unk6[6];
    u8 kind;            /* 0x0C */
    u8 unkD[3];
} MsgScene;

/* Per scene, two lists of moves (0x38 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x38 - 4];
} MsgMove;

/* Per set, 7 lists of moves (0x24 bytes an entry, 0xFFFF time ends it). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x24 - 4];
} MsgSetMove;

/* One of a message's 16 things (0x11A0 bytes). */
typedef struct {
    s8 on;              /* 0x00 */
    s8 shown;           /* 0x01 */
    u8 type;            /* 0x02: 10 */
    u8 unk3[0x18 - 3];
    s16 rot[3];         /* 0x18 */
    u8 unk1E[2];
    s32 x;              /* 0x20: (floats, copied as words) */
    s32 y;              /* 0x24 */
    f32 z;              /* 0x28 */
    u8 unk2C[0x1178 - 0x2C];
    void *placed;       /* 0x1178: the move that placed it */
    s32 unk117C;        /* 0x117C */
    u16 id;             /* 0x1180 */
    u8 unk1182[0x118C - 0x1182];
    s32 flags;          /* 0x118C: 1 unk117C set, 2 placed */
    u8 unk1190[0x11A0 - 0x1190];
} MsgThing;

/* A thing's move (0x24 bytes, like MsgSetMove). */
typedef struct {
    u8 unk0;
    u8 op;              /* 0x01: 0 place, 1 show/hide, 2 unk117C, 3 attach */
    u16 time;           /* 0x02 */
    s32 a;              /* 0x04 */
    s32 b;              /* 0x08 */
    f32 z;              /* 0x0C */
    s16 ang[3];         /* 0x10: degrees */
    u8 unk16[0x20 - 0x16];
    s32 who;            /* 0x20: (3) a thing (b != 0) or a set */
} MsgThingMove;

/* A message's effects (0x24 bytes an entry, MsgWork.unk2E of them; 0xFFFF time once done). */
typedef struct {
    f32 x, y, z;
} MsgFxPos;

typedef struct {
    s16 x, y, z, w;
} MsgFxRot;

typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04: 0x8000: a sound (unk6) */
    s16 unk6;           /* 0x06 */
    MsgFxPos pos;       /* 0x08 */
    MsgFxRot rot;       /* 0x14 */
    u8 unk1C[4];
    s16 n;              /* 0x20: 1: on nothing */
    s16 unk22;          /* 0x22 */
} MsgEffect;

/* Per light (MsgWork.unk1C of them), two lists of changes (0x30 bytes an entry). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 unk4[0x30 - 4];
} MsgLightMove;

/* A message's camera cuts (0x10 bytes an entry, MsgWork.unk20 of them). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u16 id;             /* 0x04 */
    u8 flag;            /* 0x06 */
    u8 unk7;
    f32 a;              /* 0x08 */
    f32 b;              /* 0x0C */
} MsgCut;

/* A message's scene effects (0x28 bytes an entry, MsgWork.unk22 of them). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    u8 kind;            /* 0x04 */
    u8 unk5[0x28 - 5];
} MsgSceneFx;

/* An entry of the pool D_00360104 as claim_temporary_scene_object_record reads it. */
typedef struct {
    s8 active;          /* 0x0 */
    s8 unk1;
    u8 type;            /* 0x2 */
    u8 unk3[0x1198 - 0x3];
    s32 unk1198;        /* 0x1198: taken */
    s32 unk119C;
} Pool11A0;
extern s8 D_0023BE28, D_0023BE29, D_0023BE30, D_0023BE31;
extern u8 D_0047F4D0[0xA340];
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
extern u32 D_0023BE14;          /* players */
extern u32 D_003064D0[];        /* buttons pressed this frame (unsized: not $gp-relative) */
extern ScenePlayers D_0048AC10;
extern DrawObjFull D_00476DD0[];

/* The characters' player ids (offline, from the tables at D_006D8630) and the room's data. */
extern u8 *D_006D8630[];
extern s32 D_003AEF70[];
extern MsgWork *D_0023BE7C;     /* the message (D_0035FFD0) */
extern void (*D_006D8A70[16])(void);
extern MsgScene *D_0023BD60;
extern MsgMove *D_003613B0[][2];
extern MsgSetMove *D_00360E80[16][8];
extern MsgThingMove *D_00360AE0[16][7];
extern MsgEffect *D_0023BD70;
extern MsgLightMove *D_003612A0[][2];
extern MsgCut *D_0023BE8C;
extern MsgSceneFx *D_0023BD64;
extern DrawObjFull *D_00360100[];       /* the players' pool */
extern s8 D_0023BE80;                   /* how many bytes D_0070E4F0 holds */
extern s8 D_0070E4F0[];
extern s8 D_0023BE84;                   /* how many bytes D_0070E510 holds */
extern s8 D_0070E510[];
extern Pool11A0 *D_00360104[];
void init_model_pointer_cache_700(void);
void init_motion_token_cache_64(void);
void func_001B0230(void);
void func_001B02B0(void);
void zero_motion_stores_reset_id_map(void);
void func_001B1360(void);
void func_001B13D0(void);
void set_palette_entry_opaque(s32 i);
void init_cached_render_mode(s32 i);
void clear_room_owned_entity_registry_and_pending_message_buffers(void);
void clear_all_eight_primary_actor_slots_8700_bytes_candidate(void);
void func_00651040(void);
void func_00551DB0(void);
void func_005A9740(void);
void func_00590B60(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void func_006AC300(void);
void func_006200C0(void);
void func_00543580(void);
void cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate(void);
void clear_four_large_callback_records(void);
void func_0067ED70(void);
void func_00543D00(void);
void func_0067B520(void);
void func_006631B0(void);
void clear_single_room_navigation_banks(void);
void clear_sixty_four_auxiliary_actor_persistent_descriptors(void);
void func_00651E10(s32 a);
void clear_cutscene_transition_tables_and_counts_candidate(void);
void clear_all_four_room_sound_work_records(void);
void func_005BA9D0(void);
s32 query_stream_channel_start_ready(s32 a);
s32 func_0034A290(void);
s32 func_0034A2F0(void);
void conditionally_release_stream_start_wait(s32 a);
void func_00349E20(void);
void Msg_ShowNext();           /* (s16, unused: one call passes nothing) */
void func_00349B40(void);
s32 get_session_mode_byte(void);

/* After an event: everything in the room is set up again (the characters, the scenario's
   tables, the script's routine 1, the enemies...). */
void read_vblank_counter(void);

void load_voice_archive_slot(s32 player, u8 kind);
void initialize_scene_stream_stage_once_using_flag43fe_candidate(void);
void compact_resource_heap_around_two_resource_setup_stages_candidate(void);
void func_005BA810(void);
void load_actor_weapon_sound_bank_sync(DrawObjFull *obj);
void load_actor_voice_bank_slot4_plus(DrawObjFull *obj);
void func_001AFBB0(void);
void reset_actor_progression_modifiers_for_configured_actor_count_candidate(void);
void initialize_scenario_resource_records_tables_and_actor_grants_candidate(void);
void func_0067B2C0(void);
void Script_RunRoomRoutine1(void);
void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void);
void load_scenario_message_binary(void);
void load_scenario_rtp_route_buffer(void);
void load_scenario_enemy_placement_epp(void);
void func_001D5200(void);
void clear_sixty_four_position_record_pool_candidate(void);
void func_0060DE80(void);
void draw_status_sprite_three_passes(void);
void load_selection_texture_list_key_2000(void);
void load_default_texture_list_at_key_2500(void);
s32 is_session_submode_1_or_2(void);
s32 func_00347340(DrawObjFull *obj, s32 a, u8 kind);
void func_00347580(DrawObjFull *obj, u8 kind);
void load_common_player_motion_once(void);
void load_scenario_motion_table(u8 room);
void libsnap_send_op04_create_slot(void);
void queue_stream_request_2a00_if_online(u16 room);
void construct_object_bank_key_2A00(u8 room);

/* Entering a room: its data, then everything in it. */
void close_sound_bank_loader(void);

void Script_StartIdleThreads(void);
void ensure_room_resources_for_cache_key(u8 room, u8 a, u8 b);
void refresh_spk_spm_resource_tables(void);
void ensure_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);
void reload_motion_banks_on_room_change(void);
void func_001B1E70(void);
void reconcile_mode1_asset_caches(void);
void broadcast_state2_members(void);
void instantiate_enabled_auxiliary_actor_descriptors_for_room_policy(void);
void clear_contact_registry_and_auxiliary_collision_boundary_candidate(void);
void load_relocate_dispatch_room_sections(void);
void apply_pending_actor_bound_scene_transition_control_candidate(void);
void Players_RoomStart(void);
void ItemObj_RemakeRoom(void);
void RoomObj_SetUpRoom(void);
void initialize_scene_texture_color_and_render_program_workers_candidate(void);
void init_room_sound_records_and_cue(void);
void invoke_overlay_810F40_in_mode1(void);
#ifdef VERSION_F2
void admit_map_room_and_mark_its_door_record_groups_candidate(u16 room);
#else
void admit_map_room_and_mark_its_door_record_groups_candidate(u16 a);
#endif
s32 start_float_overlay_rise(s16 frames, u32 color);
s32 test_float_overlay_status_equals_63(void);
void stop_stream_channel(s32 n);
void collect_roster_for_cutscene_and_begin_scene_transition_candidate(void);
s32 func_005BDA70(void);
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);
void release_motion_family0(void);
void clear_text_queue_and_unregister(void);
void func_003419C0(void);
void Enemy_SaveRoomToSets(void);
void func_00652360(void);
void release_two_scene_models_and_resource_range_candidate(void);
void release_npc_models_and_reload_range(s32 keep);
void release_linked_scene_models_and_select_primary_resource_range_candidate(s32 keep);
void clear_resource_selectors_reset_ids(void);
void trim_model_part_arena_tail(void);
s32 func_005BC430(void);
void func_005BC690(void);
void initialize_temporary_scene_actor_storage_candidate(void);
void start_letterbox_alpha_ramp(s32 a, s32 b);
s32 func_005BCD80(void);
void func_005903A0(void);
void clear_thirty_two_cutscene_light_start_end_record_pairs(void);
void clear_camera_curve_channel_state_108_bytes_candidate(void);
void func_0064A670(void);
void release_special_mode_scene_models_and_reset_three_ids_candidate(void);
void func_005BF950(void);
void load_model_motion_pair(void);
void load_demo_motion_triple(s32 room, s32 a, s32 b, s32 who);
void load_cutscene_texture_list_key_3000(u8 i, u16 id);
void send_op0b_small(void *t, u8 i, u16 id);
void load_demo_bg_motion(s32 room, s32 a, s32 b, s32 who);
void func_0064A6F0(s32 id, s32 a, s32 x, s32 y);
void load_selection_texture_list_key_2400(void);
void build_and_send_list_screen_msg(void);
void func_005BC7D0(void);
void prepare_current_scene_adx_stream_from_scenario_name_table_candidate(void);
void select_scene_list_adx_entries_and_restart_stream_candidate(void);
s32 func_005C0C60(void);
void func_00349DE0(void);
void restore_channel_level_and_unpause(s32 n);
void stop_stream_channel_after_backend_noop(s32 n);
void func_005C0E10(void);
void interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(s8 i);
void MsgCam_UpdateCut(void);
void func_005903E0(MsgMove *m);
void func_005BDD10(void);
void apply_seven_cutscene_actor_command_kinds_candidate(s32 id, MsgSetMove *m);
void consume_seven_cutscene_entity_streams_at_exact_frame_candidate(void);
void derive_attachment_pose_from_normalized_parent_node_basis_scaled_offset_and_local_rotation(MsgThing *t, s32 to, MsgThingMove *m, s32 n);
void consume_seven_cutscene_model_object_command_streams_candidate(void);
void func_005479C0(s32 n);
s32 get_scene_entity_model_node_candidate(s32 a, s32 n, s32 c);
void instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, s32 on, f32 *pos, s16 *rot);
void bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(MsgLightMove *m, s8 i);
void *func_005C0C00(s32 id);
void install_camera_chunk_channels(void *p, s32 flag, f32 a, f32 b);
void optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(s16 *m);

/* Clears the game's data and every subsystem. */
void func_005BA390(void) {
    D_0023BE31 = 0;
    D_0023BE30 = 0;
    D_0023BE29 = 0;
    D_0023BE28 = 0;
    memset(D_0047F4D0, 0, sizeof(D_0047F4D0));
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
    func_00551DB0();
    func_005A9740();
    func_00590B60();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    func_006AC300();
    func_006200C0();
    func_00543580();
    cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate();
    clear_four_large_callback_records();
    func_0067ED70();
    reset_runtime_route_point_records_and_count_candidate();
    func_00543D00();
    func_0067B520();
    func_006631B0();
    if (is_idle() == 1) {
        clear_single_room_navigation_banks();
    }
    clear_sixty_four_auxiliary_actor_persistent_descriptors();
    func_00651E10(0xFF);
    memset(D_0070E4D0, 0xFF, sizeof(D_0070E4D0));
    clear_cutscene_transition_tables_and_counts_candidate();
    clear_all_four_room_sound_work_records();
    D_0048BF60.bgm[2] = -1;
    D_0048BF60.bgm[1] = -1;
    D_0048BF60.bgm[0] = -1;
}

/* Clears the game's state for a new game. */
void func_005BA2B0(void) {
    init_model_pointer_cache_700();
    init_motion_token_cache_64();
    zero_motion_stores_reset_id_map();
    func_001B0230();
    func_001B02B0();
    func_001B1360();
    func_001B13D0();
    D_00306590.unk18 = 0;
    D_00306590.unk19 = 0;
    D_00306590.scenario = 0;
    D_00306590.unk1C = 0;
    D_00306590.unk1E = 0;
    D_00306590.unk20 = 0;
    D_00306590.unk22 = 0;
    D_00306590.unk24 = 0;
    D_00306590.unk26 = 0;
    D_00306590.unk28 = 0;
    D_00306590.unk29 = 0;
#ifdef VERSION_F2
    memset(&D_0048BF60, 0, 0xD4);
#else
    memset(&D_0048BF60, 0, sizeof(D_0048BF60));
#endif
    func_005BA390();
    set_palette_entry_opaque(0);
    init_cached_render_mode(0);
    flCompact();
    clear_room_owned_entity_registry_and_pending_message_buffers();
}

void initialize_scenario_from_launch_record_and_room_zero_candidate(GameState *g) {
    D_00306590.unk1C = 0;
    D_00306590.scenario = D_002F88B0[3];
}

/* NOT USED BY FILE 2: its own is in game/game_flow/game_setup/game_setup_11_f2.c. */
void func_005BA9D0(void) {
    s32 i;
    DrawObjFull *obj;

    D_00306590.unk10[2] = 2;
    read_vblank_counter();
    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        load_voice_archive_slot(i, obj->unkB98);
    }
    set_palette_entry_opaque(0);
    initialize_scene_stream_stage_once_using_flag43fe_candidate();
    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        obj->kind = i;
    }
    compact_resource_heap_around_two_resource_setup_stages_candidate();
    func_005BA810();
    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        load_actor_weapon_sound_bank_sync(obj);
        load_actor_voice_bank_slot4_plus(obj);
    }
    func_001AFBB0();
    reset_actor_progression_modifiers_for_configured_actor_count_candidate();
    initialize_scenario_resource_records_tables_and_actor_grants_candidate();
    func_0067B2C0();
    decode_npc_set_file_to_spawns();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_asset_with_callback();
    Script_RunRoomRoutine1();
    load_single_mode_navigation_resource();
    cache_ten_localized_resource_strings_in_bounded_slots_candidate();
    load_scenario_message_binary();
    load_scenario_rtp_route_buffer();
    load_scenario_enemy_placement_epp();
    release_assets_by_key_range(0x2600, 2);
    func_001D5200();
    flCompact();
    load_scenario_door_records_and_initialize_admission_bytes_candidate();
    clear_sixty_four_position_record_pool_candidate();
    func_0060DE80();
    read_vblank_counter();
    D_00306590.unk10[2] = 0;
    D_00306590.unk3E = 0;
}

void initialize_scene_stream_stage_once_using_flag43fe_candidate(void) {
    if (D_00306590.unk3E == 0) {
        draw_status_sprite_three_passes();
        D_00306590.unk3E = 1;
    }
}

void compact_resource_heap_around_two_resource_setup_stages_candidate(void) {
    flCompact();
    load_selection_texture_list_key_2000();
    load_default_texture_list_at_key_2500();
    flCompact();
}

void func_005BA810(void) {
    DrawObjFull *obj;
    s32 i;
    s32 mode = D_0048BF60.unk20[D_0048BF60.unk27];
    u8 *ids;

    if (is_session_submode_1_or_2() == 0) {
        ids = D_006D8630[mode];
        ids++;
    }
    for (obj = D_00476DD0, i = 0; i < (s32)D_0023BE14; i++, obj++) {
        ensure_actor_model_resource_slot_candidate(i, obj);
        if (D_00306590.unk17 == 0 && func_00347340(obj, 0, obj->unkB98) != 0) {
            func_00347580(obj, obj->kind);
        }
        if (is_session_submode_1_or_2() == 1) {
            get_session_mode_byte();
            ids = D_006D8630[mode];
            if (mode == 3) {
                ids += (D_00476DD0[i].unkB98 & 1) * 4;
            } else {
                ids += i * 4;
            }
            ids++;
        }
        if (D_002F88D0[0] == 0) {
            obj->unk1E2 = *ids;
        }
    }
    flCompact();
    load_common_player_motion_once();
    load_scenario_motion_table(D_00306590.scenario);
    flCompact();
    libsnap_send_op04_create_slot();
    flCompact();
    queue_stream_request_2a00_if_online(D_00306590.scenario);
    construct_object_bank_key_2A00(D_00306590.scenario);
    flCompact();
}

void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void) {
    s32 i;
    DrawObjFull *obj;

    close_sound_bank_loader();
    read_vblank_counter();
    initialize_scene_stream_stage_once_using_flag43fe_candidate();
    load_common_player_motion_once();
    Script_StartIdleThreads();
    ensure_room_resources_for_cache_key(D_00306590.scenario, D_00306590.unk1C, D_00306590.unk1E);
    refresh_spk_spm_resource_tables();
    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        ensure_actor_model_resource_slot_candidate(i, obj);
    }
    read_vblank_counter();
}

#ifdef VERSION_F2
void func_1B2B20(void);
void func_006965E0(void);
void func_00662DC0(void);
void rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate(void);
void func_006897A0(void);
void func_006402B0(void);
void func_00688AE0(void);
void func_00651340(void);
void Players_Update(void);
void func_00346810(void);
void func_00346900(void);
void func_00346990(void);
void postprocess_eight_actor_slots_room_motion_state_and_authority_statistics_candidate(void);
void func_00651660(void);
void func_34AC40(void);
void func_1B8E30(void);
void func_006BA8C0(void);
void flCompact(void);
void func_006AB4E0(s32 n);
void func_1DABC0(DrawObjFull *o);
#endif
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void) {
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
    reconcile_mode1_asset_caches();
#ifdef VERSION_F2
    func_006965E0();
#else
    instantiate_current_room_and_admitted_remote_emd_actor_nodes_and_sound_set_candidate();
#endif
    flCompact();
    broadcast_state2_members();
#ifdef VERSION_F2
    func_00662DC0();
#else
    instantiate_enabled_auxiliary_actor_descriptors_for_room_policy();
#endif
    flCompact();
    rebuild_target_distance_bearing_admission_caches_and_sorted_lists_candidate();
    clear_contact_registry_and_auxiliary_collision_boundary_candidate();
    func_006897A0();
    load_relocate_dispatch_room_sections();
    apply_pending_actor_bound_scene_transition_control_candidate();
    flCompact();
#ifdef VERSION_F2
    func_006402B0();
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
    func_00346810();
    func_00346900();
    func_00346990();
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
    for (i = 0, p = D_00476DD0; i < 8; i++, p++) {
        if (p->active != 0) {
            func_1DABC0(p);
        }
    }
#else
    init_room_sound_records_and_cue();
#endif
    read_vblank_counter();
    invoke_overlay_810F40_in_mode1();
#ifdef VERSION_F2
    func_006BA8C0();
#endif
    admit_map_room_and_mark_its_door_record_groups_candidate(D_00306590.unk1C);
    func_006AB4E0(-1);
    D_00306590.unk3E = 0;
}

/* Leaving a room: the characters hidden, and the room's things, effects, routes and the rest
   cleared (less of it when a message is to play in it). */
void hide_roster_and_teardown_room_resources_by_transition_flags_candidate(void) {
    s32 i;
    DrawObjFull *o;

    clear_text_queue_and_unregister();
    func_003419C0();
    for (i = 0, o = D_00476DD0; i < (s32)D_0023BE14; i++, o++) {
        o->visible = 0;
    }
    D_00470090[1] = 0;
    Enemy_SaveRoomToSets();
    func_00652360();
    if (D_0023BB98 == 1) {
        release_two_scene_models_and_resource_range_candidate();
        release_npc_models_and_reload_range(0);
        release_linked_scene_models_and_select_primary_resource_range_candidate(0);
    } else {
        if ((s8)D_0048BF60.unk65 != 0) {
            release_two_scene_models_and_resource_range_candidate();
        }
        if (D_0048BF60.unk28 != 0) {
            release_linked_scene_models_and_select_primary_resource_range_candidate(0);
            clear_resource_selectors_reset_ids();
            release_npc_models_and_reload_range(0);
        } else {
            release_linked_scene_models_and_select_primary_resource_range_candidate(1);
            release_npc_models_and_reload_range(1);
        }
    }
    trim_model_part_arena_tail();
    func_00551DB0();
    func_005A9740();
    func_00590B60();
    func_006200C0();
    func_00543580();
    cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate();
    clear_four_large_callback_records();
    reset_runtime_route_point_records_and_count_candidate();
    func_00543D00();
    func_0067B520();
    func_006631B0();
    clear_contact_registry_and_auxiliary_collision_boundary_candidate();
    if (is_idle() == 1) {
        clear_single_room_navigation_banks();
    }
    flCompact();
}
void initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(DrawObjFull *o);

/* The message's work memory and its 8 characters, cleared. */
void initialize_temporary_scene_actor_storage_candidate(void) {
    s32 i;
    DrawObjFull *o;

    memset((void *)(D_00306590.unk4C + 0x2FF000), 0, 0x20000);
    D_0035FFD0.objs = (void *)(D_00306590.unk4C + 0x31F000);
    for (i = 0, o = D_0035FFD0.objs; i < 8; i++, o++) {
        memset(o, 0, sizeof(DrawObjFull));
        o->kind = i;
    }
    initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(o);
}

/* The message's scene: its room, its things and their sets (1: not ready yet). */
s32 func_005BC430(void) {
    s32 i;
    u8 *t;
    s32 j;

    if (D_0035FFD0.kind == 1) {
        Msg_LoadShown(0);
        return 0;
    }
    if (func_005BCD80() != 0) {
        return 1;
    }
    func_005903A0();
    clear_thirty_two_cutscene_light_start_end_record_pairs();
    clear_camera_curve_channel_state_108_bytes_candidate();
    init_cutscene_fullscreen_color(0xFF000000);
    func_0064A670();
    D_00306590.scenario = D_0035FFD0.room2[0];
    D_00306590.unk1C = D_0035FFD0.room2[1];
    D_00306590.unk1E = D_0035FFD0.room2[2];
    if (D_0023BB98 == 1) {
        release_special_mode_scene_models_and_reset_three_ids_candidate();
    }
    ensure_room_resources_for_cache_key(D_0035FFD0.room2[0], D_0035FFD0.room2[1], D_0035FFD0.room2[2]);
    func_005BF950();
    load_model_motion_pair();
    reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
    initialize_scene_texture_color_and_render_program_workers_candidate();
    load_demo_motion_triple(D_00306590.scenario, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who);
    for (i = 0, t = D_0035FFD0.things; i < D_0035FFD0.unk18; i++, t += 0x11A0) {
        load_cutscene_texture_list_key_3000(i, *(u16 *)(t + 0x1180));
        send_op0b_small(t, i, *(u16 *)(t + 0x1180));
        for (j = 0; j < 8; j++) {
            t[8 + j] = 1;
        }
    }
    load_demo_bg_motion(D_00306590.scenario, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who);
    for (j = 0; j < 16; j++) {
        for (i = 0; i < D_0035FFD0.sets[j].n; i++) {
            func_0064A6F0(D_0035FFD0.sets[j].id, D_0035FFD0.a, D_0035FFD0.sets[j].a[i][0], D_0035FFD0.sets[j].b[i][0]);
        }
    }
    load_selection_texture_list_key_2400();
    build_and_send_list_screen_msg();
    load_scenario_dm_event_file(0);
    return 0;
}

/* The demo stream (1) resumes. */
void call_stream_channel_operation1adf50_for_channel_one_candidate(void) {
    restore_channel_level_and_unpause(1);
}

/* The demo stream (1) is let go. */
void stop_stream_channel_one_adapter_candidate(void) {
    stop_stream_channel_after_backend_noop(1);
}

#pragma push

#pragma optimization_level 4

/* Each frame of a message: the next scene when its time comes (or both its move lists ended),
   then the scene's moves due now. */
void func_005BDD10(void) {
    MsgScene *e;
    MsgMove *m;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BD60;
    if (e != NULL) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (D_0023BE7C->ended == 3 || t == now) {
            D_0023BE7C->ended = 0;
            if (e->time == 0xFFFF) {
                e = NULL;
            } else {
                RoomLight_SetCurrent(e->kind);
                D_0023BE7C->scene = e->scene;
                e++;
            }
        }
    }
    D_0023BD60 = e;
    for (i = 0; i < 2; i++) {
        m = D_003613B0[D_0023BE7C->scene][i];
        if (m == NULL) {
            continue;
        }
        t = m->time;
        now = D_0023BE7C->frames;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            func_005903E0(m);
            m++;
            if (m->time == 0xFFFF) {
                m = NULL;
                D_0023BE7C->ended |= 1 << i;
            }
        }
        D_003613B0[D_0023BE7C->scene][i] = m;
    }
}

#pragma pop
/* Each frame of a message: the sets' moves due now. */
#ifdef NON_MATCHING   /* 7 words: the set's row and type addresses are computed in another order */
void consume_seven_cutscene_entity_streams_at_exact_frame_candidate(void) {
    MsgSetMove *m;
    s32 i;
    s32 j;
    u16 t;
    MsgSetMove **row;
    s8 *ty;
    u16 now;
    s32 *id;

    for (i = 0; i < D_0035FFD0.unk16; i++) {
        row = D_00360E80[i];
        ty = &D_0035FFD0.sets[i].type;
        id = &D_0035FFD0.sets[i].id;
        for (j = 0; j < 7; j++) {
            m = row[j];
            if (m == NULL) {
                continue;
            }
            now = D_0023BE7C->frames;
            t = m->time;
            if (D_00306590.unkC != 0) {
                t >>= 1;
                now >>= 1;
            }
            if (t == now) {
                switch (*ty) {
                case 0:
                case 1:
                case 2:
                    apply_seven_cutscene_actor_command_kinds_candidate(*id, m);
                    break;
                }
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            row[j] = m;
        }
    }
}
#endif
/* Each frame of a message: the things' moves due now. */
#ifdef NON_MATCHING   /* the field pointers' stack slots and registers (247 vs 248) */
void consume_seven_cutscene_model_object_command_streams_candidate(void) {
    MsgThing *things = D_0035FFD0.things;
    MsgThing *t;
    MsgThingMove *m;
    MsgThingMove **pp;
    u16 tm;
    u16 now;
    s32 i;
    s32 j;
    s32 *px;
    s32 *py;
    f32 *pz;
    s16 *r0;
    s16 *r1;
    s16 *r2;
    void **pl;
    s32 *pu;

    for (i = 0; i < D_0035FFD0.unk18; i++) {
        t = &things[i];
        px = &t->x;
        py = &t->y;
        pz = &t->z;
        r0 = &t->rot[0];
        r1 = &t->rot[1];
        r2 = &t->rot[2];
        pl = &t->placed;
        pu = &t->unk117C;
        for (j = 0; j < 7; j++) {
            pp = &D_00360AE0[i][j];
            m = *pp;
            if (m == NULL) {
                continue;
            }
            now = D_0023BE7C->frames;
            tm = m->time;
            if (D_00306590.unkC != 0) {
                tm >>= 1;
                now >>= 1;
            }
            if (tm == now) {
                switch (m->op) {
                case 0:
                    t->on = 1;
                    t->shown = 1;
                    *px = m->a;
                    *py = m->b;
                    *pz = m->z;
                    *r0 = (u32)(65536.0f * m->ang[0] / 360.0f + 0.5f);
                    *r1 = (u32)(65536.0f * m->ang[1] / 360.0f + 0.5f);
                    *r2 = (u32)(65536.0f * m->ang[2] / 360.0f + 0.5f);
                    *pl = m;
                    t->flags |= 2;
                    break;
                case 2:
                    t->flags |= 1;
                    *pu = m->a;
                    break;
                case 3:
                    if (m->a != 0) {
                        if (m->b != 0) {
                            derive_attachment_pose_from_normalized_parent_node_basis_scaled_offset_and_local_rotation(t, (s32)D_0035FFD0.things + m->who * 0x11A0, m, m->a - 1);
                        } else {
                            derive_attachment_pose_from_normalized_parent_node_basis_scaled_offset_and_local_rotation(t, D_0035FFD0.sets[m->who].id, m, m->a - 1);
                        }
                    }
                    break;
                case 1:
                    t->shown = m->a;
                    break;
                }
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            *pp = m;
        }
    }
}
#endif

/* Each frame of a message: the effects due now. */
void dispatch_cutscene_actor_resource_event_records_once_candidate(void) {
    MsgFxPos pos;
    MsgFxRot rot;
    MsgEffect *e;
    s32 i;
    u16 t;
    u16 now;
    s32 n;

    e = D_0023BD70;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < (u8)D_0035FFD0.unk2E; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->id & 0x8000) {
                func_005479C0(e->unk6 & 0x7FFF);
            } else {
                pos = e->pos;
                rot = e->rot;
                n = e->n - 1;
                if (n == 0) {
                    instantiate_table_driven_render_effect_or_delayed_effect_spawner((s16)e->id, 0, &pos.x, &rot.x);
                } else {
                    instantiate_table_driven_render_effect_or_delayed_effect_spawner((s16)e->id, get_scene_entity_model_node_candidate(e->unk6, n, e->unk22), &pos.x, &rot.x);
                }
            }
            e->time = 0xFFFF;
        }
    }
}

/* Each frame of a message: the lights' changes due now. */
void consume_two_cutscene_effect_streams_per_group_candidate(void) {
    MsgLightMove *m;
    s32 i;
    s32 j;
    MsgLightMove **row;
    MsgLightMove **pp;
    u16 t;
    u16 now;

    for (i = 0; i < D_0035FFD0.unk1C; i++) {
        row = D_003612A0[i];
        for (j = 0; j < 2; j++) {
            pp = &row[j];
            m = *pp;
            if (m == NULL) {
                continue;
            }
            now = D_0023BE7C->frames;
            t = m->time;
            if (D_00306590.unkC != 0) {
                t >>= 1;
                now >>= 1;
            }
            if (t == now) {
                bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(m, i);
                m++;
                if (m->time == 0xFFFF) {
                    m = NULL;
                }
            }
            *pp = m;
        }
    }
}

/* Each frame of a message: the cuts due now. */
void func_005BEF10(void) {
    MsgCut *e;
    void *p;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BE8C;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.unk20; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            p = func_005C0C00(e->id);
            if (p != NULL) {
                install_camera_chunk_channels(p, e->flag, e->a, e->b);
            }
            e->time = 0xFFFF;
        }
    }
}

/* Each frame of a message: the scene effects due now. */
void func_005BEE70(void) {
    MsgSceneFx *e;
    u16 t;
    u16 now;
    s32 i;

    e = D_0023BD64;
    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.unk22; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            RoomLight_SetCurrent(e->kind);
            e->time = 0xFFFF;
        }
    }
}

/* (Nothing.) */
void func_005BDD00(void) {
}

/* Each frame of a message: START (not in its first or last half second) asks to skip it. */
void func_005BEFD0(void) {
    s16 m[5];
    u16 now;
    u16 end;

    m[0] = D_0035FFD0.kind;
    m[1] = D_0035FFD0.a;
    m[2] = D_0035FFD0.b;
    m[3] = D_0035FFD0.who;
    m[4] = D_0035FFD0.who2;
    now = D_0023BE7C->frames;
    end = D_0023BE7C->count;
    if (D_00306590.unkC != 0) {
        now >>= 1;
        end >>= 1;
    }
    if (now >= 0x20 && end - now >= 0x20 && (D_003064D0[0] & 0x8000)) {
        optionally_send_scene_ack_tuple_then_apply_local_ack_candidate(m);
    }
}

/* The message plays: (0) its text or movie starts, (1) its stream is ready, (2) the movie ends,
   (3) each frame until it's over. */
void func_005BD690(void) {
    s32 end;
    s32 i;

    switch (D_0023BE7C->sub) {
    case 0:
        if (D_0023BE7C->kind == 1) {
            if (D_0048BF60.unk3B == 1) {
                prepare_current_scene_adx_stream_from_scenario_name_table_candidate();
            } else {
                select_scene_list_adx_entries_and_restart_stream_candidate();
            }
        } else {
            prepare_current_scene_adx_stream_from_scenario_name_table_candidate();
        }
        D_0023BE7C->sub++;
        break;
    case 1:
        if (D_0023BE7C->kind == 1) {
            if (D_0048BF60.unk3B == 1 && query_stream_channel_start_ready(1) == 0) {
                break;
            }
        } else if (query_stream_channel_start_ready(1) == 0) {
            break;
        }
        if (D_0023BE7C->kind == 0) {
            D_0023BE7C->sub = 3;
            conditionally_release_stream_start_wait(1);
            start_float_overlay_fall(1, 0xFF000000);
            init_cutscene_fullscreen_color(0xFF000000);
        } else {
            func_00349B40();
            D_0023BE7C->sub++;
        }
        D_0023BE7C->frames = 0;
        D_0023BE7C->done = 0;
        D_0023BE7C->scene = 0;
        D_0023BE7C->ended = 0;
        break;
    case 2:
        if (func_0034A290() == 2) {
            D_0023BE7C->sub++;
            if (D_0048BF60.unk3B == 1) {
                conditionally_release_stream_start_wait(1);
            }
            if (D_0048BF60.unk3B > 1) {
                call_stream_channel_operation1adf50_for_channel_one_candidate();
            }
            init_cutscene_fullscreen_color(0xFF000000);
            start_float_overlay_fall(1, 0xFF000000);
        }
        break;
    case 3:
        end = 0;
        if (D_0023BE7C->kind != 0) {
            if (func_0034A2F0() == 0) {
                end = 1;
            }
        } else {
            end |= D_0023BE7C->done;
        }
        if (func_005C0C60() != 0) {
            D_0023BE7C->step++;
            D_0023BE7C->sub = 0;
            D_0023BE7C->sub2 = 0;
            D_0048BF60.unk3D[1] = 0;
            clear_resident_text_queue_work_only();
            stop_stream_channel(1);
            stop_stream_channel(2);
            flSndAllStop();
            if (D_0023BE7C->kind != 0) {
                func_00349DE0();
                func_00349E20();
                stop_stream_channel_one_adapter_candidate();
            }
            if (is_session_submode_1_or_2() == 1) {
                func_005C0E10();
            }
        } else if (end != 0) {
            if (D_0023BE7C->kind != 0) {
                func_00349DE0();
                stop_stream_channel_one_adapter_candidate();
            }
            D_0023BE7C->step++;
            D_0023BE7C->sub = 0;
            D_0023BE7C->sub2 = 0;
            D_0048BF60.unk3D[1] = 0;
            stop_stream_channel(1);
            stop_stream_channel(2);
            flSndAllStop();
            clear_resident_text_queue_work_only();
        } else {
            for (i = 0; i < 16; i++) {
                D_006D8A70[i]();
            }
            MsgCam_UpdateKeys();
            for (i = 0; i < D_0035FFD0.unk1C; i++) {
                interpolate_cutscene_light_position_colors_radius_and_mirror_kind_two_candidate(i);
            }
            MsgCam_UpdateCut();
            func_001BA180();
            tick_scene_countdown_and_clear_completion_word();
            if (D_00306590.unkC != 0) {
                D_0023BE7C->frames += 2;
            } else {
                D_0023BE7C->frames += 1;
            }
            if (D_0023BE7C->frames >= D_0023BE7C->count) {
                D_0023BE7C->done = 1;
            }
        }
        break;
    }
}

/* While changing rooms: the queued messages play (1 once the queue is empty). */
s32 func_005BDA70(void) {
    s32 r;

    D_0023BE7C = &D_0035FFD0;
    r = 0;
    switch (D_0023BE7C->step) {
    case 0:
        D_0023BE7C->step++;
        break;
    case 1:
        func_005BD690();
        break;
    case 2:
        if (D_0023BD7C == D_0023BD78) {
            D_0023BE7C->step = 0;
            r = 1;
            break;
        }
        start_float_overlay_rise(1, 0xFF000000);
        set_palette_entry_opaque(0);
        D_0023BE7C->step++;
        D_0023BE7C->sub = 0;
        D_0023BE7C->sub2 = 0;
        D_0023BE7C->sub3 = 0;
        break;
    case 3:
        if (test_float_overlay_status_equals_63() == 0) {
            break;
        }
        stop_stream_channel(1);
        stop_stream_channel(2);
        Msg_ShowNext();
        if (D_0035FFD0.item == 0) {
            D_0035FFD0.owner = 0;
        } else {
            D_0035FFD0.owner = D_0048BBE0[D_0035FFD0.item];
        }
        memset(D_0035FFD0.sets, 0, 0x9D8);
        func_005BC7D0();
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        if (func_005BC430() != 0) {
            D_0048BF60.unk28 = 0;
            D_0048BF60.unkCA = 0;
        } else {
            D_0048BF60.unk28 = 1;
        }
        D_0023BE7C->step = 1;
        D_0023BE7C->sub = 0;
        D_0023BE7C->sub2 = 0;
        D_0023BE7C->sub3 = 0;
        select_font6_reset_text_workspace();
        break;
    }
    return r;
}
/* The next queued message comes up: the players it's for (those near its item's owner, or
   all), the room, and its fade. */
#ifdef NON_MATCHING   /* regalloc in the player loop (11 differ) */
void collect_roster_for_cutscene_and_begin_scene_transition_candidate(void) {
    s32 i;
    s32 n;
    s32 cnt;
    s32 st;
    DrawObjFull *o;

    D_0048BF60.unk3A = 0;
    D_0048BF60.unk1E[0] = 0;
    D_0048BF60.unk3D[1] = 0;
    memset(&D_0035FFD0, 0, sizeof(D_0035FFD0));
    if (D_0023BD7C == D_0023BD78) {
        D_0048BF60.unk28 = 0;
        D_0048BF60.unkCA = 0;
        return;
    }
    Msg_ShowNext(D_0023BD7C);
    D_0048BF60.unk28 = 1;
    D_0048BF60.unkCA = 1;
    initialize_temporary_scene_actor_storage_candidate();
    if (D_0035FFD0.item == 0) {
        D_0035FFD0.owner = 0;
    } else {
        D_0035FFD0.owner = D_0048BBE0[D_0035FFD0.item];
    }
    cnt = D_0023BE14;
    D_0035FFD0.n = 0;
    for (i = 0, n = 0; i < cnt; i++) {
        o = &D_00476DD0[i];
        o->visible = 0;
        st = o->unkBA0;
        if (st & 0x5E0) {
            continue;
        }
        if (D_0035FFD0.who2 == 4 || D_0035FFD0.who2 == 5) {
            if (D_0035FFD0.owner == 0) {
                continue;
            }
            if (D_00476DD0[D_0035FFD0.owner - 1].unk1E2 != o->unk1E2) {
                continue;
            }
        } else if (D_0035FFD0.who2 == 6) {
            if (D_0035FFD0.owner - 1 != i && D_0048AC10.players[D_0035FFD0.owner - 1][1] != o->unk1E2) {
                continue;
            }
        }
        D_0035FFD0.chr[n] = o->unkB98;
        D_0035FFD0.status[n] = st;
        D_0035FFD0.pl[n] = o->kind;
        n++;
        D_0035FFD0.n++;
    }
    if (D_0035FFD0.owner != 0) {
        for (i = 0; i < D_0035FFD0.n; i++) {
            if (D_0035FFD0.pl[i] == D_0035FFD0.owner - 1) {
                D_0035FFD0.owner = i + 1;
                break;
            }
        }
    }
    D_0035FFD0.room[0] = D_00306590.scenario;
    D_0035FFD0.room[1] = D_00306590.unk1C;
    D_0035FFD0.room[2] = D_00306590.unk1E;
    if (D_0035FFD0.kind != 1) {
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        func_005BC690();
        AdxDelete__Fv();
    } else {
        func_00341B50();
    }
    D_003AEF6C[0] = 0;
    D_003AEF70[0] = -1;
    if (func_005BC430() != 0) {
        D_0048BF60.unk28 = 0;
        D_0048BF60.unkCA = 0;
    }
    start_float_overlay_fall(1, 0xFF000000);
    start_letterbox_alpha_ramp(1, 0);
    select_font6_reset_text_workspace();
}
#endif

/* The first free player slot (its number goes into kind); NULL when all 8 are taken. */
DrawObjFull *find_inactive_temporary_scene_actor(void) {
    DrawObjFull *p = D_00360100[0];
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 8; i++, p++) {
        if (p->active == 0) {
            p->kind = i;
            return p;
        }
    }
    return NULL;
}

/* Adds v to the byte list D_0070E4F0. */
void append_scene_character_reservation_unchecked(u8 v) {
    D_0070E4F0[D_0023BE80] = v;
    D_0023BE80++;
}

/* Whether v is 0xFF or in one of the byte lists D_0070E510 and D_0070E4F0. */
s32 func_005C0020(s32 v) {
    s32 i;

    if (v == 0xFF) {
        return 1;
    }
    for (i = 0; i < D_0023BE84; i++) {
        if (D_0070E510[i] == v) {
            return 1;
        }
    }
    for (i = 0; i < D_0023BE80; i++) {
        if (D_0070E4F0[i] == v) {
            return 1;
        }
    }
    return 0;
}

/* release_actor_model_resource_slot_candidate for the four players, then release_motion_family0. */
void func_005BFF40(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        release_actor_model_resource_slot_candidate(i, &D_00476DD0[i]);
    }
    release_motion_family0();
}

/* The first free slot of D_00360104's 16 (not in use, unk1198 clear): made type 10 and taken. */
void *claim_temporary_scene_object_record(void) {
    Pool11A0 *p = D_00360104[0];
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 16; i++, p++) {
        if (p->active == 0 && p->unk1198 == 0) {
            p->type = 10;
            p->unk1198 = 1;
            return p;
        }
    }
    return NULL;
}

/* Fills both byte lists with 0x88 and empties them, then copies n bytes from src into
   D_0070E510. */
void func_005BFFA0(void *src, s8 n) {
    memset(D_0070E510, 0x88, 0x20);
    memset(D_0070E4F0, 0x88, 0x20);
    D_0023BE84 = 0;
    D_0023BE80 = 0;
    memcpy(D_0070E510, src, n);
    D_0023BE84 = n;
}

/* Whether bit 0 of the game state's byte 0x3E is set. */
s32 test_local_scene_acknowledgement_bit(void) {
    return (FIELD(&D_0048BF60, u8, 0x3E) & 1) != 0;
}
