/* FILE 2 ONLY | include > item_asking_notices_f2.h */
#ifndef ITEM_ASKING_NOTICES_F2_H
#define ITEM_ASKING_NOTICES_F2_H

#include "common.h"
#include "game.h"
#include "player_head_look_f2.h"
#include "row_views_f2.h"

typedef struct {
    u16 v;
    u8 unk2[0x10FE];
} PlayerHalf;

/* Message 13: an item one player gave or asks for. */
typedef struct {
    u8 kind;            /* 0x00 */
    u8 size;            /* 0x01 */
    u8 unk2;
    u8 to;              /* 0x03 */
    s16 item;           /* 0x04 */
    u8 guest;           /* 0x06 */
} ItemNoticeMsg;

extern u8 D_00720890[];
extern u8 D_00755098[];
extern u8 D_007550A0[];
extern PlayerByte D_47C8E4[];    /* by player: whether it is a person's */
extern PlayerByte D_47CDDC[];    /* by player: the notice */
extern PlayerByte D_47CDE6[];    /* the same for a guest */
extern PlayerHalf D_47BF12[];    /* by player: the room */
extern PlayerHalf D_47CDDA[];    /* by player: how long the notice stays */
extern PlayerHalf D_47CDE4[];    /* the same for a guest */

s32 is_session_offline();
char *get_default_character_name_unchecked(s32 n);
char *get_alternate_character_name(s32 n);
char *get_inventory_action_help_text_unchecked(s32 n);
s32 find_npc_model_name_index(s32 id);
char *strcpy();
s32 sprintf();
void split_text_at_tag();
s32 measure_text_width();
void create_text_message_unless_suppressed();
s32 is_session_submode_1_or_2(void);
void show_item_notice_lines(s32 itemId, u8 slot, u8 isGuest);
void func_001AF000();

void ItemNotice_ShowCharacterLine(DrawObjFull *o, u8 mode);
void ItemNotice_SendOrShow(s32 from, s32 to, s32 item, s32 count, s32 guest);

#endif
