/* FILE 1 ONLY | include > item_pair_action_f1.h */
#ifndef ITEM_PAIR_ACTION_F1_H
#define ITEM_PAIR_ACTION_F1_H

#include "common.h"
#include "object.h"
#include "item.h"

typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;

extern ActionWeaponRow gWeapons[];

ItemInfo *ItemSlot_GetInfo(u8 i);
s32 ItemSlot_GetCombineKind(u8 i);
s32 ItemSlot_TestFlags(u8 i, s32 mask);
s8 func_00584800(u8 i);
s32 test_actor_inventory_mutation_blocked_candidate(DrawObjFull *o, u8 what);
u8 classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(DrawObjFull *o, u8 *first, u8 *second);

#endif
