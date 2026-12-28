/* FILE 2 ONLY | online > lobby > talking to the server > cnf_work_f2.c */
/* NETWK.BIN, File 2: the steps of File 2's network front end, which reads the network settings from the memory card,
 * asks before joining, connects, passes the DNAS check, opens KDDI's start page and then runs the lobby. Its work is
 * net_common_w, reached through gNetCnfWork; work.mode picks the step. Start at CnfWork_Start; the mode runner
 * (NetFront_RunModes) runs one mode a frame and moves to the next. */
#include "netwk_cnfwork.h"
#include "actor_step.h"
#include "mcjob.h"
#include "online_connection_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "capcom/lobby_f.h"
#include "collection_f2.h"
#include "cri/string_2.h"
#include "netwk_ext_decls.h"
#include "web_pages.h"
#include "cnf_work_f2_externs.h"
#include "cnf_work_f2_decls.h"
#include "capcom/browser.h"
#include "capcom/net_save.h"
#include "netwk_ver.h"

#define NET_CNF_FILE_SIZE NET_SAVE_SIZE

void CnfWork_SetupCardJob(s32);
s32 CnfWork_RunCardJob(void);
void CnfWork_Draw(void);
s32 load_network_card_icon_asset(void *buf);
void CnfWork_DrawBackground(void);
s32 CnfWork_ShowConnectError(void);
void CnfWork_CopyOutSettings(void);
s32 CnfWork_TakeReadSettings(void);

u8 f2_D_005E5730[32] = {
    0, 0, 0, 0, 128, 2, 192, 1, 255, 255, 255, 255,
    0, 0, 0, 0, 0, 2, 192, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

char D_005FCFC0[32] = "\203\112\203\176\201\133\203\206\201\105\203\162\203\137\203\223";

char f2_D_005FCFE0[48] = "https://www01.kddi-mmbb.jp/00000010/CRS-top.jsp";

/* Points the work at net_common_w, then clears it, sets it up and runs its page.
   File 2 only. */
void CnfWork_Start(void) {
    gNetCnfWork = &net_common_w;
    switch (gNetCnfWork->screensStep) {
    case 0:
        start_net_screens();
        gNetCnfWork->screensStep++;
        break;
    case 1:
        if (NetFront_RunModes() != 0) {
            gNetCnfWork->screensStep++;
        }
        break;
    case 2:
        Net_ReturnToFrontEnd();
        break;
    }
}

/* Switches the work to a new mode, step 0. Static: only this file calls it, and the mode runner's code relies on it
   leaving a0 alone.
   File 2 only. */
static void CnfWork_SetMode(u8 mode) {
    gNetCnfWork->mode = mode;
    gNetCnfWork->step = 0;
}

#pragma push
#pragma optimization_level 4
/* Draws the two scrolling layers of the background texture, each moved on and wrapped at 512.
   File 2 only. */
/* match: only at -O4 is the work pointer for each wrap in v0 */
void CnfWork_DrawBackground(void) {
    s32 tex = gNetCnfWork->tex[0];

    if (tex != 0) {
        gNetCnfWork->scroll0 += D_00249198;
        if (gNetCnfWork->scroll0 >= 512.0f) {
            gNetCnfWork->scroll0 -= 512.0f;
        }
        gNetCnfWork->scroll1 += D_002491EC;
        if (gNetCnfWork->scroll1 >= 512.0f) {
            gNetCnfWork->scroll1 -= 512.0f;
        }
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Prim_ScrollSprite((Sprite *)f2_D_005E5730, gNetCnfWork->scroll0);
        Prim_ScrollSprite((Sprite *)f2_D_005E5730, gNetCnfWork->scroll1);
    }
}
#pragma pop

/* The front end's draw callback, set while its pages are up: draws the scrolling background while scrollBgOn is
   set, and the menu text (Net_trans_set) unless bit 1 of unkE is set.
   File 2 only. */
void CnfWork_Draw(void) {
    /* the US and PAL discs test the word after scrollBgOn */
    if (F2_WEST(gNetCnfWork->scrollBgOn, *(s32 *)gNetCnfWork->unk158) != 0) {
        CnfWork_DrawBackground();
    }
    if (!(gNetCnfWork->unkE & 2)) {
        Net_trans_set(0);
    }
}

/* The front end's mode runner (File 2), one mode a frame: runs the start, the first page, the card read, the network
   menu, joining, the connection, the network start and the lobby, and moves to the next mode as each ends. Returns 1
   once a closing mode (0x28, 0x2A or 0x2B) has finished, else 0.
   File 2 only. */
s32 NetFront_RunModes(void) {
    switch (gNetCnfWork->mode) {
    case 0:
        if (NetFront_ModeStart() != 0) {
            CnfWork_SetMode(1);
            D_006AE378[0] = 1;
        }
        break;
    case 1:
        D_006AE378[0] = 1;
        switch (CnfWork_AskFirstPage()) {
        case 0:
            break;
        case 1:
            CnfWork_SetMode(2);
            break;
        default:
            CnfWork_SetMode(0x2B);
            break;
        }
        break;
    case 2:
        D_006AE378[0] = 1;
        switch (CnfWork_ReadCard()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unkC = 1;
            gNetCnfWork->unk11 = 0;
            if (D_00360701[0] == 0) {
                gNetCnfWork->cursor = 0;
            } else {
                gNetCnfWork->cursor = 1;
            }
            CnfWork_SetMode(4);
            break;
        default:
            CnfWork_SetMode(0x2B);
            break;
        }
        break;
    case 3:
        goto quit;
    case 4:
        D_006AE378[0] = 1;
        switch (NetMenu_Run()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(5);
            break;
        case 2:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(0x1A);
            break;
        case 3:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(8);
            break;
        default:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(0x2A);
            break;
        }
        break;
    case 5:
        D_006AE378[0] = 1;
        switch (run_join_yes_no()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unkE = 3;
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(6);
            break;
        default:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(4);
            if (gNetCnfWork->unk10 == 0) {
                gNetCnfWork->cursor = 0;
            } else {
                gNetCnfWork->cursor = 1;
            }
            break;
        }
        break;
    case 6:
        D_006AE378[0] = 1;
        switch (func_005CA3D0()) {
        case 0:
            break;
        case 1:
            set_active_font_render_flag(0);
            gNetCnfWork->unk11 = 1;
            gNetCnfWork->unkE = 0;
            CnfWork_SetMode(7);
            break;
        default:
            set_active_font_render_flag(0);
            gNetCnfWork->unk11 = 1;
            gNetCnfWork->unkE = 0;
            CnfWork_SetMode(4);
            break;
        }
        break;
    case 7:
        D_006AE378[0] = 1;
        switch (CnfWork_Connect()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(0x1F);
            break;
        default:
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(4);
            break;
        }
        break;
    case 8:
        D_006AE378[0] = 1;
        switch (NetMenu_EraseLogin()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(4);
            if (gNetCnfWork->unk10 == 0) {
                gNetCnfWork->cursor = 0;
            } else {
                gNetCnfWork->cursor = 1;
            }
            break;
        default:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(4);
            gNetCnfWork->cursor = 2;
            break;
        }
        break;
    case 0x1A:
        D_006AE378[0] = 1;
        switch (func_005CA660()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 0;
            CnfWork_SetMode(5);
            break;
        default:
            goto quit;
        }
        break;
    case 0x1F:
        D_006AE378[0] = 1;
        if (run_network_start_steps() != 0) {
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(0x21);
        }
        break;
    case 0x21:
        D_006AE378[0] = 1;
        switch (NetSetup_DnasF2()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(0x23);
            break;
        default:
            gNetCnfWork->unk11 = 1;
            if (disabled_feature_query_zero(0xD) != 0) {
                CnfWork_SetMode(0x23);
            } else {
                CnfWork_SetMode(0x28);
            }
            break;
        }
        break;
    case 0x23:
        D_006AE378[0] = 0;
        switch (CnfWork_OpenStartPage()) {
        case 0:
            break;
        case 1:
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(0x25);
            break;
        default:
            gNetCnfWork->unk11 = 1;
            CnfWork_SetMode(0x28);
            break;
        }
        break;
    case 0x25:
        D_006AE378[0] = 0;
        switch (CnfWork_RunLobby()) {
        case 0:
            break;
        case 1:
            unregister_render_callback(CnfWork_Draw);
            stop_three_stream_channels();
            CnfWork_SetMode(0x27);
            break;
        default:
            CnfWork_SetMode(0x28);
            break;
        }
        break;
    case 0x28:
    case 0x2A:
    case 0x2B:
        if (NetFront_ModeLeave() != 0) {
            return 1;
        }
        break;
    }
    if (!(gNetCnfWork->unkE & 1)) {
        Net_work_move(0);
    }
    return 0;
quit:
    /* match: mode 3 and a failed mode 0x1A leave through their own return, after the main one */
    return 0;
}

/* Mode 0, the start: waits for the network screens to be ready, clears the front end's results and puts in the
   default name (D_005FCFC0) if the name is empty; 1 when done, and the front end goes on to mode 1.
   File 2 only. */
s32 NetFront_ModeStart(void) {
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        gNetCnfWork->unk11 = 1;
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            gNetCnfWork->step++;
        }
        break;
    case 2:
        gNetCnfWork->sub = 0;
        gNetCnfWork->unk3 = 0;
        gNetCnfWork->unk12 = 0;
        gNetCnfWork->unk28 = 0;
        gNetCnfWork->unk15 = 0;
        gNetCnfWork->unkC = 0;
        gNetCnfWork->unkC = 0;
#if defined(NETFRONT_REGIONAL)
        {
            /* a word the US and PAL discs keep after gNetCnfWork; what it holds is not known */
            extern s32 D_us_006E9458;

            D_us_006E9458 = 0;
        }
#endif
        if (gNetCnfWork->unk88[0] == 0) {
            memset(gNetCnfWork->unk88, 0, sizeof(gNetCnfWork->unk88));
            sprintf(gNetCnfWork->unk88, D_005FCFC0);
        }
        Net_work_init_all();
        Net_setBGcolor(0);
        Lobby_PlayMusic();
        return 1;
    }
    return 0;
}

/* Mode 1: opens the first yes/no page (message 0x37) and waits; 1 when the player says yes (the front end goes on to
   read the memory card, mode 2), -1 when they cancel (it leaves, mode 0x2B).
   File 2 only. */
s32 CnfWork_AskFirstPage(void) {
    s32 r = 0;

    switch (gNetCnfWork->step) {
    case 0:
        AreaFade_Start(0xA);
        gNetCnfWork->step++;
        Ncm_spr_BG_set();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        gNetCnfWork->wait = 0xA;
        register_unique_render_callback_up(CnfWork_Draw);
        break;
    case 1:
        if (--gNetCnfWork->wait == 0) {
            Ncm_spr_SVAE_GAME_set(0xA);
            gNetCnfWork->step++;
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x37);
        Ncm_mssage_disp_req(1);
        Ncm_menu_disp_req(3);
        if (is_confirm_pressed() != 0) {
            gNetCnfWork->step = 3;
            gNetCnfWork->timer = 0xF;
            Ncm_spr_kill(0x10000, 3);
        } else if (is_cancel_pressed() != 0) {
            gNetCnfWork->step = 0xA;
            gNetCnfWork->timer = 1;
            Ncm_spr_kill(0x10000, 0xA);
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x37);
        if (--gNetCnfWork->timer != 0) {
            break;
        }
        gNetCnfWork->step++;
        /* fallthrough */
    case 4:
        r = 1;
        break;
    case 10:
        r = -1;
        break;
    }
    return r;
}

/* Mode 2: after a short wait, reads and checks the network settings file on the memory card (CnfWork_SetupCardJob, then
   CnfWork_RunCardJob each frame until it stops). 1 when that worked, so the front end goes on to its menu (mode 4); -1
   when unk180 reports a failure, and it leaves (mode 0x2B).
   File 2 only. */
s32 CnfWork_ReadCard(void) {
    s32 r = 0;
    u8 *step;
    u8 *p;

    Ncm_mssage_disp_req(0x38);
    step = &gNetCnfWork->step;
    switch (*step) {
    case 0:
        if (gNetCnfWork->timer == 0) {
            (*step)++;
            gNetCnfWork->sub = 0;
            gNetCnfWork->wait = 0xA;
        } else {
            gNetCnfWork->timer--;
        }
        break;
    case 1:
        if (gNetCnfWork->wait > 0) {
            gNetCnfWork->wait--;
        } else {
            p = &gNetCnfWork->sub;
            switch (*p) {
            case 0:
                (*p)++;
                gNetCnfWork->cursor = 0;
                gNetCnfWork->unkA = 0;
                CnfWork_SetupCardJob(0);
                break;
            case 1:
                if (CnfWork_RunCardJob() == 0) {
                    r = -1;
                    if (gNetCnfWork->unk180 == 0) {
                        r = 1;
                    }
                    gNetCnfWork->step = 0;
                    gNetCnfWork->timer = 0xA;
                    Net_work_init_all();
                    Ncm_spr_kill_all();
                }
                break;
            }
        }
        break;
    }
    Ncm_mssage_disp_req(gNetCnfWork->cardMsg);
    return r;
}

/* Mode 6, after the player chose to join: starts the yes/no screen with unk10 (set_yn_font) and
   waits for its answer. 1 (answer 1 or 2; 2 also sets unk28) goes on to connect (mode 7); -1 goes back to the menu
   (mode 4).
   File 2 only. */
s32 func_005CA3D0(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_fade_kill();
        break;
    case 1:
        (*step)++;
        set_yn_font(gNetCnfWork->unk10);
        break;
    case 2:
        switch (run_settings_screens()) {
        case 0:
            break;
        case 2:
            gNetCnfWork->unk28 = 1;
            /* fallthrough */
        case 1:
            gNetCnfWork->step = 3;
            break;
        case -1:
            gNetCnfWork->step = 4;
            break;
        }
        break;
    case 3:
        r = 1;
        break;
    case 4:
        r = -1;
        break;
    }
    return r;
}

/* Mode 7: connects to the network (the same steps as File 1's connect_to_network). 1 when connected, so the front end
   goes on to the DNAS check (mode 0x1F); when the connection fails it shows the error page
   (CnfWork_ShowConnectError) and returns -1, back to the menu (mode 4).
   File 2 only. */
s32 CnfWork_Connect(void) {
    s32 r = 0;
    s32 state;

    switch (gNetCnfWork->step) {
    case 0:
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        Ncm_spr_PRG_BAR_set();
        Ncm_spr_set_diarog_b();
        gNetCnfWork->timer = 0;
        gNetCnfWork->step++;
        break;
    case 1:
        if (gMenuPadHeld[0] & 0x8000) {
            D_0031F866[0] += 2;
        } else {
            D_0031F866[0] = 0;
        }
        state = InetConnectAll();
        gNetCnfWork->timer = D_0031F86D[0];
        switch (state) {
        case 2:
            gNetCnfWork->step++;
            break;
        case 4:
            gNetCnfWork->step = 3;
            gNetCnfWork->sub = 0;
            break;
        }
        r = 0;
        break;
    case 2:
        Ncm_spr_kill_all();
        r = 1;
        break;
    case 3:
        if (CnfWork_ShowConnectError() != 0) {
            gNetCnfWork->step++;
        }
        break;
    case 4:
        Ncm_spr_kill_all();
        r = -1;
        break;
    }
    return r;
}

/* Mode 0x1A: reads byte 0xC81 of the network settings file (one of the sixteen choice bytes check_option_flags checks;
   what it chooses is not known) and marks the front end by it (2 clears unkC and sets unk12; any other value sets
   unkC). Returns the byte: 1 goes on to the join question (mode 5); on 2 the runner changes nothing and stays in
   this mode.
   File 2 only. */
s32 func_005CA660(void) {
    u8 *file = CNFile;       /* match: the file's address is taken first */

    if ((s8)CNFile[F2_WEST(0xC81, 0xE10)] == 2) {
        gNetCnfWork->unk12 = 1;
        gNetCnfWork->unkC = 0;
        gNetCnfWork->unkC = 0;
    } else {
        gNetCnfWork->unkC = 1;
        gNetCnfWork->unkC = 1;
    }
    gNetCnfWork->unk10 = 1;
    return (s8)file[F2_WEST(0xC81, 0xE10)];
}

/* Mode 0x23: opens KDDI's start page (CRS-top.jsp, the address at f2_D_005FCFE0) in the web browser and waits for
   the browser to finish. 1 when the page set byte 0x2E of the browser's result, and the front end goes on to the
   lobby (mode 0x25); 2 when it did not, or -1 when the browser failed, and it leaves (mode 0x28); the page is opened
   again on -100.
   File 2 only. */
s32 CnfWork_OpenStartPage(void) {
    s32 r = 0;

    switch (gNetCnfWork->step) {
    case 0:
        gNetCnfWork->step++;
        gNetCnfWork->timer = 10;
        /* fallthrough */
    case 1:
        if (--gNetCnfWork->timer == 0) {
            Net_fade_kill();
            gNetCnfWork->step++;
        }
        break;
    case 2:
        Browser_SetWorkArea((u8 *)(gOptionsWorkMemory[0] + 0x2FF000));
        memset(gBrowserStartUrl, 0, 0x100);
        strcpy(gBrowserStartUrl, f2_D_005FCFE0);
        gBrowserKeepAccount = 0;
        gBrowserTopMode = 0;
        Browser_Start(0);
        gNetCnfWork->step++;
        break;
    case 3:
        switch (Browser_RunFrame()) {
        case 0:
            break;
        case 1:
            if (gBrowserState->page == 0) {
                gBrowserKeepAccount = 0;
                close_browser_and_restore_font();
                r = 2;
            } else {
                gBrowserKeepAccount = 1;
                close_browser_and_restore_font();
                r = 1;
            }
            break;
        case -1:
            gBrowserKeepAccount = 0;
            close_browser_and_restore_font();
            r = -1;
            break;
        case -100:
            gBrowserKeepAccount = 0;
            close_browser_and_restore_font();
            gNetCnfWork->step = 2;
            break;
        }
        break;
    }
    return r;
}

/* Mode 0x25: after the unk2 frames' wait, clears the settings work (clr_set_work) and runs the lobby, returning
   Lobby_RunFrame's answer each frame: 1 ends the front end (mode 0x27), any other answer but 0 leaves it (mode
   0x28).
   File 2 only. */
s32 CnfWork_RunLobby(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        break;
    case 1:
        if (--gNetCnfWork->sub == 0) {
            clr_set_work();
            gNetCnfWork->step++;
            FrontEnd_Setup();
        }
        break;
    case 2:
        r = Lobby_RunFrame();
        break;
    }
    return r;
}

/* Modes 0x28, 0x2A and 0x2B: leaves the front end. Fades the picture and the sound out and stops its draw callback;
   for mode 0x28 it also waits for InetDisconnect_Poll. 1 when done.
   File 2 only. */
s32 NetFront_ModeLeave(void) {
    switch (gNetCnfWork->step) {
    case 0:
        AreaFade_Start(7);
        gNetCnfWork->wait = 0x14;
        gNetCnfWork->step++;
        break;
    case 1:
        if (--gNetCnfWork->wait == 0) {
            unregister_render_callback(CnfWork_Draw);
            configure_stream_channel_level_ramp(0, 0, 8);
            gNetCnfWork->wait = 0xA;
            gNetCnfWork->step++;
        }
        break;
    case 2:
        if (--gNetCnfWork->wait == 0) {
            AreaFade_ResetAndClearPause();
            Net_work_init_all();
            if (gNetCnfWork->mode == 0x28) {
                InetDisconnect_ClearState();
                gNetCnfWork->step++;
            } else {
                return 1;
            }
        }
        break;
    case 3:
        if (InetDisconnect_Poll() == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The connection error page: after 20 frames shows the error dialog with the message for the network library's error
   code (gConnErrorKind); the page closes after 0x258 frames, or with a button press after the first 0x78. Returns 1
   when it has closed.
   File 2 only. */
s32 CnfWork_ShowConnectError(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->sub;

    switch (*step) {
    case 0:
        (*step)++;
        gNetCnfWork->timer = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        if (--gNetCnfWork->timer <= 0) {
            gNetCnfWork->sub++;
            gNetCnfWork->timer = 0x258;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 2:
        switch (gConnErrorKind[0]) {
        case -2:
            Ncm_err_mssage_disp_req(3);
            break;
        case -3:
            Ncm_err_mssage_disp_req(4);
            break;
        case -5:
            Ncm_err_mssage_disp_req(5);
            break;
        case -81:
            Ncm_err_mssage_disp_req(1);
            break;
        case -82:
            Ncm_err_mssage_disp_req(2);
            break;
        case -83:
            Ncm_err_mssage_disp_req(6);
            break;
        case -84:
            Ncm_err_mssage_disp_req(7);
            break;
        case -85:
            Ncm_err_mssage_disp_req(8);
            break;
        case -86:
            Ncm_err_mssage_disp_req(0xC);
            break;
        }
        if (--gNetCnfWork->timer <= 0) {
            gNetCnfWork->sub++;
        } else if (gNetCnfWork->timer <= 0x1E0 && is_confirm_pressed() != 0) {
            gNetCnfWork->sub++;
        }
        break;
    case 3:
        (*step)++;
        /* fallthrough */
    case 4:
        r = 1;
        break;
    }
    return r;
}

#pragma push
#pragma opt_common_subs off /* match: loads the buffer offsets first, reloads the work for each store */
/* Sets the front end up for a memory card job: clears the card job's state, keeps the job's kind (only kind 0 is run
   by CnfWork_RunCardJob), and points the write, read and icon buffers into the shared work area (gOptionsWorkMemory).
   File 2 only. */
void CnfWork_SetupCardJob(s32 x) {
    gNetCnfWork->unkD = 0;
    gNetCnfWork->unk79 = 0;
    gNetCnfWork->unk160 = 0;
    gNetCnfWork->cardStep = 0;
    gNetCnfWork->unk162 = 0;
    gNetCnfWork->unk163 = 0;
    gNetCnfWork->unk164 = 0;
    gNetCnfWork->unk168 = x;
    gNetCnfWork->unk170 = gOptionsWorkMemory[0] + 0x2FF000;
    gNetCnfWork->unk174 = gOptionsWorkMemory[0] + 0x31F000;
    gNetCnfWork->unk178 = (u8 *)(gOptionsWorkMemory[0] + 0x33F000);
    McActInit(1);
}
#pragma pop

/* One frame of the memory card job: for kind 0, starts loading the card icon, then runs the card steps
   (CnfWork_RunCardSteps: the card checks, and taking the settings file read from the card) and the card library
   (McActMain). 1 while the job runs, 0 when it is over.
   File 2 only. */
s32 CnfWork_RunCardJob(void) {
    s8 *step = (s8 *)&gNetCnfWork->unk160;

    switch (*step) {
    case 0:
        switch (gNetCnfWork->unk168) {
        case 0:
            *step = 1;
            break;
        case 1:
        default:
            return 0;
        }
        gNetCnfWork->unk17C = load_network_card_icon_asset(gNetCnfWork->unk178);
        break;
    case 1:
        if (CnfWork_RunCardSteps() == 0) {
            return 0;
        }
        break;
    case 2:
        return 0;
    }
    McActMain();
    return 1;
}

/* The memory card steps of the front end's card job, one step a frame (cardStep): reads the network settings file
   from the card (steps 0 and 1 start and check the read; 5 takes the file read), and when the card fails, shows why
   (cardMsg) and offers what can be done (step 0x14: load again, save a new file, format the card), then waits
   for a button (0x5A, 0x5B) or the player's answer (0x1E). unk180 keeps the card's error, -1 when the job gave up.
   1 while the steps run, 0 when they are over.
   File 2 only. */
s32 CnfWork_RunCardSteps(void) {
    s8 *step = &gNetCnfWork->cardStep;
    s32 r;

    switch (*step) {
    case 0:
        (*step)++;
        gNetCnfWork->cardMsg = 2;
        McActSave0Set(gNetCnfWork->unk164, gNetCnfWork->unk170, 0);
        gNetCnfWork->cardWait = 0x3C;
    case 1:
        r = McActResult();
        switch (r) {
        case -0xFD:
            gNetCnfWork->cardMsg = 5;
            gNetCnfWork->cardStep = 0x14;
            gNetCnfWork->unk180 = 2;
            McActCheckSet();
            goto ask;
        case -0xFE:
            gNetCnfWork->cardMsg = 5;
            gNetCnfWork->cardStep = 0x14;
            gNetCnfWork->unk180 = 3;
            McActCheckSet();
            goto ask;
        case -0x100:
            gNetCnfWork->cardMsg = 0x99;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = -1;
            goto ask;
        case -0xFB:
            gNetCnfWork->cardMsg = 0x92;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = -1;
            goto ask;
        case 0:
            gNetCnfWork->cardMsg = 3;
            gNetCnfWork->cardStep = 0x14;
            gNetCnfWork->unk180 = 1;
            McActCheckSet();
            goto show_no;
        case -1:
            break;
        default:
            gNetCnfWork->unk180 = r & 0xFF;
            gNetCnfWork->cardStep = 0x63;
            switch (gNetCnfWork->unk180) {
            case 1:
                gNetCnfWork->cardMsg = 4;
                gNetCnfWork->cardStep = 0x1E;
                gNetCnfWork->unk180 = 5;
                McActCheckSet();
                goto ask;
            case 2:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 3;
                McActCheckSet();
                goto ask;
            case 3:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 2;
                McActCheckSet();
                goto ask;
            case 4:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 4;
                McActCheckSet();
                goto ask;
            }
            break;
        }
        break;
    case 5:
        r = McActResult();
        switch (r) {
        case 0:
            if (CnfWork_TakeReadSettings() == 0) {
                McActNewClr();
                gNetCnfWork->cardMsg = 0x62;
                gNetCnfWork->cardStep = 0x5A;
                gNetCnfWork->unk180 = 0;
                gNetCnfWork->cardWait = 0x5A;
                break;
            }
            gNetCnfWork->cardMsg = 0x92;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = 0;
            goto ask;
        case -0x100:
            gNetCnfWork->cardMsg = 0x63;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = 0;
            goto ask;
        default:
            gNetCnfWork->cardMsg = 0x63;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            switch (gNetCnfWork->unk180) {
            case 1:
                gNetCnfWork->cardMsg = 4;
                gNetCnfWork->cardStep = 0x1E;
                gNetCnfWork->unk180 = 5;
                McActCheckSet();
                break;
            case 2:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 3;
                McActCheckSet();
                break;
            case 3:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 2;
                McActCheckSet();
                break;
            case 4:
                gNetCnfWork->cardMsg = 5;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 4;
                McActCheckSet();
                break;
            }
            goto ask;
        case -1:
            break;
        }
        gNetCnfWork->cardTime = ps2_v_counter;
        break;
    case 0xA:
        r = McActResult();
        switch (r) {
        case 0:
            CnfWork_CopyOutSettings();
            McActSaveSet(gNetCnfWork->unk164, gNetCnfWork->unk170);
            gNetCnfWork->cardMsg = 9;
            gNetCnfWork->cardStep = 0xF;
            gNetCnfWork->unk180 = 0;
            break;
        case -0x100:
            gNetCnfWork->cardMsg = 0x8C;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            goto ask;
        default:
            gNetCnfWork->cardMsg = 0x8C;
        card_error:
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            switch (gNetCnfWork->unk180) {
            case 1:
                gNetCnfWork->cardMsg = 4;
                break;
            case 2:
                gNetCnfWork->cardMsg = 0x91;
                break;
            case 3:
                gNetCnfWork->cardMsg = 5;
                break;
            case 4:
                gNetCnfWork->cardMsg = 0x67;
                break;
            }
            goto ask;
        case -1:
            break;
        }
        gNetCnfWork->cardTime = ps2_v_counter;
        break;
    case 0xF:
        r = McActResult();
        switch (r) {
        case 0:
            McActNewClr();
            gNetCnfWork->cardMsg = 0xA;
            gNetCnfWork->cardStep = 0x5A;
            gNetCnfWork->unk180 = 0;
            gNetCnfWork->cardWait = 0x5A;
            break;
        case -0x100:
            gNetCnfWork->cardMsg = 0x69;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            goto ask;
        case -0xFE:
            gNetCnfWork->cardMsg = 0x91;
            gNetCnfWork->cardStep = 0x1E;
            gNetCnfWork->unk180 = r & 0xFF;
            goto ask;
        default:
            gNetCnfWork->cardMsg = 0x69;
            goto card_error;
        case -1:
            break;
        }
        gNetCnfWork->cardTime = ps2_v_counter;
        break;
    case 0x14:
        Ncm_menu_disp_req(4);
        switch (gNetCnfWork->unk180) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            if (McActConChk(0) == 0) {
                gNetCnfWork->cardMsg = 4;
                gNetCnfWork->cardStep = 0x1E;
                gNetCnfWork->unk180 = 5;
                goto ask;
            }
        }
        switch (net_yesno_operation_move()) {
        case 0:
            break;
        case 1:
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            switch (gNetCnfWork->unk180) {
            case 1:
                start_card_job_two(gNetCnfWork->unk164, gNetCnfWork->unk174);
                gNetCnfWork->cardMsg = 0x61;
                gNetCnfWork->cardStep = 5;
                gNetCnfWork->unk180 = 0;
                break;
            case 2:
                CnfWork_CopyOutSettings();
                McActSaveSet(gNetCnfWork->unk164, gNetCnfWork->unk170);
                gNetCnfWork->cardMsg = 9;
                gNetCnfWork->cardStep = 0xF;
                gNetCnfWork->unk180 = 0;
                break;
            case 3:
                gNetCnfWork->cardMsg = 0x6A;
                gNetCnfWork->cardStep = 0x14;
                gNetCnfWork->unk180 = 6;
                goto ask;
            case 6:
                McActFormatSet(gNetCnfWork->unk164);
                gNetCnfWork->cardMsg = 0x6B;
                gNetCnfWork->cardStep = 0xA;
                gNetCnfWork->unk180 = 0;
                break;
            case 4:
                gNetCnfWork->cardMsg = 0x67;
                gNetCnfWork->cardStep = 0x1E;
                gNetCnfWork->unk180 = 0;
                goto ask;
            }
            break;
        case -1:
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            gNetCnfWork->cardMsg = 0x98;
            gNetCnfWork->cardStep = 0x1E;
            goto ask;
        }
        break;
    case 0x1E:
        Ncm_menu_disp_req(4);
        switch (net_yesno_operation_move()) {
        case 0:
            break;
        case 1:
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            gNetCnfWork->cardMsg = 0;
            gNetCnfWork->unk180 = -1;
            return 0;
        case -1:
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            gNetCnfWork->cardStep = 0;
            gNetCnfWork->cardMsg = 0;
            gNetCnfWork->unk180 = 0;
            break;
        }
        break;
    case 0x5A:
        if (--gNetCnfWork->cardWait == 0) {
            gNetCnfWork->cardMsg = 7;
            gNetCnfWork->unk180 = 0;
            gNetCnfWork->cardStep++;
            gNetCnfWork->cardWait = 0x1E;
        }
        break;
    case 0x5B:
        if (gNetCnfWork->cardWait == 0) {
            if (gMenuPad.pressed & 0xFFF0) {
                play_confirm_sound();
                return 0;
            }
        } else {
            gNetCnfWork->cardWait--;
        }
        break;
    case 0x63:
        gNetCnfWork->unk180 = -1;
        return 0;
    }
    return 1;

ask:
    gNetCnfWork->yesNo = 1;
    gNetCnfWork->wait = 4;
    Ncm_spr_D_MENU_set(0, 2);
    return 1;

show_no:
    gNetCnfWork->yesNo = 0;
    gNetCnfWork->wait = 4;
    Ncm_spr_D_MENU_set(0, 2);
    return 1;
}

/* Copies the settings file out to the work's write buffer and sets its checksum.
   File 2 only. */
void CnfWork_CopyOutSettings(void) {
    memcpy((void *)gNetCnfWork->unk170, CNFile, NET_CNF_FILE_SIZE);
    check_sum_set_cn_file((u8 *)gNetCnfWork->unk170);
}

/* Takes the network settings file just read from the memory card, if its sixteen choice bytes are valid
   (check_option_flags); 1 when they are not, and the file in memory is left alone.
   File 2 only. */
s32 CnfWork_TakeReadSettings(void) {
    if (check_option_flags(gNetCnfWork->unk174) != 0) {
        return 1;
    }
    memcpy(CNFile, (void *)gNetCnfWork->unk174, NET_CNF_FILE_SIZE);
    return 0;
}
