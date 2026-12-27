/* FILE 2 ONLY | menus > in game > game_small_tables_f2.c */
/* GAME.BIN: small tables, points and strings of the gameplay program. */
#include "common.h"

/* A value and the frame it is reached on; frame -1 ends the list. */
typedef struct {
    f32 value;
    s32 frame;
} BoneKey;

/* A command of the room scripts and who skips it. */
typedef struct {
    void (*fn)();
    u8 notOthers;       /* 0x04: skipped while running as another player */
    u8 notGuests;       /* 0x05: skipped for players 2 and up */
    u8 notMine;         /* 0x06: skipped while running as ourselves */
    u8 unk7;
} NetOp;

void AlphaHunter_AppearAtStoredPlace();
void AlphaHunter_ComeThroughDoor();
void AlphaHunter_ComeThroughDoorB();
void AlphaHunter_EntranceStep2F2();
void Crow_StartCopyF2();
void Dog_BiteHeldTarget();
void Dog_LeapAndFallStepF2();
void Dog_StepLeap();
void Dog_StepTurnAndLunge();
void Effect_FreePartsAndSlotDF2();
void Effect_InitSpinningParticle();
void Effect_PlaceOnOwnerJoint();
void Effect_Release();
void Effect_ReturnToPool();
void Effect_UpdateDriftingFragment();
void Effect_UpdateParts();
void Effect_UpdateScatteredFragment();
void Enemy12_Start();
void Enemy35_Start();
void Enemy35_StepDie();
void Enemy35_StepLieDown();
void Enemy48_Start();
void Enemy48_StepFlyRoute();
void Enemy48_StepFlyToSpot();
void Enemy48_StepSpinAndDrift();
void Enemy60_Move();
void Enemy_PlayLoopingMotion();
void Enemy_RunStepFlagged();
void Enemy_RunStepUnhittable();
void Enemy_UpdateTouchSounds();
void Job_StepPromptWait();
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
void admit_flag68_timer_callback();
void f2_func_0066C3E0();
void f2_func_0066CC60();
void f2_func_0066E500();
void f2_func_00670410();
void f2_func_00673DB0();
void f2_func_00674260();
void f2_func_0067C2D0();
void func_00563740();
void func_00569950();
void func_00569C70();
void func_00579820();
void func_00579BE0();
void func_00579FA0();
void func_0057A140();
void func_0058E6A0();
void func_0058F690();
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
void func_0067C1C0();
void func_0067C260();
void func_0067C340();
void func_0067C3A0();
void func_006CCBC0();
void func_006CDA90();
void func_006CDC00();
void func_006CDD80();
void func_006CDFF0();
void func_006CE2C0();
void func_006CEB20();
void func_006CEDB0();
void func_006D6AD0();
void func_006D6CB0();
void func_006D6CC0();
void func_006D8C10();
void func_006D9610();
void func_006D9760();
void func_006D97F0();
void func_006D9870();
void func_006D9C00();
void func_006F2010();
void func_006F20D0();
void func_006F21D0();
void func_006F3020();
void func_006F4D00();
void func_006F5A10();
void func_006F6510();
void func_006F6830();
void func_006F6BE0();
void init_admitted_actor_state();
void script_op_1a0_select_single_resource();
void script_op_1a4_set_active_single_actor();
void script_op_1a6_set_single_actor();
void script_op_1aa_condition_single_actor();
void script_op_1ab_deactivate_selected_single();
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
void script_op_e3_condition_first_context();
void script_op_ed_condition_first_flag();
void script_op_ef_condition_second_context();
void script_op_enable_records_matching_words();
void script_op_f0_clear_room_mask_byte();
void script_op_f1_set_room_mask_byte();
void script_op_f3_set_scene_half_66();
void script_op_f6_activate_category_d_scene();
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
void script_op_route_global();
void script_op_route_second_context();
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

extern char D_00715CD0[];
extern char D_00716460[];
extern char D_00716BF0[];
extern char D_0071A800[];
extern char D_0071A880[];
extern char D_0071A8A0[];
extern char D_0071A8C0[];
extern char D_0071A8E0[];
extern char D_0071A900[];
extern char D_0071A920[];
extern char D_0071A940[];
extern char D_0071A960[];
extern char D_0071A980[];
extern char D_0071AA10[];

/* Used by Task_SwellActorByKeys. */
void *D_00717378[3] = {
    D_00715CD0, D_00716460, D_00716BF0,
};

/* Used by func_0055F560. */
void (*jtbl_006D5BD8[3])() = {
    Effect_InitSpinningParticle, Effect_UpdateScatteredFragment, Effect_ReturnToPool,
};

/* Used by func_00563720. */
void (*jtbl_00717CE8[3])() = {
    func_00563740, Effect_UpdateDriftingFragment, Effect_Release,
};

/* Used by Enemy12_Update. */
void (*D_00717D40[5])() = {
    Enemy12_Start, func_00569950, func_00569C70, Enemy_PlayLoopingMotion, Enemy_PlayLoopingMotion,
};

/* Used by draw_choice_cursor. */
s8 D_00717E38[12] = {
    2, 3, 3, 2, 3, 3, 2, 4, 2, 2, 2, 2,
};

/* Used by Enemy35_Update. */
void (*D_00717E50[5])() = {
    Enemy35_Start, func_00579820, func_00579BE0, Enemy_PlayLoopingMotion, func_00579FA0,
};

/* Used by func_00579FA0. */
void (*D_00717E68[3])() = {
    Enemy35_StepLieDown, func_0057A140, Enemy35_StepDie,
};

s16 D_00718640[24] = {
    500, 0, 0, 1000, 1700, 2000, 500, 1000, 2200, 9000, 800, 0, 0, 0, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Used by func_0058DBF0. */
Vec3 D_00718728 = { 0.0f, 0.0f, 100.0f };

/* Used by Zone_StartInteractionForCharacter. */
void (*gZoneKind3Jobs[3])() = {
    func_0058E6A0, Job_StepPromptWait, admit_flag68_timer_callback,
};

/* Used by Zone_ShowMessageOnEntryF2. */
void (*D_0071881C[1])() = {
    func_0058F690,
};

/* Used by Zone_StartInteractionForCharacter. */
Vec3 gZoneFacingForward = { 0.0f, 0.0f, 1.0f };

/* Used by Char_StepBlownAway. */
Vec3 gBlownDirection = { 0.0f, 0.0f, 1.0f };

/* Used by Zone_FindEnemyTargetPose, Zone_OnDoorTouched, collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate and others. */
Vec3 D_00719550[4] = {
    { 42.7f, 0.0f, 93.0f },
    { -42.7f, 0.0f, 93.0f },
    { 42.7f, 0.0f, -93.0f },
    { -42.7f, 0.0f, -93.0f },
};

/* Used by Zone_StartReactionOnTouch. */
Vec3 D_006D77B8 = { 0.0f, 0.0f, -50.0f };

f32 D_007196E8[2] = {
    0.0f, 50.0f,
};

/* Used by Zone_StartInteractionForCharacter. */
Vec3 gZoneKind2Offsets[2] = {
    { 0.0f, 0.0f, -72.5f },
    { 0.0f, 0.0f, -72.5f },
};

/* Used by func_0058E6A0. */
Vec3 D_00719748 = { 0.0f, 0.0f, -100.0f };

/* Used by Job_RunClimb, Zone_StartInteractionForCharacter. */
Vec3 gZoneKind14Offset[2] = {
    { -45.0f, 0.0f, -50.0f },
    { -45.0f, 0.0f, -50.0f },
};

/* Used by Zone_StartInteractionForCharacter. */
Vec3 gZoneKind13Offset[2] = {
    { 0.0f, 0.0f, -50.0f },
    { 0.0f, 0.0f, -50.0f },
};

/* Used by Zone_StartInteractionForCharacter. */
Vec3 gZoneKind26Offsets[4] = {
    { -70.0f, 0.0f, 50.0f },
    { -70.0f, 0.0f, 50.0f },
    { 70.0f, 0.0f, 50.0f },
    { 70.0f, 0.0f, 50.0f },
};

/* Used by Zone_StartInteractionForCharacter. */
Vec3 gZoneKind31Offset = { -60.0f, 0.0f, 25.0f };

/* Used by Zone_StartInteractionForCharacter. */
Vec3 gZoneKind34Offset = { 0.0f, 0.0f, 60.0f };

s16 D_007197F0[34] = {
    0, 0, 0, 0, 3, 160, 160, 160, 5, 0, 0, 0, 3, 160, 160, 160, 5, 0, 0, 0, 60, 60, 60, 60, 15, 60, 60, 60, 5,
    255, 255, 255, -1, 0,
};

/* Used by Item_FollowBoneBasis. */
Vec3 D_006D7918 = { -11.3f, -2.0f, 1.9f };

BoneKey D_00719850[16] = {
    { 0.0f, 0 },
    { 0.0f, 98 },
    { -10.91987f, 182 },
    { 0.0f, -1 },
    { -2.000000e-06f, 0 },
    { -2.000000e-06f, 98 },
    { 27.26001f, 102 },
    { 75.97108f, 114 },
    { 93.83131f, 122 },
    { 101.4488f, 130 },
    { 99.45893f, 138 },
    { 94.75023f, 145 },
    { 77.96645f, 156 },
    { 45.56431f, 168 },
    { -21.16259f, 182 },
    { 0.0f, -1 },
};

/* Used by func_005AF2E0. */
Vec3 D_00719A28 = { 0.0f, 0.0f, -106.362f };

/* Used by func_005BD7D0. */
void (*jtbl_0071A330[3])() = {
    Effect_PlaceOnOwnerJoint, Effect_UpdateParts, Effect_FreePartsAndSlotDF2,
};

/* Used by func_005B99B0. */
u8 D_0023A940[12] = {
    0, 6, 6, 8, 14, 11, 25, 11, 36, 8, 0, 0,
};

void *D_0071A870[4] = {
    D_0071A800, D_0071A800, D_0071A800, D_0071A800,
};

void *D_0071A9A0[9] = {
    D_0071A880, D_0071A8A0, D_0071A8C0, D_0071A8E0, D_0071A900, D_0071A920, D_0071A940, D_0071A960, D_0071A980,
};

void *D_0071AA80[4] = {
    D_0071AA10, D_0071AA10, D_0071AA10, D_0071AA10,
};

/* Used by ResultScreen_DrawEventList, ResultScreen_DrawPlayersDifficulty, ResultScreen_DrawStatsPage. */
u32 gResultTextColor[1] = {
    0x80ffffff,
};

/* Used by ResultScreen_DrawFrame, ResultScreen_DrawPlayersDifficulty. */
u32 gResultHeadingColor[1] = {
    0x80ffcab3,
};

/* Used by ResultScreen_DrawPlayersDifficulty. */
u32 gResultRecordColor[2] = {
    0x8000ff1e, 0x80444444,
};

/* Used by Dog_RunAttackActionF2. */
void (*jtbl_0071C5C0[4])() = {
    Dog_LeapAndFallStepF2, Dog_StepTurnAndLunge, Dog_BiteHeldTarget, Dog_StepLeap,
};

f32 D_0071C720 = -1.0f;

/* Used by func_005DDFB0. */
s32 D_0071CC40[4] = {
    8, 5, 9, 6,
};

/* Used by AlphaHunter_StepJumpIn. */
Vec3 D_0071CE68 = { 0.0f, 0.0f, 20.0f };

/* Used by AlphaHunter_RunEntryAction. */
void (*D_0071CFC0[4])() = {
    AlphaHunter_ComeThroughDoorB, AlphaHunter_AppearAtStoredPlace, AlphaHunter_EntranceStep2F2,
    AlphaHunter_ComeThroughDoor,
};

/* Used by Char_ShoulderPartner. */
Vec3 gShoulderOffset = { -33.21f, 0.0f, 10.11f };

f32 D_0071E140[4] = {
    0.0f, 0.0f, 0.0f, 30.0f,
};

/* Used by Enemy_ScoreTargetInView. */
s16 D_006DC770[6] = {
    0, 0, 10, 0, 1000, 3000,
};

/* Used by Char_HeldByZombie. */
s8 gZombieBiteOrder[24] = {
    6, 0, 1, 0, 1, 0, 1, -1, 6, 0, 1, 0, 1, 0, 1, -1, 6, 0, 1, 0, 1, 0, 1, -1,
};

/* Used by f2_func_0067C1A0. */
void (*jtbl_00726BE0[5])() = {
    func_0067C1C0, func_0067C260, f2_func_0067C2D0, func_0067C340, func_0067C3A0,
};

s16 D_00726D70[8] = {
    0, 1, 2, 3, 4, 3, 2, 1,
};

f32 D_00735160[10] = {
    145.0f, 30.0f, -8.0f, 0.3f, 0.0f, -8.0f, 0.3f, 0.0f, -8.0f, 0.3f,
};

/* Used by Enemy_SetUpFromSet. */
u8 D_006F7AE0[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Used by Enemy_FollowPendingTargetF2, Enemy_SwitchTargetToAttacker. */
u8 D_00737A90[64] = {
    0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Used by Enemy_PickBestPlayer. */
u16 D_0073C2D0[96] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 300, 100,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* Used by GiantBee_HoverNearPointStep, GiantBee_TurnTowardTarget. */
f32 D_006FC1E8[3] = {
    4504.0f, -3200.0f, 3526.0f,
};

u8 D_0073E3F8[11] = {
    80, 78, 80, 81, 82, 81, 80, 83, 84, 85, 255,
};

u8 D_0073E408[15] = {
    80, 81, 82, 81, 83, 84, 85, 86, 91, 89, 88, 87, 88, 89, 255,
};

u8 D_0073E418[9] = {
    80, 81, 82, 81, 80, 83, 84, 85, 255,
};

f32 D_0074C900[1] = {
    325.0f,
};

/* Used by tick_actor_6ffca0_saved_pose_primary. */
void (*D_00708460[6])() = {
    init_admitted_actor_state, Enemy60_Move, func_006D6AD0, func_006D6CB0, func_006D6CC0, func_006CCBC0,
};

/* Used by func_006CCD20, func_006CCDA0, func_006CCDE0 and others. */
u8 D_00708478[9] = {
    1, 0, 0, 0, 2, 0, 0, 0, 3,
};

/* Used by interpret_context_filtered_room_script. */
NetOp D_00708490[432] = {
    { func_0066C200, 0, 0, 0, 0 },
    { Scr_LoopStart, 0, 0, 0, 0 },
    { func_0066C270, 0, 0, 0, 0 },
    { Scr_Skip, 0, 0, 0, 0 },
    { Scr_Sleep, 0, 0, 0, 0 },
    { func_0066C340, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { f2_func_0066C3E0, 0, 0, 0, 0 },
    { Scr_IfEventFlag, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C520, 0, 0, 0, 0 },
    { script_op_route_global, 1, 0, 1, 0 },
    { script_op_route_second_context, 1, 0, 1, 0 },
    { Scr_NextRoutineAndYield, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { Scr_CameraOn, 1, 1, 1, 0 },
    { Scr_CameraOff, 1, 1, 1, 0 },
    { Scr_AllCamerasOn, 1, 1, 1, 0 },
    { script_op_sequence_parameter_adapter, 1, 1, 1, 0 },
    { script_op_condition_sequence_state_four, 1, 1, 1, 0 },
    { Scr_ReleaseCamera, 1, 1, 1, 0 },
    { func_0066C950, 1, 1, 1, 0 },
    { Scr_IfCamera, 1, 0, 1, 0 },
    { func_0066CA50, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066CAD0, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066CAF0, 1, 1, 1, 0 },
    { func_0066CB10, 1, 1, 1, 0 },
    { Scr_AllLightsOn, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066CB70, 1, 1, 1, 0 },
    { func_0066CB90, 1, 1, 1, 0 },
    { func_0066CBB0, 1, 1, 1, 0 },
    { func_0066CBD0, 1, 1, 1, 0 },
    { Scr_IfItemTaken, 1, 1, 1, 0 },
    { f2_func_0066CC60, 1, 1, 1, 0 },
    { Scr_IfItemCount, 1, 1, 1, 0 },
    { func_0066CDF0, 1, 1, 1, 0 },
    { func_0066CE20, 1, 1, 1, 0 },
    { func_0066CF40, 1, 1, 1, 0 },
    { func_0066D090, 1, 1, 1, 0 },
    { script_op_select_actor_resource_by_id_candidate, 1, 1, 1, 0 },
    { script_op_select_actor_type_resource_candidate, 1, 1, 1, 0 },
    { func_0066D420, 1, 1, 1, 0 },
    { func_0066D4F0, 1, 1, 1, 0 },
    { func_0066D590, 1, 1, 1, 0 },
    { Scr_FlagWordSet, 0, 1, 0, 0 },
    { Scr_FlagWordClear, 0, 1, 0, 0 },
    { Scr_FlagWordSetTold, 0, 1, 0, 0 },
    { Scr_FlagWordClearTold, 0, 1, 0, 0 },
    { func_0066D6F0, 0, 1, 0, 0 },
    { Scr_SetOption, 1, 1, 1, 0 },
    { script_op_three_argument_message_adapter, 1, 1, 1, 0 },
    { script_op_condition_predicate_nonzero, 1, 1, 1, 0 },
    { script_op_condition_predicate_equals_one, 1, 1, 1, 0 },
    { func_0066D8C0, 1, 1, 1, 0 },
    { func_0065C570, 1, 1, 1, 0 },
    { script_op_set_type_one_packed_parameter, 1, 1, 1, 0 },
    { func_0066DAC0, 0, 1, 0, 0 },
    { script_op_condition_halfword_mask, 0, 1, 0, 0 },
    { func_0066DB80, 0, 1, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_006CDA90, 0, 1, 0, 0 },
    { script_op_set_type_one_halfword86, 1, 1, 1, 0 },
    { func_006CDC00, 0, 1, 0, 0 },
    { func_006CDD80, 0, 1, 0, 0 },
    { script_op_set_zone_value, 0, 1, 0, 0 },
    { Scr_SetExamine, 1, 1, 1, 0 },
    { Scr_ResetExamine, 1, 1, 1, 0 },
    { script_op_restart_type_five_byte_parameter_candidate, 1, 1, 1, 0 },
    { func_006CDFF0, 0, 1, 0, 0 },
    { script_op_disarm_switch_zones_b, 0, 1, 0, 0 },
    { func_006CE2C0, 0, 1, 0, 0 },
    { script_op_arm_zones_1, 0, 1, 0, 0 },
    { script_op_disarm_zones_1, 0, 1, 0, 0 },
    { script_op_arm_zones_0_2, 0, 1, 0, 0 },
    { script_op_disarm_zones_0_2, 0, 1, 0, 0 },
    { Scr_SetDoorLock, 1, 1, 1, 0 },
    { func_0066E470, 0, 1, 0, 0 },
    { f2_func_0066E500, 0, 1, 0, 0 },
    { Scr_MessageF2, 0, 1, 0, 0 },
    { script_op_select_paired_control_action, 0, 1, 0, 0 },
    { func_0066E6D0, 0, 1, 0, 0 },
    { script_op_store_global_byte_4b9d17, 0, 1, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066E730, 0, 1, 0, 0 },
    { func_0066E770, 0, 1, 0, 0 },
    { func_0066E800, 0, 1, 0, 0 },
    { func_0066E940, 0, 1, 0, 0 },
    { script_op_raise_global_request_4bae30, 0, 1, 0, 0 },
    { func_0066E9B0, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { Scr_PlayMusic, 1, 1, 1, 0 },
    { script_op_call_1ae190_zero, 1, 1, 1, 0 },
    { func_0065D640, 1, 1, 1, 0 },
    { func_0066EC20, 1, 1, 1, 0 },
    { script_op_create_callback_task_5d93f0, 1, 1, 1, 0 },
    { func_0066EB50, 0, 1, 0, 0 },
    { func_0066EB80, 0, 1, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_set_record32_flag1, 1, 1, 1, 0 },
    { script_op_clear_record32_flag1, 1, 1, 1, 0 },
    { script_op_object_create_default_adapter, 1, 1, 1, 0 },
    { script_op_object_release_and_notify, 1, 1, 1, 0 },
    { script_op_object_action_adapter_6844c0, 1, 1, 1, 0 },
    { func_0066F2A0, 1, 1, 1, 0 },
    { Scr_RemapAbsentChars, 1, 1, 1, 0 },
    { script_op_insert_object_halfword_pair, 1, 1, 1, 0 },
    { script_op_remove_object_pairs_all_rows, 1, 1, 1, 0 },
    { script_op_remove_object_pairs_row, 1, 1, 1, 0 },
    { Scr_PlaceNpc, 1, 1, 1, 0 },
    { script_op_object_position_adapter, 1, 1, 1, 0 },
    { script_op_object_flags_40000000, 1, 1, 1, 0 },
    { script_op_object_flags_40000008, 1, 1, 1, 0 },
    { script_op_object_flags_select_high_bit, 1, 1, 1, 0 },
    { func_0066EF40, 1, 1, 1, 0 },
    { func_0066EF90, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_create_callback_task_5d8850, 1, 1, 1, 0 },
    { script_op_store_global_word_49f784, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_create_resource_callback_task_6b7000, 1, 1, 1, 0 },
    { script_op_create_linked_task_type_five, 1, 1, 1, 0 },
    { script_op_start_actor_callback, 1, 0, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_set_global_mask_bit_4b9d0c, 1, 1, 1, 0 },
    { script_op_clear_global_mask_bit_4b9d0c, 1, 1, 1, 0 },
    { script_op_set_global_mask_all, 1, 1, 1, 0 },
    { script_op_clear_global_mask_all, 1, 1, 1, 0 },
    { Scr_SetEnemyGroupGone, 1, 1, 1, 0 },
    { script_op_clear_extended_flag_bit, 1, 1, 1, 0 },
    { func_0066FA80, 1, 1, 1, 0 },
    { func_0066FAA0, 1, 1, 1, 0 },
    { script_op_set_scaled_parameters, 1, 1, 1, 0 },
    { func_0066FC30, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066FC50, 1, 1, 1, 0 },
    { func_0066FC90, 1, 1, 1, 0 },
    { func_0066FCD0, 1, 1, 1, 0 },
    { func_0066FD10, 1, 1, 1, 0 },
    { script_op_adjust_actor_matrix, 1, 1, 1, 0 },
    { Scr_SetActorState, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_condition_strided_halfword, 1, 1, 1, 0 },
    { func_0066FFF0, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_006700C0, 1, 1, 1, 0 },
    { func_006700E0, 1, 1, 1, 0 },
    { func_00670100, 1, 1, 1, 0 },
    { func_006701C0, 1, 1, 1, 0 },
    { script_op_set_grid_object_pos, 1, 1, 1, 0 },
    { func_00670380, 1, 1, 1, 0 },
    { f2_func_00670410, 1, 1, 1, 0 },
    { func_006704A0, 1, 1, 1, 0 },
    { func_00670530, 1, 1, 1, 0 },
    { func_006705C0, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { Scr_StartEvent, 1, 0, 1, 0 },
    { Scr_SetupEvent, 1, 0, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_e3_condition_first_context, 0, 0, 0, 0 },
    { Scr_Else, 0, 0, 0, 0 },
    { Scr_EndIfF2, 0, 0, 0, 0 },
    { Scr_IfFlagB, 0, 0, 0, 0 },
    { Scr_SetFlagByZone, 1, 0, 1, 0 },
    { script_op_store_session_counter, 0, 0, 0, 0 },
    { script_op_condition_consume_session_counter, 0, 0, 0, 0 },
    { Scr_IfKindInGame, 0, 0, 0, 0 },
    { func_00670F30, 0, 0, 0, 0 },
    { Scr_IfFlagAB, 0, 0, 0, 0 },
    { script_op_ed_condition_first_flag, 0, 0, 0, 0 },
    { Scr_IfDifficulty, 0, 0, 0, 0 },
    { script_op_ef_condition_second_context, 0, 0, 0, 0 },
    { script_op_f0_clear_room_mask_byte, 0, 1, 0, 0 },
    { script_op_f1_set_room_mask_byte, 0, 1, 0, 0 },
    { script_op_set_room_timer, 0, 1, 0, 0 },
    { script_op_f3_set_scene_half_66, 0, 1, 0, 0 },
    { script_op_set_strided_halfword_bank, 0, 1, 0, 0 },
    { script_op_clear_strided_halfword_bank, 0, 1, 0, 0 },
    { script_op_f6_activate_category_d_scene, 0, 1, 0, 0 },
    { func_00671690, 1, 1, 1, 0 },
    { func_006D8C10, 0, 1, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_00671710, 1, 0, 1, 0 },
    { script_op_enable_records_matching_words, 1, 1, 1, 0 },
    { script_op_duplicate_byte_adapter_63f370, 1, 1, 1, 0 },
    { func_00671810, 1, 1, 1, 0 },
    { func_006CEB20, 0, 1, 0, 0 },
    { func_006CEDB0, 0, 1, 0, 0 },
    { func_00671BD0, 0, 0, 0, 0 },
    { script_op_set_type_four_word68, 1, 1, 1, 0 },
    { func_00671D00, 1, 1, 1, 0 },
    { func_00671D60, 1, 0, 1, 0 },
    { script_op_set_global_byte_4bae89_bit1, 1, 1, 1, 0 },
    { func_00671DE0, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { Scr_SetVar, 0, 1, 0, 0 },
    { script_op_add_counter_four, 0, 1, 0, 0 },
    { script_op_subtract_counter_four, 0, 1, 0, 0 },
    { script_op_condition_counter_four_unsigned_compare, 0, 1, 0, 0 },
    { Scr_ClearVars, 0, 1, 0, 0 },
    { func_006720D0, 0, 1, 0, 0 },
    { func_00672100, 0, 1, 0, 0 },
    { func_00672150, 0, 1, 0, 0 },
    { func_00672180, 0, 1, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { Scr_TimerOn, 1, 1, 1, 0 },
    { Scr_TimerOff, 1, 1, 1, 0 },
    { script_op_change_global_byte, 1, 1, 1, 0 },
    { func_00672240, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_set_type_five_indexed_halfword, 1, 1, 1, 0 },
    { func_006723F0, 1, 1, 1, 0 },
    { script_op_halfword_adapter_570120, 1, 1, 1, 0 },
    { ScriptOp_DrawTickTimer, 1, 1, 1, 0 },
    { func_00660F70, 1, 1, 1, 0 },
    { script_op_random_filtered_type_five, 1, 1, 1, 0 },
    { script_op_restart_type_five_with_byte6e, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_store_banked_halfword_4ba420, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { Scr_IfPlayerInRoom, 0, 1, 0, 0 },
    { Scr_IfAllPlayersInRoom, 0, 1, 0, 0 },
    { func_00672E50, 0, 1, 0, 0 },
    { func_00672F50, 0, 1, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { Scr_IfOurKind, 0, 1, 0, 0 },
    { Scr_IfPlayerTestF2, 0, 0, 0, 0 },
    { Scr_SetFlagWhenInZone, 1, 1, 1, 0 },
    { func_00673670, 0, 1, 0, 0 },
    { func_006736A0, 0, 1, 0, 0 },
    { func_00673770, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_00673870, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_arm_type35_records, 1, 1, 1, 0 },
    { func_00673A60, 1, 1, 1, 0 },
    { script_op_clear_flag, 1, 1, 1, 0 },
    { func_00673B40, 1, 1, 1, 0 },
    { Scr_SetFlagWhenEnemiesInZone, 1, 1, 1, 0 },
    { script_op_update_matching_scene_record_transform, 1, 1, 1, 0 },
    { func_0066C200, 1, 1, 1, 0 },
    { func_00673B70, 1, 1, 1, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { f2_func_00673DB0, 0, 1, 1, 0 },
    { func_00673EA0, 0, 1, 1, 0 },
    { func_00673ED0, 1, 1, 1, 0 },
    { Scr_GiveCindyExtraItems, 0, 1, 1, 0 },
    { script_op_resource_two_halfword_adapter, 0, 1, 1, 0 },
    { script_op_give_slot_partner_item, 0, 1, 1, 0 },
    { script_op_give_partner_item, 0, 1, 1, 0 },
    { func_00674190, 0, 1, 1, 0 },
    { func_006741B0, 0, 1, 1, 0 },
    { f2_func_00674260, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_condition_session_mode_zero, 0, 1, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_00674360, 0, 1, 0, 0 },
    { func_00674380, 0, 1, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { script_op_1a0_select_single_resource, 1, 1, 1, 0 },
    { Script_CallForPlayers, 1, 1, 1, 0 },
    { script_op_warp_partner_to_room, 1, 1, 1, 0 },
    { script_op_set_partner_action, 1, 1, 1, 0 },
    { script_op_1a4_set_active_single_actor, 1, 1, 1, 0 },
    { func_006D9610, 0, 0, 0, 0 },
    { script_op_1a6_set_single_actor, 0, 0, 0, 0 },
    { func_006D9760, 0, 0, 0, 0 },
    { func_006D97F0, 0, 0, 0, 0 },
    { func_006D9870, 1, 1, 1, 0 },
    { script_op_1aa_condition_single_actor, 0, 0, 0, 0 },
    { script_op_1ab_deactivate_selected_single, 0, 0, 1, 0 },
    { script_op_condition_flag_bank, 0, 0, 0, 0 },
    { func_006D9C00, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
    { func_0066C200, 0, 0, 0, 0 },
};

/* Used by Enemy48_Update. */
void (*D_0074E920[5])() = {
    Enemy48_Start, Enemy_UpdateTouchSounds, Enemy_PlayLoopingMotion, Enemy_RunStepFlagged,
    Enemy_RunStepUnhittable,
};

/* Used by Enemy_UpdateTouchSounds. */
void (*D_0074E938[3])() = {
    Enemy48_StepSpinAndDrift, Enemy48_StepFlyToSpot, Enemy48_StepFlyRoute,
};

/* Used by Enemy48_Start, Enemy48_StepFlyToSpot, func_006F1C10. */
Vec3 D_0074E948 = { 8204.0f, 0.0f, 4074.0f };

/* Used by Enemy48_StepFlyRoute, Enemy48_StepFlyToSpot, Enemy48_StepSpinAndDrift. */
Vec3 D_0074E958 = { 0.0f, 0.0f, 30.0f };

/* Used by Enemy_RunFrameFlagged. */
void (*jtbl_0074E9E0[5])() = {
    func_006F2010, func_006F20D0, Enemy_PlayLoopingMotion, Enemy_PlayLoopingMotion, func_006F21D0,
};

/* Used by Enemy49_Update. */
void (*D_0074EC20[11])() = {
    Crow_StartCopyF2, func_006F3020, func_006F4D00, func_006F5A10, func_006F6510, func_006F6830,
    Enemy_PlayLoopingMotion, Enemy_PlayLoopingMotion, Enemy_PlayLoopingMotion, Enemy_PlayLoopingMotion,
    func_006F6BE0,
};

/* Used by ResultScreen_DrawPlayersDifficulty. */
char gPlayersPagePercentWideFmt[] = "%d\201\223";

/* Used by ResultScreen_DrawPlayersDifficulty. */
char gPlayersPagePercentFmt[] = "%d%%";

/* Used by ResultScreen_DrawPlayersDifficulty. */
char gPlayersListRoomFmt[] = "%s%d";

/* Used by ResultScreen_DrawPlayersDifficulty. */
char gPlayersModePagePointsFmt[] = "%d%s";

/* Used by ResultScreen_DrawStatsPage. */
char D_0070AB88[] = "%3d";

/* Used by Char_CheckPushAnswer, Char_CheckPushTogether, Char_CheckPushWhileHolding and others. */
char D_00752B48[] = "BOX MASTER";

/* Used by Char_CheckPushAnswer, Char_CheckPushTogether, Char_CheckPushWhileHolding and others. */
char D_00752B58[] = " ";

/* Used by RoomObj_LoadPlacementsF2. */
char D_00753B38[] = "%s/r%03d.sto";

/* Used by Talk_StartSpeech. */
char D_00753BA8[] = "\201i";

/* Used by set_window_text_jp. */
char D_0070DBB8[] = "\201b\201@\223\257\216\236\215\217";

/* Used by set_window_text_jp. */
char D_0070DBC8[] = "\201b%s";

/* Used by show_item_notice_lines, show_local_player_obtained_item_text. */
char D_00755088[] = "<I>";

/* Used by format_selected_item_text. */
char D_0070DDE8[] = "\216g\227p\202\265\202\334\202\265\202\275";

/* Used by FileReader_DrawTextPageF2. */
char D_00755248[] = "\201u%s\201v";
