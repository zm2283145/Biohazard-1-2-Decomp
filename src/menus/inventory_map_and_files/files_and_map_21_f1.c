/* FILE 1 ONLY | menus > inventory map and files > files_and_map_21_f1.c */
/* GAME.BIN (File 1 only): the in-game UI page render callback and the three file-local page drawers above it. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"

#ifdef NON_MATCHING /* registered_ui_render_callback_acquire: 43 words differ
                       (the original leaves the delay slots after its four resource tests empty); 9 attempts. The three
                       drawers are static copies: they are linked from the shared page code, and this draft inlines
                       them. */
extern u8 D_00720BE4[];
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EBC[];
extern s32 D_00723EC0[];
extern u8 D_00723F9E[];
extern u8 D_006FF560[];
extern u8 *D_0023BFBC;
extern s8 D_0048BF88[];
extern s8 D_0048BF60[];

s32 count_cbyte_ui_descriptors(u8 *d);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(u8 *d, s32 n, s32 x);
void flSetRenderState(s32 a, s32 b);
void publish_combined_render_mode(s32 a, s32 b);
void func_006B60E0(void);
void func_006B8670(void);
void func_006B66F0(void);
void func_006B7020(s32 a, u8 b);
void func_006B72D0(s32 a, u8 b);
void draw_options_screen(void);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);
void emit_full_viewport_color_packet(s32 a, s32 b);
void tick_item_message_background_and_enqueue_selected_packet_candidate(u8 *w);
void Loading_Request(void);

/* Draws the interface's sprites and solid rectangles from a table and sets the render mode for what follows. */
static void func_006B92B0(void) {
    s32 n = count_cbyte_ui_descriptors(D_006FF560);

    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_006FF560, n, -1);
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}

/* Draws the interface page picked by a page number, then its border rectangles, and sets the render mode. */
static void func_006B9300(void) {
    switch (D_00723F9E[0]) {
    case 0:
        func_006B60E0();
        break;
    case 1:
        func_006B8670();
        break;
    case 2:
        func_006B66F0();
        break;
    }
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}

/* Sets the render state, draws the full-viewport background and the item message background packet. */
static void func_006B9390(void) {
    flSetRenderState(0x6C, 1);
    emit_full_viewport_color_packet(0, 0);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    tick_item_message_background_and_enqueue_selected_packet_candidate(D_0023BFBC);
    flSetRenderState(0x6C, 1);
    Loading_Request();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
}

void registered_ui_render_callback_acquire(void) {
    if (D_00720BE4[0] != 5) {
        func_006B9390();
    }
    D_00723EB4[0] = rescache_lookup_current(0x2600);
    D_00723EB8[0] = rescache_lookup_current(0x2601);
    D_00723EBC[0] = rescache_lookup_current(0x2602);
    D_00723EC0[0] = rescache_lookup_current(0x2603);
    if (D_00723EB4[0] != 0 && D_00723EB8[0] != 0 && D_00723EBC[0] != 0) {
        if (D_00723EC0[0] == 0) {
            return;
        }
        switch (D_00720BE4[0]) {
        case 1:
            func_006B9300();
            return;
        case 2:
            func_006B72D0(2, D_00720BE4[0]);
            return;
        case 4:
            draw_options_screen();
            return;
        case 5:
            func_006B92B0();
            return;
        default:
            if (D_0048BF88[0] == 0 && D_0048BF60[0] == 2) {
                func_006B7020(2, D_00720BE4[0]);
            }
            break;
        }
    }
}
#endif
