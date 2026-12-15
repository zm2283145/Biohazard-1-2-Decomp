/* BOTH GAMES | online > lobby > web pages > browser steps > changing_step.c */
/* NETWK.BIN: sends the browser to another step.
   The browser is a state machine: a mode, then a step within it (BrowserState.mode and .step). Each To_ function
   here picks one: receiving a page, showing it, or ending the browser. */

#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "web_pages.h"
#include "capcom/browser.h"

#define gBrowserState ((BrowserState *)D_0023C090)
#define gBrowserSub ((BrowserSub *)D_0023C094)

int BsSetRenderState(s32, u32);
extern s32 D_0068C61C[];
void reset_net_screens(s32);
void Net_work_init_all(void);
s32 func_0058E1D0(void);
void load_netdnas_overlay(void);
void load_overlay_5_and_record(void);

/* Empty. */
void BsRetValOnly(void) {
}

/* Empty. */
void Dialog_EmptyStep(void) {
}

/* Sends the browser to mode 1, step 0, with no object in use. */
void func_0056C790(void) {
    gBrowserSub->activeObj = 0;
    D_0023C08C->unk69014 = 0;
    gBrowserState->mode = 1;
    gBrowserState->step = 0;
    gBrowserState->sub = 0;
}

/* Sends the browser to the step that receives a page's source (mode 1, step 1). */
void To_BodyMain_RcvSrc(void) {
    gBrowserState->histDir = 0;
    gBrowserState->page = 1;
    gBrowserSub->activeObj = 0;
    D_0023C08C->unk69014 = 0;
    gBrowserState->mode = 1;
    gBrowserState->step = 1;
    gBrowserState->sub = 0;
    if (*((u8 *)D_0023C08C + 0x60DC7) == 0) {
        gBrowserState->fade = -0x10;
    }
    if (D_0023C08C->unk5FFC0[0] == 0) {
        gBrowserState->fade = 0;
        if (gBrowserState->initMode != 0) {
            gBrowserState->bgColor = 0xFF000000;
        }
    }
}

/* Sends the browser to the step that shows the page (mode 1, step 5). */
void To_BodyMain_ActDsp(void) {
    gBrowserState->page = PAGE_LOAD_DONE;
    D_0023C08C->unk68E85 = 1;
    gBrowserState->mode = 1;
    gBrowserState->step = 5;
}

/* Sends the browser to its end (mode 2), with mode telling why. */
void To_QuitMain_Init(u8 mode) {
    gBrowserState->page = mode;
    gBrowserState->mode = 2;
    gBrowserState->step = 0;
    gBrowserSub->dlgStep = 2;
    BsSetRenderState(0x14, 0xFF000000);
}

/* Empty. */
void func_005897E0(void) {
}

/* Leaves the network screens for overlay 5 (mode 0) or 4 (mode 1) once func_0058E1D0 is 0; returns 1 when done. */
s32 Net_LoadOverlay(s32 mode) {
    s32 done = 0;

    if (func_0058E1D0() == 0) {
        switch (mode) {
        case 0:
            reset_net_screens(0);
            Net_work_init_all();
            D_0068C61C[0] = 0;
            load_overlay_5_and_record();
            break;
        case 1:
            reset_net_screens(0);
            Net_work_init_all();
            D_0068C61C[0] = 0;
            load_netdnas_overlay();
            break;
        case 2:
            break;
        }
        done = 1;
    }
    return done;
}
