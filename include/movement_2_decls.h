/* BOTH GAMES | include > movement_2_decls.h */
#ifndef MOVEMENT_2_DECLS_H
#define MOVEMENT_2_DECLS_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "relation.h"
#include "room.h"
#include "camera.h"
#include "shot.h"
#include "batch_gameplay_step.h"

s32 Char_CheckNothingAfterCondition(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
void Char_SaveStart(DrawObjFull *o);
s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 check_action_button_for_local_player(DrawObjFull *o);
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir);
s32 Char_CheckRun(DrawObjFull *o, u8 set);
s32 Char_CheckBackAway(DrawObjFull *o, u8 set);

#endif
