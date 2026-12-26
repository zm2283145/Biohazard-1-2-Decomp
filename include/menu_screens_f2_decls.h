#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > menu_screens_f2_decls.h */
#ifndef MENU_SCREENS_F2_DECLS_H
#define MENU_SCREENS_F2_DECLS_H

#include "common.h"
#include "online_game_session_decls.h"

typedef struct {
s32 pic;
s32 unk4;
s32 unk8;
void *task;
s32 x;
s32 y;
} F2MenuDef;
extern F2MenuDef D_005E8520[10];
extern char D_00631CF4[], D_00631B04[];
extern char **D_005DE2D0[];
extern s16 gAnnexPlayerCount[];
extern char *D_005DE358[];
extern s16 D_0023C1C8;
void ChatWindow_DrawRowsF2(s32);
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32, s32, s8, void *);
char *get_scenario_name(s32);
char *get_alternate_character_name(s32);
s32 lookup_id_to_index(s32);
void release_overlay_callback_record();
void get_result_text_line(AQRESULT *r, u16 n, char *out);
extern char f2_D_005F9080[], f2_D_005F9088[], f2_D_005F9098[];

#endif

#else
/* BOTH GAMES | include > menu_screens_f2_decls.h */
#ifndef MENU_SCREENS_F2_DECLS_H
#define MENU_SCREENS_F2_DECLS_H

#include "common.h"
#include "online_game_session_decls.h"
#include "netwk_ext_decls.h"

typedef struct {
s32 pic;
s32 unk4;
s32 unk8;
void *task;
s32 x;
s32 y;
} F2MenuDef;
extern F2MenuDef D_005E8520[10];
extern char D_00631CF4[], D_00631B04[];
extern char **D_005DE2D0[];
extern s16 gAnnexPlayerCount[];
extern char *D_005DE358[];
extern s16 D_0023C1C8;
void ChatWindow_DrawRowsF2(s32);
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32, s32, s8, void *);
char *get_scenario_name(s32);
char *get_alternate_character_name(s32);
s32 lookup_id_to_index(s32);
void release_overlay_callback_record();
void get_result_text_line(AQRESULT *r, u16 n, char *out);
extern char f2_D_005F9080[], f2_D_005F9088[], f2_D_005F9098[];

#endif

#endif
