/* FILE 2 ONLY | include > item_things_and_reports_f2.h */
#ifndef ITEM_THINGS_AND_REPORTS_F2_H
#define ITEM_THINGS_AND_REPORTS_F2_H

#include "common.h"
#include "game.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "item.h"
#include "effect.h"
#include "inventory_ui_screen.h"
#include "row_views_f2.h"

typedef struct {
    u8 unk0[2];
    u16 id;
} ItemOfSlot;

typedef struct {
    u16 id;
    u8 unk2[0x3A];
} ItemIdRow;

typedef struct {
    u8 unk0;
    s8 unk1;
    u8 unk2[0x1FE];
    f32 at[3];          /* 0x200 */
} ItemModelPlace;

extern DrawObjFull gPlayers[];
extern u16 gOptionsScenario[];
extern ItemRowShort D_003967F8[];
extern f32 D_00239CB0;
extern f32 D_0024920C;
extern UiScreen *D_0023BFBC;
extern u16 gFrameCounter;
extern ItemIdRow gRoomItemId[];
extern u16 D_00389690[];
extern u16 D_0038968E[];

void ItemObj_UpdateGlint(ItemObj *o);
void release_marked_instance(ItemObj *o);
f32 flConvertStoR();
Npc *Npc_FindByModel();
void ItemSlot_PutAway(u8 slot);
s32 is_session_offline();
s32 is_locally_controlled_actor();
void request_bank1_sound_no_owner();
f32 get_content_property_zero_scaled();
u16 func_00589890();
u16 func_00589920();
f32 get_content_property_signed_half_six();
s32 func_00345610();
void f2_func_0058AA70();
void TimeBomb_SetOffNow();
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);

void Items_RunTimers(void);
void ItemActor_UpdateHeldOrRoom(ItemObj *o);
void ItemScreen_SetUpItemModel(ItemObj *p, ItemOfSlot *it, s32 kind);
void report_item_transfer();

#endif
