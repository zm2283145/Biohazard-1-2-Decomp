#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_step_pass_door_f2.h */
#ifndef CHAR_STEP_PASS_DOOR_F2_H
#define CHAR_STEP_PASS_DOOR_F2_H

#include "object.h"
#include "row_views_f2.h"
#include "char_step_helpers_f2.h"

extern u8 D_0071DF30[];

void announce_own_player_left_room();
void Char_SetStopStatus();
void Npc_TakePartnerThroughDoor();

void Char_StepPassDoor(DrawObjFull *o);

#endif
#endif
