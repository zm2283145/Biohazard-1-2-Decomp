#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > menu_run_pick_up_question_f2.h */
#ifndef MENU_RUN_PICK_UP_QUESTION_F2_H
#define MENU_RUN_PICK_UP_QUESTION_F2_H

#include "npc.h"
#include "common.h"

/* A character, as far as what it carries. */
typedef struct {
    u8 unk0[3];
    u8 kind;            /* 0x03 */
    u8 unk4[0xBB0 - 4];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[0xC8A - 0xBB1];
    u8 place;           /* 0xC8A */
    u8 unkC8B[9];
    u8 held[5];         /* 0xC94 */
    u8 bag[4][9];       /* 0xC99 */
    u8 unkCBD[0xF88 - 0xCBD];
    s32 pressed;        /* 0xF88 */
} ItemTaker;

/* An item of the room, as far as who holds it. */
typedef struct {
    u8 v;
    u8 unk1[59];
} RoomItemHolder;

/* An item of the room, as far as its number. */
typedef struct {
    u16 v;
    u8 unk2[58];
} RoomItemNumber;

/* One byte of each player. */
typedef struct {
    u8 v;
    u8 unk1[0x10FF];
} TakerRowByte;

/* An NPC, as far as its action. */
typedef struct {
    u8 unk0[8];
    u8 act[4];
} NpcStepView;

extern u8 D_491354[];
extern u8 D_491355[];
extern u8 D_38AE30[];
extern RoomItemHolder D_003967F8[];
extern RoomItemNumber gRoomItemId[];
extern TakerRowByte D_47AC38[];
extern TakerRowByte D_47AC39[];

void Menu_Open();
s32 func_006AC490();
void ItemPosition_Record();
void func_005C3950();
Npc *Npc_FindByModel();
void play_bank_sound_default();
s32 Item_TakeConfirmed();
void clear_answer_and_send_item_message();
void close_status_menu();

s32 Menu_RunPickUpQuestion(ItemTaker *o);

#endif
#endif
