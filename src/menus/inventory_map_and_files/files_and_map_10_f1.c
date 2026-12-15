/* FILE 1 ONLY | menus > inventory map and files > files_and_map_10_f1.c */
/* GAME.BIN (File 1 only): actor ticks, effect jobs and the obtained-item and UI messages from 0x64A530 to 0x6AD3A0 (run 10) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "game.h"
typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 color;
} ScreenRect;
void flSetRenderState(s32 a, s32 b);
void publish_combined_render_mode(s32 a, s32 b);
void net_flps0004(ScreenRect *r);
extern u8 D_00720890[];
extern u8 D_0070DC78[];
s32 func_006AAFC0(s32 id);
u8 *get_default_character_name_unchecked(u8 id);
u8 *get_alternate_character_name(s32 id);
u8 *get_inventory_action_help_text_unchecked(s32 id);
u8 *strcpy(u8 *d, u8 *s);
s32 sprintf(u8 *buf, u8 *fmt, ...);
s32 strlen(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *f);

/* Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen. */
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void) {
    ScreenRect r;

    flSetRenderState(0x6C, 0);
    publish_combined_render_mode(4, 5);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x10;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0;
    r.y0 = 0x1B0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x10;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    r.x0 = 0x270;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    net_flps0004(&r);
    flSetRenderState(0x6C, 1);
}

/* Shows the local player's character name and an inventory help text (0x13, or 0x16 when the flag is set) as a
   centred message. */
void func_006AD3A0(u8 *o, u8 mode) {
    u8 name[0x40];
    u16 sel = FIELD(o, u16, 0xBB4);
    s32 id;
    s32 x;
    s32 len;

    if (sel == 0) {
        strcpy(name, get_default_character_name_unchecked(o[0xB98]));
    } else {
        id = func_006AAFC0(sel - 1);
        if (id >= 0) {
            strcpy(name, get_alternate_character_name(id));
        } else {
            name[0] = 0;
        }
    }
    if (mode == 0) {
        sprintf(D_00720890, D_0070DC78, name, get_inventory_action_help_text_unchecked(0x13));
    } else {
        sprintf(D_00720890, D_0070DC78, name, get_inventory_action_help_text_unchecked(0x16));
    }
    len = strlen(D_00720890);
    x = (0x280 - len * 10) / 2;
    create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720890);
}
