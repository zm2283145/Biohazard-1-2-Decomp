/* BOTH GAMES | online > lobby > network settings > network_save_dialog.c */
/* NETWK.BIN: the dialog that saves the network settings to the memory card (the same code as Monster Hunter's
   network save dialog): opening and closing the dialog, and the step that runs the memory card screen. */
#include "common.h"
#include "task.h"

int McActResult();
extern s8 D_0068C66C[], D_0068C66D[];
void func_001C0940(s32, s32);
s32 func_001C0C20(void);

/* The network screens' work (net_common_w), as far as this file uses it. */
typedef struct {
    u8 unk0[2];
    u8 step2;                       /* 0x2: save_and_check_net_settings_card's step */
    u8 unk3;                        /* 0x3 */
    s16 unk4;                       /* 0x4: a countdown */
    s16 unk6;                       /* 0x6: the memory card error */
    u8 unk8[2];
    s16 unkA;                       /* 0xA */
    u8 unkC;
    u8 unkD;                        /* 0xD */
    u8 unkE[0x79 - 0xE];
    u8 unk79;                       /* 0x79 */
    u8 unk7A[0x7C - 0x7A];
    s8 unk7C;                       /* 0x7C: the save's step */
    s8 unk7D;                       /* 0x7D */
    s8 unk7E;                       /* 0x7E */
} NetCommonWork;

extern NetCommonWork net_common_w;

/* Always 1.
   File 1 only. */
s32 func_00591C00(void) {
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
void Net_McWorkInit(void);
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
            memcpy(CNFile, (void *)(gOptionsWorkMemory[0] + 0x31F000), 0x1BEC);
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
/* Always 1.
   Both games. */
s32 func_00593730(void) {
    return 1;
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
