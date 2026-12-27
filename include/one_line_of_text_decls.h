/* BOTH GAMES | include > one_line_of_text_decls.h */
#ifndef ONE_LINE_OF_TEXT_DECLS_H
#define ONE_LINE_OF_TEXT_DECLS_H

#include "common.h"

extern const char D_005F35B8[];
extern u32 gPrimSpritePacket[]; /* the textured rectangle's packet header (Prim_Sprite) */
void Font_SetHalfType(); /* an empty function (engine/text/font.c); this caller passes 1, yn_set_halftype its type */
void Font_DoNothing(void);
void Font_EndText(void);
void set_font_glyph_sizes(u32 size, u32 height);
void set_second_font_clut(s32);
void set_second_font_color(u32);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void draw_formatted_default_font_text(char*, ...);
s32 flPS2psAddQueue(u32 *pkt);

#endif
