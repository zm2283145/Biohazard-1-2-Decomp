/* FILE 2 ONLY | menus > in game > game_extra_tables_f2.h */
/* External symbol declarations for game_extra_tables_f2.c. */
#ifndef GAME_EXTRA_TABLES_F2_H
#define GAME_EXTRA_TABLES_F2_H

#include "common.h"

extern u8 Job_Clear[];
extern u8 clear_actor_transient_command_and_restore_saved_word_candidate[];
extern u8 clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate[];
extern u8 conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate[];
extern u8 enter_actor_action_one_d7[];
extern u8 Effect_FreePartsAndSlotAF2[];
extern u8 Effect_StartWithNoMotion[];
extern u8 Effect_UpdateParentJointParts[];
extern u8 Effect_FreePartsAndSlotCF2[];
extern u8 func_005488D0[];
extern u8 func_00548970[];
extern u8 Effect_UpdateRoomMotionTrack[];
extern u8 Char_StartStepD9F2[];
extern u8 Reaction23_EnterStepDA[];
extern u8 Char_StartStepDBF2[];
extern u8 Reaction16_EnterStepDC[];
extern u8 Char_StartStepDFSyncedF2[];
extern u8 Char_StartStepDFSyncedVariant1[];
extern u8 Char_StartStepCFAndTell[];
extern u8 Reaction1B_EnterStepCE[];
extern u8 Char_StartStepBEAndTell[];
extern u8 Reaction14_EnterStepC2[];
extern u8 Reaction15_EnterStepC3[];
extern u8 Npc_FindWantedTarget[];
extern u8 Reaction02_EnterStep1D[];
extern u8 Reaction03_EnterStep1A[];
extern u8 Char_StartStep2EVariant2[];
extern u8 Char_StartStep2EVariant3[];
extern u8 Char_StartStep2EVariant4[];
extern u8 Reaction04_EnterStep6B[];
extern u8 Reaction11_EnterStep6C[];
extern u8 Reaction0F_EnterStep70[];
extern u8 Reaction1D_EnterStep61[];
extern u8 Reaction1E_EnterStep39[];
extern u8 Reaction1F_EnterStep7F[];
extern u8 Reaction20_EnterStep80[];
extern u8 Reaction24_SetCommandFlag[];
extern u8 Reaction28_SetCommandFlagAndMark[];
extern u8 func_00601BB0[];
extern u8 Reaction2A_EnterStep41[];
extern u8 Reaction2B_EnterStepB9[];
extern u8 Reaction18_EnterStep12[];
extern u8 Reaction21_EnterAction3Step13[];
extern u8 func_006DEF10[];
extern u8 Job_RollThreeDigitCode[];
extern u8 EffectJob_SpawnDelayedEffectsAtList[];
extern u8 Job_AskToSetFlag[];
extern u8 Job_RunThreeDigitLock[];
extern u8 tick_record_selected_transition_channel[];
extern u8 Job_ShowFiveModelPairs[];
extern u8 Job_UseItemAtSpot[];
extern u8 EffectJob_EndAtOnce[];
extern u8 Job_ShowDoorDamage[];
extern u8 EffectJob_StartListedEffects[];
extern u8 func_006E71D0[];
extern u8 EffectJob_SpawnEffectsAtList[];
extern u8 Job_AskAndClaim[];
extern u8 EffectJob_SpawnTwoDelayedEffects[];
extern u8 func_006E75A0[];
extern u8 Job_FlagActionInZone[];
extern u8 Job_FlagPlayersLowInRooms[];
extern u8 func_006E7BD0[];
extern u8 func_00712A00[];
extern u8 initialize_actor_zero_health_flags[];
extern u8 restore_actor_saved_transform[];
extern u8 set_actor_action_one_secondary_0[];
extern u8 set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70[];
extern u8 set_actor_action_one_secondary_2e_variant_0_and_snapshot[];
extern u8 set_actor_action_one_secondary_2e_variant_1_and_snapshot[];
extern u8 set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate[];
extern u8 set_actor_command_pending_flag_and_global_notification_byte[];
extern u8 set_actor_secondary8c_or8d[];

#endif
