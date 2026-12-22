/* FILE 1 ONLY | online > lobby > network settings > network_screens_start_and_close_f1.c */
/* NETWK.BIN, File 1: starting and closing the network settings screens. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

void reset_net_screens();
void Net_work_init_all();
void Net_fade_kill();
s32 set_yn_font(s32 value);
s32 run_settings_screens();

/* Opens the netcnf library and reads the settings list; -1 on failure, 1 once done.
   File 1 only. */
s32 func_005982C0(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_fade_kill();
        break;
    case 1:
        D_0068C5F1[0]++;
        set_yn_font(D_0068C600[0]);
        break;
    case 2:
        switch (run_settings_screens()) {
        case 0:
            break;
        case 2:
            D_0068C618[0] = 1;
        case 1:
            D_0068C5F1[0] = 3;
            break;
        case -1:
            D_0068C5F1[0] = 4;
            break;
        }
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = -1;
        break;
    }
    return result;
}

void Net_setBGcolor();
s32 close_net_screens_when_ready();
s32 net_ready_flag_get();
void empty_network_screen_step();
void start_frontend_movie();
void request_stream_or_prior_transition(s32, s32, s32);

/* Closes the netcnf screens and, once the network is ready, resets the sequence's state.
   File 1 only. */
s32 func_00597410(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_setBGcolor(0);
        D_0068C601[0] = 1;
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            gNetCommonFlags[0] = 0;
            D_0068C5F1[0]++;
        }
        break;
    case 2:
        if (net_ready_flag_get() != 0) {
            D_0068C5F1[0] = 0;
            D_0068C5F2[0] = 0;
            D_0068C5F3[0] = 0;
            D_0068C602[0] = 0;
            D_0068C618[0] = 0;
            D_0068C605[0] = 0;
            D_0068C5FC[0] = 0;
            D_0023C0B0 = 0;
            if (D_0068C678[0] == 0) {
                memset(D_0068C678, 0, 0x80);
                sprintf(D_0068C678, D_005F8090);
            }
            Net_work_init_all();
            Net_setBGcolor(0);
            result = 1;
            empty_network_screen_step();
            start_frontend_movie();
            request_stream_or_prior_transition(0, 0x3B, 0);
        }
        break;
    }
    return result;
}

void Ncm_mssage_disp_req(u8 id);
void Ncm_menu_disp_req(u8 id);
void Ncm_spr_D_MENU_set(s8, s8);
void Ncm_spr_kill(u32);
void Ncm_spr_kill2(s32 mask);
void Ncm_spr_kill_all(void);
s32 net_yesno_operation_move(void);
s32 is_confirm_pressed(void);
void init_card_work(void);
void start_card_save(int data);
s32 run_card_job(void);
void start_card_check(void);
s32 step_card_check(void);
void Net_McWorkInit();
s32 save_and_check_net_settings_card(void);
s32 check_card_and_save_net_settings(void);
void func_0058D760(void);
void *memcpy(void *, const void *, int);
extern u8 CNFile[];
extern s16 D_0068C5F4[];
extern s16 D_0068C5F6[];
extern s16 D_0068C5F8[];
extern s16 D_0068C5FA[];
extern u8 D_0068C5FD[];
extern u8 D_0068C613[];
extern u8 D_0068C619[];
extern u8 D_0068C669[];
extern s32 D_0023C0E4;
extern s8 gNetMode[];

#define NS_STEP D_0068C5F1[0]
#define NS_SUB D_0068C5F2[0]
#define NS_WAIT D_0068C5F4[0]
#define NS_FADE D_0068C5F6[0]
#define NS_ERR D_0068C5F8[0]

/* The network settings screen's save path: checks the memory card (a test save), asks whether to save the
   settings and saves them, or reports why it cannot. Returns 1 when done, -1 when given up.
   File 1 only. */
s32 run_net_settings_save_screen(void) {
    s8 *cfg = (s8 *)CNFile;
    s32 r = 0;
    s32 e;

    switch (NS_STEP) {
    case 0:
        Ncm_mssage_disp_req(0x35);
        if (NS_WAIT == 0) {
            NS_SUB = 0;
            NS_FADE = 0xA;
            NS_STEP++;
        } else {
            NS_WAIT--;
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
    case 5:
    wait:
        if (NS_WAIT == 0) {
            NS_STEP++;
        } else {
            NS_WAIT--;
        }
        break;
    case 1:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        if (--NS_FADE > 0) {
            break;
        }
        switch (NS_SUB) {
        case 0:
            NS_ERR = 0;
            NS_SUB++;
            D_0068C5FA[0] = 0;
            D_0068C5FD[0] = 0;
            D_0068C669[0] = 0;
            init_card_work();
            start_card_save(gOptionsWorkMemory[0] + 0x40000);
            D_0068C5FD[0] = 0;
            break;
        case 1:
            e = run_card_job();
            if (e == -1) {
                break;
            }
            if (e == -0xFB) {
                e = 0;
            }
            NS_ERR = e;
            if (e == 0) {
                NS_SUB = 0;
                NS_STEP = 3;
                NS_FADE = 5;
                D_0068C5FD[0] = 0;
                D_0068C669[0] = 0;
                D_0023C0E4 = D_0068C5FD[0];
            } else {
                NS_SUB = 3;
            }
            break;
        case 2:
            NS_SUB = 0;
            break;
        case 3:
            if (NS_ERR == -0xFF) {
                NS_SUB = 0;
                NS_STEP = 0xA;
                NS_FADE = 5;
            } else {
                NS_SUB = 0;
                NS_STEP = 0x14;
                NS_FADE = 5;
            }
            break;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x35);
        if (--NS_FADE == 0) {
            start_card_check();
            NS_STEP = 4;
            D_0068C619[0] = 1;
            NS_FADE = 0xA;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 4:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(3);
        Ncm_menu_disp_req(4);
        if (NS_FADE > 0) {
            NS_FADE--;
            break;
        }
        switch (net_yesno_operation_move()) {
        case 0:
            if (step_card_check() == 0) {
                NS_ERR = -0xFF;
                goto no;
            }
            break;
        case 1:
            NS_STEP = 6;
            NS_WAIT = 0xA;
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Net_McWorkInit();
            break;
        case -1:
            NS_ERR = 0;
        no:
            NS_SUB = 0;
            NS_STEP = 0xA;
            NS_FADE = 0xA;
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
        break;
    case 6:
        goto wait;
    case 7:
        Ncm_mssage_disp_req(0x35);
        switch (save_and_check_net_settings_card()) {
        case 0:
            break;
        case 1:
            NS_STEP++;
            gNetMode[0] = cfg[0xC76];
            memcpy(D_0068C613, cfg + 0xC77, 5);
            break;
        case -1:
            r = -1;
            func_0058D760();
            break;
        }
        break;
    case 8:
        NS_STEP = 0x64;
        NS_WAIT = 0xA;
        break;
    case 0xA:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        if (--NS_FADE == 0) {
            NS_STEP++;
            start_card_save(gOptionsWorkMemory[0] + 0x40000);
            NS_STEP = 0xC8;
        }
        break;
    case 0xB:
        Ncm_mssage_disp_req(0x35);
        switch (NS_ERR) {
        case 0:
            Ncm_mssage_disp_req(0x98);
            break;
        case -0xFF:
            Ncm_mssage_disp_req(4);
            break;
        default:
            Ncm_mssage_disp_req(0x97);
            break;
        }
        Ncm_menu_disp_req(4);
        if (NS_FADE > 0) {
            NS_FADE--;
            break;
        }
        switch (net_yesno_operation_move()) {
        case 0:
            break;
        case 1:
            NS_STEP += 2;
            NS_FADE = 0xA;
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            break;
        case -1:
            NS_STEP++;
            NS_FADE = 0xA;
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x200000);
            } else {
                Ncm_spr_kill2(0x200000);
            }
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            break;
        }
        break;
    case 0xC:
        if (--NS_FADE == 0) {
            NS_STEP = 0;
        }
        break;
    case 0xD:
        if (--NS_FADE == 0) {
            r = -1;
            NS_STEP = 0;
        }
        break;
    case 0x14:
        Ncm_mssage_disp_req(0x35);
        if (--NS_FADE == 0) {
            NS_STEP++;
            D_0068C619[0] = 1;
            NS_FADE = 8;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x15:
        Ncm_mssage_disp_req(5);
        Ncm_menu_disp_req(4);
        Ncm_mssage_disp_req(0x35);
        if (NS_FADE > 0) {
            NS_FADE--;
            break;
        }
        switch (net_yesno_operation_move()) {
        case 0:
            break;
        case 1:
            NS_STEP++;
            Ncm_spr_kill(0x200000);
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            break;
        case -1:
            NS_SUB = 0;
            NS_STEP = 0xA;
            NS_FADE = 5;
            func_0058D760();
            break;
        }
        break;
    case 0x16:
        Ncm_mssage_disp_req(0x35);
        NS_STEP++;
        Net_McWorkInit();
        break;
    case 0x17:
        Ncm_mssage_disp_req(0x35);
        switch (check_card_and_save_net_settings()) {
        case 0:
            break;
        case 1:
            NS_STEP++;
            gNetMode[0] = cfg[0xC76];
            memcpy(D_0068C613, cfg + 0xC77, 5);
            break;
        case -1:
            if (NS_SUB == 0x2F) {
                r = -1;
            } else if (NS_SUB == 0x35 && NS_FADE == 0) {
                NS_SUB = 0;
                NS_STEP = 0xA;
                NS_FADE = 5;
                NS_ERR = 0;
            } else {
                NS_SUB = 0;
                NS_STEP = 0xA;
                NS_FADE = 5;
            }
            func_0058D760();
            break;
        }
        break;
    case 0x18:
        NS_STEP++;
        break;
    case 0x19:
        NS_STEP = 8;
        break;
    case 0x5A:
        Ncm_mssage_disp_req(0x35);
        NS_STEP++;
        NS_FADE = 5;
        break;
    case 0x5B:
        Ncm_mssage_disp_req(0x35);
        if (NS_FADE > 0) {
            NS_FADE--;
            break;
        }
        Ncm_mssage_disp_req(6);
        if (is_confirm_pressed() != 0) {
            NS_STEP++;
            NS_FADE = 5;
        }
        break;
    case 0x5C:
        Ncm_mssage_disp_req(0x35);
        if (--NS_FADE == 0) {
            NS_STEP = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
        Ncm_mssage_disp_req(0x35);
        NS_STEP = 0;
        r = 1;
        NS_WAIT = 0xA;
        Net_work_init_all();
        Ncm_spr_kill_all();
        break;
    case 0xC8:
        Ncm_mssage_disp_req(0x35);
        Ncm_mssage_disp_req(2);
        e = run_card_job();
        if (e == -1) {
            break;
        }
        if (e == -0xFB) {
            e = 0;
        }
        NS_ERR = e;
        NS_STEP = 0xB;
        D_0068C619[0] = 1;
        NS_FADE = 8;
        Ncm_spr_D_MENU_set(0, 2);
        break;
    }
    return r;
}