/* BOTH GAMES | online > lobby > talking to the server > page_poster.c */
/* NETWK.BIN: two of the web browser's modes. The page poster (mode 1, func_005616A0) sends a filled-in web page form
 * to its address and ends with success or failure. The page reader (mode 2, func_005619A0) asks for a page, reads the
 * answer and ends; no code in either game selects mode 2. Start at func_005616A0.
 *
 * Moved here from a file that holds code from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
 * itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/lobby/cnet/cnlbs.c. */
#include "common.h"
#include "capcom/lbnet_proto.h"
#include "netwk_browser.h"
#include "netwk_front.h"
#include "netwk_ver.h"

void Browser_LeaveWithResult(s8 result);

#ifndef VERSION_F2
void BsPoster00_PostData0(void);
void BsPosterInit(void);
void BsPosterMain(void);
void BsPosterQuit(void);
void BsRetValOnly();
void func_005619D0(void);
void func_005619F0(void);
void func_00561A20(void);
void func_00561A70(void);
void func_00561B10(void);
void func_00561B50(void);
void func_00561BB0(void);
void func_00561BF0(void);
void skip_post_step_four();
void skip_post_step_one();
void skip_post_step_three();
void skip_post_step_two();
void wait_for_last_post_answer();
void wait_for_post_answer();
#endif

#ifndef VERSION_F2
void (*jtbl_005E1940[4])(void) = {
    (void (*)(void))BsPosterInit, (void (*)(void))BsPosterMain, (void (*)(void))BsPosterQuit,
    (void (*)(void))BsRetValOnly,
};

void (*jtbl_005E1950[7])(void) = {
    (void (*)(void))BsPoster00_PostData0, (void (*)(void))skip_post_step_one, (void (*)(void))skip_post_step_two,
    (void (*)(void))skip_post_step_three, (void (*)(void))skip_post_step_four, (void (*)(void))wait_for_post_answer,
    (void (*)(void))wait_for_last_post_answer,
};

void (*jtbl_005E1970[4])(void) = {
    (void (*)(void))func_005619D0, (void (*)(void))func_005619F0, (void (*)(void))func_00561BF0,
    (void (*)(void))BsRetValOnly,
};

void (*jtbl_005E1980[5])(void) = {
    (void (*)(void))func_00561A20, (void (*)(void))func_00561A70, (void (*)(void))func_00561B10,
    (void (*)(void))func_00561B50, (void (*)(void))func_00561BB0,
};
#endif

/* BsPosterQuit: lobby web browser, poster quit.
   Ends the page poster with success (the same code as MH1's BsPosterQuit).
   File 1 only. */
// src: MH1 0x005F2AC0 (same shape as MH1's BsPosterQuit; calls Browser_LeaveWithResult)
void BsPosterQuit(void) {
    Browser_LeaveWithResult(1);
}

s32 BsRequestCheck(void *);

u16 *run_html_parser_slice(s32);
extern u8 *gBrowserState;

void BsParseInitialize(void);
void BsParseStart(char *);

typedef struct { char *url; s8 unk4; s8 unk5; } NetBsResult;

#ifdef VERSION_F2
extern u8 gBrowserAwaitingAnswer;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

/* Waits for the browser's answer: on success keeps the page it points to and goes on a step, else ends the page reader
   with a failure.
   Both games. */
void func_00561A70(void) {
    NetBsResult *r = (NetBsResult *)BsRequestCheck(gBrowserWork->urlWork);

    if (r != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        switch (r->unk4) {
        case 0:
            if (r->unk5 == 9) {
                Browser_LeaveWithResult(-1);
            } else {
                gBrowserWork->pageData = r->url;
                gBrowserState[2]++;
            }
            break;
        default:
            Browser_LeaveWithResult(-1);
            break;
        }
    }
}

/* Starts reading the page the answer pointed to and goes on a step.
   Both games. */
void func_00561B10(void) {
    BsParseInitialize();
    BsParseStart(gBrowserWork->pageData);
    gBrowserState[2]++;
}

/* Waits for the page to be read; when it says so, moves the page reader to its last stage.
   Both games. */
void func_00561B50(void) {
    u16 *p = run_html_parser_slice(1);

    if (p != NULL) {
        switch (*p) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            gBrowserState[1] = 2;
            gBrowserState[2] = 0;
            break;
        }
    }
}

/* Waits for the browser's answer, then ends the page reader with a failure.
   Both games. */
void func_00561BB0(void) {
    if (BsRequestCheck(gBrowserWork->urlWork) != 0) {
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 0;
#endif
        Browser_LeaveWithResult(-1);
    }
}

/* Ends the page reader with success (the same code as MH1's BsPosterQuit).
   Both games. */
// src: MH1 0x005F2AC0 (same shape as MH1's BsPosterQuit; calls Browser_LeaveWithResult)
void func_00561BF0(void) {
    Browser_LeaveWithResult(1);
}

/* The page poster's steps: bsSys[1] is the stage, bsSys[2] the step within it. Each dispatcher calls through its
 * own table, which holds the step that follows it in the code. */
extern char gUserIdField[], gConnectionIdField[];     /* the post's two field names */
typedef struct NetPostForm {
    u8 first[0x11];
    u8 second[0x10C];
    u8 url[1];          /* 0x11D */
} NetPostForm;
extern NetPostForm *gBrowserAccount;             /* the post's form values */
extern s32 gBrowserResult;
extern void (*jtbl_005E1940[])(void);
extern void (*jtbl_005E1950[])(void);
extern void (*jtbl_005E1970[])(void);
extern void (*jtbl_005E1980[])(void);
s32 BrowserForm_Add(char *name, char *value);
void clear_form_query(void);
void BrowserReq_Post(void *url);

/* Runs the page poster's stage (the first of its two step counters).
   Both games. */
void func_005616A0(void) {
    jtbl_005E1940[gBrowserState[1]]();
}

/* BsPosterInit: lobby web browser, poster set up.
   Starts the page poster: clears the form and goes on to its next stage.
   Both games. */
void BsPosterInit(void) {
    clear_form_query();
    gBrowserState[1]++;
    gBrowserState[2] = 0;
    gBrowserResult = 0;
}

/* BsPosterMain: lobby web browser, poster main.
   Runs the step within the page poster's first stage.
   Both games. */
void BsPosterMain(void) {
    jtbl_005E1950[gBrowserState[2]]();
}

/* BsPoster00_PostData0: lobby web browser, poster 00 post data 0.
   Fills the post's two fields and sends it to its address; when a field or the address is empty, goes to the last stage
   instead.
   Both games. */
void BsPoster00_PostData0(void) {
    if (gBrowserAccount->first[0] != 0 && BrowserForm_Add(gUserIdField, (char *)gBrowserAccount->first) >= 0
        && gBrowserAccount->second[0] != 0 && BrowserForm_Add(gConnectionIdField, (char *)gBrowserAccount->second) >= 0
        && gBrowserAccount->url[0] != 0) {
        BsUrlSet(gBrowserWork->urlWork, gBrowserAccount->url);
        BrowserReq_Post(gBrowserWork->urlWork);
        gBrowserResult = 0;
#ifdef VERSION_F2
        gBrowserAwaitingAnswer = 1;
#endif
        gBrowserState[2] = 5;
    } else {
        gBrowserState[1] = 2;
    }
}

/* The browser's mode 2 (the third entry of gBrowserTopModes, the browser's mode table; the page poster is mode 1): runs
   the current stage of the page reader, a second poster that sends no form. No code in either game sets the browser
   to mode 2, so it may never run.
   Both games. */
void func_005619A0(void) {
    jtbl_005E1970[gBrowserState[1]]();
}

/* The page reader's first stage: clears gBrowserResult and goes on to its next stage, step 0.
   Both games. */
void func_005619D0(void) {
    gBrowserResult = 0;
    gBrowserState[1]++;
    gBrowserState[2] = 0;
}

/* The page reader's second stage: runs its current step.
   Both games. */
void func_005619F0(void) {
    jtbl_005E1980[gBrowserState[2]]();
}

/* The page reader's first step: asks the browser for the page whose address the browser keeps at offset 0x4F7A0 of
   its work, then goes on a step.
   Both games. */
void func_00561A20(void) {
    BsUrlSet(gBrowserWork->urlWork, (u8 *)gBrowserWork + 0x4F7A0);
    gBrowserState[2]++;
}
