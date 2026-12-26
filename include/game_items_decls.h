#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_items_decls.h */
#ifndef GAME_ITEMS_DECLS_H
#define GAME_ITEMS_DECLS_H

#include "common.h"
#include "item.h"

ItemObj * ItemActor_Alloc(s32 at);
s32 ItemActor_Free(ItemObj *o);
void ItemSlot_ClearReservations(u8 p);
s32 ItemSlot_IsReservedByOther(u8 i, u8 who);
void ItemSlot_Release(u8 i, u8 who);
void ItemSlot_Reserve(u8 i, u8 who);
void func_00682750(s32 kind, s32 w);
extern char D_0070BEE0[]; /* the weapon data file's name (%d) */

#endif
#else
/* BOTH GAMES | include > game_items_decls.h */
#ifndef GAME_ITEMS_DECLS_H
#define GAME_ITEMS_DECLS_H

#include "common.h"
#include "item.h"

ItemObj * ItemObj_Alloc(s32 at);
s32 ItemObj_Free(ItemObj *o);
void ItemSlot_ClearReservations(u8 p);
s32 ItemSlot_IsReservedByOther(u8 i, u8 who);
void ItemSlot_Release(u8 i, u8 who);
void ItemSlot_Reserve(u8 i, u8 who);
void func_00682750(s32 kind, s32 w);
extern char D_0070BEE0[]; /* the weapon data file's name (%d) */

#endif
#endif
