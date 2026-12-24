/* BOTH GAMES | include > f_sk_externs.h */
#ifndef F_SK_EXTERNS_H
#define F_SK_EXTERNS_H

#include "common.h"

extern char fmt_text[]; /* "%s" */
extern char fmt_page[]; /* "%d/%d" */
int strlen(const char *);
int strncmp(const char *, const char *, int);
void *strncpy(void *dst, const void *src, u32 n);
void set_second_font_clut(s32);
extern u8 palette_set_tbl[]; /* the cursor's start (column, row) on each palette */
void set_font_glyph_sizes(u32 size, u32 height);
void set_active_font_draw_order_second_entry(s32);
void draw_formatted_default_font_text(char *, ...);
#ifdef VERSION_F2
s32 sceUsbKbSetRepeat(s32, s32, s32);
#endif
#ifdef VERSION_F2
#ifdef NON_MATCHING
void softkbd_key_space(s32); /* File 2's hk_key_space */
s32 sceUsbKbClearRbuf(u32);
#endif
#endif

#endif
