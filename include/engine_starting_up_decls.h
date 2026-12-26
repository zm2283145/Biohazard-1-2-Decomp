/* BOTH GAMES | include > engine_starting_up_decls.h */
#ifndef ENGINE_STARTING_UP_DECLS_H
#define ENGINE_STARTING_UP_DECLS_H

#include "common.h"
#include "enemy.h"
#include "model.h"
#include "task.h"
#include "sprite2d.h"
#include "engine_starting_up_types.h"
#include "tim2.h"

void PatchInitCS(void);
void PatchLoadinDNAS_Init(void);
void Tsk_Execute(void (*fn)(Task *), s16 slot);
void add_memory_handle_in_use(s32 handle);
u32 alloc_front_arena_bytes(u32 size);
void announce_player_left_room(s32 player);
void apply_saved_effect_gain(void);
void apply_stereo_mono_option(s32 sound);
void bind_render_resource_in_arrays(u32 n, s32 i, s32 tex);
void boot_sequence_step(Task *t);
char * build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt);
void clear_all_four_room_sound_work_records(void);
void clear_fade_work(void);
void clear_frame_callbacks(void);
void clear_fullscreen_fade(void);
void clear_heap_checkpoints(void);
void clear_model_part_arena(void);
void clear_model_part_span(u8 *buf);
void clear_resident_callback_slots(void);
void clear_resource_selectors_reset_ids(void);
void clear_scene_resource_trackers(void);
void clear_session_byte_3243CD(void);
void clear_two_shared_motion_bank_cursors(void);
void clear_voice_archive_slot_bytes(void);
s32 compute_placed_sound_volume_pan(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
void conditionally_release_stream_start_wait(s32 n);
void copy_saved_settings(void);
void destroy_model_nodes_and_parts(Slot1468 *m);
s32 disabled_positioned_debug_text_sink(s32 a, s32 b, s32 c, ...);
void draw_debug_text_at_cursor(s32 x, s32 y, const char *fmt, ...);
void draw_debug_text_colored(s32 x, s32 y, s32 color, const char *fmt, ...);
void end_movie_playback(void);
void end_render_pass(void);
s32 find_asset_handle_at_offset(s32 n);
void flSetFPS(s32 wait);
void func_001AB970(u16 scenario);
void func_001B0230(void);
void func_001B02B0(void);
void func_001B1A60(void);
void func_001B1D30(Slot1468 *m);
void RoomEnemies_CollectKinds(void);
void func_001B28A0(void);
void func_001B69B0(void);
void BootTask_End(void);
void Movie_DecodeFrame(void);
void func_001CF590(void);
void func_001CF5A0(s16 *p);
void func_001CFC50(void);
void StatusScreen_LoadTextures(void);
s32 UpdatePatch_LoadStep(void);
extern char *gAssetNamePrefixes[2];
extern s8 gPlayerCount;
s32 get_current_asset_registry_key(void);
void go_to_game(void);
void go_to_network_screens_second_task(void);
void init_cached_render_mode(s32 keep);
void init_movie_player(void);
void init_transition_frontend(void);
void initialize_model_part_record_arena(s32 count);
void invoke_overlay_810F40_in_mode1(void);
s32 is_player_in_session(s32 i);
void load_cutscene_texture_list_key_3000(u8 n);
void load_default_texture_list_at_key_2500(void);
void load_demo_common_textures(s32 *tex);
void load_demo_shared_textures(void);
void load_effect_texture_list(void);
void load_effect_texture_list_2(void);
s32 load_event_list(u32 addr);
s32 load_event_list_to_addr(u32 addr);
void load_font_file(u32 n);
s32 load_item_message_event_list(u32 addr);
void load_item_message_text_table(void *buf);
void load_lobby_player_textures(s32 a, s32 b, s8 *list);
void load_lobby_sound_bank(void);
void load_missing_lobby_textures(void);
void load_model_materials(Slot1468 *m, void *model, s16 *tex);
void load_model_parts(Slot1468 *m, void *model, u8 mode);
void load_named_assets_pair(void);
void load_relocate_dispatch_room_sections(void);
void load_room_lighting(void);
void load_scenario_common_sound_bank_slot1(u16 scenario);
void load_scenario_env_archive(s32 scenario);
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n);
void load_special_item_message_table(void *buf);
s32 load_texture_file_by_id(const char *name, s32 id, s32 mode);
void load_texture_list_file(u32 arg, s32 id);
void load_voice_archive_slot(s32 player, s32 kind);
void pop_front_arena_checkpoint(u32 *mark);
void printf_at_in_color(s32 x, s32 y, s32 size, s32 color, const char *fmt, ...);
void push_front_arena_checkpoint(u32 *mark);
s32 query_stream_channel(s32 n, s32 what);
s32 query_stream_channel_start_ready(s32 n);
u8 * record_pool_reserve(s32 count, s32 owner);
void refresh_spk_spm_resource_tables(void);
s32 register_texture_bytes(u32 tim, s32 id);
void release_active_model_record(s8 *held);
void release_all_motion_cache_tokens(void);
void release_all_motion_handles(u16 *anims);
void release_asset_key_range_from_pair_table(s32 n);
void release_cached_models(void);
void release_common_ui_keys_1_to_6(void);
void release_extra_motion_stores(void);
void release_model_alt_status_gate(Slot1468 *m);
void release_model_and_node_ownership(Slot1468 *m);
void release_model_parts_and_motion(Slot1468 *m);
void release_model_parts_keep_motion(Slot1468 *m);
void release_motion_store_pairs(void);
void release_scene_caches_variant(void);
void release_scene_motion_resources(void);
void release_scene_subsystems(void);
void release_selection_textures(s32 n);
void reload_motion_banks_on_room_change(void);
void remove_memory_handle_in_use(s32 handle);
void remove_resident_callback_slot(s16 slot);
void replace_lobby_room_texture_key(s32 a, s32 b, s32 c);
void replace_resident_callback_slot(void (*fn)(Task *), s16 slot);
void request_overlays(s8 ovl, s8 ovl2);
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c);
s32 request_voice_archive_member(s32 player, s32 kind);
void rescache2_release_by_handle(s32 handle);
s32 rescache_lookup_by_index_array(s16 *tex, s32 n);
void reset_memory_handles_in_use(void);
void reset_packet_groups_in_use(void);
void reset_saved_settings(void);
void resource_release_low_high_handles(s32 handle);
void restart_stream_backend(s32 n);
s32 restore_channel_level_and_unpause(s32 n);
void return_to_front_end(void);
void run_boot_task(Task *t);
void run_frame_tasks(void);
void select_stream_backend_afs_entry_by_name(s32 slot, const char *name);
void service_adx_vblank(void);
void service_sound_bank_queue(void);
void service_stream_volume_ramps(void);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void set_clay_buffer_address(s32 value);
void set_screen_adjust(s32 x, s32 y);
s32 set_stream_channel_level(s32 n, s32 vol);
s32 start_ADXT_archive_member(s32 n, s32 fid, s32 ptid);
void start_boot_systems(void);
void start_front_end_task(void);
void start_owned_e3_mix_adx_on_channel_zero(void);
void start_session_options(void);
void stop_stream_channel_after_backend_noop(s32 n);
u16 take_material_slot(void);
u8 * take_node_block(void);
s32 test_any_room_owner_by_session_mode(s32 player);
s32 EnemySet_IsInPlayersArea(EnemySet *e);
void unpause_three_nonnull_stream_channels(void);
void update_all_controllers(void);
void zero_motion_stores_reset_id_map(void);
s32 rescache_lookup_current(s32 id);
void Frame_RunSystemFrames(s32);

void Backdrop_DrawBarsAndFade(void);
void D_599570(Task *t);          /* NETWK.BIN */
void D_599730(Task *t);          /* NETWK.BIN */
void D_5CD580(Task *t);          /* GAME.BIN */
void DrawCb_Init(void);
void DrawCb_Reset(void);
void DrawCb_ResetAndRun(void);
void Fade_StepFullAndArea(void);
void Letterbox_Update(Task *t);
void LevelFade_Update(Task *t);
void Logo_Draw(s32 logo);
void Mat_CopySlot(Mat44 *dst, s32 n);
s32 Render_ApplyState(u8 cmd, u32 arg);
void allocate_game_system_memory(void);
void bind_actor_or_common_spk_subtables(u8 *data, s32 kind, s32 slot);
void flPS2VramFullClear(void);
void func_00820200(void);     /* SINGLE.BIN */
void func_00820820(void);     /* SINGLE.BIN */
void func_00820860(s32 to, void *msg, s32 kind, s32 a3);  /* NETAQ.BIN */
void func_00820AA0(void);     /* SINGLE.BIN */
void func_00820F30(void);     /* NETAQ.BIN */
void func_008212F0(s32 player, s32 a, s32 b);  /* NETAQ.BIN */
s32 func_00821590(s32 room);   /* NETAQ.BIN */
s32 func_00821750(void);      /* SINGLE.BIN */
void func_00821B10(s32 player, s32 a, s32 b);  /* SINGLE.BIN */
s32 func_00821D00(s32 i);     /* SINGLE.BIN */
s32 func_00821D20(s32 room);   /* SINGLE.BIN */
void func_008229C0(void);     /* NETAQ.BIN */
s32 func_34B0C0();
void func_5998C0(void);
/* The game overlay's room lighting, by the names main links them under. */
void func_67FB70(u8 *file, s32 size);   /* RoomLightSet_Load */
void func_680090(u8 *file, s32 size);   /* RoomLight_Load */
void func_6814A0(void);                 /* instantiate_default_lighting_handles */
s32 func_743F50(s8 *a, s8 *b, u8 *data, s32 size, s32 bufSize);
void init_boot_graphics_and_image(void);   /* system init: graphics, IOP modules, ... */
s32 Room_GetSpeechVariant(void);
s32 project_and_emit_gouraud_line(WorldLine *l);
void read_snd_file_and_install_bank(const char *name, u32 slot);
void reset_scene_auxiliary_work_pools(void);
s32 run_system_frame_step(void);   /* per-frame work */
char *strtok(char *s, const char *delim);
extern s8 DP_end, DP_cnt, DP_r_no, DR_NO_0;
extern char *gScenarioNamesJapanese[];
extern s16 D_002167D0[];        /* bits set at start, -1 terminated */
extern u32 D_002167F0[];    /* blend flags of each source factor */
extern u32 D_00216820[];    /* and of each destination factor */
extern char *D_00216C20[];     /* the font files in ROMDATA.AFS */
extern char D_00217248[];       /* "Nov 17 2003" */
extern char D_00217258[];       /* "22:18:28" */
extern char *D_00217270[12];    /* "Jan" ... "Dec" */
extern s32 D_00218E50[4]; /* offsets of the cockpit's 4 textures */
extern char D_002319D0[];   /* "s%02denv.afs" */
extern char D_002319E0[];   /* "movie%03d.afs" */
extern char D_00231A08[];   /* "vo001%02d.afs" */
extern char D_00231A40[];        /* "cdrom0:\IOP\MODULES\DNAS280.IMG;1" (IOP replacement image) */
extern char D_00231A70[];        /* "cdrom0:\IOP\MODULES\DRIVE.DAT;1" (packed IOP modules) */
extern char D_00231A90[];        /* "cdrom0:\IOP\MODULES\USBD.IRX;1" */
extern char D_00231AB0[];        /* "cdrom0:\IOP\MODULES\USBKB.IRX;1" */
extern char D_00231AD0[];        /* "keybd=1" */
extern char D_00231B18[];
extern char D_00231C70[];       /* "%s" */
extern char D_00231FB0[]; /* "vo001%02d.afs" */
extern char D_00232020[];       /* "%02d" */
extern char D_00232028[];       /* "0%s" */
extern char D_00232030[];       /* "%s" */
extern char D_00232038[];       /* "%s%s%s%s%s" */
extern char D_00237FE0[];   /* "%sEFFECT\ef%02d" */
extern char D_00237FF0[];   /* "%sEFFECT\def%02d" */
extern char D_00238008[];   /* "NPC\LOW\N" */
extern char D_00238018[];   /* "NPC\N" */
extern char D_00238020[];   /* "PL\LOW\P" */
extern char D_00238030[];   /* "PL\P" */
extern char D_00238038[];   /* "PL\EP" */
extern char D_00238040[];   /* "PL\HIGH\HP" */
extern char D_00238050[];   /* "PL\HP" */
extern char D_00238058[];   /* "NPC\HIGH\HN" */
extern char D_00238068[];   /* "NPC\HN" */
extern char D_00238090[];
extern char D_00238190[];   /* "data\rom\scene\item_msg\evelist.dat" */
extern char D_002381C0[];
extern char D_002381F0[];
extern char D_002384F0[]; /* "data\rom\scene\pit_tex\cockpit.tex" */
extern char D_00238518[]; /* "%ssii_%03d.tm2" */
extern char D_00238530[]; /* "data\rom\scene\item_msg\" */
extern char D_00238550[]; /* "sii_%03d.itt" */
extern char D_00238560[];   /* "data\rom\scene\pit_tex\select.tex" */
extern char D_002385D8[]; /* "weapon%02d" */
extern char D_00238618[]; /* "pl%02d_voi" */
extern char D_00238638[];   /* "s%02d_com" */
extern char D_00238650[];   /* "%s/r%03d.evb" */
extern char D_00238660[];   /* "data/rom/scene/script" */
extern char D_00238678[];   /* "r%03d.evb" */
extern char D_00238688[];   /* "%s/r%03d.sgl" */
extern char D_002386A0[];   /* "data/rom/scene/single" */
extern char D_002386B8[];   /* "r%03d.sgl" */
extern char D_002386C8[]; /* "%s/r%03d.bin" */
extern char D_002386E0[]; /* "data/rom/scene/message" */
extern char D_002386F8[]; /* "%s/r%03du.bin" */
extern char D_00238708[]; /* "r%03d.bin" */
extern char D_00238718[]; /* "r%03du.bin" */
extern char D_00238760[]; /* "data/rom/scene/spk/r%03d/sp%02d%02d%02d.bin" */
extern char D_00238790[]; /* "sp%02d%02d%02d.bin" */
extern char D_002387B0[]; /* "data/rom/scene/spk/r%03d/sp%02d%02d08.bin" */
extern char D_002387E0[]; /* "sp%02d%02d08.bin" */
extern char D_00238800[]; /* "data/rom/scene/spk/r%03d/spm%02d%02d%02d.bin" */
extern char D_00238830[]; /* "spm%02d%02d%02d.bin" */
extern char D_00238850[]; /* "data/rom/scene/spk/r%03d/spm%02d%02d08.bin" */
extern char D_00238880[]; /* "spm%02d%02d08.bin" */
extern char D_002388A0[]; /* "data/rom/scene/rtp/r%02d.rtp" */
extern char D_002388C0[]; /* "r%02d.rtp" */
extern char D_002388D0[];   /* "%s/r%03d.npc" */
extern char D_002388E0[];   /* "data/rom/scene/npc_set" */
extern char D_002388F8[];   /* "r%03d.npc" */
extern char D_00238910[];
extern char D_00238930[];
extern char D_00238950[];
extern char D_00238970[];
extern char D_00238990[];
extern char D_002389B0[];
extern char D_002389C8[]; /* "%s/r%02d.epp" */
extern char D_002389E0[]; /* "data/rom/scene/em_set" */
extern char D_00238D20[];
extern char D_00238D40[];
extern char D_00238D48[];
extern char D_00238D50[];
extern char D_00239B90[];       /* "1000" */
extern f32 D_00239C88;    /* 59.94 Hz */
extern f32 D_00239CFC;
extern s8 D_00239F50[3]; /* channels per stream */
extern u8 D_00239F58[8];        /* name slots, 0xFF terminated */
extern u8 D_00239F68[2]; /* the debug text's font sizes (width, height) */
extern u8 D_00239F69[2];
extern s32 D_00239F98;          /* frames until the next clock read */
extern char *D_0023A080[1];
extern char *D_0023A084[1];
extern char *D_0023A088[1];
extern char *D_0023A08C[1];
extern char *D_0023A090[1];
extern char *D_0023A094[1];
extern char *D_0023A098[1];
extern char *D_0023A09C[1];
extern char *D_0023A0A0[1];
extern char *D_0023A0A4[1];
extern char *D_0023A0A8[1];
extern char *D_0023A0AC[1];
extern char *D_0023A0B0[1];
extern char *D_0023A0B4[1];
extern char *D_0023A0B8[1];
extern char *D_0023A0BC[1];
extern char *D_0023A0C0[1];
extern s32 D_0023BA98;       /* frames sent */
extern s32 D_0023BB0C;   /* everything muted */
extern s32 D_0023BB10;   /* streams created */
extern u32 D_0023BB18[2]; /* sized, so it is addressed through $gp */
extern s32 D_0023BB20;          /* deepest mark used */
extern s32 D_0023BB24;          /* most memory taken under one mark */
extern s32 D_0023BB2C;
extern s32 D_0023BB30;          /* per-frame callbacks registered (font.c) */
extern void *D_0023BB50;
extern f32 D_0023BB60;
extern u32 D_0023BB68[2];       /* heap mark for the game */
extern u16 D_0023BB9C; /* random seed (sounds, effects) */
extern u16 D_0023BBA8;
extern s32 gUpdatePatchResult;      /* UpdatePatch_LoadStep's answer (0: still working) */
extern s32 D_0028216C[];
extern s32 D_00282170[];
extern u8 D_00294C80[];
extern s32 D_0029B050[3];
extern void *D_0029B0A8[4];      /* work areas */
extern char D_0029B480[];
extern char D_0029BC80[];
extern char D_0029C480[];
extern char D_002F87F0[];     /* the game's version stamp: a date and time, set at start-up (gameinit.c) */
extern u8 D_003063A0[];   /* (in a structure not mapped yet) */
extern s32 D_003065C4[];   /* (Options) */
extern u8 D_003065D0[];     /* (Options) */
extern u8 D_003065D1[];
extern u8 D_003065D2[];
extern u8 D_003065D3[];
extern char D_00320B50[][0x40];
extern char D_00320F50[][0x40];
extern u8 D_0035C580[];         /* (SUBMAIN.BIN) */
extern s32 D_0048BFB4[]; /* the music on each stream */
extern char cng_netAQ[];   /* boot path: argv[0] */
extern char gAssetFileName[];   /* the name */
extern u8 gBackgroundColour[];
extern s32 gDiscLockOn;          /* a movie is playing (CRI Sofdec runs the frame) */
extern s32 gFrameStepPhase;
extern u16 gGamePaused;        /* the game is paused */
extern char *gLobbyPictureFiles[], *gLobbyPlayerPictureFiles[];
extern s8 gPendingMainOverlay;    /* overlay to load next frame (slot 0x540000), -1 none */
extern s8 gPendingSecondOverlay;    /* overlay to load next frame (slot 0x820000), -1 none */
extern s32 gRenderPassOpen;          /* drawing open (misc2.c) */
extern char kTexSuffix[];   /* ".TEX" */
#ifdef VERSION_F2
void D_00594220(Task *t);
s32 func_001DBDC0(Task *t);
extern s32 gBootNoticeSprites[2][5];    /* two sprite descriptions */
extern char kEffectFileNamePattern[];
extern char kEffectDefFileNamePattern[];
extern char kEventListFileName[];
extern char kSpecialItemMessagesFileName[];
extern s16 gBootNoticeScreen[];
#endif

extern AxisLine D_00216930[3];      /* the unit axes */
extern TexRange D_00218DA0[], D_00218DA4[];
extern Delims D_00239FA0;
extern AdxStreamVol D_0029B064[];
extern AdxStreamTarget D_0029B068[];
extern GameAreas D_003065D8;   /* addresses of the game's memory areas */
extern DriveEntry D_01000008[]; /* DRIVE.DAT's entries once it is loaded at 0x01000000 */
extern AdxStream gAdxStreams[3];
extern HeapMark gHeapCheckpoints[8];

extern sceCdCLOCK D_0023BB88;
extern s32 gAssetKeyBase; /* texture id base for the next loads */
s32 flReleaseTextureHandle(u32 tex);
s32 flReleasePaletteHandle(u32 pal);
s32 flRetrieveTextureInfo(PixFormat *fmt, s32 handle);
u32 flCreateTextureFromBMP_mem(u8 *bmp, u32 flag);
s32 flInitialize(s32 w, s32 h);
s32 flPS2DmaWait(void);
extern s32 flHeight; /* screen height */
extern s32 flWidth; /* screen width */
extern u32 flPs2FBA;
extern s32 D_0029CC80[];
s32 init_audio_streams(void);
extern char D_00231C80[];
extern char D_00231CA0[];
void release_motion_families_one_and_two(void);
void load_character_motion_banks(u16 id);
extern u16 gOptionsRoom[];    /* the room we are in: gOptions.room under its own name */
extern u16 D_0048B7B0[];
extern u16 D_0048B8B0[];
extern u16 D_0048B9B0[];
extern u16 D_0048B9B2[];
extern s32 D_006D6150[];    /* enemy types whose models are shared, one bit each */
extern s32 *CurDevice;
void update_player_ctrls(void);
void build_menu_input_snapshot(void);
void ADXT_SetOutputMono(int flag);
extern u8 D_00476DC5[]; /* per player: a pending reset (D_00470090 + 0x6D35) */
extern s32 *D_00217084[]; /* gSoundFalloffTables[1] */
s32 flPS2DmaInterrupt(s32 channel);
s32 flPADInitialize(void);
extern s32 D_0023BAA8;
extern s32 gClays;

#ifdef VERSION_F2
s32 begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero(s32 ptid, const char *name, void *dir, void *buf);
void func_001B5920(void);
extern char *D_002187F0[];
extern char *D_00218A30[];
extern char *D_00218AB0[];
extern char *D_00218D20[];
extern s32 D_00218E60[3];
extern s32 D_00218E70[3];
extern s32 D_00218E80[6];
extern s32 D_00218EA0[6];
extern const char D_0023DA28[];
extern char D_00247810[];     /* "data\\rom\\scene\\pit_tex\\demo_com.tex" */
extern s32 D_0024AC9C;
extern void *D_0024ACD8, *D_0024ACDC;
extern u32 D_0024AD70[2];       /* heap mark for the game */
extern u32 D_003065F0[];
extern u32 D_0030661C[];
extern u32 D_00306634[];
/* File 2 keeps some of the area addresses with the options and the rest in a block of their own. */
extern u32 D_003137F8[];
extern u32 D_00313800[];
extern u32 D_00313820[];
extern u32 D_00313824[];
extern u32 D_00313830[];
extern u32 D_00313840[];
extern u32 D_00313844[];
extern u32 D_00313848[];
extern u32 D_0031388C[];
extern u8 D_541120[];
#endif

#ifdef VERSION_F2
/* build_texture_file_name's tables in File 2 (bootinit.c gives File 1's names to those both games have). */
extern char *D_00249570[1];
extern char *D_00249574[1];
extern char *D_00249578[1];
extern char *D_0024957C[1];
extern char *D_00249580[1];
extern char *D_00249584[1];
extern char *D_00249588[1];
extern char *D_0024958C[1];
extern char *D_00249590[1];
extern char *D_00249594[1];
extern char *D_00249598[1];
extern char *D_0024959C[1];
extern char *D_002495A0[1];
extern char *D_002495A4[1];
extern char *D_002495A8[1];
extern char *D_002495AC[1];
extern char *D_002495B0[1];
extern char *D_002495B4[1];
extern char *D_002495C0[1];
extern char *D_002495C4[1];
extern char *D_002495C8[1];
extern char *D_002495CC[1];
extern char *D_002495D0[1];
extern char *D_002495D4[1];
extern char *D_002495D8[1];
extern char *D_002495DC[1];
extern char *D_002495E0[1];
extern char *D_002495E4[1];
extern char *D_002495E8[1];
extern char *D_002495EC[1];
extern char *D_002495F0[1];
extern char *D_002495F4[1];
extern char *D_002495F8[1];
extern char *D_002495FC[1];
extern char *D_00249600[1];
extern char *D_00249604[1];
extern char *D_002495B8[1];
extern char *D_00249608[1];
extern char *D_002495BC[1];
extern char D_002472E8[];   /* "NPC\LOW\N" */
extern char D_002472F8[];   /* "NPC\N" */
extern char D_00247300[];   /* "PL\LOW\P" */
extern char D_00247310[];   /* "PL\P" */
extern char D_00247318[];   /* "PL\EP" */
extern char D_00247320[];   /* "PL\HIGH\HP" */
extern char D_00247330[];   /* "PL\HP" */
extern char D_00247338[];   /* "NPC\HIGH\HN" */
extern char D_00247348[];   /* "NPC\HN" */
extern char *D_0021F420[];
extern char *D_0021F710[];
extern char *D_0021F680[];
extern char *D_0021F9A0[];
char *func_001D4060(s32 n, s32 kind);
char *func_001D40D0(s32 n, s32 kind);
#endif

#ifdef VERSION_F2
/* File 2's talk work (game overlay) as refresh_spk_spm_resource_tables sees it: from 0xA34, per character, the player
   slot that plays it (speech_2_f2.c fills it as D_007604F4); 0xFF when it has no speech. */
typedef struct {
    u8 unk0[0xA34];
    u8 slotOfCharacter[8];  /* 0xA34 */
} TalkWorkSlots;
extern TalkWorkSlots gTalkWork;
#endif

#endif
