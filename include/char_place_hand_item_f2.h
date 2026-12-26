#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_place_hand_item_f2.h */
#ifndef CHAR_PLACE_HAND_ITEM_F2_H
#define CHAR_PLACE_HAND_ITEM_F2_H

#include "common.h"
#include "object.h"
#include "vu0.h"

/* A weapon, as far as how it lies in the hand. */
typedef struct {
    u32 flags;          /* 0x00 */
    u8 unk4;
    u8 hold;            /* 0x05 */
    u8 unk6[0xA];
    Vec3 ofs[2];        /* 0x10 */
    u16 rot[2][4];      /* 0x28 */
    u8 unk38[0xC];
} HeldWeapon;

/* How something special lies in the hand. */
typedef struct {
    f32 ofs[2][3];      /* 0x00 */
    u16 rot[2][4];      /* 0x18 */
    u8 bone;            /* 0x28 */
    u8 unk29[3];
} HeldSpecial;

typedef struct {
    u8 kind;
    u8 unk1[0x43];
} HoldKind;

typedef struct {
    u8 bone;
    u8 unk1[0x2B];
} SpecialBone;

/* The model of an item, as far as its matrix. */
typedef struct {
    u8 unk0[0x180];
    f32 grip[16];       /* 0x180 */
    f32 mat[16];        /* 0x1C0 */
    f32 pos[3];         /* 0x200 */
} HandItemModel;

typedef struct {
    HandItemModel *model;
    u8 unk4[0x38];
} HeldItemRow;

typedef struct {
    u8 unk0[0x820];
    f32 *bones[1];
} HandModel;

/* A character, as far as what its hand holds. */
typedef struct {
    u8 unk0[0x34];
    HandModel *model;   /* 0x34 */
    u8 unk38[0xB4 - 0x38];
    f32 scale[3];       /* 0xB4 */
    u8 unkC0[0x544 - 0xC0];
    s16 unk544;
    u8 unk546[5];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0xBB1 - 0x54C];
    u8 motionGroup;     /* 0xBB1 */
    u8 unkBB2[0xCB8 - 0xBB2];
    u16 weaponKind;     /* 0xCB8 */
    u8 unkCBA[3];
    u8 special;         /* 0xCBD */
} HandChar;

extern HeldWeapon gWeapons[];
extern HeldSpecial D_007283A0[];
extern HoldKind D_006E5945[];
extern SpecialBone D_007283C8[];
extern HeldItemRow D_003967EC[];

s16 Item_GetWeaponKind(u8 i);

void Char_PlaceHandItem(HandChar *o, u8 item, s32 which);

#endif
#endif
