#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > game_player_hurt_decls.h */
#ifndef GAME_PLAYER_HURT_DECLS_H
#define GAME_PLAYER_HURT_DECLS_H

#include "common.h"

extern f32 D_00239DD8;
void Actor_DieVisibleB(DrawObjFull *o);
void Actor_DieVisible(DrawObjFull *o);
void Char_StepStruck(DrawObjFull *o);
#ifdef VERSION_F2
/* File 2's knock-down: Char_KnockDown with a second argument. */
void Char_KnockDownF2(DrawObjFull *o, s32 a);
#endif
void Actor_DieHiddenLoud(DrawObjFull *o);
void Actor_DieHiddenLoudB(DrawObjFull *o);
void Actor_DieHiddenLoudC(DrawObjFull *o);
s32 tick_action_four_zero_health_motion_then_gauge_dependent_recovery_or_terminal_state_candidate(DrawObjFull *o);
void Char_StepDeathFall(DrawObjFull *o);
void enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(DrawObjFull *o);
void Char_RemoveDeadFromGame(DrawObjFull *o);
void Player_DieAsIfHitFromBehind(DrawObjFull *o);
void request_random_actor_sound_variant(DrawObjFull *o);

#endif

#else
/* BOTH GAMES | include > game_player_hurt_decls.h */
#ifndef GAME_PLAYER_HURT_DECLS_H
#define GAME_PLAYER_HURT_DECLS_H

#include "common.h"

extern f32 D_00239DD8;
void enter_zero_health_terminal_actor_and_request_authority_sound_zero_second_variant_candidate(DrawObjFull *o);
void enter_zero_health_terminal_actor_and_request_authority_sound_zero_variant_candidate(DrawObjFull *o);
void Char_StepStruck(DrawObjFull *o);
void func_0063C500(DrawObjFull *o, s32 a);
void hide_zero_health_actor_and_publish_authority_event_zero_for_action_four_variant_candidate(DrawObjFull *o);
void hide_zero_health_actor_and_publish_authority_event_zero_second_entry_candidate(DrawObjFull *o);
void hide_zero_health_actor_and_publish_authority_event_zero_third_entry_candidate(DrawObjFull *o);
s32 Char_StepZeroHpCrawl(DrawObjFull *o);
void Char_StepDeathFall(DrawObjFull *o);
void enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate(DrawObjFull *o);
void hide_zero_health_actor_without_authority_event_zero_publication_candidate(DrawObjFull *o);
void delegate_terminal_actor_motion_to_directional_response_with_reverse_yaw_vector_candidate(DrawObjFull *o);
void request_random_actor_sound_variant(DrawObjFull *o);

#endif

#endif
