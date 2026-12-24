/* BOTH GAMES | include > lobby_events_f1_decls.h */
#ifndef LOBBY_EVENTS_F1_DECLS_H
#define LOBBY_EVENTS_F1_DECLS_H

#include "common.h"

extern char *D_005DF1FC[];
extern char D_005F2B08[];
void set_lobby_text_colour(s32);
void Lobby_DrawTextAlignedPlain(s32, s32, u8, char *);
extern s8 gNetFront[];
extern s32 gScreenWorkMem[];
void cnLBS_Get_RecvMessage(char *, char *, char *);
extern s8 gLobbySelection[];
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);
void release_overlay_callback_record(void *);
extern char D_0062EBB5[], D_0062EBBD[], D_0062EBD1[];
extern s8 D_0062EBB1[], D_0062EBB2[], D_0062EBB3[], D_0062EBB4[];
extern char **D_005DE1E0[], **D_005DE248[], **D_005DE24C[];
extern char D_005F2A18[], D_005FFF42[];
extern volatile s8 gModalCloseId[], D_0062E66E[];
typedef struct {
s8 kind;
s8 size;
s8 style;
s8 align;
s16 x;
s16 y;
char *text;
} F1ModalLine;
extern F1ModalLine *D_005DD390[];
extern s16 D_0062EB78[];
extern char D_0062F09D[], D_0062F0A5[], D_005F2B10[], D_005F2B18[], D_005F2B28[];
extern char **D_005DE228[];
extern char *D_005DF18C[];
extern s8 D_0062E6CD[];
extern char D_0062F13A[], D_0062F142[];
u8 *resolve_profile_label_record(s8);
s32 Widget_ChannelMatches(u8 *o);

#endif
