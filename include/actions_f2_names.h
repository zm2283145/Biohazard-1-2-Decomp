/* BOTH GAMES | include > actions_f2_names.h */
#ifndef ACTIONS_F2_NAMES_H
#define ACTIONS_F2_NAMES_H

/* What File 2 has only in actions.c, or names differently there. */

#include "common.h"
#include "thing.h"

extern u8 D_249778[8];
extern u8 gEnemySetTimer[];
void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 motion);

#endif
