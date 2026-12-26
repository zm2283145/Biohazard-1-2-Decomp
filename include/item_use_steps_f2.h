/* FILE 2 ONLY | include > item_use_steps_f2.h */
#ifndef ITEM_USE_STEPS_F2_H
#define ITEM_USE_STEPS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "actor_f2.h"
#include "item.h"
#include "effect.h"

/* A room item's id in its row (0x3C bytes). */
typedef struct {
    u16 id;
    u8 unk2[0x3A];
} RoomItemIdRow;

/* An item's model, as far as its height. */
typedef struct {
    u8 unk0[0x204];
    f32 y;              /* 0x204 */
    u8 unk208[0x18];
    s16 unk220;
} ItemHeight;

/* The zone round an item. */
typedef struct {
    u8 unk0[0x20];
    s32 y0;             /* 0x20 */
    s32 y1;             /* 0x24 */
    u8 unk28[0xC];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[8];
    s32 item;           /* 0x40 */
    u8 unk44[6];
    u16 text;           /* 0x4A */
} ItemSpotZone;

/* An item, as far as its id. */
typedef struct {
    u8 unk0[2];
    u8 slot;            /* 0x02 */
    u8 unk3[3];
    u16 id;             /* 0x06 */
} PutDownItem;

extern WeaponFlags gWeapons[];
extern RoomItemIdRow gRoomItemId[];
extern u8 D_0038AE15[];
extern s32 D_0038ADDC[];
extern f32 D_00728E70[];    /* heights to pick up from */

s8 apply_owned_resource_quantity_policy();
s32 is_locally_controlled_actor();
void request_actor_sound_or_class1_remap();
s32 Char_TakeOutItem();
s16 Char_GetHeldWeaponKind();
void Char_TidyItems();
void ItemSlot_PutAway();
s32 test_resource_contact_actor_selector_and_expected_boolean_candidate();
void TimedText_ShowMode0WithPriority();
s32 Item_CanTake();
s8 RoomItem_CountInRoom(u8 room, u16 id);
s32 is_session_offline();
u8 Char_FindItemSlot();
void Item_GetDropPoint();
void Item_PutDownPlaced();

s32 Char_UseHandItem(DrawObjFull *o, s32 item);
s32 Item_PutDownWithinLimit(PutDownItem *it, ActorF2 *o);
void Zone_OfferItem(void *z);

#endif
