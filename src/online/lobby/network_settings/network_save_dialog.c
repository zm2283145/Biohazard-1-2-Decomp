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
    u8 unk0[4];
    s16 unk4;                       /* 0x4 */
    s16 unk6;                       /* 0x6 */
    u8 unk8[0x7C - 8];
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
