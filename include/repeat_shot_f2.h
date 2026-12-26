/* FILE 2 ONLY | include > repeat_shot_f2.h */
#ifndef REPEAT_SHOT_F2_H
#define REPEAT_SHOT_F2_H

#include "common.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "shared_decls.h"
#include "game_weapons_decls.h"
#include "motion_ref.h"

extern u8 D_006E5945[];
extern u8 D_0071DFE8[];
extern u8 D_0071E008[];
extern u8 D_0071DFF0[];
extern u8 D_0071DFF8[];
extern u8 D_0071E090[];
extern u8 D_0071E088[];
extern u8 D_0071E098[];

void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void Char_StartMotionRef(DrawObjFull *, f32, f32, MotRef *);

void Char_StepSixShotsF2(DrawObjFull *o);
void Char_StepWaitForTouchF2(DrawObjFull *o);

#endif
