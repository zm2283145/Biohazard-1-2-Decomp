/* BOTH GAMES | online > lobby > web pages > browser steps > posting_to_the_server.c */
/* NETWK.BIN: the steps that post to the server and wait for the answer, for the browser's pages outside the
   portal.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z50.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gBrowserState D_0023C090

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

#ifdef VERSION_F2
extern u8 f2_D_0024B328;            /* File 2 only: cleared when a browser request answers, set while idle */
#endif

extern s32 D_0023C05C;              /* the browser's result: BROWSER_* */

/* What func_0056ED60 returns once a request has its answer. */
typedef struct {
    char *url;
    s8 unk4;
    s8 unk5;
} NetBsResult;

NetBsResult *func_0056ED60(void *work);

/* Steps 1 to 4 only go on to the next. */
// src: MH1 0x005F2940
void BsPoster01_PostData1(void) {
    gBrowserState->step++;
}

// src: MH1 0x005F2960
void BsPoster02_PostData2(void) {
    gBrowserState->step++;
}

// src: MH1 0x005F2980
void BsPoster03_PostData3(void) {
    gBrowserState->step++;
}

// src: MH1 0x005F29A0
void BsPoster04_PostData4(void) {
    gBrowserState->step++;
}

/* Waits for the answer, then ends. Answer 0 with detail 9 starts over instead, until the third try (File 2: the
   second). */
void func_00561880(void) {
    NetBsResult *r = func_0056ED60(D_0023C08C->unk4F97C);

    if (r != NULL) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        switch (r->unk4) {
        case 0:
            if (r->unk5 == 9) {
                if (++D_0023C08C->unk60DCB[1] != BY_GAME(3, 2)) {
                    D_0023C05C = BROWSER_RUNNING;
                    gBrowserState->mode = BMODE_START;
                    gBrowserState->step = 0;
                } else {
                    gBrowserState->mode = BMODE_END;
                }
            } else {
                gBrowserState->mode = BMODE_END;
            }
            break;
        default:
            gBrowserState->mode = BMODE_END;
            break;
        }
    }
}

/* Waits for the last answer, then leaves the browser as failed. */
void func_00561950(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != NULL) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        D_0023C05C = BROWSER_FAILED;
        gBrowserState->mode = BMODE_DONE;
    }
}
