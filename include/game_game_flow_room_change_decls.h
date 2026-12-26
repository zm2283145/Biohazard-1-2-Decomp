/* BOTH GAMES | include > game_game_flow_room_change_decls.h */
#ifndef GAME_GAME_FLOW_ROOM_CHANGE_DECLS_H
#define GAME_GAME_FLOW_ROOM_CHANGE_DECLS_H

#include "common.h"

s32 Map_IsBlocked(s32 unused);
u8 * ResultScreen_DecodeLine(s32 page, s32 line);
void ResultScreen_DrawCursor(void);
void SaveNotice_LoadPicture(void);
void Job_UnregisterDrawFunctions(void);
void func_005A9D20(void);
void reset_and_transform_collision_points_for_eight_active_primary_actors_candidate(void);
void func_005ABB40(void);
void func_005ABB80(void);
void dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate(void);
void update_resource_instance_list_and_conditional_followup_candidate(void);
void func_00551FF0(void);
void publish_changed_local_actor_action(void);
void GameTask_Init(void);
void GamePhase_PlayMessage(void);

#endif
