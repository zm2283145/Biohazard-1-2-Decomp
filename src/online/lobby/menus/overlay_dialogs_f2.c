/* FILE 2 ONLY | online > lobby > menus > overlay_dialogs_f2.c */
/* NETWK.BIN, File 2: the dialogs shown over the lobby screens (asked for by the work's two dialog requests), and
   the timer that repeats while one is up. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"

void request_modal_close_by_id_or_all_marker(s32);
void clear_task_busy_flag(u8 *);
void Notice_StepCountdown(NetF2Work *);
void Notice_StepConfirm(NetF2Work *);
void Dialog_ClearSteps(NetF2Work *);
void Download_StepFiles(NetF2Work *);
void Notice_StepMessage(NetF2Work *);
void Dialog_EndToFrontEnd(NetF2Work *);
s32 reset_to_frontend_mode_11(NetF2Work *);

/* Runs the server notice box when one is waiting and the screen allows it.
   File 2 only. */
s32 NoticeDialog_Run(NetF2Work *w) {
    if (w->unk76B0 != 0) {
        return 0;
    }
    if (w->unk76BC == 0) {
        return 0;
    }
    if ((s8)w->unk45A == 0) {
        return 0;
    }
    if ((s8)w->unk0 == 0) {
        return 0;
    }
    if ((s8)w->unk0 == 6) {
        return 0;
    }
    if ((s8)w->unk0 == 7) {
        return 0;
    }
    if ((s8)w->unk0 == 5) {
        return 0;
    }
    if ((s8)w->unk455 != 0) {
        return 0;
    }
    if ((s8)w->unk42C[0] == 1) {
        clear_task_busy_flag((u8 *)w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    switch (w->unk79CE) {
    case 0:
        Notice_StepCountdown(w);
        break;
    case 1:
        Notice_StepConfirm(w);
        break;
    case 2:
        Dialog_ClearSteps(w);
        break;
    }
    return 1;
}

/* Closes the notice box: clears its request flag and its steps.
   File 2 only. */
void Dialog_ClearSteps(NetF2Work *work) {
    work->unk76BC = 0;
    work->unk79CE = 0;
    work->unk79CF = 0;
    work->unk79D6 = 0;
    work->unk79D0[2] = 0;
}

/* Runs the file download box when one is waiting and the screen allows it.
   File 2 only. */
s32 DownloadDialog_Run(NetF2Work *w) {
    if (w->unk76B0 == 0) {
        return 0;
    }
    if ((s8)w->unk45A == 0) {
        return 0;
    }
    if ((s8)w->unk0 == 0) {
        return 0;
    }
    if ((s8)w->unk0 == 6) {
        return 0;
    }
    if ((s8)w->unk0 == 7) {
        return 0;
    }
    if ((s8)w->unk0 == 5) {
        return 0;
    }
    if ((s8)w->unk0 == 0xC) {
        return 0;
    }
    if ((s8)w->unk455 != 0) {
        return 0;
    }
    if ((s8)w->unk42C[0] == 1) {
        clear_task_busy_flag((u8 *)w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    switch (w->unk76B1) {
    case 0:
        Download_StepFiles(w);
        break;
    case 1:
        Notice_StepMessage(w);
        break;
    case 2:
        Dialog_EndToFrontEnd(w);
        break;
    }
    return 1;
}

/* Ends the dialogs over the screen and goes back to the front end's lobby state.
   File 2 only. */
void Dialog_EndToFrontEnd(NetF2Work *work) {
    work->unk76B0 = 0;
    work->unk76B1 = 0;
    work->unk76B2 = 0;
    if (work->unk76BC != 0) {
        work->unk79CE = 0;
        work->unk79CF = 0;
        work->unk79D6 = 0;
        work->unk79D0[2] = 0;
    }
    reset_to_frontend_mode_11(work);
}

/* While on, counts 1800 frames (a minute at 30 a second), then raises a flag and starts again.
   File 2 only. */
void tick_minute_flag(NetF2Work *w) {
    if (w->unk13F7 != 0) {
        w->unk13F4--;
        if (w->unk13F4 < 0) {
            w->unk13F4 = 0x708;
            w->unk13F6 = 1;
        }
    }
}
