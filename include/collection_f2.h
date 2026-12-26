#if defined(UPSTREAM_F2_PORT_2)
/* FILE 2 ONLY | include > collection_f2.h */
#ifndef COLLECTION_F2_H
#define COLLECTION_F2_H

#include "common.h"
#include "demoui.h"

/* DEMO.BIN, File 2 only: the declarations the Collection menu's files (collection_f2.c, collection_subtitles_f2.c and
   collection_unlocks_f2.c) share. */

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void set_font_square_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
void load_font_and_start_text_list(u32 mode);
void unregister_render_callback(void (*fn)(void));
s32 Collection_IsFlagSet(s32 row, s32 n);
void start_message_queue(void);
void *memset(void *p, s32 c, u32 n);
s32 rescache_lookup_current(s32 id);
s32 Sprite2D_DrawTexRectScreen();
int sprintf(char *s, const char *fmt, ...);
void begin_render_pass_once(void);
void set_blend_mode(s32 a, s32 b);
#include "capcom/render_state.h" /* flSetRenderState */
void decode_ff_xor_message_string();
void *memcpy(void *dst, const void *src, u32 n);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* FILE 2 ONLY | include > collection_f2.h */
#ifndef COLLECTION_F2_H
#define COLLECTION_F2_H

#include "common.h"
#include "demoui.h"

/* DEMO.BIN, File 2 only: the declarations the Collection menu's files (collection_f2.c, collection_subtitles_f2.c and
   collection_unlocks_f2.c) share. */

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void set_font_square_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
void load_font_and_start_text_list(u32 mode);
void unregister_render_callback(void (*fn)(void));
s32 Collection_IsFlagSet(s32 row, s32 n);
void start_message_queue(void);
void *memset(void *p, s32 c, u32 n);
s32 rescache_lookup_current(s32 id);
s32 Sprite2D_DrawTexRectScreen();
int sprintf(char *s, const char *fmt, ...);
void begin_render_pass_once(void);
void set_blend_mode(s32 a, s32 b);
#include "capcom/render_state.h" /* flSetRenderState */
void decode_ff_xor_message_string();
void *memcpy(void *dst, const void *src, u32 n);

#endif

#else
#ifndef COLLECTION_F2_H
#define COLLECTION_F2_H

#include "common.h"
#include "demoui.h"

/* DEMO.BIN, File 2 only: the declarations the Collection menu's files (collection_f2.c, collection_subtitles_f2.c and
   collection_unlocks_f2.c) share. */

s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void set_font_square_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_palette_index(s32 a);
void set_active_font_packed_rgba(u32 color);
void draw_text_at_cursor(char *s);
void load_font_and_start_text_list(s32 mode);
void unregister_render_callback(void (*fn)(void));
s32 Collection_IsFlagSet(s32 row, s32 n);
void start_message_queue(void);
void *memset(void *p, s32 c, u32 n);
s32 rescache_lookup_current(s32 id);
s32 Sprite2D_DrawTexRectScreen();
int sprintf(char *s, const char *fmt, ...);
void begin_render_pass_once(void);
void set_blend_mode(s32 a, s32 b);
void flSetRenderState(s32 cmd, u32 arg);
void decode_ff_xor_message_string(char *s, char *out);
void *memcpy(void *dst, const void *src, u32 n);

#endif

#endif
