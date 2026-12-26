/* BOTH GAMES | include > player_action_one_steps_decls.h */
#ifndef PLAYER_ACTION_ONE_STEPS_DECLS_H
#define PLAYER_ACTION_ONE_STEPS_DECLS_H

#include "common.h"
#include "game_player_types.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void Job_SendOwnKind4ToStep5(void *h);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s16 Char_GetTurnSpeed(DrawObjFull *o);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
extern MotRec D_006DF0A0[];
extern MotRec D_006DF0C0[];
extern u8 gClaimHolders[]; /* per mark: who holds it (0xFF none) */
extern s16 gClaimTimes[];
extern s16 D_0048AE50[]; /* its value */
extern s16 gClaimCounts[];
void route_claim_slot_owner_timer_update(u8 a, u8 b, u8 c, s16 d);

#endif
