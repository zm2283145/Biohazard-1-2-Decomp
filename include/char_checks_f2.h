/* FILE 2 ONLY | include > char_checks_f2.h */
#ifndef CHAR_CHECKS_F2_H
#define CHAR_CHECKS_F2_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "actor_f2.h"

s16 func_00346C50(const f32 *a, const f32 *b);
u16 Enemy_GetPlayerAngleOrOverride();
u16 Enemy_GetAngleToPlayerOrOverride();
s32 Char_CheckZonesAndIdle();
s32 Char_StepReadyWeapon();
void serialize_actor_state_message_candidate();

u8 Char_GetSideOfRange(Thing *t, DrawObjFull *to, u32 width);
s32 Char_StepStandingReady(ActorF2 *o);

#endif
