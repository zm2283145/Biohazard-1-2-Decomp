#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > menus_inventory_map_and_files_decls.h */
#ifndef MENUS_INVENTORY_MAP_AND_FILES_DECLS_H
#define MENUS_INVENTORY_MAP_AND_FILES_DECLS_H

#include "common.h"
#include "inventory_ui_screen.h"
#include "files_background.h"
#include "uiscreen.h"
#include "menus_inventory_map_and_files_types.h"
#include "object.h"

extern char *D_0023B1A8[2];
extern u8 *D_0023BFC0;
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;
extern u8 *D_0023BFD0;
extern s32 D_00281DBC[];
extern s32 D_00360010[];
extern u8 gItemCursor[];
extern u8 D_00389744[];
extern u8 D_00389745[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s16 D_006FEDC0[];
extern s16 D_006FEDC2[];
extern char D_0070DDB0[];
extern u8 D_00720790[];
extern u8 D_00720890[];
extern s32 gImagePacketBase[];
extern u8 gItemSelecting[];
extern u8 *gItemCellA[];
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EBC[];
extern s32 D_00723EC0[];
extern s32 D_00723EC4[];
extern s32 D_00723EE0[];
extern u8 gMenuDrawRegistered[];
extern u8 D_00723FA0[];
extern u8 D_00755088[];
extern u8 D_00755090[];
extern s32 D_0076A6B8[];
extern s32 D_0076A6C0[];
extern s32 D_0076A70C[];
extern u8 *D_24B230;
s32 Map_LoadFile(void *buf);
s32 Menu_IsOptionsPageOpen(void);
void String_CopyInverted(s8 *src, s8 *dst);
void append_consecutive_item_icon_uploads(s32 first, s32 palette, s32 count, s32 adjX, s32 adjY, s32 flag);
void append_file_icon_sprite(s32 y);
void clear_item_message(void);
void clear_position_records(void);
void clear_position_records_f2(void);
void clear_text_window(void);
s32 close_menu_if_not_usable(void);
char * copy_file_description_text(s32 id);
char * copy_file_title_text(s32 id);
void copy_map_room_name(void *dest);
u8 * copy_special_item_description(s32 n);
s32 count_found_files(void);
void deactivate_first_position_record(s32 id);
void deactivate_type_four_position_records(void);
void decode_message_text_range(void *a, u8 *src, s32 from, s32 to);
void draw_held_item_marker(s32 n);
void draw_item_message(void);
void enqueue_file_icon_packet(void);
s32 find_floor_of_room(u8 room, s16 y);
s32 find_npc_model_name_index(s32 id);
u8 * find_room_message_block(u8 id);
char * format_selected_item_text(void);
void MapData_SaveSnapshot(void *buf);
u8 * SpecialItem_CopyName(s32 n);
void Menu_DrawItemPageText(void);
void Menu_DrawPlayerItems(s32 player, s32 slot);
s32 func_006BBCB0(void);
u8 * get_first_screen_pack(void);
u8 * get_item_cell_text(s32 a);
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size);
void list_room_map_parts(s32 room, s32 *parts);
void load_door_records_f2(void);
s32 load_files_screen_data(void);
s32 load_menu_icon_images(void);
s32 mark_room_seen(s32 room);
s32 move_bounded_byte_cursor(Menu *menu, u8 *cur, s32 limit);
void move_item_cursor(Menu *menu, s32 count, u8 *cursor);
void on_text_window_ended(void);
void open_found_file(s32 n);
f32 read_selected_map_view_float_scale(s32 n);
void rebuild_menu_player_list(void);
void register_menu_draw(void);
void remove_first_position_record_id(s32 id);
void reset_files_background_tint(void);
void reset_ui_state_for_previous_subpage(void);
s32 scenario_silences_map_close(void);
void send_item_icon_packets(void);
void set_item_message(void *src, s32 v);
void show_item_use_message(u8 *o, u8 mode);
void show_obtained_file(s32 a);
void split_text_at_tag(s8 *text, s8 *out, s8 *tag);
void start_files_background(void);
void start_item_selection(void);
void unregister_menu_draw(void);
void update_file_reader_page(void);
void update_files_background_tint(void);
void update_item_page(void);
void update_options_screen(void);
void update_special_item_list_page(void);
void write_background_scroll_uv(FilesBackground *t, s64 *out);

s32 Item_TakeConfirmed(DrawObjFull *o,
    u8 item);
void cycle_ui_subpage(void);
void draw_menu_border(void);
void Menu_LoadPlayerItems();
void ItemMenu_Run(void);
void Map_RunScreen(void);
void SuspendScreen_Run(void);
void hide_virus_meter(void);
extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */
extern u8 gItemsCombined[];
extern u8 D_0048C016[];
extern UiSprite D_006FEAD0[];
extern u32 D_006FF640[16]; /* the map's palette */
extern u32 D_006FF680[]; /* palettes 0-2 (16 words each), then for 3-12 a colour and the one for the other 15 */
extern u8 D_006FF790[32]; /* palettes 13-15: alphas */
extern FileBgPart D_006FF7C0[]; /* ended by w 0 */
extern void *D_006FF8A4[];
extern s16 D_006FFC30[][5];
extern s32 D_006FFC90[][2]; /* per button setting: the two buttons swapped */
extern s32 D_006FFC94[][2];
extern f32 D_006FFCB0[12];
extern char D_0070D970[];   /* "data\\rom\\scene\\item_msg\\cp_back.img" */
extern char D_0070D998[];   /* "%sfile%03d.dat" */
extern char D_0070D9D0[];   /* "%sfile%03de.dat" */
extern char D_0070DA38[];   /* "%smap%03d.dat" */
extern char D_0070DA48[];   /* "map%03d.dat" */
extern char D_0070DB70[];
extern char D_0070DB98[];
extern char D_0070DBB8[];   /* the "same time" marker in Japanese */
extern char D_0070DBC8[];   /* a bar before the text */
extern char D_0070DDD0[]; /* a format with one %s */
extern char D_0070DDE8[];
extern char D_007204E0[];
extern u8 D_007205E0[];
extern u8 gItemPagePart[];
extern u8 D_00720BF0[];
extern u8 D_00723D28[];
extern u8 D_00723EE4[];
extern u8 D_00723F9F[];
extern s32 gSysDispAdjX[];
extern s32 gSysDispAdjY[];
extern u8 gMenuPlayerIcon[];     /* per player: the pose icon */
extern s8 gMenuPlayerHealth[];     /* per player: the health level */
extern s8 gMenuPlayerVirus[];     /* per player: the virus level */

#ifdef VERSION_F1
s32 request_actor_voice_stream(DrawObjFull *who, s32 a, s32 b);
extern f32 D_00239D3C;
extern s16 D_0023B20A;
extern s16 D_0023B20C;
extern u8 *D_00306610[];
extern u8 D_0048C014[];
extern u8 D_0048C024[];
extern UiSprite D_006FEDEC[];
extern UiSprite D_006FF060[];
extern s16 D_006FF160[];
extern UiSprite D_006FF170[];
extern UiSprite D_006FF17C[];
extern UiSprite D_006FF188[];
extern UiSprite D_006FF194[];
extern UiSprite D_006FF1B0[];
extern s16 D_006FF1E0[];
extern s16 gItemListCorner[][2];     /* where each player's item list starts (x, y) */
extern s32 D_006FFCE0[];
extern u8 D_0070DAB8[];
extern u8 D_0070DAC8[];
extern u8 D_0070DAE0[];
extern u8 D_0070DAF0[];
extern u8 D_0070DB30[];
extern u8 D_0070DB58[];
extern u8 D_0070DC78[];
extern u8 D_0070DDF8[];
extern u8 D_0070DE00[];
extern u8 D_0070DE08[];
extern u8 D_00720680[];
extern u8 D_00720770[];
extern s8 gCellListKind[];
#endif

#ifdef VERSION_F2
void Camera_SetFixedView(void);
void RoomItem_DrawF2(void *obj);
void ItemNotice_SendOrShow();
void ItemNotice_ShowCharacterLine();
void FileReader_DrawTextPageF2(void);
void ItemScreen_SetUpItemModel();
s32 update_item_prompt(DrawObjFull *o, s32 a);
extern u8 D_0038AE31[];
extern u8 D_0038AE33[];
extern u16 D_00491166[];
extern u8 D_00491364[];
extern UiSprite D_0073FBFC[];
extern UiSprite D_0073FE70[];
extern s16 D_0073FF70[];
extern UiSprite D_0073FF80[];
extern UiSprite D_0073FF8C[];
extern UiSprite D_0073FFC0[];
extern s16 D_0073FFF0[];
extern u8 D_00740B10[];
extern u8 D_00740B78[];
extern u8 D_00740BE0[];
extern u8 D_00755258[];
extern s16 D_24A212;
extern s16 D_24A214;
#endif

extern Pos16 D_006FEDA0[];

#ifdef VERSION_F2
extern UiSprite D_00740000[]; /* the screen's frame sprites */
extern UiSprite D_00740160[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_007402C0[][2]; /* where each of the seven row labels is drawn */
extern s16 D_007402E0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_007402E2[]; /* its second entry */
extern s16 D_00740300[]; /* positions of the values of the other rows */
extern s16 D_00740302[]; /* its second entry */
extern u8 D_00740320[][3]; /* the three button names of each controller layout */
extern char D_00755260[]; /* a plain number */
extern char D_00755268[]; /* brightness at its default */
extern char D_00755270[]; /* brightness above the default */
extern char D_00755278[]; /* screen X offset at zero */
extern char D_00755280[]; /* screen X offset to the right */
extern char D_00755288[]; /* screen X offset to the left */
extern char D_00755290[]; /* screen Y offset at zero */
extern char D_00755298[]; /* screen Y offset down */
extern char D_007552A0[]; /* screen Y offset up */
char **QuitConfirm_GetText(void); /* the quit question's lines */
char **get_button_hint_text(void); /* the button names */
char **get_in_game_options_text(void); /* the row labels and setting names */
char *get_plain_yes_no_label_unchecked(s32 n);
#else
extern UiSprite D_006FF1F0[]; /* the screen's frame sprites */
extern UiSprite D_006FF350[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_006FF4B0[][2]; /* where each of the seven row labels is drawn */
extern char *D_006FF4D0[]; /* the row labels */
extern s16 D_006FF4F0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_006FF4F2[]; /* its second entry */
extern s16 D_006FF510[]; /* positions of the values of the other rows */
extern s16 D_006FF512[]; /* its second entry */
extern char *D_006FF530[]; /* the button names */
extern u8 D_006FF540[][3]; /* the three button names of each controller layout */
extern char *D_006FFE90[]; /* the five lines of the quit question */
extern char D_0070DEA0[]; /* the layout line, its letter filled in at index 5 */
extern char D_0070DEA8[]; /* the vibration label */
extern char D_0070DEB8[]; /* vibration on */
extern char D_0070DEC0[]; /* vibration off */
extern char D_0070DEC8[]; /* sound: stereo */
extern char D_0070DED0[]; /* sound: mono */
extern char D_0070DEE0[]; /* the music volume label */
extern char D_0070DEF0[]; /* a plain number */
extern char D_0070DEF8[]; /* the sound effects volume label */
extern char D_0070DF08[]; /* brightness at its default */
extern char D_0070DF10[]; /* brightness above the default */
extern char D_0070DF18[]; /* screen X offset at zero */
extern char D_0070DF20[]; /* screen X offset to the right */
extern char D_0070DF28[]; /* screen X offset to the left */
extern char D_0070DF30[]; /* screen Y offset at zero */
extern char D_0070DF38[]; /* screen Y offset down */
extern char D_0070DF40[]; /* screen Y offset up */
#endif
extern s8 D_00720BA4[];
f32 Player_GetVirusPercent(void);
extern s8 gItemModelShown[];
void Inventory_DrawVirusPercent(void);
extern void reload_map_if_loaded(void);
extern u32 flPs2VIF1Control[];
void draw_menu_backdrop(void);
extern u8 D_00720910[];
extern SpritePic gMenuIcons[];
s32 Sprite2D_DrawTexRectScreen();

#ifdef VERSION_F2
void Player_BecomeZombie();
s32 func_1B3820(s32 a);
#endif

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > menus_inventory_map_and_files_decls.h */
#ifndef MENUS_INVENTORY_MAP_AND_FILES_DECLS_H
#define MENUS_INVENTORY_MAP_AND_FILES_DECLS_H

#include "common.h"
#include "inventory_ui_screen.h"
#include "files_background.h"
#include "uiscreen.h"
#include "menus_inventory_map_and_files_types.h"
#include "object.h"

extern char *D_0023B1A8[2];
extern u8 *D_0023BFC0;
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;
extern u8 *D_0023BFD0;
extern s32 D_00281DBC[];
extern s32 D_00360010[];
extern u8 D_00389740[];
extern u8 D_00389744[];
extern u8 D_00389745[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s16 D_006FEDC0[];
extern s16 D_006FEDC2[];
extern char D_0070DDB0[];
extern u8 D_00720790[];
extern u8 D_00720890[];
extern s32 D_00720AB8[];
extern u8 D_00720B81[];
extern u8 *D_00720B84[];
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EBC[];
extern s32 D_00723EC0[];
extern s32 D_00723EC4[];
extern s32 D_00723EE0[];
extern u8 D_00723F95[];
extern u8 D_00723FA0[];
extern u8 D_00755088[];
extern u8 D_00755090[];
extern s32 D_0076A6B8[];
extern s32 D_0076A6C0[];
extern s32 D_0076A70C[];
extern u8 *D_24B230;
s32 Map_LoadFile(void *buf);
s32 Menu_IsOptionsPageOpen(void);
void String_CopyInverted(s8 *src, s8 *dst);
void append_consecutive_item_icon_uploads(s32 first, s32 palette, s32 count, s32 adjX, s32 adjY, s32 flag);
void append_file_icon_sprite(s32 y);
void clear_item_message(void);
void clear_position_records(void);
void clear_position_records_f2(void);
void clear_text_window(void);
s32 close_menu_if_not_usable(void);
char * copy_file_description_text(s32 id);
char * copy_file_title_text(s32 id);
void copy_map_room_name(void *dest);
u8 * copy_special_item_description(s32 n);
s32 count_found_files(void);
void deactivate_first_position_record(s32 id);
void deactivate_type_four_position_records(void);
void decode_message_text_range(void *a, u8 *src, s32 from, s32 to);
void draw_held_item_marker(s32 n);
void draw_item_message(void);
void enqueue_file_icon_packet(void);
s32 find_floor_of_room(u8 room, s16 y);
s32 find_npc_model_name_index(s32 id);
u8 * find_room_message_block(u8 id);
char * format_selected_item_text(void);
void func_006AB010(void *buf);
u8 * SpecialItem_CopyName(s32 n);
void func_006B4C70(void);
void draw_player_item_panel(s32 player, s32 slot);
s32 func_006BBCB0(void);
u8 * get_first_screen_pack(void);
u8 * get_item_cell_text(s32 a);
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size);
void list_room_map_parts(s32 room, s32 *parts);
void load_door_records_f2(void);
s32 load_files_screen_data(void);
s32 load_menu_icon_images(void);
void mark_room_seen(s32 room);
s32 move_bounded_byte_cursor(Menu *menu, u8 *cur, s32 limit);
void move_item_cursor(Menu *menu, s32 count, u8 *cursor);
void on_text_window_ended(void);
void open_found_file(s32 n);
f32 read_selected_map_view_float_scale(s32 n);
void rebuild_menu_player_list(void);
void register_menu_draw(void);
void remove_first_position_record_id(s32 id);
void reset_files_background_tint(void);
void reset_ui_state_for_previous_subpage(void);
s32 scenario_silences_map_close(void);
void send_item_icon_packets(void);
void set_item_message(void *src, s32 v);
void show_item_use_message(u8 *o, u8 mode);
void show_obtained_file(s32 a);
void split_text_at_tag(s8 *text, s8 *out, s8 *tag);
void start_files_background(void);
void start_item_selection(void);
void unregister_menu_draw(void);
void update_file_reader_page(void);
void update_files_background_tint(void);
void update_item_page(void);
void update_options_screen(void);
void update_special_item_list_page(void);
void write_background_scroll_uv(FilesBackground *t, s64 *out);

s32 Item_TakeConfirmed(DrawObjFull *o,
    u8 item);
void cycle_ui_subpage(void);
void draw_menu_border(void);
void Menu_LoadPlayerItems(UiScreen *s, u8 player, s32 a);
void ItemMenu_Run(void);
void Map_RunScreen(void);
void SuspendScreen_Run(void);
void hide_virus_meter(void);
extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */
extern u8 D_0048C000[];
extern u8 D_0048C016[];
extern UiSprite D_006FEAD0[];
extern u32 D_006FF640[16]; /* the map's palette */
extern u32 D_006FF680[]; /* palettes 0-2 (16 words each), then for 3-12 a colour and the one for the other 15 */
extern u8 D_006FF790[32]; /* palettes 13-15: alphas */
extern FileBgPart D_006FF7C0[]; /* ended by w 0 */
extern void *D_006FF8A4[];
extern s16 D_006FFC30[][5];
extern s32 D_006FFC90[][2]; /* per button setting: the two buttons swapped */
extern s32 D_006FFC94[][2];
extern f32 D_006FFCB0[12];
extern char D_0070D970[];   /* "data\\rom\\scene\\item_msg\\cp_back.img" */
extern char D_0070D998[];   /* "%sfile%03d.dat" */
extern char D_0070D9D0[];   /* "%sfile%03de.dat" */
extern char D_0070DA38[];   /* "%smap%03d.dat" */
extern char D_0070DA48[];   /* "map%03d.dat" */
extern char D_0070DB70[];
extern char D_0070DB98[];
extern char D_0070DBB8[];   /* the "same time" marker in Japanese */
extern char D_0070DBC8[];   /* a bar before the text */
extern char D_0070DDD0[]; /* a format with one %s */
extern char D_0070DDE8[];
extern char D_007204E0[];
extern u8 D_007205E0[];
extern u8 D_00720B98[];
extern u8 D_00720BF0[];
extern u8 D_00723D28[];
extern u8 D_00723EE4[];
extern u8 D_00723F9F[];
extern s32 gSysDispAdjX[];
extern s32 gSysDispAdjY[];
extern u8 D_00720BC9[];     /* per player: the pose icon */
extern s8 D_00720BCD[];     /* per player: the health level */
extern s8 D_00720BD1[];     /* per player: the virus level */

#ifdef VERSION_F1
s32 request_actor_voice_stream(DrawObjFull *who, s32 a, s32 b);
extern f32 D_00239D3C;
extern s16 D_0023B20A;
extern s16 D_0023B20C;
extern u8 *D_00306610[];
extern u8 D_0048C014[];
extern u8 D_0048C024[];
extern UiSprite D_006FEDEC[];
extern UiSprite D_006FF060[];
extern s16 D_006FF160[];
extern UiSprite D_006FF170[];
extern UiSprite D_006FF17C[];
extern UiSprite D_006FF188[];
extern UiSprite D_006FF194[];
extern UiSprite D_006FF1B0[];
extern s16 D_006FF1E0[];
extern s16 D_006FFC80[][2];     /* where each player's item list starts (x, y) */
extern s32 D_006FFCE0[];
extern u8 D_0070DAB8[];
extern u8 D_0070DAC8[];
extern u8 D_0070DAE0[];
extern u8 D_0070DAF0[];
extern u8 D_0070DB30[];
extern u8 D_0070DB58[];
extern u8 D_0070DC78[];
extern u8 D_0070DDF8[];
extern u8 D_0070DE00[];
extern u8 D_0070DE08[];
extern u8 D_00720680[];
extern u8 D_00720770[];
extern s8 D_00723F98[];
#endif

#ifdef VERSION_F2
void Camera_SetFixedView(void);
void RoomItem_DrawF2(void *obj);
void ItemNotice_SendOrShow();
void ItemNotice_ShowCharacterLine();
void FileReader_DrawTextPageF2(void);
void ItemScreen_SetUpItemModel();
s32 update_item_prompt(DrawObjFull *o, s32 a);
extern u8 D_0038AE31[];
extern u8 D_0038AE33[];
extern u16 D_00491166[];
extern u8 D_00491364[];
extern UiSprite D_0073FBFC[];
extern UiSprite D_0073FE70[];
extern s16 D_0073FF70[];
extern UiSprite D_0073FF80[];
extern UiSprite D_0073FF8C[];
extern UiSprite D_0073FFC0[];
extern s16 D_0073FFF0[];
extern u8 D_00740B10[];
extern u8 D_00740B78[];
extern u8 D_00740BE0[];
extern u8 D_00755258[];
extern s16 D_24A212;
extern s16 D_24A214;
#endif

extern Pos16 D_006FEDA0[];

#ifdef VERSION_F2
extern UiSprite D_00740000[]; /* the screen's frame sprites */
extern UiSprite D_00740160[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_007402C0[][2]; /* where each of the seven row labels is drawn */
extern s16 D_007402E0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_007402E2[]; /* its second entry */
extern s16 D_00740300[]; /* positions of the values of the other rows */
extern s16 D_00740302[]; /* its second entry */
extern u8 D_00740320[][3]; /* the three button names of each controller layout */
extern char D_00755260[]; /* a plain number */
extern char D_00755268[]; /* brightness at its default */
extern char D_00755270[]; /* brightness above the default */
extern char D_00755278[]; /* screen X offset at zero */
extern char D_00755280[]; /* screen X offset to the right */
extern char D_00755288[]; /* screen X offset to the left */
extern char D_00755290[]; /* screen Y offset at zero */
extern char D_00755298[]; /* screen Y offset down */
extern char D_007552A0[]; /* screen Y offset up */
char **func_001C1D40(void); /* the quit question's lines */
char **get_button_hint_text(void); /* the button names */
char **get_in_game_options_text(void); /* the row labels and setting names */
char *get_plain_yes_no_label_unchecked(s32 n);
#else
extern UiSprite D_006FF1F0[]; /* the screen's frame sprites */
extern UiSprite D_006FF350[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_006FF4B0[][2]; /* where each of the seven row labels is drawn */
extern char *D_006FF4D0[]; /* the row labels */
extern s16 D_006FF4F0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_006FF4F2[]; /* its second entry */
extern s16 D_006FF510[]; /* positions of the values of the other rows */
extern s16 D_006FF512[]; /* its second entry */
extern char *D_006FF530[]; /* the button names */
extern u8 D_006FF540[][3]; /* the three button names of each controller layout */
extern char *D_006FFE90[]; /* the five lines of the quit question */
extern char D_0070DEA0[]; /* the layout line, its letter filled in at index 5 */
extern char D_0070DEA8[]; /* the vibration label */
extern char D_0070DEB8[]; /* vibration on */
extern char D_0070DEC0[]; /* vibration off */
extern char D_0070DEC8[]; /* sound: stereo */
extern char D_0070DED0[]; /* sound: mono */
extern char D_0070DEE0[]; /* the music volume label */
extern char D_0070DEF0[]; /* a plain number */
extern char D_0070DEF8[]; /* the sound effects volume label */
extern char D_0070DF08[]; /* brightness at its default */
extern char D_0070DF10[]; /* brightness above the default */
extern char D_0070DF18[]; /* screen X offset at zero */
extern char D_0070DF20[]; /* screen X offset to the right */
extern char D_0070DF28[]; /* screen X offset to the left */
extern char D_0070DF30[]; /* screen Y offset at zero */
extern char D_0070DF38[]; /* screen Y offset down */
extern char D_0070DF40[]; /* screen Y offset up */
#endif
extern s8 D_00720BA4[];
f32 Player_GetVirusPercent(void);
extern s8 D_00723F94[];
void Inventory_DrawVirusPercent(void);
extern void reload_map_if_loaded(void);
extern u32 flPs2VIF1Control[];
void draw_menu_backdrop(void);
extern u8 D_00720910[];
extern SpritePic D_006FE570[];
s32 Sprite2D_DrawTexRectScreen();

#ifdef VERSION_F2
void Player_BecomeZombie();
s32 func_1B3820(s32 a);
#endif

#endif

#else
/* BOTH GAMES | include > menus_inventory_map_and_files_decls.h */
#ifndef MENUS_INVENTORY_MAP_AND_FILES_DECLS_H
#define MENUS_INVENTORY_MAP_AND_FILES_DECLS_H

#include "common.h"
#include "inventory_ui_screen.h"
#include "files_background.h"
#include "uiscreen.h"
#include "menus_inventory_map_and_files_types.h"
#include "object.h"

extern char *D_0023B1A8[2];
extern u8 *D_0023BFC0;
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;
extern u8 *D_0023BFD0;
extern s32 D_00281DBC[];
extern s32 D_00360010[];
extern u8 D_00389740[];
extern u8 D_00389744[];
extern u8 D_00389745[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s16 D_006FEDC0[];
extern s16 D_006FEDC2[];
extern char D_0070DDB0[];
extern u8 D_00720790[];
extern u8 D_00720890[];
extern s32 D_00720AB8[];
extern s32 D_00720B44[];
extern u8 D_00720B81[];
extern u8 *D_00720B84[];
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EBC[];
extern s32 D_00723EC0[];
extern s32 D_00723EC4[];
extern s32 D_00723EE0[];
extern u8 D_00723F95[];
extern u8 D_00723FA0[];
extern u8 D_00755088[];
extern u8 D_00755090[];
extern s32 D_0076A6B8[];
extern s32 D_0076A6C0[];
extern s32 D_0076A70C[];
extern u8 *D_24B230;
s32 Map_LoadFile(void *buf);
s32 Menu_IsOptionsPageOpen(void);
void String_CopyInverted(s8 *src, s8 *dst);
void append_consecutive_item_icon_uploads(s32 first, s32 palette, s32 count, s32 adjX, s32 adjY, s32 flag);
void append_file_icon_sprite(s32 y);
void clear_item_message(void);
void clear_position_records(void);
void clear_position_records_f2(void);
void clear_text_window(void);
s32 close_menu_if_not_usable(void);
char * copy_file_description_text(s32 id);
char * copy_file_title_text(s32 id);
void copy_map_room_name(void *dest);
u8 * copy_special_item_description(s32 n);
s32 count_found_files(void);
void deactivate_first_position_record(s32 id);
void deactivate_type_four_position_records(void);
void decode_message_text_range(void *a, u8 *src, s32 from, s32 to);
void draw_held_item_marker(s32 n);
void draw_item_message(void);
void enqueue_file_icon_packet(void);
s32 find_floor_of_room(u8 room, s16 y);
s32 find_npc_model_name_index(s32 id);
u8 * find_room_message_block(u8 id);
char * format_selected_item_text(void);
void func_006AB010(void *buf);
u8 * func_006AB9D0(s32 n);
void func_006B4C70(void);
void func_006B5B60(s32 player, s32 slot);
s16 func_006BBCB0(void);
u8 * get_first_screen_pack(void);
u8 * get_item_cell_text(s32 a);
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size);
void list_room_map_parts(s32 room, s32 *parts);
void load_door_records_f2(void);
s32 load_files_screen_data(void);
s32 load_menu_icon_images(void);
void mark_room_seen(s32 room);
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit);
void move_item_cursor(UiScreen *input, s32 count, u8 *cursor);
void on_text_window_ended(void);
void open_found_file(s32 n);
f32 read_selected_map_view_float_scale(s32 n);
void rebuild_menu_player_list(void);
void register_menu_draw(void);
void remove_first_position_record_id(s32 id);
void reset_files_background_tint(void);
void reset_ui_state_for_previous_subpage(void);
s32 scenario_silences_map_close(void);
void send_item_icon_packets(void);
void set_item_message(void *src, s32 v);
void show_item_use_message(u8 *o, u8 mode);
void show_obtained_file(s32 a);
void split_text_at_tag(s8 *text, s8 *out, s8 *tag);
void start_files_background(void);
void start_item_selection(void);
void unregister_menu_draw(void);
void update_file_reader_page(void);
void update_files_background_tint(void);
void update_item_page(void);
void update_options_screen(void);
void update_special_item_list_page(void);
void write_background_scroll_uv(FilesBackground *t, s64 *out);

s32 Item_TakeConfirmed(DrawObjFull *o,
    u8 item);
void cycle_ui_subpage(void);
void draw_menu_border(void);
void Menu_LoadPlayerItems(UiScreen *s, s32 player, s32 a);
void ItemMenu_Run(void);
void Map_RunScreen(void);
void update_suspend_screen(void);
void hide_virus_meter(void);
extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */
extern u8 D_0048C000[];
extern u8 D_0048C016[];
extern UiSprite D_006FEAD0[];
extern u32 D_006FF640[16]; /* the map's palette */
extern u32 D_006FF680[]; /* palettes 0-2 (16 words each), then for 3-12 a colour and the one for the other 15 */
extern u8 D_006FF790[32]; /* palettes 13-15: alphas */
extern FileBgPart D_006FF7C0[]; /* ended by w 0 */
extern void *D_006FF8A4[];
extern s16 D_006FFC30[][5];
extern s32 D_006FFC90[][2]; /* per button setting: the two buttons swapped */
extern s32 D_006FFC94[][2];
extern f32 D_006FFCB0[12];
extern char D_0070D970[];   /* "data\\rom\\scene\\item_msg\\cp_back.img" */
extern char D_0070D998[];   /* "%sfile%03d.dat" */
extern char D_0070D9D0[];   /* "%sfile%03de.dat" */
extern char D_0070DA38[];   /* "%smap%03d.dat" */
extern char D_0070DA48[];   /* "map%03d.dat" */
extern char D_0070DB70[];
extern char D_0070DB98[];
extern char D_0070DBB8[];   /* the "same time" marker in Japanese */
extern char D_0070DBC8[];   /* a bar before the text */
extern char D_0070DDD0[]; /* a format with one %s */
extern char D_0070DDE8[];
extern char D_007204E0[];
extern u8 D_007205E0[];
extern s32 D_00720B04[];
extern s32 D_00720B08[];
extern s32 D_00720B18[];
extern u8 D_00720B98[];
extern u8 D_00720BF0[];
extern u8 D_00723D28[];
extern u8 D_00723EE4[];
extern u8 D_00723F9F[];
extern s32 gSysDispAdjX[];
extern s32 gSysDispAdjY[];
extern u8 D_00720BC9[];     /* per player: the pose icon */
extern s8 D_00720BCD[];     /* per player: the health level */
extern s8 D_00720BD1[];     /* per player: the virus level */

#ifdef VERSION_F1
s32 request_actor_voice_stream(DrawObjFull *who, s32 a, s32 b);
extern f32 D_00239D3C;
extern s16 D_0023B20A;
extern s16 D_0023B20C;
extern u8 *D_00306610[];
extern u8 D_0048C014[];
extern u8 D_0048C024[];
extern UiSprite D_006FEDEC[];
extern UiSprite D_006FF060[];
extern s16 D_006FF160[];
extern UiSprite D_006FF170[];
extern UiSprite D_006FF17C[];
extern UiSprite D_006FF188[];
extern UiSprite D_006FF194[];
extern UiSprite D_006FF1B0[];
extern s16 D_006FF1E0[];
extern s16 D_006FFC80[][2];     /* where each player's item list starts (x, y) */
extern s32 D_006FFCE0[];
extern u8 D_0070DAB8[];
extern u8 D_0070DAC8[];
extern u8 D_0070DAE0[];
extern u8 D_0070DAF0[];
extern u8 D_0070DB30[];
extern u8 D_0070DB58[];
extern u8 D_0070DC78[];
extern u8 D_0070DDF8[];
extern u8 D_0070DE00[];
extern u8 D_0070DE08[];
extern u8 D_00720680[];
extern u8 D_00720770[];
extern s8 D_00723F98[];
#endif

#ifdef VERSION_F2
void Camera_SetFixedView(void);
void RoomItem_DrawF2(void *obj);
void func_00660390();
void func_006BCD40(void *p, s32 a);
void func_006C5F60(void);
void func_006C6850(u8 *out, u8 *src, s32 flag, s32 c);
s32 update_item_prompt(DrawObjFull *o, s32 a);
extern u8 D_0038AE31[];
extern u8 D_0038AE33[];
extern u16 D_00491166[];
extern u8 D_00491364[];
extern UiSprite D_0073FBFC[];
extern UiSprite D_0073FE70[];
extern s16 D_0073FF70[];
extern UiSprite D_0073FF80[];
extern UiSprite D_0073FF8C[];
extern UiSprite D_0073FFC0[];
extern s16 D_0073FFF0[];
extern u8 D_00740B10[];
extern u8 D_00740B78[];
extern u8 D_00740BE0[];
extern u8 D_00755258[];
extern s16 D_24A212;
extern s16 D_24A214;
#endif

extern Pos16 D_006FEDA0[];

#ifdef VERSION_F2
extern UiSprite D_00740000[]; /* the screen's frame sprites */
extern UiSprite D_00740160[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_007402C0[][2]; /* where each of the seven row labels is drawn */
extern s16 D_007402E0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_007402E2[]; /* its second entry */
extern s16 D_00740300[]; /* positions of the values of the other rows */
extern s16 D_00740302[]; /* its second entry */
extern u8 D_00740320[][3]; /* the three button names of each controller layout */
extern char D_00755260[]; /* a plain number */
extern char D_00755268[]; /* brightness at its default */
extern char D_00755270[]; /* brightness above the default */
extern char D_00755278[]; /* screen X offset at zero */
extern char D_00755280[]; /* screen X offset to the right */
extern char D_00755288[]; /* screen X offset to the left */
extern char D_00755290[]; /* screen Y offset at zero */
extern char D_00755298[]; /* screen Y offset down */
extern char D_007552A0[]; /* screen Y offset up */
char **func_1C1D40(void); /* the quit question's lines */
char **get_button_hint_text(void); /* the button names */
char **get_in_game_options_text(void); /* the row labels and setting names */
char *get_plain_yes_no_label_unchecked(s32 n);
#else
extern UiSprite D_006FF1F0[]; /* the screen's frame sprites */
extern UiSprite D_006FF350[]; /* the same frame in the layout used when the session mode is 1 */
extern s16 D_006FF4B0[][2]; /* where each of the seven row labels is drawn */
extern char *D_006FF4D0[]; /* the row labels */
extern s16 D_006FF4F0[]; /* positions of the controller layout lines and the vibration value */
extern s16 D_006FF4F2[]; /* its second entry */
extern s16 D_006FF510[]; /* positions of the values of the other rows */
extern s16 D_006FF512[]; /* its second entry */
extern char *D_006FF530[]; /* the button names */
extern u8 D_006FF540[][3]; /* the three button names of each controller layout */
extern char *D_006FFE90[]; /* the five lines of the quit question */
extern char D_0070DEA0[]; /* the layout line, its letter filled in at index 5 */
extern char D_0070DEA8[]; /* the vibration label */
extern char D_0070DEB8[]; /* vibration on */
extern char D_0070DEC0[]; /* vibration off */
extern char D_0070DEC8[]; /* sound: stereo */
extern char D_0070DED0[]; /* sound: mono */
extern char D_0070DEE0[]; /* the music volume label */
extern char D_0070DEF0[]; /* a plain number */
extern char D_0070DEF8[]; /* the sound effects volume label */
extern char D_0070DF08[]; /* brightness at its default */
extern char D_0070DF10[]; /* brightness above the default */
extern char D_0070DF18[]; /* screen X offset at zero */
extern char D_0070DF20[]; /* screen X offset to the right */
extern char D_0070DF28[]; /* screen X offset to the left */
extern char D_0070DF30[]; /* screen Y offset at zero */
extern char D_0070DF38[]; /* screen Y offset down */
extern char D_0070DF40[]; /* screen Y offset up */
#endif
extern s8 D_00720BA4[];
f32 Player_GetVirusPercent(void);
extern s8 D_00723F94[];
void Inventory_DrawVirusPercent(void);
extern void reload_map_if_loaded(void);
extern u32 flPs2VIF1Control[];
void draw_menu_backdrop(void);
extern u8 D_00720910[];
extern SpritePic D_006FE570[];
s32 Sprite2D_DrawTexRectScreen();

#ifdef VERSION_F2
void func_0063DA40(void *player);
s32 func_1B3820(s32 a);
#endif

#endif

#endif
