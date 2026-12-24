/* BOTH GAMES | include > chat_window_draw_decls.h */
#ifndef CHAT_WINDOW_DRAW_DECLS_H
#define CHAT_WINDOW_DRAW_DECLS_H

#include "common.h"

extern s32 gScreenWorkMem[];
extern s8 gNetFront[];
extern s8 gChatFocus[];        /* not 0 while the chat window has the focus */
extern f32 D_00239D7C;
#ifdef VERSION_F2
extern char f2_D_005F8C80[];   /* the bracket after the sender's mark */
extern char f2_D_005F8C88[];   /* the bracket after the name */
#else
extern char D_005FA108[];      /* the bracket after the sender's mark */
extern char D_005FA110[];      /* the bracket after the name */
#endif
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
s32 List_ReadUpKey(void);
s32 Chat_ReadScrollKeys(void);
void ChatLog_SetLineColour(s32 i, u8 kind);
u32 strlen(const char *);
/* match: the window passes floats, and the game converts them as for (s16 x, s32 y, s32 z): the conversion of the
   constant z is done once before the loop and x's is not. The definition takes (s32 x, s32 y, s8 align). */
void draw_lobby_text(s16 x, s32 y, s32 z, void *s);

#endif
