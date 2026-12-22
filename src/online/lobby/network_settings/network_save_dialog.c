/* BOTH GAMES | online > lobby > network settings > network_save_dialog.c */
/* NETWK.BIN: the dialog that saves the network settings to the memory card (the same code as Monster Hunter's
   network save dialog): opening and closing the dialog, and the step that runs the memory card screen. */
#include "common.h"
#include "capcom/net_save.h"
#include "task.h"

int McActResult();
extern s8 D_0068C66C[], D_0068C66D[];
void func_001C0940(s32, s32);
void McActStopSet();
void McActCheckSet();
void *memset(void *, int, int);
s32 func_001C0C20(void);

/* The network screens' work (net_common_w), as far as this file uses it. */
typedef struct {
    u8 unk0[2];
    u8 step2;                       /* 0x2: save_and_check_net_settings_card's step */
    u8 unk3;                        /* 0x3 */
    s16 unk4;                       /* 0x4: a countdown */
    s16 unk6;                       /* 0x6: the memory card error */
    s16 unk8;                       /* 0x8: the card error shown */
    s16 unkA;                       /* 0xA */
    u8 unkC;
    u8 unkD;                        /* 0xD */
    u8 unkE[0x79 - 0xE];
    u8 unk79;                       /* 0x79 */
    s16 unk7A;                      /* 0x7A: load_network_card_icon_asset's result */
    s8 unk7C;                       /* 0x7C: the save's step */
    s8 unk7D;                       /* 0x7D */
    s8 unk7E;                       /* 0x7E */
} NetCommonWork;

extern NetCommonWork net_common_w;

/* Always 1.
   File 1 only. */
s32 func_00591C00(s32 port) {
    return 1;
}

/* Empty.
   File 1 only. */
void func_00591C10(void) {
}

/* Empty.
   File 1 only. */
void func_00591C20(void) {
}

extern s32 gOptionsWorkMemory[];
extern u8 CNFile[];
void Net_McWorkInit();
void init_card_work(void);
void start_card_save(int data);
s32 run_card_job(void);
void start_card_load(s32 data);
s32 check_option_flags(s8 *p);
void Ncm_mssage_disp_req(s32 id);
s32 is_confirm_pressed(void);
void *memcpy(void *, const void *, int);

/* Writes the network settings to the memory card and reads them back to check them: saves the block kept at
   0x31F000 of the options work memory, then loads it back, checks its option flags and copies it to the settings
   (CNFile). A failed save or load shows the error's message (step 10) before the end. Returns 1 when done, -1
   after an error.
   File 1 only. */
s32 save_and_check_net_settings_card(void) {
    s32 r = 0;
    s32 res;
    s32 e;

    switch (net_common_w.step2) {
    case 0:
        net_common_w.unk4 = 0x14;
        net_common_w.step2++;
        net_common_w.unk3 = 0;
        net_common_w.unkA = net_common_w.unkD;
        Net_McWorkInit();
        e = net_common_w.unkA;
        net_common_w.step2 = 2;
        net_common_w.unk4 = 0x14;
        net_common_w.unkD = e;
        net_common_w.unk79 = e;
        init_card_work();
        start_card_save(gOptionsWorkMemory[0] + 0x31F000);
        break;
    case 1:
        net_common_w.step2 = 2;
        break;
    case 2:
        Ncm_mssage_disp_req(8);
        if (net_common_w.unk4 != 0) {
            net_common_w.unk4--;
            break;
        }
        res = run_card_job();
        switch (res) {
        case 0:
            net_common_w.step2++;
            net_common_w.unk4 = 0x3C;
            break;
        case -0xFB:
        case -0xFF:
        case -0xFE:
        case -0xFD:
        case -0xFC:
        case -0x100:
            net_common_w.unk6 = res;
            net_common_w.step2 = 0xA;
            net_common_w.unk4 = 0x14;
            break;
        case -1:
            break;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x61);
        if (--net_common_w.unk4 <= 0) {
            net_common_w.unk4 = 0x3C;
            net_common_w.step2++;
            net_common_w.unk79 = net_common_w.unkD;
            start_card_load(gOptionsWorkMemory[0] + 0x31F000);
        }
        break;
    case 4:
        Ncm_mssage_disp_req(0x61);
        if (net_common_w.unk4 != 0) {
            net_common_w.unk4--;
            break;
        }
        switch (e = run_card_job()) {
        case 0:
            net_common_w.unk4 = 0x3C;
            net_common_w.step2++;
            if (check_option_flags((s8 *)(gOptionsWorkMemory[0] + 0x31F000)) != 0) {
                e = -0x100;
                goto fail;
            }
            memcpy(CNFile, (void *)(gOptionsWorkMemory[0] + 0x31F000), NET_SAVE_SIZE);
            break;
        case -0xFF:
        case -0x100:
        case -0xFE:
        case -0xFD:
        case -0xFC:
        fail:
            net_common_w.unk6 = e;
            net_common_w.step2 = 0x14;
            net_common_w.unk4 = 0x14;
            break;
        }
        break;
    case 5:
        Ncm_mssage_disp_req(0x62);
        if (--net_common_w.unk4 <= 0) {
            net_common_w.step2++;
            net_common_w.unk4 = 0x3C;
        } else if (net_common_w.unk4 < 0xB && is_confirm_pressed() != 0) {
            net_common_w.step2++;
            net_common_w.unk4 = 0x3C;
        }
        break;
    case 6:
        Ncm_mssage_disp_req(7);
        if (--net_common_w.unk4 <= 0) {
            net_common_w.step2++;
        } else if (net_common_w.unk4 < 0xB && is_confirm_pressed() != 0) {
            net_common_w.step2++;
        }
        break;
    case 7:
        r = 1;
        break;
    case 0xA:
        switch (net_common_w.unk6) {
        case -0xFF:
            Ncm_mssage_disp_req(0x83);
            res = -0xFF;
            break;
        case -0xFE:
            Ncm_mssage_disp_req(0x91);
            res = -0xFE;
            break;
        case -0xFD:
            res = -0xFD;
            Ncm_mssage_disp_req(0x84);
            break;
        case -0xFC:
            res = -0xFC;
            Ncm_mssage_disp_req(0x84);
            break;
        }
        if (--net_common_w.unk4 <= 0) {
            net_common_w.unk6 = res;
            net_common_w.step2 = 0x14;
            net_common_w.unk4 = 0x14;
        } else if (net_common_w.unk4 < 0xB && is_confirm_pressed() != 0) {
            net_common_w.unk6 = res;
            net_common_w.step2 = 0x14;
            net_common_w.unk4 = 0x14;
        }
        break;
    case 0x14:
        Ncm_mssage_disp_req(0x63);
        if (--net_common_w.unk4 <= 0) {
            net_common_w.step2++;
        } else if (net_common_w.unk4 < 0xB && is_confirm_pressed() != 0) {
            net_common_w.step2++;
            net_common_w.unk4 = 0x14;
        }
        break;
    case 0x15:
        if (--net_common_w.unk4 > 0) {
            break;
        }
        net_common_w.step2++;
    case 0x16:
        r = -1;
        break;
    }
    return r;
}
s16 load_network_card_icon_asset(s32 buf);
void save_net_settings(s32 dst);
void start_card_check(void);
s32 step_card_check(void);
void start_card_format(void);
void clear_settings_load_buffer(void);
void Ncm_spr_kill(u32);
void Ncm_spr_kill2(s32 mask);
void Ncm_menu_disp_req(u8 id);
void Ncm_spr_D_MENU_set(s8, s8);
s32 net_yesno_operation_move(void);
extern u8 D_0068C619[];

#define CS_STEP net_common_w.step2
#define CS_WAIT net_common_w.unk4
#define CS_RES net_common_w.unk6

/* Shuts the yes or no menu: the frame, the cursor and the two choices (the last one closed with its fade when
   the player did not press confirm). */
#define CLOSE_YES_NO_CANCEL()                       \
    Ncm_spr_kill(0x80000);                          \
    Ncm_spr_kill(0x100000);                         \
    if (is_confirm_pressed() != 0) {                \
        Ncm_spr_kill(0x200000);                     \
    } else {                                        \
        Ncm_spr_kill2(0x200000);                    \
    }

/* Checks the memory card before the network settings are saved: a test save, then the card check; offers to
   create the save, to format an unformatted card or to free space, and says when there is no card. Returns 1 when
   the settings are saved, -1 when given up.
   File 1 only. */
s32 check_card_and_save_net_settings(void) {
    s32 r = 0;
    s32 e;

    switch (CS_STEP) {
    case 0:
        CS_STEP = 2;
        net_common_w.unk3 = 0;
        Net_McWorkInit();
        clear_settings_load_buffer();
        net_common_w.unk7A = load_network_card_icon_asset(gOptionsWorkMemory[0] + 0x33F000);
        CS_WAIT = 0x14;
        net_common_w.unkA = 0;
        start_card_save(gOptionsWorkMemory[0] + 0x31F000);
        break;
    case 1:
        CS_STEP++;
        break;
    case 2:
        Ncm_mssage_disp_req(8);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        e = run_card_job();
        CS_RES = e;
        switch (e) {
        case -0xFB:
        case 0:
            CS_STEP++;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
            start_card_check();
            break;
        case -0xFD:
            net_common_w.unk3 = 0;
            CS_STEP = 4;
            CS_WAIT = 0x14;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill(0x200000);
            save_net_settings(gOptionsWorkMemory[0] + 0x31F000);
            break;
        case -0xFF:
            CS_STEP = 0xA;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
            break;
        case -0xFE:
            CS_STEP = 0x28;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
            start_card_check();
            break;
        case -0xFC:
            CS_STEP = 0x14;
            D_0068C619[0] = 1;
            CS_WAIT = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
            start_card_check();
            break;
        case -0x100:
            CS_STEP = 0x3C;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
            break;
        }
        break;
    case 3:
        if (step_card_check() == 0) {
            CS_STEP = 0xA;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            Ncm_spr_D_MENU_set(0, 2);
        } else {
            if (CS_RES == 0) {
                Ncm_mssage_disp_req(0x68);
            } else {
                Ncm_mssage_disp_req(0x65);
            }
            Ncm_menu_disp_req(4);
            if (CS_WAIT != 0 && --CS_WAIT > 0) {
                break;
            }
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.unk3 = 0;
                CS_WAIT = 0x14;
                CS_STEP++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                save_net_settings(gOptionsWorkMemory[0] + 0x31F000);
                break;
            case -1:
                CS_STEP = 0x32;
                CS_WAIT = 0x14;
                CLOSE_YES_NO_CANCEL();
                break;
            }
        }
        break;
    case 4:
        Ncm_mssage_disp_req(9);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        switch (run_card_job()) {
        case 0:
            net_common_w.unk3 = 0;
            CS_WAIT = 0x3C;
            CS_STEP++;
            break;
        case -0xFE:
            net_common_w.unk3 = 0;
            CS_STEP = 0x28;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
            break;
        case -0xFF:
        case -0x100:
            net_common_w.unk3 = 0;
            CS_STEP = 0x1E;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
            break;
        }
        break;
    case 5:
        Ncm_mssage_disp_req(0xA);
        if (--CS_WAIT > 0) {
            if (CS_WAIT < 0xB && is_confirm_pressed() != 0) {
                CS_STEP++;
                CS_WAIT = 0x3C;
            }
        } else {
            CS_STEP++;
            CS_WAIT = 0x3C;
        }
        break;
    case 6:
        Ncm_mssage_disp_req(7);
        if (--CS_WAIT > 0) {
            if (CS_WAIT < 0xB && is_confirm_pressed() != 0) {
                CS_STEP++;
            }
        } else {
            CS_STEP++;
        }
        break;
    case 7:
        r = 1;
        break;
    case 9:
        if (CS_RES == 0) {
            Ncm_mssage_disp_req(0x68);
        } else {
            Ncm_mssage_disp_req(0x65);
        }
        if (--CS_WAIT <= 0) {
            CS_STEP = 0;
        }
        break;
    case 0xA:
        net_common_w.unk8 = -0xFF;
        Ncm_mssage_disp_req(0x66);
        Ncm_menu_disp_req(4);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        switch (net_yesno_operation_move()) {
        case 1:
            CS_STEP++;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill(0x200000);
            break;
        case -1:
            CS_STEP = 0xC;
            CS_WAIT = 0x14;
            CLOSE_YES_NO_CANCEL();
            break;
        }
        break;
    case 0xB:
        r = -1;
        break;
    case 0xC:
        Ncm_mssage_disp_req(0x66);
        if (--CS_WAIT <= 0) {
            CS_STEP = 0;
        }
        break;
    case 0x14:
        if (step_card_check() == 0) {
            CS_STEP = 0xA;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            Ncm_spr_D_MENU_set(0, 2);
        } else {
            net_common_w.unk8 = -0xFC;
            Ncm_mssage_disp_req(0x67);
            Ncm_menu_disp_req(4);
            if (CS_WAIT != 0 && --CS_WAIT > 0) {
                break;
            }
            switch (net_yesno_operation_move()) {
            case 1:
                CS_STEP++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                CS_STEP = 0x16;
                CS_WAIT = 0x14;
                CLOSE_YES_NO_CANCEL();
                break;
            }
        }
        break;
    case 0x15:
        r = -1;
        break;
    case 0x16:
        Ncm_mssage_disp_req(0x67);
        if (--CS_WAIT <= 0) {
            CS_STEP = 0;
        }
        break;
    case 0x1E:
        if (CS_RES == 0) {
            Ncm_mssage_disp_req(0x8D);
        } else {
            Ncm_mssage_disp_req(0x69);
        }
        Ncm_menu_disp_req(4);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        switch (net_yesno_operation_move()) {
        case 1:
            CS_STEP++;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill(0x200000);
            break;
        case -1:
            CS_STEP = 0x20;
            CS_WAIT = 0x14;
            CLOSE_YES_NO_CANCEL();
            break;
        }
        break;
    case 0x1F:
        r = -1;
        break;
    case 0x20:
        if (CS_RES == 0) {
            Ncm_mssage_disp_req(0x8D);
        } else {
            Ncm_mssage_disp_req(0x69);
        }
        if (--CS_WAIT <= 0) {
            CS_STEP = 0;
        }
        break;
    case 0x28:
        if (step_card_check() == 0) {
            CS_STEP = 0xA;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            Ncm_spr_D_MENU_set(0, 2);
        } else {
            net_common_w.unk8 = -0xFE;
            Ncm_mssage_disp_req(0x6A);
            Ncm_menu_disp_req(4);
            if (CS_WAIT != 0 && --CS_WAIT > 0) {
                break;
            }
            switch (net_yesno_operation_move()) {
            case 1:
                CS_STEP++;
                CS_WAIT = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                start_card_format();
                break;
            case -1:
                CS_STEP = 0x31;
                CS_WAIT = 0x14;
                CLOSE_YES_NO_CANCEL();
                break;
            }
        }
        break;
    case 0x29:
        Ncm_mssage_disp_req(0x6B);
        if (CS_WAIT != 0) {
            CS_WAIT--;
            break;
        }
        switch (run_card_job()) {
        case 0:
            CS_STEP = 4;
            CS_WAIT = 1;
            net_common_w.unk79 = net_common_w.unkD;
            save_net_settings(gOptionsWorkMemory[0] + 0x31F000);
            break;
        case -0x100:
            CS_STEP = 0x2D;
            CS_WAIT = 0x3C;
            break;
        }
        break;
    case 0x2A:
        Ncm_mssage_disp_req(0x88);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        if (is_confirm_pressed() != 0) {
            CS_STEP = 0;
        }
        break;
    case 0x2D:
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        CS_STEP++;
        CS_WAIT = 0x14;
        Ncm_spr_D_MENU_set(0, 2);
        break;
    case 0x2E:
        Ncm_mssage_disp_req(0x8C);
        Ncm_menu_disp_req(4);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        switch (net_yesno_operation_move()) {
        case 1:
            CS_STEP++;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill(0x200000);
            break;
        case -1:
            CS_STEP = 0;
            CLOSE_YES_NO_CANCEL();
            break;
        }
        break;
    case 0x2F:
        r = -1;
        break;
    case 0x31:
        Ncm_mssage_disp_req(0x6A);
        if (--CS_WAIT <= 0) {
            CS_STEP = 0x33;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x32:
        if (--CS_WAIT <= 0) {
            CS_STEP++;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x33:
        Ncm_mssage_disp_req(0x78);
        Ncm_menu_disp_req(4);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        switch (net_yesno_operation_move()) {
        case 1:
            CS_STEP++;
            CS_WAIT = 0x14;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill(0x200000);
            break;
        case -1:
            CS_STEP = 0;
            CLOSE_YES_NO_CANCEL();
            break;
        }
        break;
    case 0x34:
        if (--CS_WAIT > 0) {
            break;
        }
        CS_STEP++;
    case 0x35:
        r = -1;
        break;
    case 0x3C:
        Ncm_mssage_disp_req(0x75);
        Ncm_menu_disp_req(4);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        switch (net_yesno_operation_move()) {
        case 1:
            CS_STEP++;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill(0x200000);
            break;
        case -1:
            CS_STEP = 0x3E;
            CS_WAIT = 0x14;
            CLOSE_YES_NO_CANCEL();
            break;
        }
        break;
    case 0x3D:
        r = -1;
        break;
    case 0x3E:
        Ncm_mssage_disp_req(0x75);
        if (--CS_WAIT <= 0) {
            CS_STEP = 0;
        }
        break;
    case 0x46:
        if (--CS_WAIT <= 0) {
            CS_STEP++;
            CS_WAIT = 0x14;
            D_0068C619[0] = 1;
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x47:
        if (CS_RES == 0) {
            Ncm_mssage_disp_req(0x8E);
        } else {
            Ncm_mssage_disp_req(0x87);
        }
        Ncm_menu_disp_req(4);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        switch (net_yesno_operation_move()) {
        case 1:
            CS_STEP++;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill(0x200000);
            break;
        case -1:
            CS_STEP = 0x49;
            CS_WAIT = 0x14;
            CLOSE_YES_NO_CANCEL();
            break;
        }
        break;
    case 0x48:
        r = -1;
        break;
    case 0x49:
        if (CS_RES == 0) {
            Ncm_mssage_disp_req(0x8E);
        } else {
            Ncm_mssage_disp_req(0x87);
        }
        if (--CS_WAIT <= 0) {
            CS_STEP = 0;
        }
        break;
    }
    return r;
}
/* Always 1: the card in `port` is taken to be ready.
   Both games. */
s32 func_00593730(s32 port) {
    return 1;
}

void McActInit(s32 layout);
void McActMain(void);
void McActSaveSet(s32 port, s32 buf);
s16 measure_save_size(s32 buf);
s32 read_pad_presses(void);
void play_cursor_sound(void);
s32 is_cancel_pressed(void);

/* The yes or no menu's cancel: back to `to` after 20 frames with the cursor on the first choice. */
#define YES_NO_BACK_TO(to)                          \
    net_common_w.unk3 = 0;                          \
    CS_STEP = (to);                                 \
    CS_WAIT = 0x14;                                 \
    net_common_w.unkA = 0;                          \
    CLOSE_YES_NO_CANCEL()

/* The yes or no menu's yes: on to the next step after 20 frames, with the menu shut. */
#define YES_NO_NEXT()                               \
    net_common_w.unk3 = 0;                          \
    CS_WAIT = 0x14;                                 \
    CS_STEP++;                                      \
    Ncm_spr_kill(0x80000);                          \
    Ncm_spr_kill(0x100000);                         \
    Ncm_spr_kill(0x200000)

/* Waits out the message, then opens the yes or no menu for the next step. */
#define WAIT_THEN_YES_NO()                          \
    if (--CS_WAIT <= 0) {                           \
        D_0068C619[0] = 0;                          \
        CS_STEP++;                                  \
        CS_WAIT = 0x14;                             \
        Ncm_spr_D_MENU_set(0, 2);                   \
    }

/* The network settings save menu: picks the save slot, then saves the settings to the card through the main
   program's card job, asking whether to format an unformatted card, to overwrite and to try again after each
   card error. Returns 1 when saved, -1 when given up.
   File 1 only. */
s32 run_net_settings_save_menu(void) {
    s32 r = 0;
    s32 pad;

    switch (CS_STEP) {
    case 0:
        net_common_w.unk3 = 0;
        CS_STEP++;
        Net_McWorkInit();
        McActInit(0);
        memset((void *)(gOptionsWorkMemory[0] + 0x31F000), 0, 0x16800);
        break;
    case 1:
        if (func_00593730(1) != 0) {
            net_common_w.unk3 = 0;
            CS_WAIT = 0x14;
            net_common_w.unkA = 0;
            CS_STEP++;
            Ncm_spr_D_MENU_set(0xB, 1);
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x6D);
        Ncm_menu_disp_req(0xB);
        if (CS_WAIT == 0) {
            pad = read_pad_presses();
            if (pad & 1) {
                if (net_common_w.unkA != 0) {
                    play_cursor_sound();
                    net_common_w.unkA = 0;
                }
            } else if (pad & 2) {
                if (net_common_w.unkA != 1) {
                    play_cursor_sound();
                    net_common_w.unkA = 1;
                }
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                CS_STEP++;
                CS_WAIT = 0x14;
                net_common_w.unk7A = measure_save_size(gOptionsWorkMemory[0] + 0x33F000);
                net_common_w.unk79 = net_common_w.unkA;
                save_net_settings(gOptionsWorkMemory[0] + 0x31F000);
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                CS_STEP = 0x64;
                CS_WAIT = 0x14;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(8);
        if (CS_WAIT == 0) {
            CS_RES = run_card_job();
            switch (CS_RES) {
            case 0:
                CS_STEP++;
                CS_WAIT = 0x3C;
                func_00591C00(0);
                func_00591C10();
                McActSaveSet((s8)net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000);
                break;
            case -0xFF:
                CS_STEP = 0x6E;
                break;
            case -0xFE:
                CS_STEP = 0x78;
                break;
            case -0xFD:
                CS_STEP = 0x82;
                break;
            case -0xFC:
                CS_STEP = 0x8C;
                break;
            case -0x100:
                CS_STEP = 0x96;
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 4:
        Ncm_mssage_disp_req(0x5A);
        if (CS_WAIT == 0) {
            McActMain();
            CS_RES = McActResult();
            switch (CS_RES) {
            case 0:
                CS_STEP++;
                CS_WAIT = 0x3C;
                break;
            case -0xFF:
                CS_STEP = 0x6E;
                break;
            case -0xFE:
                CS_STEP = 0x78;
                break;
            case -0x100:
                CS_STEP = 0xA0;
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 5:
        Ncm_mssage_disp_req(0x5B);
        if (CS_WAIT == 0) {
            CS_STEP++;
        } else if (--CS_WAIT < 0xA && is_confirm_pressed() != 0) {
            CS_STEP++;
        }
        break;
    case 6:
        r = 1;
        break;
    case 0x64:
        WAIT_THEN_YES_NO();
        break;
    case 0x65:
        Ncm_mssage_disp_req(0x6E);
        Ncm_menu_disp_req(4);
        if (CS_WAIT == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                YES_NO_NEXT();
                break;
            case -1:
                YES_NO_BACK_TO(0x67);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0x66:
        r = -1;
        break;
    case 0x67:
        if (--CS_WAIT <= 0) {
            net_common_w.unk3 = 0;
            CS_STEP = 2;
            CS_WAIT = 0x14;
            net_common_w.unkA = 0;
            Ncm_spr_D_MENU_set(0xB, 1);
        }
        break;
    case 0x6E:
        WAIT_THEN_YES_NO();
        break;
    case 0x6F:
        Ncm_mssage_disp_req(0x6F);
        Ncm_menu_disp_req(4);
        if (CS_WAIT == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                YES_NO_NEXT();
                break;
            case -1:
                YES_NO_BACK_TO(0x67);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0x70:
        r = -1;
        break;
    case 0x78:
        WAIT_THEN_YES_NO();
        break;
    case 0x79:
        Ncm_mssage_disp_req(0x6A);
        Ncm_menu_disp_req(4);
        if (CS_WAIT == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                YES_NO_NEXT();
                start_card_format();
                break;
            case -1:
                YES_NO_BACK_TO(0x64);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0x7A:
        Ncm_mssage_disp_req(0x6B);
        if (CS_WAIT == 0) {
            CS_RES = run_card_job();
            switch (CS_RES) {
            case 0:
                net_common_w.unk3 = 0;
                CS_STEP = 0x67;
                CS_WAIT = 0x3C;
                net_common_w.unkA = 0;
                break;
            case -0x100:
                D_0068C619[0] = 0;
                CS_WAIT = 0x14;
                CS_STEP++;
                Ncm_spr_D_MENU_set(0, 2);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0x7B:
        Ncm_mssage_disp_req(0x70);
        Ncm_menu_disp_req(4);
        if (CS_WAIT == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                YES_NO_NEXT();
                start_card_format();
                break;
            case -1:
                YES_NO_BACK_TO(0x67);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0x7C:
        r = -1;
        break;
    case 0x82:
        if (--CS_WAIT <= 0) {
            D_0068C619[0] = 0;
            CS_STEP++;
            CS_WAIT = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
            McActCheckSet();
        }
        break;
    case 0x83:
        Ncm_mssage_disp_req(0x71);
        Ncm_menu_disp_req(4);
        if (step_card_check() == 0) {
            D_0068C619[0] = 0;
            CS_STEP = 0xAA;
            CS_WAIT = 0x14;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else if (CS_WAIT == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.unk3 = 0;
                CS_STEP = 4;
                CS_WAIT = 0x14;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                McActStopSet();
                func_00591C20();
                McActSaveSet((s8)net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000);
                break;
            case -1:
                YES_NO_BACK_TO(0x64);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0x8C:
        WAIT_THEN_YES_NO();
        break;
    case 0x8D:
        Ncm_mssage_disp_req(0x72);
        Ncm_menu_disp_req(4);
        if (CS_WAIT == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                YES_NO_NEXT();
                func_00591C20();
                McActSaveSet((s8)net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000);
                break;
            case -1:
                YES_NO_BACK_TO(0x67);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0x8E:
        r = -1;
        break;
    case 0x96:
        WAIT_THEN_YES_NO();
        break;
    case 0x97:
        Ncm_mssage_disp_req(0x76);
        Ncm_menu_disp_req(4);
        if (CS_WAIT == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                YES_NO_NEXT();
                func_00591C20();
                McActSaveSet((s8)net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000);
                break;
            case -1:
                YES_NO_BACK_TO(0x67);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0x98:
        r = -1;
        break;
    case 0xA0:
        WAIT_THEN_YES_NO();
        break;
    case 0xA1:
        Ncm_mssage_disp_req(0x73);
        Ncm_menu_disp_req(4);
        if (CS_WAIT == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                YES_NO_NEXT();
                func_00591C20();
                McActSaveSet((s8)net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000);
                break;
            case -1:
                YES_NO_BACK_TO(0x67);
                break;
            }
        } else {
            CS_WAIT--;
        }
        break;
    case 0xA2:
        r = -1;
        break;
    case 0xAA:
        if (--CS_WAIT <= 0) {
            CS_STEP++;
            CS_WAIT = 0x14;
            Ncm_spr_D_MENU_set(0, 2);
            McActStopSet();
        }
        break;
    case 0xAB:
        Ncm_mssage_disp_req(0x8A);
        Ncm_menu_disp_req(4);
        if (CS_WAIT != 0 && --CS_WAIT > 0) {
            break;
        }
        switch (net_yesno_operation_move()) {
        case 1:
            CS_STEP++;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill(0x200000);
            break;
        case -1:
            YES_NO_BACK_TO(0x67);
            break;
        }
        break;
    case 0xAC:
        r = -1;
        break;
    }
    return r;
}
/* Runs the main program's memory card check and save screens for the network: 0 while they run, 1 when they ended
   well, -1 when the card reported an error.
   File 1 only. */
s32 run_card_screen(void) {
    s32 r = 0;

    switch (D_0068C66C[0]) {
    case 0:
        func_001C0940(4, 1);
        D_0068C66C[0]++;
        break;
    case 1:
        if (func_001C0C20() == 0) {
            s32 err = McActResult();

            D_0068C66D[0] = 0;
            D_0068C66C[0] = 0;
            if (err == 0) {
                r = 1;
            } else {
                r = -1;
            }
        }
        break;
    }
    return r;
}

/* Opens a dialog on the save screen: remembers which step comes afterwards and which message to show, then moves to
   the step that opens the dialog.
   Both games. */
// src: MH1 0x0028A110
void dialog_open_set(s8 step, s8 message) {
    net_common_w.unk7D = step;
    net_common_w.unk7E = message;
    net_common_w.unk7C = 0x64;
    net_common_w.unk4 = 8;
    net_common_w.unk6 = 0x3A2;
}

/* Closes the save screen's dialog, then goes on to `step`.
   Both games. */
// src: MH2 0x007D2890
// src: MH1 0x0028A150
void dialog_close_set(s8 step) {
    net_common_w.unk7D = step;
    net_common_w.unk7C = 0x6E;
}

extern s32 D_0023C08C;
extern s32 D_0023C0D8;          /* the card buffer the save screen uses */
extern s32 D_00306608[];
s16 load_network_card_icon_asset(s32 buf);
void save_net_settings(s32 dst);
void start_card_check(void);
s32 step_card_check(void);
void Net_DrawCountdown(void);
void do_nothing_b(void);
void func_005D5B30(s32 v);
s32 mc_bs_chg(s8 message);

void McActNewClr(void);
void McActStopSet();
s32 McActConChk(s32 port);
void Ncm_spr_kill(u32);

/* The memory card part of the DNAS connection: saves the icon and the settings block to the card and checks the
   card again; when the card is missing, full or changed, it shows why and waits for the card (holding the step
   until McActConChk sees a card) before trying again. Returns 1 when saved, -1 when given up.
   File 1 only. */
s32 dnas_connect_state_machine(void) {
    s32 r = 0;

    switch (net_common_w.step2) {
    case 0:
        net_common_w.unk3 = 0;
        net_common_w.step2++;
        Net_McWorkInit();
        net_common_w.unk8 = 0;
        net_common_w.unk79 = net_common_w.unkD;
        break;
    case 1:
        if (func_00593730(0) != 0) {
            net_common_w.unk3 = 0;
            net_common_w.unk4 = 0x14;
            net_common_w.step2++;
            init_card_work();
            net_common_w.unk7A = load_network_card_icon_asset(gOptionsWorkMemory[0] + 0x33F000);
            start_card_save(gOptionsWorkMemory[0] + 0x31F000);
        }
        break;
    case 2:
        Ncm_mssage_disp_req(8);
        if (net_common_w.unk4 != 0) {
            net_common_w.unk4--;
            break;
        }
        switch (run_card_job()) {
        case -0xFB:
        case 0:
            net_common_w.step2++;
            net_common_w.unk4 = 0x3C;
            net_common_w.unk79 = net_common_w.unkD;
            save_net_settings(gOptionsWorkMemory[0] + 0x31F000);
            McActNewClr();
            break;
        case -1:
            break;
        case -0xFF:
            net_common_w.step2 = 0x14;
            net_common_w.unk4 = 0x384;
            start_card_check();
            break;
        case -0x100:
            net_common_w.step2 = 0x28;
            net_common_w.unk4 = 0x384;
            start_card_check();
            break;
        default:
            net_common_w.step2 = 0x1E;
            net_common_w.unk4 = 0x384;
            start_card_check();
            break;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(9);
        if (net_common_w.unk4 != 0) {
            net_common_w.unk4--;
            break;
        }
        switch (run_card_job()) {
        case 0:
            net_common_w.step2++;
            net_common_w.unk4 = 0x3C;
            McActNewClr();
            break;
        case -1:
            break;
        case -0xFF:
            net_common_w.step2 = 0x14;
            net_common_w.unk4 = 0x384;
            start_card_check();
            break;
        case -0x100:
            net_common_w.step2 = 0x28;
            net_common_w.unk4 = 0x384;
            break;
        }
        break;
    case 4:
        Ncm_mssage_disp_req(0xA);
        if (--net_common_w.unk4 > 0) {
            if (net_common_w.unk4 < 0xB && is_confirm_pressed() != 0) {
                net_common_w.step2++;
            }
        } else {
            net_common_w.step2++;
        }
        break;
    case 5:
        r = 1;
        break;
    case 0x14:
        net_common_w.unk8 = -0xFF;
        Ncm_mssage_disp_req(0xD);
        Ncm_mssage_disp_req(0xE);
        if (net_common_w.unk4 > 0) {
            net_common_w.unk4--;
        }
        if (net_common_w.unk4 < 0x349 && is_confirm_pressed() != 0) {
            net_common_w.step2++;
            McActStopSet();
            Ncm_spr_kill(0x400);
        } else {
            run_card_job();
            if (McActConChk(0) != 0) {
                McActStopSet();
                net_common_w.step2 = 0x19;
                net_common_w.unk4 = 0x14;
            }
        }
        break;
    case 0x15:
        r = -1;
        break;
    case 0x19:
        net_common_w.unk3 = 0;
        net_common_w.step2 = 2;
        net_common_w.unk4 = 0x14;
        start_card_save(gOptionsWorkMemory[0] + 0x31F000);
        break;
    case 0x1E:
        net_common_w.unk8 = -0xFD;
        Ncm_mssage_disp_req(0xF);
        Ncm_mssage_disp_req(0x10);
        if (net_common_w.unk4 > 0) {
            net_common_w.unk4--;
        }
        if (net_common_w.unk4 < 0x349 && is_confirm_pressed() != 0) {
            net_common_w.step2 = 0x15;
            McActStopSet();
            Ncm_spr_kill(0x400);
        } else {
            run_card_job();
            if (McActConChk(0) == 0) {
                McActStopSet();
                net_common_w.step2 = 0x19;
                net_common_w.unk4 = 0x14;
            }
        }
        break;
    case 0x23:
        Ncm_mssage_disp_req(0xF);
        Ncm_mssage_disp_req(0x10);
        if (net_common_w.unk4 > 0) {
            net_common_w.unk4--;
        }
        if (net_common_w.unk4 < 0xB && is_confirm_pressed() != 0) {
            net_common_w.step2 = 0x15;
            McActStopSet();
            Ncm_spr_kill(0x400);
        } else {
            switch (step_card_check()) {
            case 1:
                McActStopSet();
                net_common_w.step2 = 0x19;
                net_common_w.unk4 = 0x14;
                break;
            case 0:
                break;
            }
        }
        break;
    case 0x28:
        Ncm_mssage_disp_req(0xB);
        Ncm_mssage_disp_req(0xC);
        if (net_common_w.unk4 > 0) {
            net_common_w.unk4--;
        }
        if (net_common_w.unk4 < 0x349 && is_confirm_pressed() != 0) {
            net_common_w.step2 = 0x15;
            Ncm_spr_kill(0x400);
        } else {
            run_card_job();
            if (McActConChk(0) == 0) {
                McActStopSet();
                net_common_w.step2 = 0x19;
                net_common_w.unk4 = 0x14;
            }
        }
        break;
    case 0x29:
        r = -1;
        break;
    }
    return r;
}
void *memset(void *, int, int);
s32 net_shot_ok_ck(s32 pad);
void McActCheckSet();
void create_predefined_modal_text_callback(s32);
void request_modal_close_by_id_or_all_marker(s32);
void create_modal_with_choice_cursor(s32, void *);
extern u8 D_0068C619[];

/* The lobby's save of the network settings: copies the settings into the save buffer, checks the card and saves
   the icon and the settings, with the lobby's message windows for each stage and for the card's errors. Returns 1
   when saved, -1 when given up.
   Both games. */
s32 save_net_settings_lobby_screen(void) {
    s32 r = 0;

    switch (net_common_w.unk7C) {
    case 0:
        net_common_w.unk3 = 0;
        net_common_w.unk7C++;
        Net_McWorkInit();
        net_common_w.unk79 = net_common_w.unkD;
        memset((void *)(D_00306608[0] + 0x20000), 0, NET_SAVE_SIZE);
        memcpy((void *)(D_00306608[0] + 0x20000), CNFile, NET_SAVE_SIZE);
        dialog_open_set(1, 0x1D);
        break;
    case 1:
        if (func_00593730(0) != 0) {
            net_common_w.unk3 = 0;
            net_common_w.unk4 = 0xA;
            net_common_w.unk7C++;
            init_card_work();
            net_common_w.unk7A = load_network_card_icon_asset(D_00306608[0] + 0x40000);
            net_common_w.unk4 = 0xA;
            net_common_w.unkA = 0;
            start_card_save(D_00306608[0] + 0x20000);
        }
        break;
    case 2:
        net_common_w.unkA = run_card_job();
        switch (net_common_w.unkA) {
        case -0xFB:
        case 0:
            dialog_close_set(3);
            break;
        case -1:
            break;
        case -0x100:
            dialog_close_set(0x3C);
            break;
        case -0xFF:
            dialog_close_set(0x1E);
            break;
        case -0xFC:
        case -0xFD:
        case -0xFE:
            dialog_close_set(0x46);
            break;
        }
        break;
    case 3:
        dialog_open_set(4, 0x31);
        save_net_settings(D_00306608[0] + 0x20000);
        break;
    case 4:
        net_common_w.unkA = run_card_job();
        if (net_common_w.unkA != -1) {
            dialog_close_set(5);
        }
        break;
    case 5:
        switch (net_common_w.unkA) {
        case 0:
            dialog_open_set(6, 0x32);
            break;
        default:
            net_common_w.unk7C = 0x3C;
            net_common_w.unk7D = 0;
            break;
        }
        break;
    case 6:
        net_common_w.unk7C++;
        net_common_w.unk4 = 0x96;
    case 7:
        if (--net_common_w.unk4 < 0x79) {
            if (net_common_w.unk4 == 0 || net_shot_ok_ck(0) != 0) {
                dialog_close_set(0x5A);
            }
        }
        break;
    case 0x1E:
        dialog_open_set(0x1F, 0x2C);
        McActCheckSet();
        break;
    case 0x1F:
        Net_DrawCountdown();
        if (step_card_check() != 0) {
            dialog_close_set(0);
        } else if (net_shot_ok_ck(0) != 0 || net_common_w.unk6 == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x28:
        dialog_open_set(0x29, 0x2D);
        start_card_check();
        break;
    case 0x29:
        Net_DrawCountdown();
        if (step_card_check() == 0) {
            net_common_w.unk7C = 0x1F;
        } else if (net_shot_ok_ck(0) != 0 || net_common_w.unk6 == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x32:
        dialog_open_set(0x33, 0x68);
        break;
    case 0x33:
        Net_DrawCountdown();
        if (net_shot_ok_ck(0) != 0) {
            dialog_close_set(0x5B);
        } else if (net_common_w.unk6 == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x3C:
        dialog_open_set(0x33, 0x23);
        break;
    case 0x46:
        dialog_open_set(0x29, 0x72);
        McActCheckSet();
        break;
    case 0x5A:
        r = 1;
    clear:
        net_common_w.unk7D = 0;
        net_common_w.unk7C = 0;
        break;
    case 0x5B:
        r = -1;
        goto clear;
    case 0x5C:
        r = -1;
        goto clear;
    case 0x64:
        net_common_w.unk7C++;
        create_predefined_modal_text_callback(net_common_w.unk7E);
        break;
    case 0x65:
        if (--net_common_w.unk4 == 0) {
            net_common_w.unk7C = net_common_w.unk7D;
            net_common_w.unk7D = 0;
        }
        break;
    case 0x6E:
        net_common_w.unk7C++;
        net_common_w.unk4 = 3;
        request_modal_close_by_id_or_all_marker(net_common_w.unk7E);
        break;
    case 0x6F:
        if (--net_common_w.unk4 == 0) {
            net_common_w.unk7C = net_common_w.unk7D;
            net_common_w.unk7D = 0;
        }
        break;
    case 0x78:
        net_common_w.unk7C++;
        create_modal_with_choice_cursor(net_common_w.unk7E, D_0068C619);
        break;
    case 0x79:
        if (--net_common_w.unk4 == 0) {
            net_common_w.unk7C = net_common_w.unk7D;
            net_common_w.unk7D = 0;
        }
        break;
    case 0x82:
        net_common_w.unk7C++;
        break;
    case 0x83:
        if (--net_common_w.unk4 == 0) {
            net_common_w.unk7C = 0x6E;
        }
        break;
    }
    return r;
}
/* The network settings save screen: checks the card, saves the icon and the settings with a dialog for each
   stage, and shows the card error's message when one fails. Returns 1 when saved, -1 when given up.
   File 1 only. */
s32 save_net_settings_card_screen(void) {
    s32 r = 0;
    s32 base;

    switch (net_common_w.unk7C) {
    case 0:
        net_common_w.unk3 = 0;
        Net_McWorkInit();
        net_common_w.unk79 = net_common_w.unkD;
        dialog_open_set(1, 0x1D);
        base = gOptionsWorkMemory[0] + 0x2FF000;
        if (D_0023C08C == base) {
            D_0023C0D8 = D_00306608[0];
        } else {
            D_0023C0D8 = base;
        }
        break;
    case 1:
        if (func_00593730(0) != 0) {
            net_common_w.unk7D = 0;
            net_common_w.unk7C++;
            init_card_work();
            net_common_w.unk7A = load_network_card_icon_asset(D_0023C0D8 + 0x40000);
            start_card_save(D_0023C0D8 + 0x20000);
        }
        break;
    case 2:
        net_common_w.unkA = run_card_job();
        switch (net_common_w.unkA) {
        case -0xFB:
        case 0:
            net_common_w.unk7C++;
            break;
        case -0x100:
            net_common_w.unk7C = 0x3C;
            break;
        case -0xFF:
            net_common_w.unk7C = 0x1E;
            break;
        case -0xFC:
        case -0xFD:
        case -0xFE:
            net_common_w.unk7C = 0x46;
            break;
        }
        net_common_w.unk7D = 0;
        break;
    case 3:
        dialog_open_set(4, 0x31);
        save_net_settings(D_0023C0D8 + 0x20000);
        break;
    case 4:
        net_common_w.unkA = run_card_job();
        if (net_common_w.unkA != -1) {
            dialog_close_set(5);
        }
        break;
    case 5:
        switch (net_common_w.unkA) {
        case 0:
            dialog_open_set(6, 0x32);
            break;
        default:
            net_common_w.unk7C = 0x3C;
            net_common_w.unk7D = 0;
            break;
        }
        break;
    case 6:
        net_common_w.unk7C++;
        net_common_w.unk4 = 0x96;
    case 7:
        if (--net_common_w.unk4 < 0x79) {
            if (net_common_w.unk4 == 0 || is_confirm_pressed() != 0) {
                dialog_close_set(0x5A);
            }
        }
        break;
    case 0x1E:
        dialog_open_set(0x1F, 0x2C);
        start_card_check();
        break;
    case 0x1F:
        Net_DrawCountdown();
        if (step_card_check() != 0) {
            dialog_close_set(0);
        } else if (is_confirm_pressed() != 0 || net_common_w.unk6 == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x3C:
        dialog_open_set(0x3D, 0x23);
        break;
    case 0x3D:
        Net_DrawCountdown();
        if (is_confirm_pressed() != 0) {
            dialog_close_set(0x5B);
        } else if (net_common_w.unk6 == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x46:
        dialog_open_set(0x47, 0x72);
        start_card_check();
        break;
    case 0x47:
        Net_DrawCountdown();
        if (step_card_check() == 0) {
            dialog_close_set(0x1F);
        } else if (is_confirm_pressed() != 0 || net_common_w.unk6 == 0) {
            dialog_close_set(0x5C);
        }
        break;
    case 0x5A:
        r = 1;
    clear:
        net_common_w.unk7D = 0;
        net_common_w.unk7C = 0;
        net_common_w.unk4 = 0;
        net_common_w.unk6 = 0;
        break;
    case 0x5B:
        r = -1;
        goto clear;
    case 0x5C:
        r = -1;
        goto clear;
    case 0x64:
        net_common_w.unk7C++;
        func_005D5B30(mc_bs_chg(net_common_w.unk7E));
        break;
    case 0x65:
        if (--net_common_w.unk4 == 0) {
            net_common_w.unk7C = net_common_w.unk7D;
            net_common_w.unk7D = 0;
        }
        break;
    case 0x6E:
        net_common_w.unk7C++;
        net_common_w.unk4 = 3;
        do_nothing_b();
        net_common_w.unk7E = 0;
        break;
    case 0x6F:
        if (--net_common_w.unk4 == 0) {
            net_common_w.unk7C = net_common_w.unk7D;
            net_common_w.unk7D = 0;
        }
        break;
    case 0x78:
        net_common_w.unk7C++;
        break;
    case 0x79:
        if (--net_common_w.unk4 == 0) {
            net_common_w.unk7C = net_common_w.unk7D;
            net_common_w.unk7D = 0;
        }
        break;
    case 0x82:
        net_common_w.unk7E = 0;
        net_common_w.unk7C++;
        break;
    case 0x83:
        if (--net_common_w.unk4 == 0) {
            net_common_w.unk7C = 0x6E;
        }
        break;
    }
    return r;
}
/* Turns a message number of the save screen's dialog into the browser's error number; 0 for the messages that have
   none. The name is Capcom's (Monster Hunter's symbols).
   Both games. */
// src: MH2 0x007D3370
// src: MH1 0x0028B210
s32 mc_bs_chg(s8 message) {
    s32 error;

    error = 0;
    switch (message) {
    case 29:
        error = 20;
        break;
    case 49:
        error = 40;
        break;
    case 50:
        error = 41;
        break;
    case 44:
        error = -10;
        break;
    case 35:
        error = -21;
        break;
    case 114:
        error = -23;
        break;
    }
    return error;
}
