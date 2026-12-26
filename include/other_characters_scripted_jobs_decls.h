/* BOTH GAMES | include > other_characters_scripted_jobs_decls.h */
#ifndef OTHER_CHARACTERS_SCRIPTED_JOBS_DECLS_H
#define OTHER_CHARACTERS_SCRIPTED_JOBS_DECLS_H

#include "common.h"
#include "npc.h"

s32 Npc_AtGoalOrFlag20000(void *o);
void Npc_FollowPlayer(Npc *n);
s32 Npc_IsAtScriptGoal(u8 *o);
s32 finish_near_point_or_send_to_others(Thing *t);
void ScriptedNpc_Update(Npc *n);
void func_006F8330(Thing *t);
void func_006F8340(Npc *n);
void func_006F8350(Npc *n);
void func_006F8360(Npc *n);
void func_006F8370(void);
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);
void start_scripted_motion(Thing *t, s32 kind);
void Npc_StepFollowPlayer(Npc *n);
s32 test_character_one_present_in_room(Actor *t);
s32 test_actor_signed_fcc_equals_zero(Npc *n);
s32 test_near_script_position(Thing *t);
s32 test_near_position_or_event_flag8(Thing *t);

#endif
