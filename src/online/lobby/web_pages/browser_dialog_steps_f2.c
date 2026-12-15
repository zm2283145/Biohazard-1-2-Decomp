/* FILE 2 ONLY | online > lobby > web pages > browser_dialog_steps_f2.c */
/* NETWK.BIN, File 2: the web browser's own steps in File 2: posting, the address dialog, the account page, and
   leaving a page. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"

extern u8 *D_0023C090;
extern u8 f2_D_0024B328;
void MoveAndTransSet(void);
void CheckAllImages(void);
void BsUrlSet();
void func_0056DFE0();
void To_BodyMain_RcvSrc(void);
extern char *D_0023C098;
extern s8 D_0024B324;
extern char D_005F2F68[], D_005F2F70[];
s32 strcmp(const char *, const char *);
s32 func_0056E070(char *, char *);
void SetNextURL(char *);
void func_005783D0(void);
extern u8 D_0023C0BC, D_0024AEF8;
extern s32 D_0023C05C;
void func_005763A0(void);
void link_browser_free_node_pool(void);
void func_0056CAD0(s32);
void BsWorkMove(s32);
void TransSet();
void BsDialogTrans();
s32 func_0056ED60();
s32 func_005D5960();

extern s32 D_0024B320;

/* BsPoster04_PostData4 (browser_steps/posting_to_the_server.c): the browser's next step. */
void BsPoster_NextStep(void) {
    D_0023C090[2]++;
}

/* The action of the browser's address dialog: checks the images, or loads the page whose address was typed
   (route_browser_dialog_url_request_action of browser_steps/waiting_for_requests_to_end.c, also setting f2_D_0024B328
   before the page loads). */
void Browser_AddressAction(void) {
    MoveAndTransSet();
    switch (D_0023C090[0x2E]) {
    case 8:
        CheckAllImages();
        break;
    case 10:
        BsUrlSet(D_0023C08C->unk4F97C, D_0023C090 + 0x3B);
        func_0056DFE0(D_0023C08C->unk4F97C);
        f2_D_0024B328 = 1;
        To_BodyMain_RcvSrc();
        break;
    }
}

/* Opens the account page in the browser when there is an address for it; else shows the account entry window. */
void Browser_OpenAccount(void) {
    char *url;
    char *id;

    if (D_0024B324 != 0) {
        D_0024AEF8 = 0;
        url = D_0023C098 + 0x11D;
        if (*(u8 *)url != 0) {
            SetNextURL(url);
            id = (char *)D_0023C090 + 0x55D;
            if (*(u8 *)id != 0 && strcmp(id, D_0023C098) != 0) {
                func_0056E070(D_005F2F68, (char *)D_0023C090 + 0x55D);
            } else {
                func_0056E070(D_005F2F68, D_0023C098);
            }
            func_0056E070(D_005F2F70, D_0023C098 + 0x11);
            BsUrlSet(D_0023C08C->unk4F97C, D_0023C098 + 0x11D);
            func_0056DFE0(D_0023C08C->unk4F97C);
            f2_D_0024B328 = 1;
            D_0023C08C->unk68E85 = 3;
            D_0023C090[2] = 4;
            return;
        }
    }
    D_0023C08C->unk60DC4 = 0;
    D_0023C08C->unk68E7E = 4;
    D_0023C08C->unk68E7F = 5;
    D_0023C08C->unk68E82 = 5;
    D_0023C08C->unk68E81 = 5;
    D_0023C08C->unk68E80 = 5;
    D_0023C08C->unk68E83 = 2;
    D_0023C08C->unk68E84 = 3;
    D_0023C08C->unk68E85 = 0xC;
    D_0023C08C->unk68E86 = 3;
    if ((s8)D_0023C090[0x36] == 0) {
        func_005783D0();
    }
    D_0023C090[2] = 1;
}

/* Leaves the page as the browser always does, then sets File 2's retry flag and resets the browser. */
void Browser_LeaveRetry(void) {
    func_005763A0();
    if (D_0023C0BC != 0) {
        D_0023C0BC = 3;
    }
    link_browser_free_node_pool();
    switch (D_0023C090[0x2E]) {
    case 0:
        FIELD(D_0023C08C, s32, 0x6901C) = 3;
        D_0023C090[1] = 2;
        D_0023C090[2] = 0;
        break;
    case 5:
        D_0023C090[1] = 2;
        D_0023C090[2] = 0;
        break;
    }
    D_0023C05C = 1;
    if (D_0024B324 != 0) {
        D_0023C05C = -0x64;
    }
    if (D_0023C08C->unk60DC6[2] != 0) {
        func_0056CAD0(-0x64);
    }
}

/* Once the page's address is ready, sets up the browser's dialog. */
void Browser_SetupDialog(void) {
    BsWorkMove(6);
    TransSet(BsDialogTrans);
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
        f2_D_0024B328 = 0;
        D_0023C098[0x11D] = 0;
        D_0023C08C->unk60DC4 = 0;
        D_0023C08C->unk68E7E = 4;
        D_0023C08C->unk68E7F = 5;
        D_0023C08C->unk68E82 = 5;
        D_0023C08C->unk68E81 = 5;
        D_0023C08C->unk68E80 = 5;
        D_0023C08C->unk68E83 = 2;
        D_0023C08C->unk68E84 = 3;
        D_0023C08C->unk68E85 = 0xC;
        D_0023C08C->unk68E86 = 3;
        if ((s8)D_0023C090[0x36] == 0) {
            func_005783D0();
        }
        D_0023C090[2] = 1;
    }
}

/* Returns 1 while the browser's dialog has nothing to do. */
s8 Browser_IsDialogIdle(void) {
    return !D_0023C090[0x2E];
}

/* Calls func_005D5960, which writes the changed account into the save file. */
s32 func_00567360(void) {
    return func_005D5960();
}

/* Does nothing: an empty function the game keeps. */
void func_00567B00(void) {
}

/* Does nothing: an empty function the game keeps. */
void func_0056D830(void) {
}

/* Leaves the web browser with result 1. */
void Browser_Leave(void) {
    func_0056CAD0(1);
    if (D_0024AEF8 == 3) {
        D_0024B320 = -0x64;
    }
}

/* Clears the browser's mode. */
void Browser_ClearMode(void) {
    D_0024AEF8 = 0;
}
