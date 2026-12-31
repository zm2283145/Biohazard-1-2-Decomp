/* FILE 2 ONLY | online > lobby > menus > front_end_setup_f2.c */
/* NETWK.BIN, File 2: setting the online front end up and taking it down: its work, sound, palette and pictures, the
   connecting state, the way into the game start screen and the image heap. */
#include "common.h"
#include "options.h"
#include "netwk_ver.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_f2_screens.h"

s32 set_active_font_render_flag(s32);
s32 close_browser_and_restore_font();
s32 load_eighth_font_into_own_block();
extern s8 gLobbyScreenStep[];
extern s8 f2_D_0062E23E[];
void LobbyConnect_Reset(void);
s32 poll_lobby_connect(void);
void arm_screen_state1_mode7(void);
void invoke_overlay_callbacks(void);
extern s8 gLobbyScreen[];
extern s8 D_0062E237[];
void clear_frame_callbacks(void);
s32 cpn_GetCNData();
void set_background_colour(s32 i);
s32 register_unique_render_callback_up(s32 *);
void Loading_DrawPictureThrice(void);
s32 Lobby_LoadFontAndDictionary();
s32 FrontEnd_ClearFade();
s32 func_00542E90();
extern s32 draw_overlay_pool_and_avatars[];
s32 init_lobby_avatar_workspace();
s32 Menu_SetUpBackdropWidgets();
#ifdef VERSION_F2_PAL
void Lobby_InitKeyboard(s32);
void Frame_RunSystemFrames(s32);
#else
void Lobby_InitKeyboard(void);
#endif
s32 func_0059A980();
s32 AccountScreens_Restart();
s32 FriendTimers_Fill();
s32 reset_net_session_state();
void fade_screen_out(s32 id, s32 a1);
s32 func_00540080();
extern u8 D_0024B38C;
s32 load_lobby_dictionary_into_workspace(void);
void AskRom_SetDictionary(s32, void *);
void Lobby_GetTimeLimit(u8 *);
s32 func_00540500();
s32 release_scene_model_motion_caches_and_mode3_service_candidate();
s32 LobbyConnect_ResetRetries();
s32 free_image_buffer();
s32 get_boot_state(void);
void flSetRenderState(s32 cmd, u32 arg);
s32 flReloadTexture(s32, s32 *);
s32 rescache_lookup_current(s32);
extern s32 D_006357F0[];
extern s32 D_00635844[];
void draw_overlay_rectangles();
s32 func_005499C0(s32 *);
s32 func_1BBD90();
extern u8 D_00696DD0[];
s32 Img_InitHeap();
s32 flReleaseTextureHandle_NOWAITDMA(u32 handle);
s32 flReleasePaletteHandle_NOWAITDMA(u32);

/* Resets the screen's graphics and turns the font back on.
   File 2 only. */
void Screen_GfxReset(void) {
    close_browser_and_restore_font();
    load_eighth_font_into_own_block();
    set_active_font_render_flag(1);
}

/* Runs the connecting screen.
   File 2 only. */
void menu_state3_step(void) {
    s8 *w = (s8 *)gNetFront;
    s32 r;

    f2_D_0062E23E[0] = 1;
    switch (gLobbyScreenStep[0]) {
    case 0:
        LobbyConnect_Reset();
        w[0x41B]++;
        break;
    case 1:
        r = poll_lobby_connect();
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

/* Clears the online front end's two state flags.
   File 2 only. */
void FrontEnd_ClearFlags(void) {
    gLobbyScreen[0] = 0;
    gLobbyScreenStep[0] = 0;
}

/* Sets the online front end up from scratch: clears its work, sets up sound, palette, avatars and overlay callbacks, and installs draw_overlay_pool_and_avatars as the render callback.
   File 2 only. */
void FrontEnd_Setup(void) {
    *(s8 *)F2_REG(0x3137A0, 0x300940, 0x343560) = 0;
    memset(gNetFront, 0, F2_REG(0x79F4, 0x63A4, 0x54DC));
    FrontEnd_ClearFade();
    fade_screen_out(0, 1);
    set_background_colour(0);
    D_0062E237[0] = 1;
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    Menu_SetUpBackdropWidgets();
    Loading_DrawPictureThrice();
    Lobby_LoadFontAndDictionary();
    reset_net_session_state();
#if defined(NETFRONT_REGIONAL)
    { void FrontTexts_Setup(void); FrontTexts_Setup(); }
#endif
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
#ifdef VERSION_F2_PAL
    Lobby_InitKeyboard((s8)gOptions.language);
#else
    Lobby_InitKeyboard();
#endif
    func_0059A980();
    func_00542E90();
    cpn_GetCNData();
    FriendTimers_Fill();
    AccountScreens_Restart();
}

/* Sets the online front end up again without reloading the lobby connection's data.
   File 2 only. */
void FrontEnd_Restart(void) {
    func_00540080();
    *(s8 *)F2_REG(0x3137A0, 0x300940, 0x343560) = 0;
    memset(gNetFront, 0, F2_REG(0x79F4, 0x63A4, 0x54DC));
#if defined(NETFRONT_REGIONAL)
    { void FrontTexts_Setup(void); FrontTexts_Setup(); }
#endif
    FrontEnd_ClearFade();
    fade_screen_out(0, 1);
    set_background_colour(0);
    D_0062E237[0] = 1;
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    Menu_SetUpBackdropWidgets();
    Loading_DrawPictureThrice();
    Lobby_LoadFontAndDictionary();
    reset_net_session_state();
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
#ifdef VERSION_F2_PAL
    Lobby_InitKeyboard((s8)gOptions.language);
#else
    Lobby_InitKeyboard();
#endif
    func_0059A980();
    AccountScreens_Restart();
#if defined(NETFRONT_REGIONAL)
    gLobbyScreen[0] = 0;
    gLobbyScreenStep[0] = 0;
#endif
}

/* Loads the front end's picture, font and conversion dictionary, a step a frame.
   File 2 only. */
void FrontEnd_LoadAssets(void) {
    u8 *w = (u8 *)gNetFront;
    s32 assets;

    switch (gLobbyScreenStep[0]) {
    case 0:
        Loading_DrawPictureThrice();
        load_eighth_font_into_own_block();
        set_active_font_render_flag(1);
        ((s8 *)w)[0x41B]++;
        break;
    case 1:
#ifndef VERSION_F2_PAL
        Loading_DrawPictureThrice();
        assets = load_lobby_dictionary_into_workspace();
        if (assets != 0) {
            AskRom_SetDictionary(D_00313814[0] + F2_WEST(0x32100, 0x38000), (void *)assets);
        } else {
            AskRom_SetDictionary(0, 0);
        }
#endif
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + NF2(0x550)) = 0xE10;
        Lobby_GetTimeLimit(w + NF2(0x554));
        D_0024B38C = 0;
        break;
    }
}

/* Runs one frame of the lobby front end.
   File 2 only. */
#if defined(NETFRONT_REGIONAL)
/* the US and PAL discs hold the session socket's lock for the frame */
void Lobby_RunFrontEnd(void) {
    void SessionSocket_LockIfRunning(void);
    void SessionSocket_UnlockIfRunning(void);

    SessionSocket_LockIfRunning();
    func_00540500();
    SessionSocket_UnlockIfRunning();
}
#else
s32 Lobby_RunFrontEnd(void) {
    return func_00540500();
}
#endif

/* Frees the lobby's pictures and effects and goes to the game start screen.
   File 2 only. */
void FrontEnd_OpenGameStart(void) {
    free_image_buffer();
    release_scene_model_motion_caches_and_mode3_service_candidate();
    clear_overlay_callback_pool();
    clear_frame_callbacks();
    LobbyConnect_ResetRetries();
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 5;
    *(s32 *)F2_REG(0x86BD9C, 0x8AB05C, 0x874F7C) = 0;
}

/* Returns the low byte of the main program's boot state.
   File 2 only. */
s32 read_boot_state_byte(void) {
    return get_boot_state() & 0xFF;
}

/* Looks the front end's picture up and makes it the current texture.
   File 2 only. */

/* Does nothing.
   File 2 only. */

/* Updates and draws the two overlay chains.
   File 2 only. */
void draw_two_overlay_chains(void) {
    func_005499C0(D_006357F0);
    func_005499C0(D_00635844);
    draw_overlay_rectangles(D_006357F0);
    draw_overlay_rectangles(D_00635844);
}

/* Returns the main program's boot state.
   File 2 only. */
s32 get_boot_state(void) {
    return func_1BBD90();
}

/* Clears the effect work.
   File 2 only. */
void Effect_ClearWork(void) {
#ifdef VERSION_F2_PAL
    Frame_RunSystemFrames(3);
#endif
#if defined(NETFRONT_REGIONAL)
    { void free_image_buffer(void); free_image_buffer(); }
#endif
    clear_frame_callbacks();
}

/* Goes to the screen that reloads the lobby page, at its first step.
   File 2 only. */
void LobbyPage_RequestReload(void) {
    gLobbyScreen[0] = 10;
    memset(D_00696DD0, 0, 0xC);
}

/* Initializes the image heap.
   File 2 only. */
void ImageHeap_Init(void) {
    Img_InitHeap();
}

/* Frees a texture: both its halves when it has two.
   File 2 only. */
void gs_free_texture_handle(s32 handle) {
    u32 high;

    flReleaseTextureHandle_NOWAITDMA(handle & 0xFFFF);
    high = (u32)(handle & 0xFFFF0000) >> 0x10;
    if (high != 0) {
        flReleasePaletteHandle_NOWAITDMA(high);
    }
}

void SoftkeyTextureSet(void) {
    s32 tex;

    tex = rescache_lookup_current(0x4100);
    if (tex != 0) {
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
    }
}
