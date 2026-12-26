/* BOTH GAMES | include > game_player_commands_decls.h */
#ifndef GAME_PLAYER_COMMANDS_DECLS_H
#define GAME_PLAYER_COMMANDS_DECLS_H

#include "common.h"
#include "npc.h"

extern u8 D_0048AEA8[];
void Npc_FindWantedTarget(Npc *n);
void flush_queued_actor_control_publication_candidate(Npc *n);
void Npc_QueueCommandSelector(void *o, u8 sel);
void Npc_SetState(Npc *n, s8 s);
void reset_screen_load_flags_and_reload(void);
void Npc_WalkRouteToNextRoom(Npc *n);
void publish_actor_transition_pair_payload_candidate(u8 id, s32 b, s32 c);
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind);
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o);
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir);

#endif
