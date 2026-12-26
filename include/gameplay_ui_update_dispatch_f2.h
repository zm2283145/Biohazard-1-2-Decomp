#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > gameplay_ui_update_dispatch_f2.h */
#ifndef GAMEPLAY_UI_UPDATE_DISPATCH_F2_H
#define GAMEPLAY_UI_UPDATE_DISPATCH_F2_H

#include "common.h"
#include "inventory_ui_screen.h"

/* A player, as far as its number. */
typedef struct {
    u8 unk0[3];
    u8 kind;            /* 0x03 */
    u8 unk4[0x10FC];
} MenuOpener;

extern u8 D_49135D[];
extern u8 D_491303[];
extern u8 D_4912BD[];
extern u8 D_4912BE[];
extern u8 D_4912D8[];
extern Menu gMenu;
extern MenuOpener gPlayers[];
extern u8 gItemCursor[16];
extern u8 D_38AE30[];
extern u8 D_00723F9E[];
extern u16 D_00723EA0[];

void close_status_menu();
void copy_controller_to_menu_input_f2();
s32 is_session_submode_1_or_2();
void update_virus_meter();
s32 Player_CanOpenMap();
s32 disabled_feature_query_zero();
s32 get_session_mode_byte();
void Menu_Open();
s32 scenario_silences_map_close();
void Char_TidyItems();
void *memset(void *, s32, u32);
void cycle_ui_subpage();
void update_files_background_tint();
void update_item_page();
void update_special_item_list_page();
void update_file_pages_menu();
void Map_RunScreen();
void update_options_screen();
void SuspendScreen_Run();

void gameplay_ui_update_dispatch(void);

#endif
#endif
