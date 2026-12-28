/* BOTH GAMES | game > scripts > scripts_3.c */
/* GAME.BIN: the room script online. Thread 1 runs once for every player (as that player, so
   per-player instructions act for each), and what each run did to the event flags is merged;
   the opcode table D_00708490 says which instructions to skip for someone else. */

#include "common.h"
#include "script_args.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "zone.h"
#include "sgl.h"
#include "gamedecl.h"

typedef s32 (*ScriptOp)(u32 *args);

typedef struct {
    ScriptOp fn;
    u8 notOthers;       /* 0x04: skipped while running as another player */
    u8 notGuests;       /* 0x05: skipped for players 2 and up */
    u8 notMine;         /* 0x06: skipped while running as ourselves (gScriptOwner 2) */
    u8 unk7;
} NetOp;

typedef struct {
    u32 unk0[0x60];
    u32 ev[0x10];       /* 0x180: = gEventFlags */
    u32 ev2[0x10];      /* 0x1C0: = gGlobalFlags */
} SceneFlags;

/* (SINGLE.BIN) per room: its script's routine table */
typedef struct {
    u32 **tbl;
    u8 unk4[0xA4 - 4];
} RoomScriptRef;

extern NetOp D_00708490[];
extern s32 gScriptPlayerNo;          /* the player it runs as, 1-based (0: the scene) */
extern s32 gScriptRoom;          /* their id */
extern s32 gScriptOwner;          /* 0: ours, 1: another player's */
extern SceneFlags D_0048AC10;
extern u32 gEventFlags[0x10];
extern u32 gGlobalFlags[0x10];
extern u32 D_007246B0[0x20];    /* the flags before */
extern u32 D_007246F0[0x10];
extern u32 D_00724530[3][0x20]; /* what each player's run set */
extern u32 D_007243B0[3][0x20]; /* and cleared */
extern u8 D_00708478[][4];      /* by character kind: the thread its player runs */
extern DrawObjFull gPlayers[];

/* The per-player flags: run as the scene (gScriptPlayerNo 0) a flag is all three players' (rows 1-3
   of D_0048ABD0, 0x10 words each; the second set from D_0048AC90), else the player's own. */
extern u32 D_0048ABD0[][0x10];

extern u32 D_0048AC50[0x10];
extern u32 D_0048AC90[][0x10];
extern u32 D_0048ACD0[0x10];
extern u32 D_0048AD10[0x10];
extern u32 D_0048AD50[0x10];
extern u32 D_0023BE14;          /* players */
extern RoomScriptRef D_0084E344[];

s32 Script_IsIfInstruction(u32 insn);
void memcpy(void *dst, const void *src, s32 n);
void func_006CCEE0(s32 t);
s32 query_second_context_selected_script(u32 n);
void EvFlag_PutAsOurs(s32 id, s32 on);
void EvFlag_PutAsScenario(s32 id, s32 on);
void select_single_actor_weight_profile_candidate(DrawObjFull *p, s32 mode);   /* SINGLE.BIN */
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);    /* SINGLE.BIN */
void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v);    /* SINGLE.BIN */
void Char_DropHeldItems(DrawObjFull *p, s32 a);
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place);
s32 positions_not_strictly_within_radius(f32 r, f32 *pos, f32 *to);
s32 script_op_1ab_deactivate_selected_single(u32 *args);
void select_single_resource_variant(s32 a, s32 b, s32 c);        /* SINGLE.BIN */
Zone *Zone_FindDoorSub(u8 id, s32 which);
void set_indexed_upper_scene_render_mask_bit_candidate(s32 n);
void clear_indexed_upper_scene_render_mask_bit_candidate(s32 n);

#ifndef VERSION_F2
s32 Scr_AllCamerasOn();

s32 Scr_AllLightsOn();

s32 Scr_CameraOff();

s32 Scr_CameraOn();

s32 Scr_ClearSceneSlots();

s32 Scr_ClearVars();

s32 Scr_Else();

s32 Scr_EndIf();

s32 Scr_FlagWordClear();

s32 Scr_FlagWordClearTold();

s32 Scr_FlagWordSet();

s32 Scr_FlagWordSetTold();

s32 Scr_GiveCharExtraItem();

s32 Scr_GiveEnemyExtraItem();

s32 Scr_GiveKindExtraItem();

s32 Scr_HideRoomPart();

s32 Scr_IfAllPlayersInRoom();

s32 Scr_IfCamera();

s32 Scr_IfDifficulty();

s32 Scr_IfEventFlag();

s32 Scr_IfFlagAB();

s32 Scr_IfFlagB();

s32 Scr_IfItemCount();

s32 Scr_IfItemTaken();

s32 Scr_IfKindInGame();

s32 Scr_IfOurKind();

s32 Scr_IfPlayerCountInRoom();

s32 Scr_IfPlayerInRoom();

s32 Scr_IfPlayerTest();

s32 Scr_LightOff();

s32 Scr_LightOn();

s32 Scr_LoopBack();

s32 Scr_LoopBackAndYield();

s32 Scr_LoopStart();

s32 Scr_MakeItemArea();

s32 Scr_Message();

s32 Scr_NextRoutine();

s32 Scr_NextRoutineAndYield();

s32 Scr_Nop();

s32 Scr_PlaceNpc();

s32 Scr_PlayMusic();

s32 Scr_ReleaseCamera();

s32 Scr_RemapAbsentChars();

s32 Scr_ResetExamine();

s32 Scr_RestoreItem();

s32 Scr_SelectLightSet();

s32 Scr_SetActorState();

s32 Scr_SetDoorLock();

s32 Scr_SetEnemyGroupGone();

s32 Scr_SetExamine();

s32 Scr_SetFlagByZone();

s32 Scr_SetFlagWhenEnemiesInZone();

s32 Scr_SetFlagWhenInZone();

s32 Scr_SetOption();

s32 Scr_SetVar();

s32 Scr_SetupEvent();

s32 Scr_ShowItem();

s32 Scr_Skip();

s32 Scr_Sleep();

s32 Scr_StartEvent();

s32 Scr_TakeItem();

s32 Scr_TimerOff();

s32 Scr_TimerOn();

s32 ScriptOp_DrawTickTimer();

s32 func_0065C570();

s32 func_0065D640();

s32 func_00660F70();

s32 func_006CE2C0();

s32 script_op_1a1_set_single_actor_weight(u32 *args);

s32 script_op_1a5_set_eight_active_single(u32 *args);

s32 script_op_1a7_clear_single_actor(u32 *args);

s32 script_op_1a8_set_eight_active_single(u32 *args);

s32 script_op_1a9_deactivate_single_actor(u32 *args);

s32 script_op_1ad_mark_active_first_three();

s32 script_op_actor_control_adapter_6671d0();

s32 script_op_add_counter_four();

s32 script_op_add_resource_to_type7_actor();

s32 script_op_adjust_actor_matrix();

s32 script_op_arm_type35_records();

s32 script_op_arm_zones_0_2();

s32 script_op_arm_zones_1();

s32 script_op_call_1ae190_zero();

s32 script_op_call_1b3c40();

s32 script_op_call_681c70();

s32 script_op_call_scene_parameter_577ab0();

s32 script_op_call_scene_parameter_577b00();

s32 script_op_change_global_byte();

s32 script_op_clear_actor_mapping_flag80();

s32 script_op_clear_alternate_actor_mapping();

s32 script_op_clear_extended_flag_bit();

s32 script_op_clear_flag();

s32 script_op_clear_global_mask_all();

s32 script_op_clear_global_mask_bit_4b9d0c();

s32 script_op_clear_record32_flag1();

s32 script_op_clear_resource_flag10();

s32 script_op_clear_strided_halfword_bank();

s32 script_op_condition_any_actor_excluded_predicate();

s32 script_op_condition_byte_flag_bank();

s32 script_op_condition_consume_session_counter();

s32 script_op_condition_counter_four_unsigned_compare();

s32 script_op_condition_flag_bank();

s32 script_op_condition_halfword_mask();

s32 script_op_condition_mapped_resource_presence();

s32 script_op_condition_mapped_resource_type();

s32 script_op_condition_predicate_equals_one();

s32 script_op_condition_predicate_nonzero();

s32 script_op_condition_selected_actor();

s32 script_op_condition_selected_actor_room();

s32 script_op_condition_sequence_state_four();

s32 script_op_condition_session_mode_zero();

s32 script_op_condition_strided_halfword();

s32 script_op_condition_strided_plus4();

s32 script_op_create_actor_callback_task();

s32 script_op_create_callback_task_5d8850();

s32 script_op_create_callback_task_5d93f0();

s32 script_op_create_linked_task_type_five();

s32 script_op_create_resource_callback_task_6b7000();

s32 script_op_disarm_switch_zones_b();

s32 script_op_disarm_type33_records();

s32 script_op_disarm_zones_0_2();

s32 script_op_disarm_zones_1();

s32 script_op_duplicate_byte_adapter_63f370();

s32 script_op_enable_records_matching_words();

s32 script_op_entity_parameter_adapter();

s32 script_op_entity_signed_byte_parameter();

s32 script_op_file1_return_only();

s32 script_op_flag_value_adapter();

s32 script_op_flag_value_adapter_5709e0();

s32 script_op_give_partner_item();

s32 script_op_give_slot_partner_item();

s32 script_op_halfword_adapter_570120();

s32 script_op_insert_object_halfword_pair();

s32 script_op_object_action_adapter_6844c0();

s32 script_op_object_create_default_adapter();

s32 script_op_object_flags_40000000();

s32 script_op_object_flags_40000008();

s32 script_op_object_flags_select_high_bit();

s32 script_op_object_position_adapter();

s32 script_op_object_release_and_notify();

s32 script_op_queue_actor_control();

s32 script_op_queue_actor_control_with_mode();

s32 script_op_queue_actor_type_control();

s32 script_op_queue_selected_actor_parameter();

s32 script_op_queue_selected_actor_request();

s32 script_op_raise_global_request_4bae30();

s32 script_op_random_filtered_type_five();

s32 script_op_remove_object_pairs_all_rows();

s32 script_op_remove_object_pairs_row();

s32 script_op_resource_signed_byte_adapter();

s32 script_op_resource_two_halfword_adapter();

s32 script_op_restart_type_five_byte_parameter_candidate();

s32 script_op_restart_type_five_three();

s32 script_op_restart_type_five_with_byte6e();

s32 script_op_scenario1c_reassign_type1b_room_candidate();

s32 script_op_secondary_noop_192();

s32 script_op_select_actor_resource_by_id_candidate();

s32 script_op_select_actor_type_resource_candidate();

s32 script_op_select_object_resource_candidate();

s32 script_op_select_paired_control_action();

s32 script_op_selected_actor_transition_candidate();

s32 script_op_sequence_parameter_adapter();

s32 script_op_sequence_percent_parameter();

s32 script_op_set_actor_target_transform();

s32 script_op_set_all_actor_byte54d();

s32 script_op_set_alternate_actor_mapping();

s32 script_op_set_armed_type33_toggle();

s32 script_op_set_bounded_actor_flag80000();

s32 script_op_set_extended_flag_bit();

s32 script_op_set_flag_on_actor_pair_match();

s32 script_op_set_global_byte_4bae89_bit1();

s32 script_op_set_global_mask_all();

s32 script_op_set_global_mask_bit_4b9d0c();

s32 script_op_set_grid_object_pos();

s32 script_op_set_matching_resource_triplet();

s32 script_op_set_matching_resource_two();

s32 script_op_set_partner_action();

s32 script_op_set_record32_flag1();

s32 script_op_set_resource_flag10();

s32 script_op_set_resource_flag20();

s32 script_op_set_resource_quantity_with_cap_candidate();

s32 script_op_set_room_timer();

s32 script_op_set_scaled_parameters();

s32 script_op_set_selected_actor_flag400();

s32 script_op_set_session_flag_from_actor_resource_test();

s32 script_op_set_strided_halfword_bank();

s32 script_op_set_type_five_indexed_halfword();

s32 script_op_set_type_four_word68();

s32 script_op_set_type_one_halfword86();

s32 script_op_set_type_one_packed_parameter();

s32 script_op_set_zone_value();

s32 script_op_signed_byte_adapter_6ae310();

s32 script_op_signed_byte_adapter_6ae390();

s32 script_op_sound_with_optional_position();

s32 script_op_start_actor_callback();

s32 script_op_store_actor_byte54d();

s32 script_op_store_banked_halfword_4ba420();

s32 script_op_store_global_byte_4b9d17();

s32 script_op_store_global_halfword_49f788();

s32 script_op_store_global_word_49f784();

s32 script_op_store_indexed_byte_4b9da0();

s32 script_op_store_session_counter();

s32 script_op_subtract_counter_four();

s32 script_op_three_argument_message_adapter();

s32 script_op_three_byte_adapter_5a8f40();

s32 script_op_update_matching_scene_record_transform();

s32 script_op_warp_partner_to_room();
void Scr_ArmType33Enemies();
#endif
s32 func_006CDA90(u32 *args);
s32 func_006CDC00(u32 *args);
s32 func_006CDD80(u32 *args);
s32 func_006CDFF0(u32 *args);
s32 func_006CEB20(u32 *args);
s32 func_006CEDB0(u32 *args);
s32 script_op_1a0_select_single_resource(u32 *args);
s32 script_op_1a4_set_active_single_actor(u32 *args);
s32 script_op_1a6_set_single_actor(u32 *args);
s32 script_op_1aa_condition_single_actor(u32 *args);
s32 script_op_e3_condition_first_context(u32 *args);
s32 script_op_ed_condition_first_flag(u32 *args);
s32 script_op_ef_condition_second_context(u32 *args);
s32 script_op_f0_clear_room_mask_byte(u32 *args);
s32 script_op_f1_set_room_mask_byte(u32 *args);
s32 script_op_f3_set_scene_half_66(u32 *args);
s32 script_op_f6_activate_category_d_scene(u32 *args);
s32 script_op_route_global(u32 *args);
s32 script_op_route_second_context(u32 *args);
#ifdef VERSION_F2
void Scr_AllCamerasOn();
void Scr_AllLightsOn();
void Scr_CameraOff();
void Scr_CameraOn();
void Scr_ClearVars();
void Scr_Else();
void Scr_EndIfF2();
void Scr_FlagWordClear();
void Scr_FlagWordClearTold();
void Scr_FlagWordSet();
void Scr_FlagWordSetTold();
void Scr_GiveCindyExtraItems();
void Scr_IfAllPlayersInRoom();
void Scr_IfCamera();
void Scr_IfDifficulty();
void Scr_IfEventFlag();
void Scr_IfFlagAB();
void Scr_IfFlagB();
void Scr_IfItemCount();
void Scr_IfItemTaken();
void Scr_IfKindInGame();
void Scr_IfOurKind();
void Scr_IfPlayerInRoom();
void Scr_IfPlayerTestF2();
void Scr_LoopStart();
void Scr_MessageF2();
void Scr_NextRoutineAndYield();
void Scr_PlaceNpc();
void Scr_PlayMusic();
void Scr_ReleaseCamera();
void Scr_RemapAbsentChars();
void Scr_ResetExamine();
void Scr_SetActorState();
void Scr_SetDoorLock();
void Scr_SetEnemyGroupGone();
void Scr_SetExamine();
void Scr_SetFlagByZone();
void Scr_SetFlagWhenEnemiesInZone();
void Scr_SetFlagWhenInZone();
void Scr_SetOption();
void Scr_SetVar();
void Scr_SetupEvent();
void Scr_Skip();
void Scr_Sleep();
void Scr_StartEvent();
void Scr_TimerOff();
void Scr_TimerOn();
void ScriptOp_DrawTickTimer();
void Script_CallForPlayers();
void f2_func_0066C3E0();
void f2_func_0066CC60();
void f2_func_0066E500();
void f2_func_00670410();
void f2_func_00673DB0();
void f2_func_00674260();
void func_0065C570();
void func_0065D640();
void func_00660F70();
void func_0066C200();
void func_0066C270();
void func_0066C340();
void func_0066C520();
void func_0066C950();
void func_0066CA50();
void func_0066CAD0();
void func_0066CAF0();
void func_0066CB10();
void func_0066CB70();
void func_0066CB90();
void func_0066CBB0();
void func_0066CBD0();
void func_0066CDF0();
void func_0066CE20();
void func_0066CF40();
void func_0066D090();
void func_0066D420();
void func_0066D4F0();
void func_0066D590();
void func_0066D6F0();
void func_0066D8C0();
void func_0066DAC0();
void func_0066DB80();
void func_0066E470();
void func_0066E6D0();
void func_0066E730();
void func_0066E770();
void func_0066E800();
void func_0066E940();
void func_0066E9B0();
void func_0066EB50();
void func_0066EB80();
void func_0066EC20();
void func_0066EF40();
void func_0066EF90();
void func_0066F2A0();
void func_0066FA80();
void func_0066FAA0();
void func_0066FC30();
void func_0066FC50();
void func_0066FC90();
void func_0066FCD0();
void func_0066FD10();
void func_0066FFF0();
void func_006700C0();
void func_006700E0();
void func_00670100();
void func_006701C0();
void func_00670380();
void func_006704A0();
void func_00670530();
void func_006705C0();
void func_00670F30();
void func_00671690();
void func_00671710();
void func_00671810();
void func_00671BD0();
void func_00671D00();
void func_00671D60();
void func_00671DE0();
void func_006720D0();
void func_00672100();
void func_00672150();
void func_00672180();
void func_00672240();
void func_006723F0();
void func_00672E50();
void func_00672F50();
void func_00673670();
void func_006736A0();
void func_00673770();
void func_00673870();
void func_00673A60();
void func_00673B40();
void func_00673B70();
void func_00673EA0();
void func_00673ED0();
void func_00674190();
void func_006741B0();
void func_00674360();
void func_00674380();
void func_006CE2C0();
void func_006D8C10();
void func_006D9610();
void func_006D9760();
void func_006D97F0();
void func_006D9870();
void func_006D9C00();
void script_op_add_counter_four();
void script_op_adjust_actor_matrix();
void script_op_arm_type35_records();
void script_op_arm_zones_0_2();
void script_op_arm_zones_1();
void script_op_call_1ae190_zero();
void script_op_change_global_byte();
void script_op_clear_extended_flag_bit();
void script_op_clear_flag();
void script_op_clear_global_mask_all();
void script_op_clear_global_mask_bit_4b9d0c();
void script_op_clear_record32_flag1();
void script_op_clear_strided_halfword_bank();
void script_op_condition_consume_session_counter();
void script_op_condition_counter_four_unsigned_compare();
void script_op_condition_flag_bank();
void script_op_condition_halfword_mask();
void script_op_condition_predicate_equals_one();
void script_op_condition_predicate_nonzero();
void script_op_condition_sequence_state_four();
void script_op_condition_session_mode_zero();
void script_op_condition_strided_halfword();
void script_op_create_callback_task_5d8850();
void script_op_create_callback_task_5d93f0();
void script_op_create_linked_task_type_five();
void script_op_create_resource_callback_task_6b7000();
void script_op_disarm_switch_zones_b();
void script_op_disarm_zones_0_2();
void script_op_disarm_zones_1();
void script_op_duplicate_byte_adapter_63f370();
void script_op_enable_records_matching_words();
void script_op_give_partner_item();
void script_op_give_slot_partner_item();
void script_op_halfword_adapter_570120();
void script_op_insert_object_halfword_pair();
void script_op_object_action_adapter_6844c0();
void script_op_object_create_default_adapter();
void script_op_object_flags_40000000();
void script_op_object_flags_40000008();
void script_op_object_flags_select_high_bit();
void script_op_object_position_adapter();
void script_op_object_release_and_notify();
void script_op_raise_global_request_4bae30();
void script_op_random_filtered_type_five();
void script_op_remove_object_pairs_all_rows();
void script_op_remove_object_pairs_row();
void script_op_resource_two_halfword_adapter();
void script_op_restart_type_five_byte_parameter_candidate();
void script_op_restart_type_five_with_byte6e();
void script_op_select_actor_resource_by_id_candidate();
void script_op_select_actor_type_resource_candidate();
void script_op_select_paired_control_action();
void script_op_sequence_parameter_adapter();
void script_op_set_global_byte_4bae89_bit1();
void script_op_set_global_mask_all();
void script_op_set_global_mask_bit_4b9d0c();
void script_op_set_grid_object_pos();
void script_op_set_partner_action();
void script_op_set_record32_flag1();
void script_op_set_room_timer();
void script_op_set_scaled_parameters();
void script_op_set_strided_halfword_bank();
void script_op_set_type_five_indexed_halfword();
void script_op_set_type_four_word68();
void script_op_set_type_one_halfword86();
void script_op_set_type_one_packed_parameter();
void script_op_set_zone_value();
void script_op_start_actor_callback();
void script_op_store_banked_halfword_4ba420();
void script_op_store_global_byte_4b9d17();
void script_op_store_global_word_49f784();
void script_op_store_session_counter();
void script_op_subtract_counter_four();
void script_op_three_argument_message_adapter();
void script_op_update_matching_scene_record_transform();
void script_op_warp_partner_to_room();
#endif

#ifdef VERSION_F2
NetOp D_00708490[432] = {
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_LoopStart, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C270, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Skip, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Sleep, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C340, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))f2_func_0066C3E0, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfEventFlag, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C520, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_route_global, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_route_second_context, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))Scr_NextRoutineAndYield, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_CameraOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_CameraOff, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_AllCamerasOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_sequence_parameter_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_sequence_state_four, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_ReleaseCamera, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C950, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_IfCamera, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))func_0066CA50, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066CAD0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066CAF0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066CB10, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_AllLightsOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066CB70, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066CB90, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066CBB0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066CBD0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_IfItemTaken, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))f2_func_0066CC60, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_IfItemCount, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066CDF0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066CE20, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066CF40, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066D090, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_select_actor_resource_by_id_candidate, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_select_actor_type_resource_candidate, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066D420, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066D4F0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066D590, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_FlagWordSet, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_FlagWordClear, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_FlagWordSetTold, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_FlagWordClearTold, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066D6F0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetOption, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_three_argument_message_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_predicate_nonzero, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_predicate_equals_one, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066D8C0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0065C570, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_type_one_packed_parameter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066DAC0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_halfword_mask, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066DB80, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_006CDA90, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_type_one_halfword86, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006CDC00, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_006CDD80, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_zone_value, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetExamine, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_ResetExamine, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_restart_type_five_byte_parameter_candidate, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006CDFF0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_disarm_switch_zones_b, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_006CE2C0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_arm_zones_1, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_disarm_zones_1, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_arm_zones_0_2, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_disarm_zones_0_2, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetDoorLock, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066E470, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))f2_func_0066E500, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_MessageF2, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_select_paired_control_action, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066E6D0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_store_global_byte_4b9d17, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066E730, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066E770, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066E800, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066E940, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_raise_global_request_4bae30, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066E9B0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_PlayMusic, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_call_1ae190_zero, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0065D640, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066EC20, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_create_callback_task_5d93f0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066EB50, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066EB80, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_record32_flag1, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_record32_flag1, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_create_default_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_release_and_notify, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_action_adapter_6844c0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066F2A0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_RemapAbsentChars, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_insert_object_halfword_pair, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_remove_object_pairs_all_rows, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_remove_object_pairs_row, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_PlaceNpc, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_position_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_flags_40000000, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_flags_40000008, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_flags_select_high_bit, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066EF40, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066EF90, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_create_callback_task_5d8850, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_store_global_word_49f784, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_create_resource_callback_task_6b7000, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_create_linked_task_type_five, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_start_actor_callback, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_global_mask_bit_4b9d0c, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_global_mask_bit_4b9d0c, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_global_mask_all, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_global_mask_all, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_SetEnemyGroupGone, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_extended_flag_bit, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066FA80, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066FAA0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_scaled_parameters, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066FC30, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066FC50, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066FC90, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066FCD0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066FD10, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_adjust_actor_matrix, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_SetActorState, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_strided_halfword, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066FFF0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_006700C0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006700E0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00670100, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006701C0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_grid_object_pos, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00670380, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))f2_func_00670410, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006704A0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00670530, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006705C0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_StartEvent, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))Scr_SetupEvent, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_e3_condition_first_context, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Else, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_EndIfF2, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfFlagB, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetFlagByZone, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_store_session_counter, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_consume_session_counter, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfKindInGame, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_00670F30, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfFlagAB, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_ed_condition_first_flag, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfDifficulty, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_ef_condition_second_context, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_f0_clear_room_mask_byte, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_f1_set_room_mask_byte, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_room_timer, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_f3_set_scene_half_66, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_strided_halfword_bank, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_clear_strided_halfword_bank, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_f6_activate_category_d_scene, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00671690, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006D8C10, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_00671710, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_enable_records_matching_words, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_duplicate_byte_adapter_63f370, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00671810, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006CEB20, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_006CEDB0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00671BD0, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_type_four_word68, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00671D00, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00671D60, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_global_byte_4bae89_bit1, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00671DE0, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetVar, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_add_counter_four, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_subtract_counter_four, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_counter_four_unsigned_compare, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_ClearVars, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_006720D0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00672100, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00672150, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00672180, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_TimerOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_TimerOff, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_change_global_byte, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00672240, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_type_five_indexed_halfword, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006723F0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_halfword_adapter_570120, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))ScriptOp_DrawTickTimer, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00660F70, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_random_filtered_type_five, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_restart_type_five_with_byte6e, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_store_banked_halfword_4ba420, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfPlayerInRoom, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfAllPlayersInRoom, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00672E50, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00672F50, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfOurKind, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfPlayerTestF2, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetFlagWhenInZone, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00673670, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_006736A0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00673770, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_00673870, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_arm_type35_records, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00673A60, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_flag, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00673B40, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_SetFlagWhenEnemiesInZone, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_update_matching_scene_record_transform, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00673B70, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))f2_func_00673DB0, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00673EA0, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00673ED0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_GiveCindyExtraItems, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_resource_two_halfword_adapter, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_give_slot_partner_item, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_give_partner_item, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00674190, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006741B0, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))f2_func_00674260, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_session_mode_zero, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_00674360, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_00674380, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1a0_select_single_resource, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Script_CallForPlayers, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_warp_partner_to_room, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_partner_action, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_1a4_set_active_single_actor, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006D9610, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1a6_set_single_actor, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_006D9760, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_006D97F0, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_006D9870, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_1aa_condition_single_actor, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1ab_deactivate_selected_single, 0, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_flag_bank, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_006D9C00, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_0066C200, 0, 0, 0, 0 },
};
#else
NetOp D_00708490[432] = {
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_LoopStart, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_LoopBack, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Skip, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Sleep, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_NextRoutine, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfEventFlag, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_LoopBackAndYield, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_route_global, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_route_second_context, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))Scr_NextRoutineAndYield, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_CameraOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_CameraOff, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_AllCamerasOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_sequence_parameter_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_sequence_state_four, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_ReleaseCamera, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_sequence_percent_parameter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_IfCamera, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SelectLightSet, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_LightOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_LightOff, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_AllLightsOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_RestoreItem, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_TakeItem, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_ShowItem, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_MakeItemArea, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_IfItemTaken, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_entity_parameter_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_IfItemCount, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_entity_signed_byte_parameter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_GiveCharExtraItem, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_GiveKindExtraItem, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_GiveEnemyExtraItem, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_select_actor_resource_by_id_candidate, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_select_actor_type_resource_candidate, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_select_object_resource_candidate, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_matching_resource_triplet, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_matching_resource_two, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_FlagWordSet, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_FlagWordClear, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_FlagWordSetTold, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_FlagWordClearTold, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_flag_value_adapter, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetOption, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_three_argument_message_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_predicate_nonzero, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_predicate_equals_one, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_byte_flag_bank, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0065C570, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_type_one_packed_parameter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_flag_value_adapter_5709e0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_halfword_mask, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))func_006CDA90, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_type_one_halfword86, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006CDC00, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_006CDD80, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_zone_value, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetExamine, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_ResetExamine, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_restart_type_five_byte_parameter_candidate, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006CDFF0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_disarm_switch_zones_b, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_006CE2C0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_arm_zones_1, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_disarm_zones_1, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_arm_zones_0_2, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_disarm_zones_0_2, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetDoorLock, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_selected_actor_transition_candidate, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_actor_control_adapter_6671d0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Message, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_select_paired_control_action, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_all_actor_byte54d, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_store_global_byte_4b9d17, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_queue_actor_type_control, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_queue_actor_control, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_ClearSceneSlots, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_raise_global_request_4bae30, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_queue_actor_control_with_mode, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_PlayMusic, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_call_1ae190_zero, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_0065D640, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_sound_with_optional_position, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_create_callback_task_5d93f0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_record32_flag1, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_record32_flag1, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_create_default_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_release_and_notify, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_action_adapter_6844c0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_store_indexed_byte_4b9da0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_RemapAbsentChars, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_insert_object_halfword_pair, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_remove_object_pairs_all_rows, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_remove_object_pairs_row, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_PlaceNpc, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_position_adapter, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_flags_40000000, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_flags_40000008, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_object_flags_select_high_bit, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_create_callback_task_5d8850, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_store_global_word_49f784, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_create_actor_callback_task, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_create_resource_callback_task_6b7000, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_create_linked_task_type_five, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_start_actor_callback, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_global_mask_bit_4b9d0c, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_global_mask_bit_4b9d0c, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_global_mask_all, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_global_mask_all, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_extended_flag_bit, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_extended_flag_bit, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_call_scene_parameter_577ab0, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_call_scene_parameter_577b00, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_scaled_parameters, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_clear_actor_mapping_flag80, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_HideRoomPart, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_alternate_actor_mapping, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_alternate_actor_mapping, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_adjust_actor_matrix, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_SetActorState, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_strided_plus4, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_strided_halfword, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_signed_byte_adapter_6ae310, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_signed_byte_adapter_6ae390, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_mapped_resource_type, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_mapped_resource_presence, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_grid_object_pos, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_resource_flag10, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_resource_flag10, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_resource_flag20, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_StartEvent, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))Scr_SetupEvent, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_e3_condition_first_context, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Else, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_EndIf, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfFlagB, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetFlagByZone, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_store_session_counter, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_consume_session_counter, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfKindInGame, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_flag_on_actor_pair_match, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfFlagAB, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_ed_condition_first_flag, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfDifficulty, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_ef_condition_second_context, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_f0_clear_room_mask_byte, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_f1_set_room_mask_byte, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_room_timer, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_f3_set_scene_half_66, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_strided_halfword_bank, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_clear_strided_halfword_bank, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_f6_activate_category_d_scene, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_store_global_halfword_49f788, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_queue_selected_actor_request, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_enable_records_matching_words, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_duplicate_byte_adapter_63f370, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_store_actor_byte54d, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_006CEB20, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))func_006CEDB0, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_actor_target_transform, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_type_four_word68, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_selected_actor_flag400, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_queue_selected_actor_parameter, 1, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_global_byte_4bae89_bit1, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_bounded_actor_flag80000, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetVar, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_add_counter_four, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_subtract_counter_four, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_counter_four_unsigned_compare, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_ClearVars, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_TimerOn, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_TimerOff, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_change_global_byte, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_type_five_indexed_halfword, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_restart_type_five_three, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_halfword_adapter_570120, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))ScriptOp_DrawTickTimer, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))func_00660F70, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_random_filtered_type_five, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_restart_type_five_with_byte6e, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_store_banked_halfword_4ba420, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfPlayerInRoom, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfAllPlayersInRoom, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_any_actor_excluded_predicate, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfPlayerCountInRoom, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfOurKind, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_IfPlayerTest, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_SetFlagWhenInZone, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_selected_actor_room, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_selected_actor, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_ArmType33Enemies, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_disarm_type33_records, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_armed_type33_toggle, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_arm_type35_records, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_SetEnemyGroupGone, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_clear_flag, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_three_byte_adapter_5a8f40, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_SetFlagWhenEnemiesInZone, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_update_matching_scene_record_transform, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_scenario1c_reassign_type1b_room_candidate, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_set_resource_quantity_with_cap_candidate, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_resource_signed_byte_adapter, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_session_flag_from_actor_resource_test, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_add_resource_to_type7_actor, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_resource_two_halfword_adapter, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_give_slot_partner_item, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_give_partner_item, 0, 1, 1, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_condition_session_mode_zero, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_file1_return_only, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_call_1b3c40, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_secondary_noop_192, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))script_op_call_681c70, 0, 1, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1a0_select_single_resource, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_1a1_set_single_actor_weight, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_warp_partner_to_room, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_set_partner_action, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_1a4_set_active_single_actor, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_1a5_set_eight_active_single, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1a6_set_single_actor, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1a7_clear_single_actor, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1a8_set_eight_active_single, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1a9_deactivate_single_actor, 1, 1, 1, 0 },
    { (s32 (*)(u32 *args))script_op_1aa_condition_single_actor, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1ab_deactivate_selected_single, 0, 0, 1, 0 },
    { (s32 (*)(u32 *args))script_op_condition_flag_bank, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))script_op_1ad_mark_active_first_three, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
    { (s32 (*)(u32 *args))Scr_Nop, 0, 0, 0, 0 },
};
#endif

/* match: the original builds the "nothing left to wait" test as a value before branching on it.
   Both games. */
static inline s32 WaitIsOver(s32 wait) {
    return !(wait != 0);
}

/* Runs script thread t until it sleeps or ends, skipping the instructions that are not for the player the script is
   running as; an if-block that is skipped is treated as false.
   Both games. */
void interpret_context_filtered_room_script(s32 t) {
    u32 insn;
    s32 r;
    s32 skip;
    NetOp *e;
    u32 *pc;
    u32 **next;
    s32 *wait;

    gScript.cur = t;
    if (gOptions.unk28 == 0) {
        return;
    }
    gScript.ifDepth[(u8)t] = 0;
    next = &gScript.pc[(u8)t];
    wait = &gScript.wait[(u8)t];
    for (;;) {
        pc = *next;
        insn = *pc;
        if (!WaitIsOver(*wait)) {
            gScript.wait[(u8)t]--;
            return;
        }
        e = &D_00708490[insn & 0xFFFFFF];
        r = 0;
        skip = 0;
        if (e->notGuests != 0 && gScriptPlayerNo > 1) {
            skip = 1;
        } else if (gScriptOwner == 1 && e->notOthers != 0) {
            skip = 1;
        } else if (gScriptOwner == 2 && e->notMine != 0) {
            skip = 1;
        } else {
            r = e->fn(pc + 1);
        }
        if (skip != 0 && Script_IsIfInstruction(insn) != 0) {
            gScript.ifDepth[(u8)gScript.cur]++;
            Script_SkipFalseIf();
            r = 2;
        }
        if (r == 2) {
            insn = **next;
        } else {
            if ((insn & 0xFFFFFF) == 0xA) {
                return;
            }
            if ((insn & 0xFFFFFF) == 0xD) {
                return;
            }
        }
        if (r == 0) {
            *next += SCRIPT_LEN(insn);
        }
    }
}

/* match: inline helper preserves operand evaluation order for the second cleared-flag mask.
   Both games. */
static inline u32 AndU32(u32 a, u32 b) {
    return a & b;
}
/* Both games. */
void func_006CCEE0(s32 t) {
    s32 p;
    s32 i;
    DrawObjFull *o;

    switch ((u8)t) {
    /* match: explicit case 0 orders the switch compare chain as 1, 5, 4 */
    case 0:
    case 4:
    case 5:
        goto one;
    case 1:
        goto all;
    }
one:
    gScriptOwner = 0;
    gScriptRoom = 0;
    gScriptPlayerNo = 0;
    interpret_context_filtered_room_script(t);
    return;
all:
    memcpy(D_007246B0, gEventFlags, 0x40);
    memcpy(D_007246F0, gGlobalFlags, 0x40);
    for (p = 0; p < 3; p++) {
        gGame.playerNo = p;
        o = &gPlayers[p];
        if (o->active == 0) {
            continue;
        }
        if (o->room == gOptions.room) {
            gScriptOwner = 0;
        } else {
            gScriptOwner = 1;
        }
        gScriptRoom = o->room;
        gScriptPlayerNo = o->kind + 1;
        memcpy(gEventFlags, D_007246B0, 0x40);
        memcpy(gGlobalFlags, D_007246F0, 0x40);
        interpret_context_filtered_room_script(D_00708478[o->kind][0]);
        for (i = 0; i < 16; i++) {
            D_00724530[p][i] = D_0048AC10.ev[i] & ~D_007246B0[i];
            D_00724530[p][i + 0x10] = D_0048AC10.ev2[i] & ~D_007246B0[i + 0x10];
            D_007243B0[p][i] = ~D_0048AC10.ev[i] & D_007246B0[i];
            D_007243B0[p][i + 0x10] = AndU32(D_007246B0[i + 0x10], ~D_0048AC10.ev2[i]);
        }
    }
    for (p = 0; p < 3; p++) {
        for (i = 0; i < 16; i++) {
            D_007246B0[i] |= D_00724530[p][i];
            D_007246B0[i + 0x10] |= D_00724530[p][i + 0x10];
            D_007246B0[i] &= ~D_007243B0[p][i];
            D_007246B0[i + 0x10] &= ~D_007243B0[p][i + 0x10];
        }
    }
    memcpy(gEventFlags, D_007246B0, 0x40);
    memcpy(gGlobalFlags, D_007246F0, 0x40);
    gGame.playerNo = 0;
}

/* Tests script flag n in the current script context.
   Both games. */
static s32 query_first_context_selected_script_flag(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        return (1 << (n & 0x1F)) & D_0048AC10.unk0[n >> 5];
    }
    return (1 << (n & 0x1F)) & D_0048ABD0[p][n >> 5];
}

/* Op 0xE3 online: if this player's event flag args[0] is args[1]
   Both games. */
s32 script_op_e3_condition_first_context(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_first_context_selected_script_flag(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_first_context_selected_script_flag(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0xED online: if this player's event flag args[0] is set and its second-set flag clear, is args[1]
   Both games. */
s32 script_op_ed_condition_first_flag(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_first_context_selected_script_flag(n) != 0) {
            if (query_second_context_selected_script(n) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_first_context_selected_script_flag(n) != 0 && query_second_context_selected_script(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Op 0xEF online: if this player's second-set event flag args[0] is args[1]
   Both games. */
s32 script_op_ef_condition_second_context(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (query_second_context_selected_script(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (query_second_context_selected_script(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Tests script flag n in the current second flag set.
   Both games. */
s32 query_second_context_selected_script(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 *w;

    if (p == 0) {
        w = &D_0048ACD0[n >> 5];
        return *w & (1 << (n & 0x1F));
    }
    w = &D_0048AC90[p][n >> 5];
    return *w & (1 << (n & 0x1F));
}

/* Sets script flag n in the current first flag set (and in its mirror sets in the main context).
   Both games. */
void set_first_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        D_0048AC10.unk0[n >> 5] |= 1 << (n & 0x1F);
        D_0048AC50[n >> 5] |= 1 << (n & 0x1F);
        D_0048AC90[0][n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048ABD0[p][n >> 5] |= 1 << (n & 0x1F);
    }
}

/* Sets script flag n in the current second flag set (and in its mirror sets in the main context).
   Both games. */
void set_second_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;

    if (p == 0) {
        D_0048ACD0[n >> 5] |= 1 << (n & 0x1F);
        D_0048AD10[n >> 5] |= 1 << (n & 0x1F);
        D_0048AD50[n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048AC90[p][n >> 5] |= 1 << (n & 0x1F);
    }
}

/* Clears script flag n in the current first flag set (and in its mirror sets in the main context).
   Both games. */
void clear_first_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 mask;

    if (p == 0) {
        mask = ~(1 << (n & 0x1F));
        D_0048AC10.unk0[n >> 5] &= mask;
        D_0048AC50[n >> 5] &= mask;
        D_0048AC90[0][n >> 5] &= mask;
    } else {
        D_0048ABD0[p][n >> 5] &= ~(1 << (n & 0x1F));
    }
}

/* Clears script flag n in the current second flag set (and in its mirror sets in the main context).
   Both games. */
void clear_second_script_flag_in_selected(u32 n) {
    s32 p = gScriptPlayerNo;
    u32 mask;

    if (p == 0) {
        mask = ~(1 << (n & 0x1F));
        D_0048ACD0[n >> 5] &= mask;
        D_0048AD10[n >> 5] &= mask;
        D_0048AD50[n >> 5] &= mask;
    } else {
        D_0048AC90[p][n >> 5] &= ~(1 << (n & 0x1F));
    }
}

/* script_op_route_global: room script command, route global.
   Op 0x0B online: flag args[1] set (args[2]) as args[0] says: 0 an event flag (told as ours),
   1 a per-player flag, 2 an event flag (told as the scene's).
   Both games. */
#ifdef VERSION_F2_PAL
/* script_op_route_global: room script command, route global.
   The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_route_global(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u8 a2 = *q++;

    s32 kind = a0;
    s32 n = a1;
    s32 on = a2;

    switch (kind) {
    case 0:
        EvFlag_PutAsOurs(n, on);
        break;
    case 1:
        if ((u8)on == 0) {
            clear_first_script_flag_in_selected(n);
        } else {
            set_first_script_flag_in_selected(n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, on);
        break;
    }
    return 0;
}
#else
s32 script_op_route_global(u32 *args) {
    s32 kind = args[0];
    s32 n = args[1];
    s32 on = (u8)args[2];

    switch (kind) {
    case 0:
        EvFlag_PutAsOurs(n, on);
        break;
    case 1:
        if ((u8)on == 0) {
            clear_first_script_flag_in_selected(n);
        } else {
            set_first_script_flag_in_selected(n);
        }
        break;
    case 2:
        EvFlag_PutAsScenario(n, on);
        break;
    }
    return 0;
}
#endif

/* script_op_route_second_context: room script command, route second context.
   Op 0x0C online: flag args[1] of the second event set on or off (args[2]), locally (args[0] 0) or
   told to the others too.
   Both games. */
#ifdef VERSION_F2_PAL
/* script_op_route_second_context: room script command, route second context.
   The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_route_second_context(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    s32 shared = a0;
    u32 n = a1;
    s32 on = a2;

    if (shared == 0) {
        if (on == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (on == 0) {
        clear_second_script_flag_in_selected(n);
    } else {
        set_second_script_flag_in_selected(n);
    }
    return 0;
}
#else
s32 script_op_route_second_context(u32 *args) {
    s32 shared = args[0];
    u32 n = args[1];
    s32 on = args[2];

    if (shared == 0) {
        if (on == 0) {
            gGlobalFlags[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            gGlobalFlags[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (on == 0) {
        clear_second_script_flag_in_selected(n);
    } else {
        set_second_script_flag_in_selected(n);
    }
    return 0;
}
#endif

/* Op 0x1A1 online: the partner AI mode args[2] for player args[1] (args[0] 0), or for the partners
   playing character args[1].
   File 1 only. */
s32 script_op_1a1_set_single_actor_weight(u32 *args) {
    s32 who = args[1];
    s32 mode = args[2];
    DrawObjFull *p;
    u32 i;

    if (args[0] == 0) {
        p = &gPlayers[who];
        if (p->active != 0 && p->isNpc != 0) {
            select_single_actor_weight_profile_candidate(p, mode);
        }
    } else {
        for (p = gPlayers, i = 0; i < D_0023BE14; i++, p++) {
            if (p->active != 0 && p->isNpc != 0 && p->character == who) {
                select_single_actor_weight_profile_candidate(p, (u32)mode);
            }
        }
    }
    return 0;
}

/* Op 0x1A4 online: The partner script ops (offline): on player args[0] when it is a partner.
   Both games. */
s32 script_op_1a4_set_active_single_actor(u32 *args) {
    s32 v = args[1];
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    switch (v) {
    case 0:
        p->unkFF1 = 0;
        break;
    case 1:
        p->unkFF1 = 1;
        break;
    }
    return 0;
}

/* Op 0x1A5 online: Every partner: unk1034 = (args[0] == 1).
   File 1 only. */
s32 script_op_1a5_set_eight_active_single(u32 *args) {
    DrawObjFull *p;
    s32 i;
    s32 v = args[0];

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && p->isNpc != 0) {
            if (v != 1) {
                p->unk1034 = 0;
            } else {
                p->unk1034 = 1;
            }
        }
    }
    return 0;
}

/* Op 0x1A6 online: for a partner in play, stores args[1] and a goal kind picked from args[2], then restarts its
   goal and action. File 2 keeps the two one word further on. */
#ifdef VERSION_F2
#define SINGLE_ACTOR_KIND unk10A0
#define SINGLE_ACTOR_ARG f2_unk_10C8
#else
#define SINGLE_ACTOR_KIND unk109C
#define SINGLE_ACTOR_ARG unk10A0
#endif
/* Both games. */
#ifdef VERSION_F2_PAL
/* The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_1a6_set_single_actor(u32 *args) {
    u32 *q = args;
    u32 a0 = *q++;
    u32 a1 = *q++;
    u32 a2 = *q++;

    s32 a = a1;
    s32 k = a2;
    DrawObjFull *p = &gPlayers[a0];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->SINGLE_ACTOR_ARG = a;
    switch (k) {
    default:
        p->SINGLE_ACTOR_KIND = -1;
        break;
    case 0:
        p->SINGLE_ACTOR_KIND = 4;
        break;
    case 1:
        p->SINGLE_ACTOR_KIND = 2;
        break;
    case 2:
        p->SINGLE_ACTOR_KIND = 0;
        break;
    case 3:
        p->SINGLE_ACTOR_KIND = 1;
        break;
    }
    set_single_actor_goal_and_clear_nested_state_candidate(p, 0);
    set_single_actor_action_and_clear_substates(p, 0);
    return 0;
}
#else
s32 script_op_1a6_set_single_actor(u32 *args) {
    s32 a = args[1];
    s32 k = args[2];
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->SINGLE_ACTOR_ARG = a;
    switch (k) {
    default:
        p->SINGLE_ACTOR_KIND = -1;
        break;
    case 0:
        p->SINGLE_ACTOR_KIND = 4;
        break;
    case 1:
        p->SINGLE_ACTOR_KIND = 2;
        break;
    case 2:
        p->SINGLE_ACTOR_KIND = 0;
        break;
    case 3:
        p->SINGLE_ACTOR_KIND = 1;
        break;
    }
    set_single_actor_goal_and_clear_nested_state_candidate(p, 0);
    set_single_actor_action_and_clear_substates(p, 0);
    return 0;
}
#endif
#undef SINGLE_ACTOR_KIND
#undef SINGLE_ACTOR_ARG

/* Op 0x1A7 online.
   File 1 only. */
s32 script_op_1a7_clear_single_actor(u32 *args) {
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->unk10A0 = 0;
    p->unk109C = -1;
    set_single_actor_goal_and_clear_nested_state_candidate(p, 0);
    set_single_actor_action_and_clear_substates(p, 0);
    return 0;
}

/* Op 0x1A8 online: Every partner: unk10A8 = args[0] (0-2).
   File 1 only. */
s32 script_op_1a8_set_eight_active_single(u32 *args) {
    DrawObjFull *p;
    s32 i;
    s32 v = args[0];

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && p->isNpc != 0) {
            switch (v) {
            default:
                p->unk10A8 = 0;
                break;
            case 1:
                p->unk10A8 = 1;
                break;
            case 2:
                p->unk10A8 = 2;
                break;
            }
        }
    }
    return 0;
}

/* Op 0x1A9 online: Partner args[0] leaves.
   File 1 only. */
s32 script_op_1a9_deactivate_single_actor(u32 *args) {
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->status |= 0x5E0;
    Char_DropHeldItems(p, 0);
    p->active = 0;
    p->visible = 0;
    return 0;
}

#ifdef VERSION_F2
void func_7D7050(f32 *out, s32 id, s32 place);
s32 func_7D6FE0(f32 r, f32 *pos, f32 *to);
#endif
/* Op 0x1AA online: if partner args[0] is player args[1] at place args[2] and within 30 of it
   Both games. */
s32 script_op_1aa_condition_single_actor(u32 *args) {
    s32 id = args[1];
    s32 place = args[2];
    DrawObjFull *p = &gPlayers[args[0]];
    s32 r = 2;
    f32 pos[4];

    if (p->active == 0 || p->isNpc == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (p->room == id && p->waitPlace == place) {
#ifdef VERSION_F2
        func_7D7050(pos, p->room, p->waitPlace);
        if (func_7D6FE0(30.0f, p->pos, pos) == 0) {
#else
        copy_single_room_node_xyz(pos, p->room, p->waitPlace);
        if (positions_not_strictly_within_radius(30.0f, p->pos, pos) == 0) {
#endif
            r = 0;
        }
    }
    if (r != 0) {
        Script_SkipFalseIf();
    }
    return r;
}

/* Bit n of a flag array (the word is read before the mask is made).
   Both games. */
static inline s32 BitTest(u32 *a, u32 n) {
    u32 w = a[n >> 5];

    return w & (1 << (n & 0x1F));
}

/* Op 0x1AB online: Our partner leaves when event flag args[1] (args[0] 0: the shared one, else this player's)
   is args[2].
   Both games. */
s32 script_op_1ab_deactivate_selected_single(u32 *args) {
    s32 which = SCR_NEXT(args, 0);
    u32 n = SCR_NEXT(args, 1);
    s32 v = SCR_NEXT(args, 2);
    DrawObjFull *p = &gPlayers[gGame.playerNo];
    s32 hit = 0;

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    if (which == 0) {
        if (v != 0 && BitTest(gEventFlags, n)) {
            hit = 1;
        } else if (v == 0 && !BitTest(gEventFlags, n)) {
            hit = 1;
        }
    } else {
        if (v != 0 && query_first_context_selected_script_flag(n) != 0) {
            hit = 1;
        } else if (v == 0 && query_first_context_selected_script_flag(n) == 0) {
            hit = 1;
        }
    }
    if (hit != 0) {
        Char_DropHeldItems(p, 0);
        p->active = 0;
        p->visible = 0;
    }
    return 0;
}

/* Op 0x1A0 online.
   Both games. */
#ifdef VERSION_F2_PAL
/* The PAL build reads the list into locals through a stepping copy of its pointer. */
s32 script_op_1a0_select_single_resource(u32 *args) {
    u32 *q = args;
    u32 a0;
    u32 a1;
    u32 a2;

    a0 = args[0];
    a1 = args[1];
    q++;
    q++;
    a2 = q[0];

    select_single_resource_variant(a0, a1, a2);
    return 0;
}
#else
s32 script_op_1a0_select_single_resource(u32 *args) {
    select_single_resource_variant(args[0], args[1], args[2]);
    return 0;
}
#endif

/* Op 0x50 online: Sets the value of the zones (and, for the player, the offline switches) of kind 0 with id
   args[0] or kind 2 with ids args[0], args[2] to args[1].
   Both games. */
s32 func_006CDA90(u32 *args) {
    s32 v;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);

    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->unk6C = v;
                    z->unk72 = 0;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                    z->unk6C = v;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->on != 0) {
            if (e->kind == 0 && e->id == id) {
                e->val = v;
            }
            if (e->kind == 2 && e->id == id && e->id2 == id2) {
                e->val = v;
            }
        }
    }
    return 0;
}

/* Op 0xF3 online: Sets the value (0x66) of the zone with id args[0] (kind 2: both of its halves) to args[1].
   Both games. */
s32 script_op_f3_set_scene_half_66(u32 *args) {
    s32 id = args[0];
    s32 v = (u16)args[1];
    Zone *z;

    if (gScriptOwner == 0) {
        z = Zone_FindDoorSub(id, 0);
        if (z == NULL) {
            return 0;
        }
        if (z->kind == 0) {
            FIELD(z, s16, 0x66) = v;
        } else if (z->kind == 2) {
            v = FIELD(z, s16, 0x66) = v;
            z = Zone_FindDoorSub(id, 1);
            FIELD(z, s16, 0x66) = v;
        }
    }
    return 0;
}

/* Op 0xF0 online: Clears what script_op_f1_set_room_mask_byte marks.
   Both games. */
s32 script_op_f0_clear_room_mask_byte(u32 *args) {
    s32 n = args[0];

    if (gScriptOwner == 0) {
        clear_indexed_upper_scene_render_mask_bit_candidate(n);
    }
    gPartnerRooms[gScriptRoom].ids[n] = 0;
    return 0;
}

/* Op 0xF1 online: Marks id args[0] (in the scene: set_indexed_upper_scene_render_mask_bit_candidate's flag too) as done for this player.
   Both games. */
s32 script_op_f1_set_room_mask_byte(u32 *args) {
    s32 n = args[0];

    if (gScriptOwner == 0) {
        set_indexed_upper_scene_render_mask_bit_candidate(n);
    }
    gPartnerRooms[gScriptRoom].ids[n] = 1;
    return 0;
}

/* Op 0xF6 online: Arms the kind-13 zones with id args[0], with args[1] (at 0x62).
   Both games. */
s32 script_op_f6_activate_category_d_scene(u32 *args) {
    s32 id;
    s16 v;
    Zone *z;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 13) {
                if (z->unk44 == id) {
                    z->on = 1;
                    FIELD(z, s16, 0x62) = v;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    return 0;
}

/* Op 0x104 online: Arms the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3;
   where a kind keeps its id differs) and the matching offline switches.
   Both games. */
s32 func_006CEB20(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (kind != z->kind) {
                z = z->next;
            } else {
                switch (z->kind) {
                case 0:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 1:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 2:
                    if (z->kind == 2) {
                        if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                            z->on = 1;
                        }
                        z = z->next;
                        break;
                    }
                    z = z->next;
                    break;
                case 3:
                    if (z->u.id == id && (z->unk44 & 1) == id2) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 4:
                    if (z->unk44 == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 6:
                    if (FIELD(z, s32, 0x54) == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 7:
                    if (FIELD(z, s32, 0x70) == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 11:
                    if (z->u.id == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                case 13:
                    if (z->unk44 == id) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                default:
                    z = z->next;
                    break;
                }
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == kind && e->id == id && (e->kind != 2 || e->id2 == id2) &&
            (e->kind != 3 || (e->id2 & 1) == id2)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Op 0x105 online: Disarms the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3;
   where a kind keeps its id differs) and the matching offline switches.
   Both games. */
s32 func_006CEDB0(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;
    SglSwitch *e;
    s32 i;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (kind != z->kind) {
                z = z->next;
            } else {
                switch (z->kind) {
                case 0:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 1:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 2:     /* (the original re-tests the kind, falling into case 3) */
                    if (z->kind == 2) {
                        if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                            z->on = 0;
                        }
                        z = z->next;
                        break;
                    }
                    z = z->next;
                case 3:
                    if (z->u.id == id && (z->unk44 & 1) == id2) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 4:
                    if (z->unk44 == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 6:
                    if (FIELD(z, s32, 0x54) == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 7:
                    if (FIELD(z, s32, 0x70) == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 11:
                    if (z->u.id == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                case 13:
                    if (z->unk44 == id) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                default:
                    z = z->next;
                    break;
                }
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == kind && e->id == id && (e->kind != 2 || e->id2 == id2) &&
            (e->kind != 3 || (e->id2 & 1) == id2)) {
            e->on = 0;
        }
    }
    return 0;
}

/* Op 0x53 online: Disarms the kind-3 zones (sub-kinds 0 and 2) and the kind-4 zones (0x64 0) with id args[0],
   and the matching offline switches.
   Both games. */
s32 func_006CDD80(u32 *args) {
    s32 id;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = args[0];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 0) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 0 || e->id2 == 2)) {
            e->on = 0;
        }
    }
    return 0;
}

/* Op 0x52 online: Arms the kind-3 zones (sub-kinds 0 and 2; 2 also takes args[1] at 0x58) and the kind-4 zones
   (0x64 0) with id args[0], and the matching offline switches.
   Both games. */
s32 func_006CDC00(u32 *args) {
    s32 id;
    Zone *z;
    u16 v;
    SglSwitch *e;
    s32 i;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2)) {
                if (z->u.id == id) {
                    z->on = 1;
                    if (z->unk44 == 2) {
                        FIELD(z, u16, 0x58) = v;
                    }
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 0) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 0 || e->id2 == 2)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Op 0x58 online: Arms the kind-3 zones (sub-kinds 1 and 3; 3 also takes args[1] at 0x58) and the kind-4 zones
   (0x64 1) with id args[0], and the matching offline switches.
   Both games. */
s32 func_006CDFF0(u32 *args) {
    s32 id;
    Zone *z;
    u16 v;
    SglSwitch *e;
    s32 i;

    id = args[0];
    v = args[1];
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 1 || z->unk44 == 3)) {
                if (z->u.id == id) {
                    z->on = 1;
                    if (z->unk44 == 3) {
                        FIELD(z, u16, 0x58) = v;
                    }
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 1) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 1 || e->id2 == 3)) {
            e->on = 1;
        }
    }
    return 0;
}

/* Starts thread t on routine 8 of room's script (and thread 5 on routine 12).
   Both games. */
void func_006CCE30(s32 t, s32 room) {
    u32 **tbl;

    gOptions.unk29 = 1;
    tbl = D_0084E344[room].tbl;
    gScript.entry[t] = 8;
    gScript.wait[t] = 0;
    gScript.pc[t] = tbl[8];
    gScript.base[t] = tbl;
    gScript.entry[5] = 0xC;
    gScript.wait[5] = 0;
    gScript.pc[5] = tbl[0xC];
    gScript.base[5] = tbl;
}

/* Starts each of the first three characters' threads on their rooms' scripts.
   Both games. */
void func_006CCD20(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPlayers[i].active != 0) {
            func_006CCE30(*(s32 *)D_00708478[i], gPlayers[i].room);
        }
    }
}

/* Offline, for a partner: starts its character's thread on its room's script.
   Both games. */
void func_006CCDA0(DrawObjFull *o) {
    if (o->kind < 3) {
        func_006CCE30(*(s32 *)D_00708478[o->kind], o->room);
    }
}

/* Runs the first character's thread on room's script, as our own player.
   Both games. */
void func_006CCDE0(s32 room) {
    func_006CCE30(*(s32 *)D_00708478[0], room);
    gScriptOwner = 2;
    gScriptRoom = room;
    gScriptPlayerNo = 1;
    interpret_context_filtered_room_script(D_00708478[0][0]);
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u8 D_00708478[2][4] = {
    { 1, 0, 0, 0 },
    { 2, 0, 0, 0 },
};
