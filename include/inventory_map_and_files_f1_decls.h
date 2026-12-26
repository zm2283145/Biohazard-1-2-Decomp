#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > inventory_map_and_files_f1_decls.h */
#ifndef INVENTORY_MAP_AND_FILES_F1_DECLS_H
#define INVENTORY_MAP_AND_FILES_F1_DECLS_H

#include "common.h"
#include "menus_inventory_map_and_files_types.h"
#include "uiscreen.h"

extern FlagsView D_00477974[];
void set_active_font_palette_index(s32 n);
extern s32 D_00306620[16];
extern u16 gOptionsVramBlock[16];
extern char D_0070D9E0[];
extern char D_0070DA10[];
s32 load_files_screen_data(void);
s32 setup_image_packet_buffers(s32 a, s32 buf, s32 count, u16 tbp);
s32 setup_file_image_packet_buffers(s32 a, s32 buf, s32 b, s32 tbp);
extern u8 gItemCursor[];
extern u8 D_00389741[];
extern u8 D_00389743[];
extern u8 D_00389745[];
s32 update_item_prompt(DrawObjFull *o, s32 a);
s32 move_bounded_byte_cursor(Menu *menu, u8 *cur, s32 limit);
extern void *D_007209A8[];
extern u32 D_007209A4[];
void route_item_notice_to_peers();
void clear_item_message(void);
extern s32 D_00360010[];
extern char D_0070DBA8[]; /* "same time" */
extern Byte10E0 D_0047731F[];
extern u8 *gItemCellA[];
extern u8 D_006FFD00[];
extern u8 D_006FFD68[];
extern u8 D_006FFDD0[];
void Camera_SetFixedView(void);
void setup_item_preview_model(u8 *out, u8 *src, s32 flag, s32 c);
void RoomItem_Draw(void *p);
extern u8 D_00720B80[];
extern s32 D_006FFAA4[9];
extern s32 D_006FFAC8[9];
extern s16 D_0023B208[]; /* the x of each of the three columns */
extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern char D_00723FA2[]; /* the decoded name */
extern char *D_0023B1A8[2];
extern u8 *D_0023BFC0;
extern char D_0070DC28[];
extern char D_0070DC30[];
extern char D_0070DC50[];
u8 *find_room_message_block(u8 id);
s32 find_npc_model_name_index(s32 id);
s32 Sprite2D_DrawRectScreen();
char *get_inventory_action_help_text_unchecked(s32 id);

#endif
#endif
