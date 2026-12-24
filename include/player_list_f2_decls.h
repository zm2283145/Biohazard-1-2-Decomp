/* BOTH GAMES | include > player_list_f2_decls.h */
#ifndef PLAYER_LIST_F2_DECLS_H
#define PLAYER_LIST_F2_DECLS_H

#include "common.h"
#include "netwk_widget.h"

extern NetListLine *D_005DC728[];
extern char f2_D_005F8C90[];
extern WidgetDef *D_0024AB00[2];
extern s16 D_005E8138[];
extern NetListLine *D_005DC724[];
extern char D_0062FC0C[];
void *memcpy(void *, const void *, unsigned int);
s32 input_pressed(s32);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
extern u8 D_005FE640[];
extern u8 tmp_friend_data[];
extern s16 D_005E8118[], D_005E8128[];
typedef struct { u32 flag; u8 unk4[0x24]; } F2PlayerFlag;
extern F2PlayerFlag D_00695434[];

#endif
