// cc: mwcps2-3.0b38-030307 -O3
/* FILE 1 ONLY | online > lobby > talking to the server > cnf_work_f1.c */
/* NETWK.BIN, File 1: small functions of the work at net_common_w (File 2 keeps the same work behind a pointer, in its
 * cnf_work_f2.c; netwk_cnfwork.h has the layout).
 * Each function stands alone; read them in any order. */
#include "capcom/types_4.h"
#include "common.h"
#include "system.h"
#include "ps2mem.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "netwk_cnfwork.h"
#include "netwk_ver.h"
#include "cnf_work_f1_externs.h"

/* One frame of a notice dialogue over the title picture: after 10 frames it waits for the player to accept it
   (is_confirm_pressed) or to cancel it. Returns 0 while it runs, 1 once accepted and -1 once cancelled.
   File 1 JP/US only.
   File 1 only. */
s32 TitleNotice_Run(void) {
    s32 r = 0;

    switch (net_common_w.step) {
    case 0:
        AreaFade_Start(0xA);
        net_common_w.step++;
        Ncm_spr_BG_set();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        net_common_w.wait = 0xA;
        Net_McWorkInit();
        break;
    case 1:
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
            if (net_common_w.wait == 0) {
                Ncm_spr_SVAE_GAME_set();
            }
        } else {
            Ncm_mssage_disp_req(0x35);
            Ncm_mssage_disp_req(1);
            Ncm_menu_disp_req(3);
            if (is_confirm_pressed() != 0) {
                net_common_w.step = 3;
                Ncm_spr_kill(0x10000);
                Net_McWorkInit();
                net_common_w.timer = 0xF;
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x10000);
                net_common_w.timer = 1;
                net_common_w.step = 0xA;
            }
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.timer > 0) {
            net_common_w.timer--;
        }
        net_common_w.step++;
    case 4:
        r = 1;
        break;
    case 10:
        net_common_w.step++;
    case 11:
        r = -1;
        break;
    }
    return r;
}

/* The settings file screen of File 1's network start, one step a frame: looks for the network settings file on the
   memory card; when it is there, asks whether to load it and loads it (NetFile_Load), else asks whether to make one
   (NetFile_Create); a cancelled or failed card job asks again. Returns 1 once the settings are in, -1 when the player
   gave up, 0 while it runs. Monster Hunter's ms_network_net_file has the same steps.
   File 1 JP/US only.
   File 1 only. */
s32 NetFile_RunScreen(void) {
    s8 *file;
    s32 result;
    s32 r;

    file = (s8 *)CNFile;
    result = 0;
    switch (net_common_w.step) {
    case 0:
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.timer == 0) {
            net_common_w.sub = 0;
            net_common_w.wait = 10;
            net_common_w.step++;
        } else {
            net_common_w.timer--;
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
    case 5:
    count_down:
        if (net_common_w.timer == 0) {
            net_common_w.step++;
        } else {
            net_common_w.timer--;
        }
        break;
    case 1:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        if (--net_common_w.wait <= 0) {
            switch (net_common_w.sub) {
            case 0:
                net_common_w.cursor = 0;
                net_common_w.sub++;
                net_common_w.unkA = 0;
                net_common_w.unkD = 0;
                net_common_w.unk79 = 0;
                init_card_work();
                start_card_save(gOptionsWorkMemory[0] + 0x40000);
                net_common_w.unkD = 0;
                break;
            case 1:
                r = run_card_job();
                if (r != -1) {
                    if (r == -251) {
                        r = 0;
                    }
                    net_common_w.cursor = r;
                    if (r == 0) {
                        net_common_w.sub = 0;
                        net_common_w.step = 3;
                        net_common_w.wait = 5;
                        net_common_w.unkD = 0;
                        net_common_w.unk79 = 0;
                        D_0023C0E4 = net_common_w.unkD;
                    } else {
                        net_common_w.sub = 3;
                    }
                }
                break;
            case 2:
                net_common_w.sub = 0;
                break;
            case 3:
                if (net_common_w.cursor == -255) {
                    net_common_w.sub = 0;
                    net_common_w.step = 10;
                    net_common_w.wait = 5;
                } else {
                    net_common_w.sub = 0;
                    net_common_w.step = 20;
                    net_common_w.wait = 5;
                }
                break;
            }
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.wait == 0) {
            start_card_check();
            net_common_w.step = 4;
            net_common_w.yesNo = 1;
            net_common_w.wait = 10;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 4:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(3);
        Ncm_menu_disp_req(4);
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
        } else {
            switch (net_yesno_operation_move()) {
            case 0:
                if (step_card_check() != 0) {
                    break;
                }
                net_common_w.cursor = -255;
                goto cancel;
            case 1:
                net_common_w.step = 6;
                net_common_w.timer = 10;
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Net_McWorkInit();
                break;
            case -1:
                net_common_w.cursor = 0;
            cancel:
                net_common_w.sub = 0;
                net_common_w.step = 10;
                net_common_w.wait = 10;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                func_0058D760();
                break;
            }
        }
        break;
    case 6:
        /* match: step 6 waits as step 5 does, through a jump (its own copy of the wait does not match) */
        goto count_down;
    case 7:
        Ncm_mssage_disp_req(0x35);
        switch (NetFile_Load()) {
        case 0:
            break;
        case 1:
            net_common_w.step++;
            net_common_w.unk14 = file[F1_US(0xC76, 0xE06)];
            memcpy(net_common_w.unk23, &file[F1_US(0xC77, 0xE07)], 5);
            break;
        case -1:
            result = -1;
            func_0058D760();
            break;
        }
        break;
    case 8:
        net_common_w.step = 100;
        net_common_w.timer = 10;
        break;
    case 10:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        if (--net_common_w.wait == 0) {
            net_common_w.step++;
            start_card_save(gOptionsWorkMemory[0] + 0x40000);
            net_common_w.step = 200;
        }
        break;
    case 11:
        Ncm_mssage_disp_req(0x35);
        switch (net_common_w.cursor) {
        case 0:
            Ncm_mssage_disp_req(NET_MSG(0x98));
            break;
        case -255:
            Ncm_mssage_disp_req(4);
            break;
        default:
            Ncm_mssage_disp_req(NET_MSG(0x97));
            break;
        }
        Ncm_menu_disp_req(4);
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
        } else {
            switch (net_yesno_operation_move()) {
            case 0:
                break;
            case 1:
                net_common_w.step += 2;
                net_common_w.wait = 10;
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                break;
            case -1:
                net_common_w.step++;
                net_common_w.wait = 10;
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                break;
            }
        }
        break;
    case 12:
        if (--net_common_w.wait == 0) {
            net_common_w.step = 0;
        }
        break;
    case 13:
        if (--net_common_w.wait == 0) {
            result = -1;
            net_common_w.step = 0;
        }
        break;
    case 20:
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.wait == 0) {
            net_common_w.step++;
            net_common_w.yesNo = 1;
            net_common_w.wait = 8;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 21:
        Ncm_mssage_disp_req(5);
        Ncm_menu_disp_req(4);
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
        } else {
            switch (net_yesno_operation_move()) {
            case 0:
                break;
            case 1:
                net_common_w.step++;
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                break;
            case -1:
                net_common_w.sub = 0;
                net_common_w.step = 10;
                net_common_w.wait = 5;
                func_0058D760();
                break;
            }
        }
        break;
    case 22:
        Ncm_mssage_disp_req(0x35);
        net_common_w.step++;
        Net_McWorkInit();
        break;
    case 23:
        Ncm_mssage_disp_req(0x35);
        switch (NetFile_Create()) {
        case 0:
            break;
        case 1:
            net_common_w.step++;
            net_common_w.unk14 = file[F1_US(0xC76, 0xE06)];
            memcpy(net_common_w.unk23, &file[F1_US(0xC77, 0xE07)], 5);
            break;
        case -1:
            if (net_common_w.sub == 0x2F) {
                result = -1;
            } else if (net_common_w.sub == 0x35 && net_common_w.wait == 0) {
                net_common_w.sub = 0;
                net_common_w.step = 10;
                net_common_w.wait = 5;
                net_common_w.cursor = 0;
            } else {
                net_common_w.sub = 0;
                net_common_w.step = 10;
                net_common_w.wait = 5;
            }
            func_0058D760();
            break;
        }
        break;
    case 24:
        net_common_w.step++;
        break;
    case 25:
        net_common_w.step = 8;
        break;
    case 0x5A:
        Ncm_mssage_disp_req(0x35);
        net_common_w.step++;
        net_common_w.wait = 5;
        break;
    case 0x5B:
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.wait > 0) {
            net_common_w.wait--;
        } else {
            Ncm_mssage_disp_req(6);
            if (is_confirm_pressed() != 0) {
                net_common_w.step++;
                net_common_w.wait = 5;
            }
        }
        break;
    case 0x5C:
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.wait == 0) {
            net_common_w.step = 0;
        }
        break;
    case 100:
    case 101:
    case 102:
        Ncm_mssage_disp_req(0x35);
        net_common_w.step = 0;
        result = 1;
        net_common_w.timer = 10;
        Net_work_init_all();
        Ncm_spr_kill_all();
        break;
    case 200:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        r = run_card_job();
        if (r != -1) {
            if (r == -251) {
                r = 0;
            }
            net_common_w.cursor = r;
            net_common_w.step = 11;
            net_common_w.yesNo = 1;
            net_common_w.wait = 8;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    }
    return result;
}

/* One frame of the connection error message: after 20 frames it puts up the dialogue box and shows the message for the
   error code in gConnErrorKind (-2, -3, -5 and -81 to -86 each have their own). It closes after 600 frames, or when the
   player accepts it once 120 frames have passed; returns 1 when it has closed.
   File 1 JP/US only.
   File 1 only. */
s32 ConnError_Show(void) {
    s32 r = 0;

    switch (net_common_w.sub) {
    case 0:
        net_common_w.sub++;
        net_common_w.timer = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
            net_common_w.timer = 0x258;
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
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer <= 0x1E0 && is_confirm_pressed() != 0) {
            net_common_w.sub++;
        }
        break;
    case 3:
        net_common_w.sub++;
    case 4:
        r = 1;
        break;
    }
    return r;
}
