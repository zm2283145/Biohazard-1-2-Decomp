/* FILE 2 ONLY | online > lobby > network settings > network_screens_f2.c */
/* NETWK.BIN, File 2: the network settings screens' own steps: resetting the screens and the two load_overlay_4_or_6
   calls, counting how long a button has been held, starting the screens (their work cleared, their pictures
   loaded), and the DNAS check of the network start. */
#include "capcom/types_4.h"
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "pad.h"
#include "gamedecl.h"
#include "capcom/lbnet_proto.h"
#include "netwk_cnfwork.h"
#include "netwk_ext_decls.h"
#include "netwk_ext_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "capcom/net_mode.h"
#include "net_setup_patch_f1_decls.h" /* match: after the line above: its Net_setBGcolor takes the 0 the check passes */


s32 stub_return_zero(void);

/* Mode 0 resets the network screens and loads the web page program; modes 1 and 2 call the main program's
   load_overlay_4_or_6 with 0 or 1. Always returns 1.
   File 2 only. */
s32 Net_ScreensStartStop(s32 mode) {
    if (stub_return_zero() == 0) {
        switch (mode) {
        case 0:
            reset_net_screens(0);
            Net_work_init_all();
            gNetCommonFlags[0] = 0;
            load_overlay_5_and_record();
            break;
        case 1:
            load_overlay_4_or_6(0);
            break;
        case 2:
            load_overlay_4_or_6(1);
            break;
        }
    }
    return 1;
}

/* Returns 1 once one button (bit 0x8000, not identified) has been held for 30 calls in a row; frames counts them.
   File 2 only. */
s32 count_held_button(s16 *frames) {
    s32 r = 0;

    if (gPadInputPorts->cur & 0x8000) {
        *frames = *frames + 1;
        if (*frames >= 30) {
            r = 1;
        }
    } else {
        *frames = 0;
    }
    return r;
}

/* Always returns 0: a stand-in the game keeps.
   File 2 only. */
s32 stub_return_zero(void) {
    return 0;
}

/* Clears the network screens' work and loads their pictures: File 2's start_net_screens.
   File 2 only. */
void start_net_screens(void) {
    NetCommonWork *w;

    memset(gNetCnfWork, 0, F2_WEST(sizeof(NetCommonWork), 0x19C));
    w = gNetCnfWork;
    NetScreens_LoadTextures(w->tex, w->tex2);
}

/* The DNAS check of the network start, one step a frame: File 2's copy of File 1's NetSetup_Dnas (Monster Hunter 2's
   NetSetup_Dnas). It loads the DNAS program with Net_ScreensStartStop, waits 24 frames more before the connection
   starts, gives the connection 61 frames once the button is held, and takes the error from the DNAS program. Passed,
   it fades out and returns 1; failed, the error shows until a button or its time ends, then it returns -1. 0 while
   it runs.
   File 2 only. */
// src: MH2 0x007D51C0
s32 NetSetup_DnasF2(void) {
    s32 result;
    s32 r;

    result = 0;
    switch (net_common_w.step) {
    case 0:
        if (Net_ScreensStartStop(1) != 0) {
            net_common_w.step++;
            Net_setBGcolor(0);
            Net_fade_kill();
            net_common_w.wait = 30;
        }
        break;
    case 1:
        if (--net_common_w.wait == 0) {
            net_common_w.unk3 = 0;
            net_common_w.step++;
            net_common_w.timer = 0;
            net_common_w.unk15 = 0;
        }
        break;
    case 2:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
        }
        break;
    case 3:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.step++;
        }
        break;
    case 4:
        if (Net_fade_execute(0, 20, 0) != 0) {
            net_common_w.timer = 0;
            net_common_w.step = 10;
            net_common_w.wait = 10;
            net_common_w.unk3 = 0;
            net_common_w.unk80 = 0;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_set();
            Ncm_spr_PRG_BAR_set();
        }
        break;
    case 10:
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 30;
            net_common_w.wait = 24;
            net_common_w.unk15 = 1;
            net_common_w.unkA = 0;
        }
        break;
    case 30:
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 5;
            net_common_w.wait = 0;
        }
        break;
    case 5:
        if (count_held_button(&net_common_w.unkA) != 0) {
            net_common_w.wait = 61;
        }
        r = InetDNAS2ConnectNetStart((s8 *)&net_common_w.unk3, &net_common_w.wait, &net_common_w.timer);
        if (r < 0) {
            net_common_w.sub = 0;
            net_common_w.step = 15;
            net_common_w.wait = 56;
            net_common_w.unk15 = 2;
            net_common_w.unk3 = 0;
            net_common_w.unk80 = InetDNAS2ConnectGetError();
        } else if (r > 0) {
            net_common_w.sub = 0;
            net_common_w.step = 11;
            net_common_w.wait = 24;
            net_common_w.unk15 = 3;
            net_common_w.unk3 = 0;
        }
        break;
    case 9:
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 8;
            net_common_w.wait = 10;
            net_common_w.timer = 0;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x2000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 11:
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 20;
            net_common_w.timer = 0;
            net_common_w.wait = 0;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 8:
        if (--net_common_w.wait <= 0) {
            net_common_w.step = 100;
            net_common_w.timer = 315;
            net_common_w.wait = 210;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 15:
        if (--net_common_w.wait <= 0) {
            net_common_w.timer = 0;
            net_common_w.step = 9;
            net_common_w.wait = 45;
            net_common_w.unk15 = 3;
        }
        break;
    case 100:
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
        } else if (net_common_w.timer <= net_common_w.wait && is_confirm_pressed() != 0) {
            net_common_w.step++;
        }
        break;
    case 101:
        if (Net_fade_execute(0, 20, 1) != 0) {
            net_common_w.step++;
        }
        break;
    case 102:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 103:
        result = -1;
        break;
    case 20:
        if (Net_fade_execute(0, 20, 1) != 0) {
            net_common_w.step++;
        }
        break;
    case 21:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 22:
        result = 1;
        break;
    }
    return result;
}
