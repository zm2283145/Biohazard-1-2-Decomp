/* BOTH GAMES | include > message_lines_f2_decls.h */
#ifndef MESSAGE_LINES_F2_DECLS_H
#define MESSAGE_LINES_F2_DECLS_H

#include "common.h"
#include "netwk_widget.h"

extern NetListLine *D_005DB930[];
void MsgLine_SetColour(s32 kind);
void set_active_font_render_flag(s32);
void set_active_font_draw_order_second_entry(s32);
void Text_WidenToDoubleByte();
s32 draw_tagged_text_line(s32, s32, char *, s32);
char *strstr(const char *, const char *);
extern char D_005F1338[], D_005F1398[], f2_D_005F13A0[], D_005F13A8[];

extern s16 D_0062E760[];
extern char D_0062ECA3[], D_0062ECAB[], D_005F1340[], D_005F1348[], f2_D_005F1358[];
extern char **D_005DCDC8[], **D_005DCDE8[], **D_005DCDEC[];
extern s8 D_0062E2A0[];
extern char D_0062ED40[], D_0062ED48[];
extern volatile s8 gModalCloseId[], D_0062E66E[];
/* match: the message box calls unused_return_zero with the chosen profile and prints what it returns, as File 1
   does with resolve_profile_label_record; the function itself takes nothing and returns 0 */
char *unused_return_zero();
s32 Widget_ChannelMatches(u8 *o);
void release_overlay_callback_record(void *);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);

#endif
