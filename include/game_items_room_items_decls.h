#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_items_room_items_decls.h */
#ifndef GAME_ITEMS_ROOM_ITEMS_DECLS_H
#define GAME_ITEMS_ROOM_ITEMS_DECLS_H

#include "common.h"
#include "item.h"
#include "model.h"

ItemObj *ItemActor_New(s32 id, s32 a);
void ItemSlot_Free(u8 i);
void ItemSlot_MakeArea(ItemSlot *item);
s32 ItemSlot_TestFlags(u8 i, s32 mask);
void *ItemSlot_MakeActor(ItemSlot *e);
/* An animated item thing: each of its bones gets six keyframed channels (position, then
rotation) until all are done; a carried one shows its holder's pose when it aims. */
extern RoomObjModel D_0039A3D0;
void ItemActor_Update(ItemObj *o);
extern s32 gItemSlotsUsed; /* items placed */
extern s16 D_0023BF6C; /* item types */
extern char D_00709810[]; /* "%s/item%03d%02d.tbl" */
extern char D_00709830[]; /* "data/rom/scene/item_set" */
extern char D_00709850[]; /* "item%03d%02d.tbl" */
extern char D_00709870[]; /* "%s/item%03d.dat" */
extern char D_00709880[]; /* "item%03d.dat" */
s8 Item_TypeOfId(s16 id);
void release_marked_instance(ItemObj *o);
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);
s32 Item_LoadTypes(s32 *table);
s32 Item_LoadSpots(s32 *table);
s32 copy_counted_resource_property_rows(s32 *table);
void ItemSlot_ClearAll(void);
s32 Item_LoadPlacesOnline(u16 room);
s32 Item_LoadPlacesOffline(u16 room);
void Item_LoadRoomFile(u16 room);
void Item_GiveNpcItems(void);
ItemSlot *ItemPlace_Restore(s16 a);
ItemSlot *ItemPlace_Show(s16 a);
ItemSlot *ItemSlot_PlaceAgain(s16 a);
void Item_TakeFromHolder(s16 a);
ItemSlot *ItemSlot_NewOwned(u16 owner, u16 id, s16 arg);

void activate_delayed_item_at_zero(void *o);

extern void *D_006D5C30[];             /* by item kind: the thing's update function */

#endif
#else
/* BOTH GAMES | include > game_items_room_items_decls.h */
#ifndef GAME_ITEMS_ROOM_ITEMS_DECLS_H
#define GAME_ITEMS_ROOM_ITEMS_DECLS_H

#include "common.h"
#include "item.h"
#include "model.h"

ItemObj *ItemObj_New(s32 id, s32 a);
void ItemSlot_Free(u8 i);
void ItemSlot_MakeArea(ItemSlot *item);
s32 ItemSlot_TestFlags(u8 i, s32 mask);
void *ItemSlot_MakeObj(ItemSlot *e);
/* An animated item thing: each of its bones gets six keyframed channels (position, then
rotation) until all are done; a carried one shows its holder's pose when it aims. */
extern RoomObjModel D_0039A3D0;
void ItemActor_Update(ItemObj *o);
extern s32 D_0023BE5C; /* items placed */
extern s16 D_0023BF6C; /* item types */
extern char D_00709810[]; /* "%s/item%03d%02d.tbl" */
extern char D_00709830[]; /* "data/rom/scene/item_set" */
extern char D_00709850[]; /* "item%03d%02d.tbl" */
extern char D_00709870[]; /* "%s/item%03d.dat" */
extern char D_00709880[]; /* "item%03d.dat" */
s8 Item_TypeOfId(s16 id);
void release_marked_instance(ItemObj *o);
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);
s32 Item_LoadTypes(s32 *table);
s32 Item_LoadSpots(s32 *table);
s32 copy_counted_resource_property_rows(s32 *table);
void ItemSlot_ClearAll(void);
s32 Item_LoadPlacesOnline(u16 room);
s32 Item_LoadPlacesOffline(u16 room);
void Item_LoadRoomFile(u16 room);
void Item_GiveNpcItems(void);
ItemSlot *ItemPlace_Restore(s16 a);
ItemSlot *ItemPlace_Show(s16 a);
ItemSlot *enable_resource_alternate_create(s16 a);
void Item_TakeFromHolder(s16 a);
ItemSlot *ItemSlot_NewOwned(u16 owner, u16 id, s16 arg);

void activate_delayed_resource_instance_only_at_exact_zero_counter_candidate(void *o);

extern void *D_006D5C30[];             /* by item kind: the thing's update function */

#endif
#endif
