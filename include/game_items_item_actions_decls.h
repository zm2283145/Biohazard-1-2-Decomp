/* BOTH GAMES | include > game_items_item_actions_decls.h */
#ifndef GAME_ITEMS_ITEM_ACTIONS_DECLS_H
#define GAME_ITEMS_ITEM_ACTIONS_DECLS_H

#include "common.h"

extern s16 D_0023BE90;
extern s32 D_0023BE94;
char * Item_CopyRejectionText(u8 slot);
void func_005C3950(void);
s16 get_resource_action_class_as_signed_byte_adapter_candidate(u8 i);
void publish_unowned_item_position(void *unused, s32 slot);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, s16 holder);
void show_local_player_obtained_item_text(s32 item, u8 slot);
s32 regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 index);

#endif
