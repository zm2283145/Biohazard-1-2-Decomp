/* BOTH GAMES | include > countdown_and_sprites_decls.h */
#ifndef COUNTDOWN_AND_SPRITES_DECLS_H
#define COUNTDOWN_AND_SPRITES_DECLS_H

#include "common.h"
#include "sprite2d.h"
#include "netwk_cnfwork.h"
#include "netwk_browser.h"

/* The lobby's textured rectangles (Sprite2D, sprite2d.h). */
void emit_scaled_sprite_with_depth(Sprite2D *s, s32 z);

extern char *gCountdownDigits;
extern u32 D_005E6BC0[]; /* the solid rectangle's packet header */
extern u32 D_005E6C00[]; /* the triangle's packet header */
void set_second_font_color(u32);
void set_font_glyph_sizes(u32 size, u32 height);
void set_active_font_draw_order_second_entry(s32);
void set_active_font_cursor_xy_second_entry(s32, s32);
void draw_formatted_default_font_text(char*, ...);
s32 flPS2psAddQueue(u32 *pkt);
#ifndef VERSION_F2
extern u32 gSpritePacketAlt[];        /* a second one */
#endif

/* Where the network settings' save keeps things in its buffer: the copy of the settings file it writes to the card,
   and the card icons it loads. */
#define NET_SAVE_FILE_COPY 0x20000
#define NET_SAVE_ICONS 0x40000

/* What the network settings' save to the memory card calls. */
extern u32 gMainLoadBuffer[];                 /* the main program's load buffer */
extern u8 CNFile[];
void Net_McWorkInit(void);
void dialog_open_set(s8 step, s8 message);
void dialog_close_set(s8 step);
s32 func_00593730();
void init_card_work(void);
void start_card_save(int data);
s32 run_card_job(void);
void save_net_settings(void *dst);
void start_card_check(void);
s32 step_card_check(void);
s32 net_shot_ok_ck(s32 unused);
s32 load_network_card_icon_asset(void *buf);
void McActCheckSet(void);
void create_modal_with_choice_cursor(s32, void *);
void request_modal_close_by_id_or_all_marker(s8);
extern s32 gOptionsWorkMemory[];
extern u32 D_0023C0D8;                /* the buffer the browser's save goes through */
s32 is_confirm_pressed(void);
s32 mc_bs_chg(s8 message);
void func_005D5B30(s32 v);
void do_nothing_b(void);

#endif
