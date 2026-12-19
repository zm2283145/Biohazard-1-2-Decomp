/* FILE 2 ONLY | menus > in game > game_extra_tables_f2.c */
/* GAME.BIN: remaining non-enemy action dispatch, sound task, and constant tables. */
#include "common.h"
#include "src/menus/in_game/game_extra_tables_f2.h"

u32 D_00715B90[4] = {
    (u32)Effect_StartWithNoMotion, (u32)func_00547AA0, (u32)Effect_FreePartsAndSlotAF2, 0x00000000U,
};

u32 D_00715C50[4] = {
    (u32)func_005488D0, (u32)func_00548970, (u32)func_005489B0, (u32)Effect_FreePartsAndSlotCF2,
};

u32 D_00717870[16] = {
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00718738[3] = {
    0x00000000U, 0x43480000U, 0x00000000U,
};

u32 D_0071BAB0[80] = {
    0x00000065U, 0x00640047U, 0x00100193U, 0x00000065U, 0x007C0047U, 0x00100193U, 0x00000065U, 0x00940047U,
    0x00100193U, 0x00000065U, 0x00AC0047U, 0x00100193U, 0x00000065U, 0x00C40047U, 0x00100193U, 0x00000065U,
    0x00E300BFU, 0x00180179U, 0x0000001BU, (u32)Npc_FindWantedTarget, 0x00180010U, 0x0000001DU, 0x00600050U,
    0x00180180U, 0x0000001CU, 0x006001D0U, 0x00180010U, 0x0000001BU, 0x00780040U, 0x00180010U, 0x0000001DU,
    0x00780050U, 0x00180180U, 0x0000001CU, 0x007801D0U, 0x00180010U, 0x0000001BU, 0x00900040U, 0x00180010U,
    0x0000001DU, 0x00900050U, 0x00180180U, 0x0000001CU, 0x009001D0U, 0x00180010U, 0x0000001BU, 0x00A80040U,
    0x00180010U, 0x0000001DU, 0x00A80050U, 0x00180180U, 0x0000001CU, 0x00A801D0U, 0x00180010U, 0x0000001BU,
    0x00C00040U, 0x00180010U, 0x0000001DU, 0x00C00050U, 0x00180180U, 0x0000001CU, 0x00C001D0U, 0x00180010U,
    0x00000017U, 0x00E000B8U, 0x00200010U, 0x00000019U, 0x00E000C8U, 0x00200168U, 0x00000018U, 0x00E00230U,
    0x00200010U, 0x0000000BU, 0x001A0204U, 0x00180011U, 0x0000000FU, 0x001A0204U, 0x00180023U, 0x00000000U,
    0x00000000U,
};

u32 D_006DDA80[48] = {
    (u32)clear_actor_transient_command_and_restore_saved_word_candidate,
    (u32)set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70, (u32)func_00601460,
    (u32)func_006014B0, (u32)func_00601730,
    (u32)set_actor_command_pending_flag_and_global_notification_byte,
    (u32)set_actor_action_one_secondary_2e_variant_0_and_snapshot,
    (u32)set_actor_action_one_secondary_2e_variant_1_and_snapshot, (u32)Char_StartStep2EVariant2, (u32)Char_StartStep2EVariant3,
    (u32)Char_StartStep2EVariant4, (u32)Char_StartStepDBF2, (u32)enter_actor_action_one_d7,
    (u32)set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate,
    (u32)set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate, (u32)func_006017F0,
    (u32)clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate, (u32)func_00601780,
    (u32)set_actor_secondary8c_or8d, (u32)Char_StartStepBEAndTell, (u32)func_0055B810, (u32)func_0055B860,
    (u32)Reaction16_EnterStepDC, (u32)Char_StartStepD9F2, (u32)func_006A3EF0, (u32)Char_StartStepDFSyncedF2, (u32)Char_StartStepCFAndTell,
    (u32)func_00558140, (u32)conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate,
    (u32)func_00601860, (u32)func_00601940, (u32)func_00601990, (u32)func_006019E0, (u32)func_006A3F40,
    (u32)func_006DEF10, (u32)Reaction23_EnterStepDA, (u32)Reaction24_SetCommandFlag, (u32)initialize_actor_zero_health_flags,
    (u32)restore_actor_saved_transform, (u32)set_actor_action_one_secondary_0, (u32)Reaction28_SetCommandFlagAndMark,
    (u32)func_00601BB0, (u32)func_00601C10, (u32)Reaction2B_EnterStepB9, (u32)Char_StartStepDFSyncedVariant1, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0071F748[3] = {
    0x00000000U, 0xC2C80000U, 0x00000000U,
};

u32 D_0071F758[3] = {
    0x00000000U, 0x42AD0000U, 0xC0E9999AU,
};

u32 D_0071F778[3] = {
    0x00000000U, 0xC2C80000U, 0x00000000U,
};

u32 D_006FF560[68] = {
    0x0000007EU, 0x00480040U, 0x00180018U, 0x0100007EU, 0x00480228U, 0x00180018U, 0x0000007FU, 0x01600040U,
    0x00180018U, 0x0100007FU, 0x01600228U, 0x00180018U, 0x00000080U, (u32)Npc_FindWantedTarget, 0x01000018U,
    0x00000080U, 0x00600228U, 0x01000018U, 0x00000080U, 0x00480058U, 0x013001D0U, 0x00000079U, 0x00480040U,
    0x00180018U, 0x01000079U, 0x00480228U, 0x00180018U, 0x0000007AU, 0x01600040U, 0x00180018U, 0x0100007AU,
    0x01600228U, 0x00180018U, 0x0000007CU, 0x00480058U, 0x000801D0U, 0x0000007BU, (u32)Npc_FindWantedTarget,
    0x00400008U, 0x0000007BU, 0x00A00040U, 0x00400008U, 0x0000007BU, 0x00E00040U, 0x00400008U, 0x0000007BU,
    0x01200040U, 0x00400008U, 0x0100007BU, 0x00600238U, 0x00400008U, 0x0100007BU, 0x00A00238U, 0x00400008U,
    0x0100007BU, 0x00E00238U, 0x00400008U, 0x0100007BU, 0x01200238U, 0x00400008U, 0x0000007DU, 0x01700058U,
    0x000801D0U, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074DEA0[24] = {
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
};

u32 D_006D5CD0[20] = {
    (u32)func_006E6180, (u32)func_006E6310, (u32)func_006E63C0, (u32)func_006E65C0, (u32)func_006E6AA0,
    (u32)func_006E6C00, (u32)func_006E6D20, (u32)EffectJob_EndAtOnce, (u32)func_006E6F20, (u32)func_006E7130,
    (u32)func_006E71D0, (u32)func_006E7250, (u32)func_006E72F0, (u32)func_006E7510, (u32)func_006E75A0,
    (u32)func_006E78B0, (u32)func_006E7AA0, (u32)Job_Clear, (u32)Job_Clear, 0x00000000U,
};

u32 D_006D5D30[60] = {
    (u32)Job_Clear, (u32)Job_Clear, (u32)func_006E63C0, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)func_006E7BD0,
    (u32)Job_Clear, 0x00000000U, 0x43FA0000U, 0x42480000U, 0x44B86000U, 0x44228000U, 0x42480000U,
    0x44B86000U, 0x44480000U, 0x42480000U, 0x44B86000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x454BF000U,
    0x42480000U, 0x450B9000U, 0x454BF000U, 0x42480000U, 0x451D8000U, 0x454BF000U, 0x42480000U, 0x45305000U,
    0x00000000U, 0x43DD0000U, 0x42A00000U, 0x45230000U, 0x00000000U, 0x45BD1000U, 0xC4610000U, 0x45548000U,
    0x00000000U, 0x458DE000U, 0x00000000U, 0x45A28000U, 0x00000000U, 0x45BC4800U, 0xC47A0000U, 0x4552F000U,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074FDB0[4] = {
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
};

u32 D_00750B30[16] = {
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)func_00712A00,
    (u32)Job_Clear, (u32)Job_Clear, 0x00000000U, 0x00000000U,
};

u32 D_00754FA8[3] = {
    0x64323025U, 0x3230255FU, 0x64255F64U,
};

u32 D_00754FB8[3] = {
    0x73257325U, 0x7864612EU, 0x00000000U,
};

u32 D_00754FC8[3] = {
    0x6F6D6564U, 0x0000005CU, 0x00000000U,
};
