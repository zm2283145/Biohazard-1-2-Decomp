/* FILE 1 ONLY | online > lobby > talking to the server > net_setup_patch_f1.c */
/* NETWK.BIN, File 1: the login pad check that cancels after Start is held, and the DNAS check of the network start
   that uses it (the same code is in Monster Hunter 2's decomp, mh2-decomp, CC0, src/lobby/net_setup_patch.c; the
   check's name is Capcom's, from Monster Hunter G's symbols). */
#include "capcom/common_9.h"
#include "capcom/pad_2.h"
#include "capcom/net_mode.h"
#include "netwk_cnfwork.h"
#include "net_setup_patch_f1_decls.h"

/* Counts the frames Start is held on the first pad (back to 0 once it is let go). Returns 1 from the 30th frame, else
   0: the DNAS steps then cancel the check.
   File 1 JP/US only.
   File 1 only. */
// src: MH2 0x007D5150
// src: MHG 0x002128D0
s32 start_cancel_check(s16 *heldFrames) {
    s32 ret;

    ret = 0;
    if (LoginPad_Held(0) & PAD_START) {
        *heldFrames += 1;
        if (*heldFrames >= 30) {
            ret = 1;
        }
    } else {
        *heldFrames = 0;
    }
    return ret;
}

/* NetSetup_Dnas: net setup, online disc check (DNAS).
   The DNAS check of the network start, one step a frame: loads the DNAS overlay, fades in, shows the DNAS window and
   progress bar, and runs the connection (holding Start 30 frames cancels it). Passed, the window closes, the screen
   fades out and it returns 1; failed, the error shows until a button or its time ends, then it fades out and
   returns -1. 0 while it runs. Monster Hunter 2's decomp has the same steps (NetSetup_Dnas).
   File 1 JP/US only.
   File 1 only. */
// src: MH2 0x007D51C0
s32 NetSetup_Dnas(void) {
    s32 result;
    s32 r;

    result = 0;
    switch (net_common_w.step) {
    case 0:
        if (Net_LoadOverlay(1) != 0) {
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
            net_common_w.step = 5;
            net_common_w.unk15 = 1;
            net_common_w.wait = 0;
            net_common_w.unkA = 0;
        }
        break;
    case 5:
        if (start_cancel_check(&net_common_w.unkA) != 0) {
            net_common_w.wait = 30;
        }
        r = func_007437E0((s8 *)&net_common_w.unk3, &net_common_w.wait, &net_common_w.timer, 0);
        if (r < 0) {
            net_common_w.sub = 0;
            net_common_w.step = 15;
            net_common_w.wait = 56;
            net_common_w.unk15 = 2;
            net_common_w.unk3 = 0;
            net_common_w.unk80 = D_0023C244;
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
