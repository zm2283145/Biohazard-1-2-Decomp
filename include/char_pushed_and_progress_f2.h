/* FILE 2 ONLY | include > char_pushed_and_progress_f2.h */
#ifndef CHAR_PUSHED_AND_PROGRESS_F2_H
#define CHAR_PUSHED_AND_PROGRESS_F2_H

#include "common.h"
#include "game.h"
#include "enemy_f2_steps.h"
#include "effect.h"

extern u16 gOptionsScenario[];
extern f32 D_00758B40[];    /* by character */
extern s32 gVirusMax[];
extern u8 D_308094[];
extern f32 D_00728440[];    /* by difficulty */

s32 get_session_mode_byte(void);
s32 is_session_submode_1_or_2();
s32 is_session_offline();
s32 Char_NeedsPeriodicSync();
void Char_SetUpPush();
void Char_ChoosePushStep();
void func_7E9290();

s32 Player_StepBeingMoved(DrawObjFull *o);
void Player_ResetProgressF2(DrawObjFull *o);

#endif
