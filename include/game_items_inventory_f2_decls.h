/* BOTH GAMES | include > game_items_inventory_f2_decls.h */
#ifndef GAME_ITEMS_INVENTORY_F2_DECLS_H
#define GAME_ITEMS_INVENTORY_F2_DECLS_H

#include "common.h"
#include "row_views_f2.h"
#include "item.h"

void ItemSlot_UseUp();
s32 Item_PutDownWithinLimit();
s32 is_session_offline(void);
extern s16 D_007183E8[];
s8 Item_CanUseInRoom(ItemSlot *a, DrawObjFull *who);
void ItemSlot_UseOne(DrawObjFull *o, s32 slot);
void ItemSlot_UseUpAndCloseGapF2(DrawObjFull *o, s32 slot);
void Item_PutDownPlaced(DrawObjFull *o, s32 slot, f32 *pos);
s32 transform_resource_to_template_half(DrawObjFull *o, s32 slot);
void f2_func_0058A9A0(u8 slot);
void TimeBomb_End(DrawObjFull *o, s32 slot);

extern WeaponFlags gWeapons[];

s32 ItemSlot_SpendCount(ItemSlot *e, s16 step);
s8 ItemSlot_UseUpShots(s32 slot, DrawObjFull *o, s16 shots);

#endif
