// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > scripts > scripts_4.c */
/* GAME.BIN: the room script (r%03d.evb): its header is 0x20 offsets, made pointers when it is
   loaded; entries 0x10-0x17 are tables of offsets ending with 0. */

#include "common.h"
#include "options.h"
#include "script.h"
#include "game.h"
#include "gamedecl.h"

/* The scene's tables from the script: header entries 8-11 (lists ending with 0xFF; 10 and 11 start
   with an enemy type each) and 14-15 (lists ending with 0xFFFF). */
typedef struct {
    u8 unk0[0x9A0];
    u16 lists[4][0x80];     /* 0x9A0 */
    u16 emType[2];          /* 0xDA0 */
    u16 unkDA4[2];          /* 0xDA4 */
    u8 unkDA8[8];
    u16 lists2[2][0x80];    /* 0xDB0 */
    u8 unkFB0[0x1254 - 0xFB0];
} SceneData;

/* The interpreter: runs thread t until an instruction yields (0x0A, 0x0D) or it sleeps. Each
   instruction is a word: the opcode in the low 24 bits, log2 of its length in words above. */
typedef s32 (*ScriptOp)(u32 *args);

/* Without a script: the interpreter runs an empty one. */
extern u8 D_0023AD18[];

extern SceneData D_0048AC10;
extern u8 D_0048A010[0x800];

/* 1 when the instruction opens an if-block (the opcodes in D_006E3640, ending with -1). */
extern s32 D_006E3640[];

/* Threads 1-3 and 5 start on the built-in idle scripts. */

void initialize_128_room_shared_counter_rows(void);
void Script_LoadSceneTables(u32 *script);
void func_006CCEE0(s8 t);
void EvFlag_PutAsOurs(s32 id, s32 arg);
void PlayerFlag_Put(s32 id, s32 arg, s32 arg2);

void clear_active_byte_in_sixteen_interaction_records(void);

void clear_auxiliary_work_bits(void);
void *memcpy(void *d, const void *s, u32 n);

u32 D_006E34F0[8] = {
    0x00000012u, 0x01000020u, 0x00000000u, 0x00000021u, 0x00000025u, 0x00000001u, 0x0000000Au, 0x00000000u,
};

#ifdef VERSION_F2
s32 D_006E3640[40] = {
    230, 8,  227, 52, 233, 234, 236, 237, 239, 20,  275, 336, 337, 338, 339, 341, 342, 346, 194, 195,
    238, 54, 376, 71, 72,  73,  77,  183, 184, 344, 384, 345, 23,  426, 428, 5,   291, -1,  0,   0,
};

s32 D_007251A0[8] = {
    0x83D60, 0x4F1A0, 0x1A5E0, 54000, 27000, 18000, 9000, 0,
};
#else
s32 D_006E3640[36] = {
    230, 8,  227, 52, 233, 234, 236, 237, 20,  275, 336, 337, 338, 339, 341, 342, 194, 195,
    238, 54, 71,  72, 73,  77,  183, 184, 344, 384, 345, 23,  426, 428, -1,  0,   0,   0,
};
#endif

#ifndef VERSION_F2
s32 Scr_ClearSceneSlots();

s32 Scr_EndIf();

s32 Scr_GiveCharExtraItem();

s32 Scr_GiveEnemyExtraItem();

s32 Scr_GiveKindExtraItem();

s32 Scr_HideRoomPart();

s32 Scr_IfPlayerCountInRoom();

s32 Scr_IfPlayerTest();

s32 Scr_LightOff();

s32 Scr_LightOn();

s32 Scr_LoopBack();

s32 Scr_LoopBackAndYield();

s32 Scr_MakeItemArea();

s32 Scr_Message();

s32 Scr_NextRoutine();

s32 Scr_Nop();

s32 Scr_RemapAbsentChars();

s32 Scr_RestoreItem();

s32 Scr_SelectLightSet();

s32 Scr_ShowItem();

s32 Scr_StartTimer();

s32 Scr_StopTimer();

s32 Scr_TakeItem();

s32 script_op_actor_control_adapter_6671d0();

s32 script_op_add_resource_to_type7_actor();

s32 script_op_call_1b3c40();

s32 script_op_call_681c70();

s32 script_op_call_scene_parameter_577ab0();

s32 script_op_call_scene_parameter_577b00();

s32 script_op_clear_actor_mapping_flag80();

s32 script_op_clear_alternate_actor_mapping();

s32 script_op_clear_resource_flag10();

s32 script_op_condition_any_actor_excluded_predicate();

s32 script_op_condition_byte_flag_bank();

s32 script_op_condition_mapped_resource_presence();

s32 script_op_condition_mapped_resource_type();

s32 script_op_condition_selected_actor();

s32 script_op_condition_selected_actor_room();

s32 script_op_condition_strided_plus4();

s32 script_op_create_actor_callback_task();

s32 script_op_disarm_type33_records();

s32 script_op_entity_parameter_adapter();

s32 script_op_entity_signed_byte_parameter();

s32 script_op_file1_return_only();

s32 script_op_flag_value_adapter();

s32 script_op_flag_value_adapter_5709e0();

s32 script_op_queue_actor_control();

s32 script_op_queue_actor_control_with_mode();

s32 script_op_queue_actor_type_control();

s32 script_op_queue_selected_actor_parameter();

s32 script_op_queue_selected_actor_request();

s32 script_op_resource_signed_byte_adapter();

s32 script_op_restart_type_five_three();

s32 script_op_scenario1c_reassign_type1b_room_candidate();

s32 script_op_secondary_noop_192();

s32 script_op_select_actor_resource_by_id_candidate();

s32 script_op_select_actor_type_resource_candidate();

s32 script_op_select_object_resource_candidate();

s32 script_op_selected_actor_transition_candidate();

s32 script_op_sequence_percent_parameter();

s32 script_op_set_actor_target_transform();

s32 script_op_set_all_actor_byte54d();

s32 script_op_set_alternate_actor_mapping();

s32 script_op_set_armed_type33_toggle();

s32 script_op_set_bounded_actor_flag80000();

s32 script_op_set_extended_flag_bit();

s32 script_op_set_flag_on_actor_pair_match();

s32 script_op_set_matching_resource_triplet();

s32 script_op_set_matching_resource_two();

s32 script_op_set_resource_flag10();

s32 script_op_set_resource_flag20();

s32 script_op_set_resource_quantity_with_cap_candidate();

s32 script_op_set_selected_actor_flag400();

s32 script_op_set_session_flag_from_actor_resource_test();

s32 script_op_signed_byte_adapter_6ae310();

s32 script_op_signed_byte_adapter_6ae390();

s32 script_op_sound_with_optional_position();

s32 script_op_store_actor_byte54d();

s32 script_op_store_global_halfword_49f788();

s32 script_op_store_indexed_byte_4b9d20();

s32 script_op_store_indexed_byte_4b9da0();

s32 script_op_three_byte_adapter_5a8f40();

s32 script_op_word_adapter_5dcb60();

s32 script_op_word_adapter_5dcb90();
void Scr_ArmType33Enemies();
void ScriptOp_DrawTickTimer();
#endif
s32 Scr_AllCamerasOn();
s32 Scr_AllLightsOn();
s32 Scr_CameraOff();
s32 Scr_CameraOn();
s32 Scr_ClearVars();
s32 Scr_Else();
s32 Scr_FlagOp();
s32 Scr_FlagWordClear();
s32 Scr_FlagWordClearTold();
s32 Scr_FlagWordSet();
s32 Scr_FlagWordSetTold();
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
s32 Scr_IfPlayerInRoom();
s32 Scr_LoopStart();
s32 Scr_NextRoutineAndYield();
s32 Scr_PlaceNpc();
s32 Scr_PlayMusic();
s32 Scr_ReleaseCamera();
s32 Scr_ResetExamine();
s32 Scr_SetActorState();
s32 Scr_SetDoorLock();
s32 Scr_SetEnemyGroupGone();
s32 Scr_SetExamine();
s32 Scr_SetFlag();
s32 Scr_SetFlagByZone();
s32 Scr_SetFlagWhenEnemiesInZone();
s32 Scr_SetFlagWhenInZone();
s32 Scr_SetOption();
s32 Scr_SetVar();
s32 Scr_SetupEvent();
s32 Scr_Skip();
s32 Scr_Sleep();
s32 Scr_StartEvent();
s32 Scr_TimerOff();
s32 Scr_TimerOn();
s32 func_0065C570();
s32 func_0065C830();
s32 func_0065C8F0();
s32 func_0065C9A0();
s32 func_0065CD90();
s32 func_0065CDF0();
s32 func_0065CE50();
s32 func_0065CED0();
s32 func_0065D640();
s32 func_0065FF50();
s32 func_00660F70();
s32 script_op_add_counter_four();
s32 script_op_adjust_actor_matrix();
s32 script_op_arm_type35_records();
s32 script_op_call_1ae190_zero();
s32 script_op_change_global_byte();
s32 script_op_clear_extended_flag_bit();
s32 script_op_clear_flag();
s32 script_op_clear_global_mask_all();
s32 script_op_clear_global_mask_bit_4b9d0c();
s32 script_op_clear_record32_flag1();
s32 script_op_clear_strided_halfword_bank();
s32 script_op_condition_alternate_flag_transition_pair();
s32 script_op_condition_byte_index_flag_bank();
s32 script_op_condition_consume_session_counter();
s32 script_op_condition_counter_four_unsigned_compare();
s32 script_op_condition_flag_bank_4b9a80();
s32 script_op_condition_halfword_mask();
s32 script_op_condition_predicate_equals_one();
s32 script_op_condition_predicate_nonzero();
s32 script_op_condition_sequence_state_four();
s32 script_op_condition_session_mode_zero();
s32 script_op_condition_strided_halfword();
s32 script_op_create_callback_task_5d8850();
s32 script_op_create_callback_task_5d93f0();
s32 script_op_create_linked_task_type_five();
s32 script_op_create_resource_callback_task_6b7000();
s32 script_op_disable_type_three_four_odd();
s32 script_op_disable_typed_linked_records();
s32 script_op_duplicate_byte_adapter_63f370();
s32 script_op_enable_records_matching_words();
s32 script_op_enable_type_three_four_odd();
s32 script_op_enable_typed_linked_records();
s32 script_op_halfword_adapter_570120();
s32 script_op_insert_object_halfword_pair();
s32 script_op_object_action_adapter_6844c0();
s32 script_op_object_create_default_adapter();
s32 script_op_object_flags_40000000();
s32 script_op_object_flags_40000008();
s32 script_op_object_flags_select_high_bit();
s32 script_op_object_position_adapter();
s32 script_op_object_release_and_notify();
s32 script_op_raise_global_request_4bae30();
s32 script_op_random_filtered_type_five();
s32 script_op_remove_object_pairs_all_rows();
s32 script_op_remove_object_pairs_row();
s32 script_op_resource_two_halfword_adapter();
s32 script_op_restart_type_five_byte_parameter_candidate();
s32 script_op_restart_type_five_with_byte6e();
s32 script_op_select_paired_control_action();
s32 script_op_sequence_parameter_adapter();
s32 script_op_set_global_byte_4bae89_bit1();
s32 script_op_set_global_mask_all();
s32 script_op_set_global_mask_bit_4b9d0c();
s32 script_op_set_grid_object_pos();
s32 script_op_set_linked_actor_halfword66();
s32 script_op_set_record32_flag1();
s32 script_op_set_room_timer();
s32 script_op_set_scaled_parameters();
s32 script_op_set_strided_halfword_bank();
s32 script_op_set_type_five_indexed_halfword();
s32 script_op_set_type_four_word68();
s32 script_op_set_type_one_halfword86();
s32 script_op_set_type_one_packed_parameter();
s32 script_op_set_type_zero_two_word6c();
s32 script_op_store_banked_halfword_4ba420();
s32 script_op_store_global_byte_4b9d17();
s32 script_op_store_global_word_49f784();
s32 script_op_store_session_counter();
s32 script_op_subtract_counter_four();
s32 script_op_three_argument_message_adapter();
s32 script_op_update_matching_scene_record_transform();
void Scr_TriggerRoomModelTurn();
#ifdef VERSION_F2
s32 Scr_EndIfF2();

s32 Scr_IfPlayerTestF2();

s32 Scr_MessageF2();

s32 ScriptOp_DrawTickTimer();

s32 f2_func_0066C3E0();

s32 f2_func_0066CC60();

s32 f2_func_0066E500();

s32 f2_func_00670410();

s32 f2_func_00671430();

s32 f2_func_00673DB0();

s32 f2_func_00674260();

s32 func_0066C200();

s32 func_0066C270();

s32 func_0066C340();

s32 func_0066C520();

s32 func_0066C950();

s32 func_0066CA50();

s32 func_0066CAD0();

s32 func_0066CAF0();

s32 func_0066CB10();

s32 func_0066CB70();

s32 func_0066CB90();

s32 func_0066CBB0();

s32 func_0066CBD0();

s32 func_0066CDF0();

s32 func_0066CE20();

s32 func_0066CF40();

s32 func_0066D090();

s32 func_0066D420();

s32 func_0066D4F0();

s32 func_0066D590();

s32 func_0066D6F0();

s32 func_0066D8C0();

s32 func_0066DAC0();

s32 func_0066DB80();

s32 func_0066E210();

s32 func_0066E470();

s32 func_0066E6D0();

s32 func_0066E730();

s32 func_0066E770();

s32 func_0066E800();

s32 func_0066E940();

s32 func_0066E9B0();

s32 func_0066EB50();

s32 func_0066EB80();

s32 func_0066EC20();

s32 func_0066EF40();

s32 func_0066EF90();

s32 func_0066F2A0();

s32 func_0066FA80();

s32 func_0066FAA0();

s32 func_0066FC30();

s32 func_0066FC50();

s32 func_0066FC90();

s32 func_0066FCD0();

s32 func_0066FD10();

s32 func_0066FFF0();

s32 func_006700C0();

s32 func_006700E0();

s32 func_00670100();

s32 func_006701C0();

s32 func_00670380();

s32 func_006704A0();

s32 func_00670530();

s32 func_006705C0();

s32 func_00670F30();

s32 func_00671410();

s32 func_00671690();

s32 func_006716B0();

s32 func_00671710();

s32 func_00671810();

s32 func_00671BD0();

s32 func_00671D00();

s32 func_00671D60();

s32 func_00671DE0();

s32 func_006720D0();

s32 func_00672100();

s32 func_00672150();

s32 func_00672180();

s32 func_00672240();

s32 func_006723F0();

s32 func_00672E50();

s32 func_00672F50();

s32 func_00673670();

s32 func_006736A0();

s32 func_00673770();

s32 func_00673870();

s32 func_00673A60();

s32 func_00673B40();

s32 func_00673B70();

s32 func_00673EA0();

s32 func_00673ED0();

s32 func_00674190();

s32 func_006741B0();

s32 func_00674360();

s32 func_00674380();
void Scr_RemapAbsentChars();
void Scr_GiveCindyExtraItems();
void script_op_select_actor_resource_by_id_candidate();
void script_op_select_actor_type_resource_candidate();
#endif

#ifdef VERSION_F2
ScriptOp D_006E3870[432] = {
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))Scr_LoopStart, (s32 (*)(u32 *args))func_0066C270,
    (s32 (*)(u32 *args))Scr_Skip, (s32 (*)(u32 *args))Scr_Sleep, (s32 (*)(u32 *args))func_0066C340,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))f2_func_0066C3E0, (s32 (*)(u32 *args))Scr_IfEventFlag,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C520, (s32 (*)(u32 *args))Scr_FlagOp,
    (s32 (*)(u32 *args))Scr_SetFlag, (s32 (*)(u32 *args))Scr_NextRoutineAndYield, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))Scr_CameraOn, (s32 (*)(u32 *args))Scr_CameraOff,
    (s32 (*)(u32 *args))Scr_AllCamerasOn, (s32 (*)(u32 *args))script_op_sequence_parameter_adapter,
    (s32 (*)(u32 *args))script_op_condition_sequence_state_four, (s32 (*)(u32 *args))Scr_ReleaseCamera,
    (s32 (*)(u32 *args))func_0066C950, (s32 (*)(u32 *args))Scr_IfCamera, (s32 (*)(u32 *args))func_0066CA50,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066CAD0, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066CAF0, (s32 (*)(u32 *args))func_0066CB10,
    (s32 (*)(u32 *args))Scr_AllLightsOn, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066CB70,
    (s32 (*)(u32 *args))func_0066CB90, (s32 (*)(u32 *args))func_0066CBB0, (s32 (*)(u32 *args))func_0066CBD0,
    (s32 (*)(u32 *args))Scr_IfItemTaken, (s32 (*)(u32 *args))f2_func_0066CC60, (s32 (*)(u32 *args))Scr_IfItemCount,
    (s32 (*)(u32 *args))func_0066CDF0, (s32 (*)(u32 *args))func_0066CE20, (s32 (*)(u32 *args))func_0066CF40,
    (s32 (*)(u32 *args))func_0066D090, (s32 (*)(u32 *args))script_op_select_actor_resource_by_id_candidate,
    (s32 (*)(u32 *args))script_op_select_actor_type_resource_candidate, (s32 (*)(u32 *args))func_0066D420,
    (s32 (*)(u32 *args))func_0066D4F0, (s32 (*)(u32 *args))func_0066D590, (s32 (*)(u32 *args))Scr_FlagWordSet,
    (s32 (*)(u32 *args))Scr_FlagWordClear, (s32 (*)(u32 *args))Scr_FlagWordSetTold,
    (s32 (*)(u32 *args))Scr_FlagWordClearTold, (s32 (*)(u32 *args))func_0066D6F0, (s32 (*)(u32 *args))Scr_SetOption,
    (s32 (*)(u32 *args))script_op_three_argument_message_adapter,
    (s32 (*)(u32 *args))script_op_condition_predicate_nonzero,
    (s32 (*)(u32 *args))script_op_condition_predicate_equals_one, (s32 (*)(u32 *args))func_0066D8C0,
    (s32 (*)(u32 *args))func_0065C570, (s32 (*)(u32 *args))script_op_set_type_one_packed_parameter,
    (s32 (*)(u32 *args))func_0066DAC0, (s32 (*)(u32 *args))script_op_condition_halfword_mask,
    (s32 (*)(u32 *args))func_0066DB80, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))script_op_set_type_zero_two_word6c, (s32 (*)(u32 *args))script_op_set_type_one_halfword86,
    (s32 (*)(u32 *args))func_0065C830, (s32 (*)(u32 *args))func_0065C8F0, (s32 (*)(u32 *args))func_0065C9A0,
    (s32 (*)(u32 *args))Scr_SetExamine, (s32 (*)(u32 *args))Scr_ResetExamine,
    (s32 (*)(u32 *args))script_op_restart_type_five_byte_parameter_candidate,
    (s32 (*)(u32 *args))script_op_enable_type_three_four_odd,
    (s32 (*)(u32 *args))script_op_disable_type_three_four_odd, (s32 (*)(u32 *args))func_0066E210,
    (s32 (*)(u32 *args))func_0065CD90, (s32 (*)(u32 *args))func_0065CDF0, (s32 (*)(u32 *args))func_0065CE50,
    (s32 (*)(u32 *args))func_0065CED0, (s32 (*)(u32 *args))Scr_SetDoorLock, (s32 (*)(u32 *args))func_0066E470,
    (s32 (*)(u32 *args))f2_func_0066E500, (s32 (*)(u32 *args))Scr_MessageF2,
    (s32 (*)(u32 *args))script_op_select_paired_control_action, (s32 (*)(u32 *args))func_0066E6D0,
    (s32 (*)(u32 *args))script_op_store_global_byte_4b9d17, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066E730, (s32 (*)(u32 *args))func_0066E770, (s32 (*)(u32 *args))func_0066E800,
    (s32 (*)(u32 *args))func_0066E940, (s32 (*)(u32 *args))script_op_raise_global_request_4bae30,
    (s32 (*)(u32 *args))func_0066E9B0, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))Scr_PlayMusic,
    (s32 (*)(u32 *args))script_op_call_1ae190_zero, (s32 (*)(u32 *args))func_0065D640,
    (s32 (*)(u32 *args))func_0066EC20, (s32 (*)(u32 *args))script_op_create_callback_task_5d93f0,
    (s32 (*)(u32 *args))func_0066EB50, (s32 (*)(u32 *args))func_0066EB80, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))script_op_set_record32_flag1, (s32 (*)(u32 *args))script_op_clear_record32_flag1,
    (s32 (*)(u32 *args))script_op_object_create_default_adapter,
    (s32 (*)(u32 *args))script_op_object_release_and_notify,
    (s32 (*)(u32 *args))script_op_object_action_adapter_6844c0, (s32 (*)(u32 *args))func_0066F2A0,
    (s32 (*)(u32 *args))Scr_RemapAbsentChars, (s32 (*)(u32 *args))script_op_insert_object_halfword_pair,
    (s32 (*)(u32 *args))script_op_remove_object_pairs_all_rows, (s32 (*)(u32 *args))script_op_remove_object_pairs_row,
    (s32 (*)(u32 *args))Scr_PlaceNpc, (s32 (*)(u32 *args))script_op_object_position_adapter,
    (s32 (*)(u32 *args))script_op_object_flags_40000000, (s32 (*)(u32 *args))script_op_object_flags_40000008,
    (s32 (*)(u32 *args))script_op_object_flags_select_high_bit, (s32 (*)(u32 *args))func_0066EF40,
    (s32 (*)(u32 *args))func_0066EF90, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))script_op_create_callback_task_5d8850, (s32 (*)(u32 *args))script_op_store_global_word_49f784,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))script_op_create_resource_callback_task_6b7000,
    (s32 (*)(u32 *args))script_op_create_linked_task_type_five, (s32 (*)(u32 *args))Scr_TriggerRoomModelTurn,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))script_op_set_global_mask_bit_4b9d0c,
    (s32 (*)(u32 *args))script_op_clear_global_mask_bit_4b9d0c, (s32 (*)(u32 *args))script_op_set_global_mask_all,
    (s32 (*)(u32 *args))script_op_clear_global_mask_all, (s32 (*)(u32 *args))Scr_SetEnemyGroupGone,
    (s32 (*)(u32 *args))script_op_clear_extended_flag_bit, (s32 (*)(u32 *args))func_0066FA80,
    (s32 (*)(u32 *args))func_0066FAA0, (s32 (*)(u32 *args))script_op_set_scaled_parameters,
    (s32 (*)(u32 *args))func_0066FC30, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066FC50, (s32 (*)(u32 *args))func_0066FC90,
    (s32 (*)(u32 *args))func_0066FCD0, (s32 (*)(u32 *args))func_0066FD10,
    (s32 (*)(u32 *args))script_op_adjust_actor_matrix, (s32 (*)(u32 *args))Scr_SetActorState,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))script_op_condition_strided_halfword,
    (s32 (*)(u32 *args))func_0066FFF0, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_006700C0,
    (s32 (*)(u32 *args))func_006700E0, (s32 (*)(u32 *args))func_00670100, (s32 (*)(u32 *args))func_006701C0,
    (s32 (*)(u32 *args))script_op_set_grid_object_pos, (s32 (*)(u32 *args))func_00670380,
    (s32 (*)(u32 *args))f2_func_00670410, (s32 (*)(u32 *args))func_006704A0, (s32 (*)(u32 *args))func_00670530,
    (s32 (*)(u32 *args))func_006705C0, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))Scr_StartEvent, (s32 (*)(u32 *args))Scr_SetupEvent,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))script_op_condition_flag_bank_4b9a80, (s32 (*)(u32 *args))Scr_Else,
    (s32 (*)(u32 *args))Scr_EndIfF2, (s32 (*)(u32 *args))Scr_IfFlagB, (s32 (*)(u32 *args))Scr_SetFlagByZone,
    (s32 (*)(u32 *args))script_op_store_session_counter,
    (s32 (*)(u32 *args))script_op_condition_consume_session_counter, (s32 (*)(u32 *args))Scr_IfKindInGame,
    (s32 (*)(u32 *args))func_00670F30, (s32 (*)(u32 *args))Scr_IfFlagAB,
    (s32 (*)(u32 *args))script_op_condition_alternate_flag_transition_pair, (s32 (*)(u32 *args))Scr_IfDifficulty,
    (s32 (*)(u32 *args))script_op_condition_byte_index_flag_bank, (s32 (*)(u32 *args))func_00671410,
    (s32 (*)(u32 *args))f2_func_00671430, (s32 (*)(u32 *args))script_op_set_room_timer,
    (s32 (*)(u32 *args))script_op_set_linked_actor_halfword66,
    (s32 (*)(u32 *args))script_op_set_strided_halfword_bank,
    (s32 (*)(u32 *args))script_op_clear_strided_halfword_bank, (s32 (*)(u32 *args))func_0065FF50,
    (s32 (*)(u32 *args))func_00671690, (s32 (*)(u32 *args))func_006716B0, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_00671710, (s32 (*)(u32 *args))script_op_enable_records_matching_words,
    (s32 (*)(u32 *args))script_op_duplicate_byte_adapter_63f370, (s32 (*)(u32 *args))func_00671810,
    (s32 (*)(u32 *args))script_op_enable_typed_linked_records,
    (s32 (*)(u32 *args))script_op_disable_typed_linked_records, (s32 (*)(u32 *args))func_00671BD0,
    (s32 (*)(u32 *args))script_op_set_type_four_word68, (s32 (*)(u32 *args))func_00671D00,
    (s32 (*)(u32 *args))func_00671D60, (s32 (*)(u32 *args))script_op_set_global_byte_4bae89_bit1,
    (s32 (*)(u32 *args))func_00671DE0, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))Scr_SetVar,
    (s32 (*)(u32 *args))script_op_add_counter_four, (s32 (*)(u32 *args))script_op_subtract_counter_four,
    (s32 (*)(u32 *args))script_op_condition_counter_four_unsigned_compare, (s32 (*)(u32 *args))Scr_ClearVars,
    (s32 (*)(u32 *args))func_006720D0, (s32 (*)(u32 *args))func_00672100, (s32 (*)(u32 *args))func_00672150,
    (s32 (*)(u32 *args))func_00672180, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))Scr_TimerOn,
    (s32 (*)(u32 *args))Scr_TimerOff, (s32 (*)(u32 *args))script_op_change_global_byte,
    (s32 (*)(u32 *args))func_00672240, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))script_op_set_type_five_indexed_halfword,
    (s32 (*)(u32 *args))func_006723F0, (s32 (*)(u32 *args))script_op_halfword_adapter_570120,
    (s32 (*)(u32 *args))ScriptOp_DrawTickTimer, (s32 (*)(u32 *args))func_00660F70,
    (s32 (*)(u32 *args))script_op_random_filtered_type_five,
    (s32 (*)(u32 *args))script_op_restart_type_five_with_byte6e, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))script_op_store_banked_halfword_4ba420, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))Scr_IfPlayerInRoom,
    (s32 (*)(u32 *args))Scr_IfAllPlayersInRoom, (s32 (*)(u32 *args))func_00672E50, (s32 (*)(u32 *args))func_00672F50,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))Scr_IfOurKind, (s32 (*)(u32 *args))Scr_IfPlayerTestF2,
    (s32 (*)(u32 *args))Scr_SetFlagWhenInZone, (s32 (*)(u32 *args))func_00673670, (s32 (*)(u32 *args))func_006736A0,
    (s32 (*)(u32 *args))func_00673770, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_00673870, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))script_op_arm_type35_records, (s32 (*)(u32 *args))func_00673A60,
    (s32 (*)(u32 *args))script_op_clear_flag, (s32 (*)(u32 *args))func_00673B40,
    (s32 (*)(u32 *args))Scr_SetFlagWhenEnemiesInZone,
    (s32 (*)(u32 *args))script_op_update_matching_scene_record_transform, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_00673B70, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))f2_func_00673DB0, (s32 (*)(u32 *args))func_00673EA0, (s32 (*)(u32 *args))func_00673ED0,
    (s32 (*)(u32 *args))Scr_GiveCindyExtraItems, (s32 (*)(u32 *args))script_op_resource_two_halfword_adapter,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_00674190,
    (s32 (*)(u32 *args))func_006741B0, (s32 (*)(u32 *args))f2_func_00674260, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))script_op_condition_session_mode_zero, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_00674360,
    (s32 (*)(u32 *args))func_00674380, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200, (s32 (*)(u32 *args))func_0066C200,
    (s32 (*)(u32 *args))func_0066C200,
};
#else
ScriptOp D_006E3870[432] = {
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_LoopStart, (s32 (*)(u32 *args))Scr_LoopBack,
    (s32 (*)(u32 *args))Scr_Skip, (s32 (*)(u32 *args))Scr_Sleep, (s32 (*)(u32 *args))Scr_StartTimer,
    (s32 (*)(u32 *args))Scr_StopTimer, (s32 (*)(u32 *args))Scr_NextRoutine, (s32 (*)(u32 *args))Scr_IfEventFlag,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_LoopBackAndYield, (s32 (*)(u32 *args))Scr_FlagOp,
    (s32 (*)(u32 *args))Scr_SetFlag, (s32 (*)(u32 *args))Scr_NextRoutineAndYield, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_CameraOn, (s32 (*)(u32 *args))Scr_CameraOff,
    (s32 (*)(u32 *args))Scr_AllCamerasOn, (s32 (*)(u32 *args))script_op_sequence_parameter_adapter,
    (s32 (*)(u32 *args))script_op_condition_sequence_state_four, (s32 (*)(u32 *args))Scr_ReleaseCamera,
    (s32 (*)(u32 *args))script_op_sequence_percent_parameter, (s32 (*)(u32 *args))Scr_IfCamera,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_SelectLightSet,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_LightOn,
    (s32 (*)(u32 *args))Scr_LightOff, (s32 (*)(u32 *args))Scr_AllLightsOn, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_RestoreItem, (s32 (*)(u32 *args))Scr_TakeItem, (s32 (*)(u32 *args))Scr_ShowItem,
    (s32 (*)(u32 *args))Scr_MakeItemArea, (s32 (*)(u32 *args))Scr_IfItemTaken,
    (s32 (*)(u32 *args))script_op_entity_parameter_adapter, (s32 (*)(u32 *args))Scr_IfItemCount,
    (s32 (*)(u32 *args))script_op_entity_signed_byte_parameter, (s32 (*)(u32 *args))Scr_GiveCharExtraItem,
    (s32 (*)(u32 *args))Scr_GiveKindExtraItem, (s32 (*)(u32 *args))Scr_GiveEnemyExtraItem,
    (s32 (*)(u32 *args))script_op_select_actor_resource_by_id_candidate,
    (s32 (*)(u32 *args))script_op_select_actor_type_resource_candidate,
    (s32 (*)(u32 *args))script_op_select_object_resource_candidate,
    (s32 (*)(u32 *args))script_op_set_matching_resource_triplet,
    (s32 (*)(u32 *args))script_op_set_matching_resource_two, (s32 (*)(u32 *args))Scr_FlagWordSet,
    (s32 (*)(u32 *args))Scr_FlagWordClear, (s32 (*)(u32 *args))Scr_FlagWordSetTold,
    (s32 (*)(u32 *args))Scr_FlagWordClearTold, (s32 (*)(u32 *args))script_op_flag_value_adapter,
    (s32 (*)(u32 *args))Scr_SetOption, (s32 (*)(u32 *args))script_op_three_argument_message_adapter,
    (s32 (*)(u32 *args))script_op_condition_predicate_nonzero,
    (s32 (*)(u32 *args))script_op_condition_predicate_equals_one,
    (s32 (*)(u32 *args))script_op_condition_byte_flag_bank, (s32 (*)(u32 *args))func_0065C570,
    (s32 (*)(u32 *args))script_op_set_type_one_packed_parameter,
    (s32 (*)(u32 *args))script_op_flag_value_adapter_5709e0, (s32 (*)(u32 *args))script_op_condition_halfword_mask,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))script_op_set_type_zero_two_word6c,
    (s32 (*)(u32 *args))script_op_set_type_one_halfword86, (s32 (*)(u32 *args))func_0065C830,
    (s32 (*)(u32 *args))func_0065C8F0, (s32 (*)(u32 *args))func_0065C9A0, (s32 (*)(u32 *args))Scr_SetExamine,
    (s32 (*)(u32 *args))Scr_ResetExamine, (s32 (*)(u32 *args))script_op_restart_type_five_byte_parameter_candidate,
    (s32 (*)(u32 *args))script_op_enable_type_three_four_odd,
    (s32 (*)(u32 *args))script_op_disable_type_three_four_odd,
    (s32 (*)(u32 *args))script_op_store_indexed_byte_4b9d20, (s32 (*)(u32 *args))func_0065CD90,
    (s32 (*)(u32 *args))func_0065CDF0, (s32 (*)(u32 *args))func_0065CE50, (s32 (*)(u32 *args))func_0065CED0,
    (s32 (*)(u32 *args))Scr_SetDoorLock, (s32 (*)(u32 *args))script_op_selected_actor_transition_candidate,
    (s32 (*)(u32 *args))script_op_actor_control_adapter_6671d0, (s32 (*)(u32 *args))Scr_Message,
    (s32 (*)(u32 *args))script_op_select_paired_control_action, (s32 (*)(u32 *args))script_op_set_all_actor_byte54d,
    (s32 (*)(u32 *args))script_op_store_global_byte_4b9d17, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))script_op_queue_actor_type_control, (s32 (*)(u32 *args))script_op_queue_actor_control,
    (s32 (*)(u32 *args))Scr_ClearSceneSlots, (s32 (*)(u32 *args))script_op_raise_global_request_4bae30,
    (s32 (*)(u32 *args))script_op_queue_actor_control_with_mode, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_PlayMusic,
    (s32 (*)(u32 *args))script_op_call_1ae190_zero, (s32 (*)(u32 *args))func_0065D640,
    (s32 (*)(u32 *args))script_op_sound_with_optional_position,
    (s32 (*)(u32 *args))script_op_create_callback_task_5d93f0, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))script_op_set_record32_flag1,
    (s32 (*)(u32 *args))script_op_clear_record32_flag1, (s32 (*)(u32 *args))script_op_object_create_default_adapter,
    (s32 (*)(u32 *args))script_op_object_release_and_notify,
    (s32 (*)(u32 *args))script_op_object_action_adapter_6844c0,
    (s32 (*)(u32 *args))script_op_store_indexed_byte_4b9da0, (s32 (*)(u32 *args))Scr_RemapAbsentChars,
    (s32 (*)(u32 *args))script_op_insert_object_halfword_pair,
    (s32 (*)(u32 *args))script_op_remove_object_pairs_all_rows, (s32 (*)(u32 *args))script_op_remove_object_pairs_row,
    (s32 (*)(u32 *args))Scr_PlaceNpc, (s32 (*)(u32 *args))script_op_object_position_adapter,
    (s32 (*)(u32 *args))script_op_object_flags_40000000, (s32 (*)(u32 *args))script_op_object_flags_40000008,
    (s32 (*)(u32 *args))script_op_object_flags_select_high_bit, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))script_op_create_callback_task_5d8850, (s32 (*)(u32 *args))script_op_store_global_word_49f784,
    (s32 (*)(u32 *args))script_op_create_actor_callback_task,
    (s32 (*)(u32 *args))script_op_create_resource_callback_task_6b7000,
    (s32 (*)(u32 *args))script_op_create_linked_task_type_five, (s32 (*)(u32 *args))Scr_TriggerRoomModelTurn,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))script_op_set_global_mask_bit_4b9d0c,
    (s32 (*)(u32 *args))script_op_clear_global_mask_bit_4b9d0c, (s32 (*)(u32 *args))script_op_set_global_mask_all,
    (s32 (*)(u32 *args))script_op_clear_global_mask_all, (s32 (*)(u32 *args))script_op_set_extended_flag_bit,
    (s32 (*)(u32 *args))script_op_clear_extended_flag_bit, (s32 (*)(u32 *args))script_op_call_scene_parameter_577ab0,
    (s32 (*)(u32 *args))script_op_call_scene_parameter_577b00, (s32 (*)(u32 *args))script_op_set_scaled_parameters,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))script_op_clear_actor_mapping_flag80,
    (s32 (*)(u32 *args))Scr_HideRoomPart, (s32 (*)(u32 *args))script_op_clear_alternate_actor_mapping,
    (s32 (*)(u32 *args))script_op_set_alternate_actor_mapping, (s32 (*)(u32 *args))script_op_adjust_actor_matrix,
    (s32 (*)(u32 *args))Scr_SetActorState, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))script_op_condition_strided_plus4, (s32 (*)(u32 *args))script_op_condition_strided_halfword,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))script_op_signed_byte_adapter_6ae310,
    (s32 (*)(u32 *args))script_op_signed_byte_adapter_6ae390,
    (s32 (*)(u32 *args))script_op_condition_mapped_resource_type,
    (s32 (*)(u32 *args))script_op_condition_mapped_resource_presence,
    (s32 (*)(u32 *args))script_op_set_grid_object_pos, (s32 (*)(u32 *args))script_op_set_resource_flag10,
    (s32 (*)(u32 *args))script_op_clear_resource_flag10, (s32 (*)(u32 *args))script_op_set_resource_flag20,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_StartEvent,
    (s32 (*)(u32 *args))Scr_SetupEvent, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))script_op_condition_flag_bank_4b9a80, (s32 (*)(u32 *args))Scr_Else,
    (s32 (*)(u32 *args))Scr_EndIf, (s32 (*)(u32 *args))Scr_IfFlagB, (s32 (*)(u32 *args))Scr_SetFlagByZone,
    (s32 (*)(u32 *args))script_op_store_session_counter,
    (s32 (*)(u32 *args))script_op_condition_consume_session_counter, (s32 (*)(u32 *args))Scr_IfKindInGame,
    (s32 (*)(u32 *args))script_op_set_flag_on_actor_pair_match, (s32 (*)(u32 *args))Scr_IfFlagAB,
    (s32 (*)(u32 *args))script_op_condition_alternate_flag_transition_pair, (s32 (*)(u32 *args))Scr_IfDifficulty,
    (s32 (*)(u32 *args))script_op_condition_byte_index_flag_bank, (s32 (*)(u32 *args))script_op_word_adapter_5dcb60,
    (s32 (*)(u32 *args))script_op_word_adapter_5dcb90, (s32 (*)(u32 *args))script_op_set_room_timer,
    (s32 (*)(u32 *args))script_op_set_linked_actor_halfword66,
    (s32 (*)(u32 *args))script_op_set_strided_halfword_bank,
    (s32 (*)(u32 *args))script_op_clear_strided_halfword_bank, (s32 (*)(u32 *args))func_0065FF50,
    (s32 (*)(u32 *args))script_op_store_global_halfword_49f788, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))script_op_queue_selected_actor_request,
    (s32 (*)(u32 *args))script_op_enable_records_matching_words,
    (s32 (*)(u32 *args))script_op_duplicate_byte_adapter_63f370, (s32 (*)(u32 *args))script_op_store_actor_byte54d,
    (s32 (*)(u32 *args))script_op_enable_typed_linked_records,
    (s32 (*)(u32 *args))script_op_disable_typed_linked_records,
    (s32 (*)(u32 *args))script_op_set_actor_target_transform, (s32 (*)(u32 *args))script_op_set_type_four_word68,
    (s32 (*)(u32 *args))script_op_set_selected_actor_flag400,
    (s32 (*)(u32 *args))script_op_queue_selected_actor_parameter,
    (s32 (*)(u32 *args))script_op_set_global_byte_4bae89_bit1,
    (s32 (*)(u32 *args))script_op_set_bounded_actor_flag80000, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_SetVar, (s32 (*)(u32 *args))script_op_add_counter_four,
    (s32 (*)(u32 *args))script_op_subtract_counter_four,
    (s32 (*)(u32 *args))script_op_condition_counter_four_unsigned_compare, (s32 (*)(u32 *args))Scr_ClearVars,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_TimerOn,
    (s32 (*)(u32 *args))Scr_TimerOff, (s32 (*)(u32 *args))script_op_change_global_byte, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))script_op_set_type_five_indexed_halfword,
    (s32 (*)(u32 *args))script_op_restart_type_five_three, (s32 (*)(u32 *args))script_op_halfword_adapter_570120,
    (s32 (*)(u32 *args))ScriptOp_DrawTickTimer, (s32 (*)(u32 *args))func_00660F70,
    (s32 (*)(u32 *args))script_op_random_filtered_type_five,
    (s32 (*)(u32 *args))script_op_restart_type_five_with_byte6e, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))script_op_store_banked_halfword_4ba420, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_IfPlayerInRoom,
    (s32 (*)(u32 *args))Scr_IfAllPlayersInRoom, (s32 (*)(u32 *args))script_op_condition_any_actor_excluded_predicate,
    (s32 (*)(u32 *args))Scr_IfPlayerCountInRoom, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_IfOurKind,
    (s32 (*)(u32 *args))Scr_IfPlayerTest, (s32 (*)(u32 *args))Scr_SetFlagWhenInZone,
    (s32 (*)(u32 *args))script_op_condition_selected_actor_room,
    (s32 (*)(u32 *args))script_op_condition_selected_actor, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_ArmType33Enemies,
    (s32 (*)(u32 *args))script_op_disarm_type33_records, (s32 (*)(u32 *args))script_op_set_armed_type33_toggle,
    (s32 (*)(u32 *args))script_op_arm_type35_records, (s32 (*)(u32 *args))Scr_SetEnemyGroupGone,
    (s32 (*)(u32 *args))script_op_clear_flag, (s32 (*)(u32 *args))script_op_three_byte_adapter_5a8f40,
    (s32 (*)(u32 *args))Scr_SetFlagWhenEnemiesInZone,
    (s32 (*)(u32 *args))script_op_update_matching_scene_record_transform,
    (s32 (*)(u32 *args))script_op_scenario1c_reassign_type1b_room_candidate, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))script_op_set_resource_quantity_with_cap_candidate,
    (s32 (*)(u32 *args))script_op_resource_signed_byte_adapter,
    (s32 (*)(u32 *args))script_op_set_session_flag_from_actor_resource_test,
    (s32 (*)(u32 *args))script_op_add_resource_to_type7_actor,
    (s32 (*)(u32 *args))script_op_resource_two_halfword_adapter, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))script_op_condition_session_mode_zero,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))script_op_file1_return_only, (s32 (*)(u32 *args))script_op_call_1b3c40,
    (s32 (*)(u32 *args))script_op_secondary_noop_192, (s32 (*)(u32 *args))script_op_call_681c70,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop, (s32 (*)(u32 *args))Scr_Nop,
    (s32 (*)(u32 *args))Scr_Nop,
};
#endif

/* Starts the room script: resets the threads' waits and queues, turns the header's offsets (and
   those of the tables 0x10-0x17) into pointers, and points threads 0 and 4 at their routines. */

/* likely: Script_SetUpRoom (high; resets the script threads and relocates the room script; not applied: the main
   executable calls it)
   File 1 only. */
void func_0065A370(void) {
    s32 i;
    s32 j;
    u32 *buf;
    u32 *t;

    gScript.wait[0] = 0;
    gScript.entry[0] = 0;
    gOptions.unk28 = 1;
    gScript.entry[4] = 4;
    gScript.wait[4] = 0;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    gScript.unkC8 = 0;
    gScript.unkCC = 0;
    gScript.unkD0 = 0;
    gScript.unkD4 = 0;
    for (i = 7; i >= 0; i--) {
        gScript.unkA8[i] = -1;
        gScript.unkD8[i] = i;
    }
    buf = (u32 *)gOptions.script;
    for (i = 0; i < 32; i++) {
        if (buf[i] != 0) {
            buf[i] += (u32)buf;
        }
    }
    buf = (u32 *)gOptions.script;
    for (i = 16; i < 24; i++) {
        t = (u32 *)buf[i];
        if (t != NULL) {
            for (j = 0; t[j] != 0; j++) {
                t[j] += (u32)buf;
            }
        }
    }
    gScript.pc[0] = (u32 *)buf[gScript.entry[0]];
    gScript.pc[4] = (u32 *)buf[gScript.entry[4]];
    gScript.base[0] = (u32 **)buf;
    gScript.base[4] = (u32 **)buf;
    initialize_128_room_shared_counter_rows();
    Script_LoadSceneTables(buf);
}

/* The room without a script: threads 0 and 4 run the empty one. */

/* likely: Script_SetUpEmpty (high; points threads 0 and 4 at the empty script; not applied: the main executable
   calls it)
   File 1 only. */
void func_0065A2B0(void) {
    s32 i;

    gScript.wait[0] = 0;
    gScript.wait[4] = 0;
    gScript.pc[0] = (u32 *)D_0023AD18;
    gScript.pc[4] = (u32 *)D_0023AD18;
    for (i = 0; i < 3; i++) {
        gScript.unk90[i][0] = 0;
        gScript.unk90[i][1] = 0;
    }
    gScript.unkC8 = 0;
    gOptions.unk28 = 1;
    gScript.unkCC = 0;
    gScript.unkD0 = 0;
    gScript.unkD4 = 0;
    for (i = 7; i >= 0; i--) {
        gScript.unkA8[i] = -1;
        gScript.unkD8[i] = i;
    }
}

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_port_f2.c. */
/* Copies the lists the script header's entries 8-11 and 14-15 point at into the scene's tables.
   File 1 only. */
void Script_LoadSceneTables(u32 *script) {
    u16 *p;
    s32 j;
    s32 k;

    for (k = 8; k < 12; k++) {
        p = (u16 *)script[k];
        if (k >= 0xA) {
            s32 m = k - 0xA;
            D_0048AC10.emType[m] = p[0];
            D_0048AC10.unkDA4[m] = p[1];
            p += 2;
        }
        {
            s32 i = k - 8;
            for (j = 0; *p != 0xFF; j++) {
                D_0048AC10.lists[i][j] = *p;
                p++;
            }
        }
    }
    for (k = 14; k <= 15; k++) {
        u16 *q = (u16 *)script[k];
        s32 i = k - 0xE;

        for (j = 0; *q != 0xFFFF; j++) {
            D_0048AC10.lists2[i][j] = *q;
            q++;
        }
    }
    memset(D_0048A010, 0xFF, sizeof(D_0048A010));
}

/* Both games. */
void Script_RunThread(s8 t) {
    u32 insn;
    u32 op;
    s32 r;

    op = is_session_offline();
    if (op == 1) {
        func_006CCEE0(t);
        return;
    }
    gScript.cur = t;
    if (gOptions.unk28 == 0) {
        return;
    }
    gScript.ifDepth[(u8)t] = 0;
    for (;;) {
        insn = *gScript.pc[(u8)t];
        if (!((gScript.wait[(u8)t] != 0) ^ 1)) {
            gScript.wait[(u8)t]--;
            return;
        }
        op = insn & 0xFFFFFF;
        r = D_006E3870[op](gScript.pc[(u8)t] + 1);
        if (r == 2) {
            insn = *gScript.pc[(u8)t];
        } else if (op == 0xA) {
            return;
        } else if (op == 0xD) {
            return;
        }
        if (r == 0) {
            gScript.pc[(u8)t] += 1 << ((insn & 0xFF000000) >> 24);
        }
    }
}

/* Runs routine 0 of the room script on thread 0.
   Both games. */
void Script_RunRoomStart(void) {
    gScript.entry[0] = 0;
    gScript.pc[0] = ((u32 **)gOptions.script)[gScript.entry[0]];
    Script_RunThread(0);
}

/* Runs routine 1 of the room script on thread 0.
   Both games. */
void Script_RunRoomRoutine1(void) {
    gScript.entry[0] = 1;
    gScript.pc[0] = ((u32 **)gOptions.script)[gScript.entry[0]];
    Script_RunThread(0);
}

/* Counts down the script's eight delayed flags and sets each when its time is up (bit 15: a player
   flag, else an event flag).
   Both games. */
#ifdef VERSION_F2
void Script_UpdateDelayedFlags(void) { /* File 2 passes nothing */
#else
void Script_UpdateDelayedFlags(s32 arg) {
#endif
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gScript.unkA8[i] > 0) {
            gScript.unkA8[i]--;
            if (gScript.unkA8[i] == 0) {
                if (gScript.unkB8[i] & 0x8000) {
                    PlayerFlag_Put(gScript.unkB8[i] & 0x7FFF, 1, 0);
                } else {
                    EvFlag_PutAsOurs(gScript.unkB8[i] & 0x7FFF, 1);
                }
            }
        }
    }
}

#ifdef VERSION_F2
/* File 2's play time limits, by time setting. */
extern s32 D_007251A0[];
/* File 2's own name for this. */
#define force_player_terminal_state kill_player_actor
#endif

/* Each frame: the delayed flags, thread 0, clear_active_byte_in_sixteen_interaction_records, thread 1, then the zones of kind 11.
   After 2.5 hours (540000 frames) the game is over. File 2 takes the limit from a table, by the time setting, and
   passes nothing to the delayed flags.
   Both games. */
#ifdef VERSION_F2
void Script_Update(void) {
#else
void Script_Update(s32 arg) {
#endif
#ifdef VERSION_F2
    /* File 2 takes its limit from a table, by the time setting D_002F88D0[5] */
    if (gGame.playFrames >= D_007251A0[D_002F88D0[5]]) {
#else
    if (gGame.playFrames >= 540000) {
#endif
#ifndef VERSION_F2
        arg = 1;
#endif
        if (gGame.unkA7 == 0) {
            force_player_terminal_state(1);
            return;
        }
    }
#ifdef VERSION_F2
    Script_UpdateDelayedFlags();
#else
    Script_UpdateDelayedFlags(arg);
#endif
    Script_RunThread(0);
    clear_active_byte_in_sixteen_interaction_records();
    Script_RunThread(1);
    clear_auxiliary_work_bits();
}

/* Skips n instructions.
   Both games. */
u32 *Script_SkipInstructions(u32 *pc, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        pc += SCRIPT_LEN(*pc);
    }
    return pc;
}

/* Whether insn opens an if-block (its opcode is in D_006E3640's list, ended by -1).
   Both games. */
s32 Script_IsIfInstruction(u32 insn) {
    s32 i;
    s32 v;

    for (i = 0; (v = D_006E3640[i]) != -1; i++) {
        if ((insn & 0xFFFFFF) == v) {
            return 1;
        }
    }
    return 0;
}

/* A false if: skips to the matching else (0xE4, run what follows) or endif (0xE5).
   Both games. */
void Script_SkipFalseIf(void) {
    s32 depth;
    u32 insn;
    u32 op;

    depth = gScript.ifDepth[(u8)gScript.cur];
    for (;;) {
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(insn);
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.ifDepth[(u8)gScript.cur] += Script_IsIfInstruction(insn);
        op = insn & 0xFFFFFF;
        if (op == 0xE4) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
        }
        if (op == 0xE5) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.ifDepth[(u8)gScript.cur]--;
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
            gScript.ifDepth[(u8)gScript.cur]--;
        }
        if (op == 0xA) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
        if (op == 0xD) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
    }
}

/* At an else: skips to the matching endif.
   Both games. */
void Script_SkipElse(void) {
    s32 depth;
    u32 insn;
    u32 op;

    depth = gScript.ifDepth[(u8)gScript.cur];
    for (;;) {
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(insn);
        insn = *gScript.pc[(u8)gScript.cur];
        gScript.ifDepth[(u8)gScript.cur] += Script_IsIfInstruction(insn);
        op = insn & 0xFFFFFF;
        if (op == 0xE5) {
            if (depth == gScript.ifDepth[(u8)gScript.cur]) {
                gScript.ifDepth[(u8)gScript.cur]--;
                gScript.pc[(u8)gScript.cur] += SCRIPT_LEN(*gScript.pc[(u8)gScript.cur]);
                return;
            }
            gScript.ifDepth[(u8)gScript.cur]--;
        }
        if (op == 0xA) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
        if (op == 0xD) {
            gScript.ifDepth[(u8)gScript.cur] = 0;
            return;
        }
    }
}

/* Starts threads 1-3 on the built-in idle script and thread 5 on the empty one.
   Both games. */
void Script_StartIdleThreads(void) {
    gScript.wait[1] = 0;
    gScript.wait[2] = 0;
    gScript.pc[1] = D_006E34F0;
    gScript.pc[5] = (u32 *)D_0023AD18;
    gOptions.unk29 = 1;
    gScript.pc[2] = D_006E34F0;
    gScript.pc[3] = D_006E34F0;
    gScript.wait[3] = 0;
    gScript.wait[5] = 0;
}

/* Takes the room script (size bytes) into the script buffer at 0x8000, turns its 16 routine
   offsets into pointers and, online, starts threads 1 and 5 on routines 8 and 12.
   Both games. */
void Script_Load(void *src, u32 size) {
    u32 **tbl;
    s32 i;

    gOptions.unk29 = 1;
    memcpy(gOptions.script + 0x8000, src, size);
    tbl = (u32 **)(gOptions.script + 0x8000);
    for (i = 0; i < 16; i++) {
        if (tbl[i] != NULL) {
            *(u32 *)&tbl[i] += (u32)tbl;
        }
    }
    if (is_session_offline() != 1) {
        gScript.wait[1] = 0;
        gScript.entry[1] = 8;
        gScript.pc[1] = tbl[8];
        gScript.entry[5] = 0xC;
        gScript.base[1] = tbl;
        gScript.wait[5] = 0;
        gScript.pc[5] = tbl[0xC];
        gScript.base[5] = tbl;
    }
}
