/* BOTH GAMES | include > and_scripted_tilt_and_turn_decls.h */
#ifndef AND_SCRIPTED_TILT_AND_TURN_DECLS_H
#define AND_SCRIPTED_TILT_AND_TURN_DECLS_H

#include "common.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s16 Char_GetTurnSpeed(DrawObjFull *o);
#ifndef VERSION_F2
s16 Char_GetTurnSpeed(DrawObjFull *o);
#endif

#endif
