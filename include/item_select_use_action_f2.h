#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > item_select_use_action_f2.h */
#ifndef ITEM_SELECT_USE_ACTION_F2_H
#define ITEM_SELECT_USE_ACTION_F2_H

#include "item.h"
#include "common.h"

/* A weapon, as far as what it can do. */
typedef struct {
    u32 flags;
    u8 unk4[64];
} HandWeaponFlags;

/* A weapon, as far as how it is used. */
typedef struct {
    u8 v;
    u8 unk1[67];
} WeaponUse;

/* An item of the room, as far as how much is left in it. */
typedef struct {
    s16 v;
    u8 unk2[58];
} RoomItemLoad;

/* A character, as far as what it holds and presses. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 unk3[5];
    u8 act[4];          /* 0x08 */
    u8 unkC[0xBB0 - 0xC];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[0xBBC - 0xBB1];
    s32 state;          /* 0xBBC */
    u8 unkBC0[0xBE0 - 0xBC0];
    s16 aim;            /* 0xBE0 */
    u8 unkBE2[0xC8C - 0xBE2];
    u8 inHand;          /* 0xC8C */
    u8 unkC8D[0xCB8 - 0xC8D];
    u16 weaponKind;     /* 0xCB8 */
    u8 unkCBA[0xF90 - 0xCBA];
    s32 buttons;        /* 0xF90 */
} HandItemUser;

extern HandWeaponFlags gWeapons[];
extern WeaponUse D_006E5945[];
extern RoomItemLoad gRoomItemCount[];

void Player_UpdateGunElevation();
void Char_SaveStart();
void Char_SendUpdate();
s32 Char_CanLoadWeapon();
ItemInfo *ItemSlot_GetInfo(u8);
f32 flAbs(f32);

s32 Item_SelectUseAction(HandItemUser *o);

#endif
#endif
