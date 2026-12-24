/* BOTH GAMES | include > online_lobby_web_pages_drawing_decls.h */
#ifndef ONLINE_LOBBY_WEB_PAGES_DRAWING_DECLS_H
#define ONLINE_LOBBY_WEB_PAGES_DRAWING_DECLS_H

#include "common.h"

void Browser_InitTextColors(void);
void BsBgImgTrans(void);
void BsHScrlBarTrans(void);
void BsPageObjTrans(void);
void BsSoftKbdTrans(void);
void BsTitleBarTrans(void);
void BsToolMenuTrans(void);
void BsVScrlBarTrans(void);
void BsWorkMove(s32 layer);
void Disp_Start_PullDown(void);
void Disp_Title(u8 *text);
void Page_SetStyle(u16 flags, char *msg, u8 mode, s32 marginMode);
void TransReset(void);
void TransSet(void (*fn)(void));
void add_dropdown_option_text(u8 *text);
void drawDialogMenu(f32 x0, f32 y0, f32 x1, f32 y1);
void drawScreenFilter(void);
void draw_page_frame_and_fade(void);
void BrowserWork_InitFreeList(void);
void pushTableImage(char *background);
void run_browser_draw_callbacks(void);
void stockBaseURL(char *url);
void stockBgColor(u32 color);
void stockBgImage(u8 *name);
void stockMetaRefresh(s32 secs, char *url);

#endif
