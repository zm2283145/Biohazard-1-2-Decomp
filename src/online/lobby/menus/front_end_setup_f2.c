/* FILE 2 ONLY | online > lobby > menus > front_end_setup_f2.c */
/* NETWK.BIN, File 2: setting the online front end up and taking it down: its work, sound, palette and pictures, the
   connecting state, the way into the game start screen and the image heap. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_f2_screens.h"

s32 set_active_font_control_word_a0(s32);
s32 func_00561350();
s32 load_image_into_big_buffer();
extern s8 D_0062E64B[];
extern s8 f2_D_0062E23E[];
void func_005BB800(void);
s32 lobby_resolve_step_wrapper(void);
void arm_screen_state1_mode7(void);
void invoke_overlay_callbacks(void);
extern s8 D_0062E64A[];
extern s8 D_0062E237[];
s32 clr_eft_work();
s32 cpn_GetCNData();
s32 set_palette_entry_opaque(s32);
s32 register_unique_render_callback_up(s32 *);
s32 draw_status_sprite_three_passes();
s32 func_00540240();
s32 func_00542DD0();
s32 func_00542E90();
extern s32 draw_overlay_pool_and_avatars[];
s32 init_lobby_avatar_workspace();
s32 func_005491C0();
s32 func_00553450();
s32 func_0059A980();
s32 func_005BC9E0();
s32 FriendTimers_Fill();
s32 reset_net_session_state();
s32 ui_sound_play_b(s32, s32);
s32 func_00540080();
extern u8 D_0024B38C;
s32 load_lobby_dictionary_into_workspace(void);
void func_0059A740(s32, void *);
void func_005BE050(u8 *);
s32 func_00540500();
s32 release_scene_model_motion_caches_and_mode3_service_candidate();
s32 func_005BBB80();
s32 free_image_buffer();
s32 get_boot_state(void);
s32 flSetRenderState(s32, s32);
s32 admit_texture_palette_residency(s32, s32 *);
s32 rescache_lookup_current(s32);
extern s32 D_006357F0[];
extern s32 D_00635844[];
s32 draw_overlay_definition_chain_as_textured_or_solid_rectangles(s32 *);
s32 func_005499C0(s32 *);
s32 func_1BBD90();
extern u8 D_00696DD0[];
s32 Img_InitHeap();
s32 func_19D230(s32);
s32 func_19D390(u32);

/* Resets the screen's graphics and turns the font back on. */
void screen_gfx_reset(void) {
    func_00561350();
    load_image_into_big_buffer();
    set_active_font_control_word_a0(1);
}

/* Runs the connecting screen. */
void menu_state3_step(void) {
    s8 *w = (s8 *)D_0062E230;
    s32 r;

    f2_D_0062E23E[0] = 1;
    switch (D_0062E64B[0]) {
    case 0:
        func_005BB800();
        w[0x41B]++;
        break;
    case 1:
        r = lobby_resolve_step_wrapper();
        if (r < 0) {
            clear_overlay_callback_pool();
            arm_screen_state1_mode7();
        } else if (r != 0) {
            w[0x41A] = 0;
            w[0x41B] = 0;
            w[0x41C] = 0;
            w[0x41D] = 0;
            clear_overlay_callback_pool();
        }
        break;
    case 2:
        break;
    }
    invoke_overlay_callbacks();
}

/* Clears the online front end's two state flags. */
void FrontEnd_ClearFlags(void) {
    D_0062E64A[0] = 0;
    D_0062E64B[0] = 0;
}

/* Sets the online front end up from scratch: clears its work, sets up sound, palette, avatars and overlay callbacks, and installs draw_overlay_pool_and_avatars as the render callback. */
void FrontEnd_Setup(void) {
    *(s8 *)0x3137A0 = 0;
    memset(D_0062E230, 0, 0x79F4);
    func_00542DD0();
    ui_sound_play_b(0, 1);
    set_palette_entry_opaque(0);
    D_0062E237[0] = 1;
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    func_005491C0();
    draw_status_sprite_three_passes();
    func_00540240();
    reset_net_session_state();
    clr_eft_work();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    func_00553450();
    func_0059A980();
    func_00542E90();
    cpn_GetCNData();
    FriendTimers_Fill();
    func_005BC9E0();
}

/* Sets the online front end up again without reloading the lobby connection's data. */
void FrontEnd_Restart(void) {
    func_00540080();
    *(s8 *)0x3137A0 = 0;
    memset(D_0062E230, 0, 0x79F4);
    func_00542DD0();
    ui_sound_play_b(0, 1);
    set_palette_entry_opaque(0);
    D_0062E237[0] = 1;
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    func_005491C0();
    draw_status_sprite_three_passes();
    func_00540240();
    reset_net_session_state();
    clr_eft_work();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    func_00553450();
    func_0059A980();
    func_005BC9E0();
}

/* Loads the front end's picture, font and conversion dictionary, a step a frame. */
void FrontEnd_LoadAssets(void) {
    u8 *w = (u8 *)D_0062E230;
    s32 assets;

    switch (D_0062E64B[0]) {
    case 0:
        draw_status_sprite_three_passes();
        load_image_into_big_buffer();
        set_active_font_control_word_a0(1);
        ((s8 *)w)[0x41B]++;
        break;
    case 1:
        draw_status_sprite_three_passes();
        assets = load_lobby_dictionary_into_workspace();
        if (assets != 0) {
            func_0059A740(D_00313814[0] + 0x32100, (void *)assets);
        } else {
            func_0059A740(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + 0x550) = 0xE10;
        func_005BE050(w + 0x554);
        D_0024B38C = 0;
        break;
    }
}

/* Runs one frame of the lobby front end. */
s32 Lobby_RunFrontEnd(void) {
    return func_00540500();
}

/* Frees the lobby's pictures and effects and goes to the game start screen. */
void FrontEnd_OpenGameStart(void) {
    free_image_buffer();
    release_scene_model_motion_caches_and_mode3_service_candidate();
    clear_overlay_callback_pool();
    clr_eft_work();
    func_005BBB80();
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 5;
    *(s32 *)0x86BD9C = 0;
}

/* Returns the low byte of the main program's boot state. */
s32 read_boot_state_byte(void) {
    return get_boot_state() & 0xFF;
}

/* Looks the front end's picture up and makes it the current texture. */
void bind_front_end_picture(void) {
    s32 tex;

    tex = rescache_lookup_current(0x4100);
    if (tex != 0) {
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
    }
}

/* Does nothing. */
void unused_empty_step(void) {
}

/* Updates and draws the two overlay chains. */
void draw_two_overlay_chains(void) {
    func_005499C0(D_006357F0);
    func_005499C0(D_00635844);
    draw_overlay_definition_chain_as_textured_or_solid_rectangles(D_006357F0);
    draw_overlay_definition_chain_as_textured_or_solid_rectangles(D_00635844);
}

/* Returns the main program's boot state. */
s32 get_boot_state(void) {
    return func_1BBD90();
}

/* Clears the effect work. */
void Effect_ClearWork(void) {
    clr_eft_work();
}

/* Goes to the screen that reloads the lobby page, at its first step. */
void LobbyPage_RequestReload(void) {
    D_0062E64A[0] = 10;
    memset(D_00696DD0, 0, 0xC);
}

/* Initializes the image heap. */
void ImageHeap_Init(void) {
    Img_InitHeap();
}

/* Frees a texture: both its halves when it has two. */
void gs_free_texture_handle(s32 handle) {
    u32 high;

    func_19D230(handle & 0xFFFF);
    high = (u32)(handle & 0xFFFF0000) >> 0x10;
    if (high != 0) {
        func_19D390(high);
    }
}
