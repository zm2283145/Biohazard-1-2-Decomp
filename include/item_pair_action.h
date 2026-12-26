/* BOTH GAMES | include > item_pair_action.h */
#ifndef ITEM_PAIR_ACTION_H
#define ITEM_PAIR_ACTION_H

#include "common.h"
#include "object.h"
#include "item.h"
#include "player_25_f1_decls.h"

s32 ItemSlot_TestFlags(u8 i, s32 mask);
s8 func_00584800(u8 i);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
u8 Item_FindPairAction(DrawObjFull *o, u8 *first, u8 *second);

#endif
