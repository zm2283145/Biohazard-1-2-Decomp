/* BOTH GAMES | include > online_lobby_menus_f2_decls.h */
#ifndef ONLINE_LOBBY_MENUS_F2_DECLS_H
#define ONLINE_LOBBY_MENUS_F2_DECLS_H

#include "common.h"
#include "netwk_widget.h"

extern s32 D_0023C270;
void Lobby_WaitThenStartOnline();
void Lobby_ClearFrameCallbacksF2();
void FrontEnd_Setup(void);
extern f32 D_0024A630[2];
extern u8 gNetUsbKey[];
extern char gMessageTag[0x20]; /* the tag being read (at most 31 characters and its end) */
int __cnet_Send_PatchFinish(void);
extern s32 D_005EC1E8[];
extern char **D_005DCDE4[];
extern u8 f2_D_006354A0[];
extern s8 f2_D_0062E230[];
extern u8 f2_D_005F1370[];
extern s8 D_24AA2C;
extern s8 D_24AA30;
extern WidgetDef *D_005E8B98[];
extern NetMenuPos D_005E8BA8[];
extern s32 f2_D_005F94A8[];
extern u8 *D_005DC3AC[];
void draw_text_items();
void func_005CDE80(NetWidget *o);

#endif
