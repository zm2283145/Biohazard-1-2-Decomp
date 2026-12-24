/* BOTH GAMES | include > f_sk_d_decls.h */
#ifndef F_SK_D_DECLS_H
#define F_SK_D_DECLS_H

#include "common.h"
#include "keyboard_functions.h"

extern u8 palette_set_tbl[]; /* each palette's key: its column, then its row */
extern u8 moji_size[][4];    /* each glyph font's size: the glyph's width, its scale (in 16ths), its height */
int palette_ng_sub2();
void SetFilterMode(int mode);
void SetBlendingMode(s32 mode);
void SoftkeyTextureSet(void);
void set_font_glyph_sizes(u32 size, u32 height);
void set_second_font_clut(s32 clut);
void ui_draw_set_color(s16);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void set_active_font_draw_order_second_entry(s32 z);
void draw_formatted_default_font_text(char *fmt, ...);
#ifdef VERSION_F2
s32 SoftKeyboard_IsKeyRefused(KbdKey *key);
#endif
void kbd_disp_input(f32 x, s16 y);

#endif
