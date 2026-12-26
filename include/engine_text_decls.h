#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > engine_text_decls.h */
#ifndef ENGINE_TEXT_DECLS_H
#define ENGINE_TEXT_DECLS_H

#include "common.h"
#include "drawlist.h"

u32 * append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
void apply_color_tag_palette(u8 *tag);
void begin_immediate_text_list(void);
s32 classify_font_char_span(u8 *s);
void clear_text_queue_and_unregister(void);
char * copy_angle_tag_contents(char *s, char *tag);
char * copy_font_char_run(char *s, char *out);
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha);
s32 * create_resource_message_lines(s32 id);
void deactivate_queued_messages_by_text(u8 *t);
char * decode_event_list_text(s32 file, s32 item);
void draw_debug_text(const char *str);
s32 draw_expanded_glyphs_with_shadow(char *s, s32 buf, s32 vertical);
void draw_formatted_default_font_text(const char *fmt, ...);
void draw_message_line_list(char **line, s32 x, s32 y);
void draw_queued_messages(void);
s32 draw_tagged_text_line(s32 x, s32 y, char *s, s32 max);
void draw_text_no_shadow(char *s);
void func_001B2C70(void);
void func_001B2C80(void);
s32 func_001B5ED0(void);
void Font_SetSlotColours(void);
void Font_SetHalfType(void);
void Font_DoNothing(void);
void Font_EndText(void);
void func_001B5F30(void);
char * func_001C1EC0(s32 n);
char * func_001C1EF0(s32 n);
s32 get_item_use_rejection_text_unchecked(s32 i);
char * get_language_text(s32 n);
s32 is_glyph_in_range(DrawList *dl, u32 glyph);
void load_eighth_font_into_own_block(void);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
s32 measure_text_width(const u8 *s);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_draw_order_second_entry(s32 z);
void set_active_font_no_shadow(s32 v);
void set_active_font_render_flag(s32 v);
void set_font_glyph_sizes(u32 size, u32 height);
void set_second_font_clut(s32 clut);
void set_second_font_color(u32 color);
void set_up_main_list_in_own_memory(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp);
s32 utf82unicode(const u8** str);

#endif
#else
/* BOTH GAMES | include > engine_text_decls.h */
#ifndef ENGINE_TEXT_DECLS_H
#define ENGINE_TEXT_DECLS_H

#include "common.h"
#include "drawlist.h"

u32 * append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
void apply_color_tag_palette(u8 *tag);
void begin_immediate_text_list(void);
s32 classify_font_char_span(u8 *s);
void clear_text_queue_and_unregister(void);
char * copy_angle_tag_contents(char *s, char *tag);
char * copy_font_char_run(char *s, char *out);
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha);
s32 * create_resource_message_lines(s32 id);
void deactivate_queued_messages_by_text(u8 *t);
char * decode_event_list_text(s32 file, s32 item);
void draw_debug_text(const char *str);
s32 draw_expanded_glyphs_with_shadow(char *s, s32 buf, s32 vertical);
void draw_formatted_default_font_text(const char *fmt, ...);
void draw_message_line_list(char **line, s32 x, s32 y);
void draw_queued_messages(void);
s32 draw_tagged_text_line(s32 x, s32 y, char *s, s32 max);
void draw_text_no_shadow(char *s);
void func_001B2C70(void);
void func_001B2C80(void);
s32 func_001B5ED0(void);
void func_001B5EF0(void);
void func_001B5F00(void);
void func_001B5F10(void);
void func_001B5F20(void);
void func_001B5F30(void);
char * func_001C1EC0(s32 n);
char * func_001C1EF0(s32 n);
s32 get_item_use_rejection_text_unchecked(s32 i);
char * get_language_text(s32 n);
s32 is_glyph_in_range(DrawList *dl, u32 glyph);
void load_eighth_font_into_own_block(void);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
s32 measure_text_width(const u8 *s);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_draw_order_second_entry(s32 z);
void set_active_font_no_shadow(s32 v);
void set_active_font_render_flag(s32 v);
void set_font_glyph_sizes(u32 size, u32 height);
void set_second_font_clut(s32 clut);
void set_second_font_color(u32 color);
void set_up_main_list_in_own_memory(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp);
s32 utf82unicode(const u8** str);

#endif
#endif
