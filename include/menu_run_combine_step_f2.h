#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > menu_run_combine_step_f2.h */
#ifndef MENU_RUN_COMBINE_STEP_F2_H
#define MENU_RUN_COMBINE_STEP_F2_H

#include "common.h"

/* A character, as far as the items it combines. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x54B - 0xC];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0xBB0 - 0x54C];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[7];
    s32 flags;          /* 0xBB8 */
    u8 unkBBC[0xC8C - 0xBBC];
    u8 inHand;          /* 0xC8C */
    u8 unkC8D[2];
    u8 asked;           /* 0xC8F */
    u8 unkC90[4];
    u8 held[5];         /* 0xC94 */
    u8 unkC99[0xCB8 - 0xC99];
    u16 weaponKind;     /* 0xCB8 */
    u8 first;           /* 0xCBA */
    u8 second;          /* 0xCBB */
    u8 unkCBC[0xDA6 - 0xCBC];
    u8 lastFirst;       /* 0xDA6 */
    u8 lastSecond;      /* 0xDA7 */
    u8 unkDA8[0xF88 - 0xDA8];
    s32 pressed;        /* 0xF88 */
} ItemMixer;

/* Where the cursor of the item page is. */
typedef struct {
    u8 row;
} ItemPageCursor;

extern u8 D_00389742[];
extern u8 D_00389745[];

s16 Item_GetCombineKind(u8, u8);
u8 Item_FindPairAction();
void request_bank_zero_sound_event_three();
void request_bank_zero_sound_event_zero();
void Char_SaveStart();
void Char_SendUpdate();
void ItemSlot_PutAway();
u8 Char_GetItemPlace();
s32 func_005C8220();
s8 Item_Combine(u8, u8);
void play_bank_sound_default();
void mark_own_items_changed();
void Char_TidyItems();
s16 Char_GetHeldWeaponKind();

s32 Menu_RunCombineStep(ItemMixer *o, u8 *item);

#endif
#endif
