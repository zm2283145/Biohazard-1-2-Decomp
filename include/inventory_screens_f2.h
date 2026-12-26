#if defined(UPSTREAM_F2_PORT_2)
/* FILE 2 ONLY | include > inventory_screens_f2.h */
#ifndef INVENTORY_SCREENS_F2_H
#define INVENTORY_SCREENS_F2_H

#include "common.h"

/* The item, file and map screens, File 2 (src/menus/inventory_map_and_files). */
void close_status_menu(void);
void draw_item_action_buttons(void);
void draw_item_screen_item_model(void);
void draw_item_counts(s32 player);
void draw_item_atlas_icon(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void bounce_spark_in_box(s32 i);
void load_screen_data_packs(void);
s32 get_open_file_page(void);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* FILE 2 ONLY | include > inventory_screens_f2.h */
#ifndef INVENTORY_SCREENS_F2_H
#define INVENTORY_SCREENS_F2_H

#include "common.h"

/* The item, file and map screens, File 2 (src/menus/inventory_map_and_files). */
void close_status_menu(void);
void draw_item_action_buttons(void);
void draw_item_screen_item_model(void);
void draw_item_counts(s32 player);
void draw_item_atlas_icon(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void bounce_spark_in_box(s32 i);
void load_screen_data_packs(void);
s32 get_open_file_page(void);

#endif

#else
#ifndef INVENTORY_SCREENS_F2_H
#define INVENTORY_SCREENS_F2_H

#include "common.h"

/* The item, file and map screens, File 2 (src/menus/inventory_map_and_files). */
void close_status_menu(void);
void draw_item_action_buttons(void);
void draw_item_screen_item_model(void);
void draw_item_counts(s32 player);
void draw_item_atlas_icon(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void bounce_spark_in_box(s32 i);
void load_screen_data_packs(void);
s32 get_open_file_page(void);

#endif

#endif
