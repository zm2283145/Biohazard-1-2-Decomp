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

void func_0056CAD0(s32);

/* Ends the page poster with success (the same code as MH1's BsPosterQuit). */
// src: MH1 0x005F2AC0 (same shape as MH1's BsPosterQuit; calls func_0056CAD0)
void func_00561990(void) {
    func_0056CAD0(1);
}

s32 func_0056ED60(void *);

u16 *func_00574890(s32);
extern u8 *D_0023C090;

void BsParseInitialize(void);
void BsParseStart(char *);

typedef struct { char *url; s8 unk4; s8 unk5; } NetBsResult;

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

/* Waits for the browser's answer: on success keeps the page it points to and goes on a step, else ends the page reader
   with a failure. */
void func_00561A70(void) {
    NetBsResult *r = (NetBsResult *)func_0056ED60(D_0023C08C->unk4F97C);

    if (r != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        switch (r->unk4) {
        case 0:
            if (r->unk5 == 9) {
                func_0056CAD0(-1);
            } else {
                D_0023C08C->unk68DD0 = r->url;
                D_0023C090[2]++;
            }
            break;
        default:
            func_0056CAD0(-1);
            break;
        }
    }
}

/* Starts reading the page the answer pointed to and goes on a step. */
void func_00561B10(void) {
    BsParseInitialize();
    BsParseStart(D_0023C08C->unk68DD0);
    D_0023C090[2]++;
}

/* Waits for the page to be read; when it says so, moves the page reader to its last stage. */
void func_00561B50(void) {
    u16 *p = func_00574890(1);

    if (p != NULL) {
        switch (*p) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            D_0023C090[1] = 2;
            D_0023C090[2] = 0;
            break;
        }
    }
}

/* Waits for the browser's answer, then ends the page reader with a failure. */
void func_00561BB0(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        func_0056CAD0(-1);
    }
}

/* Ends the page reader with success (the same code as MH1's BsPosterQuit). */
// src: MH1 0x005F2AC0 (same shape as MH1's BsPosterQuit; calls func_0056CAD0)
void func_00561BF0(void) {
    func_0056CAD0(1);
}

/* The page poster's steps: bsSys[1] is the stage, bsSys[2] the step within it. Each dispatcher calls through its
 * own table, which holds the step that follows it in the code. */
extern char D_005F2F68[], D_005F2F70[];     /* the post's two field names */
typedef struct NetPostForm {
    u8 first[0x11];
    u8 second[0x10C];
    u8 url[1];          /* 0x11D */
} NetPostForm;
extern NetPostForm *D_0023C098;             /* the post's form values */
extern s32 D_0023C05C;
extern void (*jtbl_005E1940[])(void);
extern void (*jtbl_005E1950[])(void);
extern void (*jtbl_005E1970[])(void);
extern void (*jtbl_005E1980[])(void);
s32 func_0056E070(char *name, char *value);
void func_0056E280(void);
void func_0056DFE0(void *url);

/* Runs the page poster's stage (the first of its two step counters). */
void func_005616A0(void) {
    jtbl_005E1940[D_0023C090[1]]();
}

/* Starts the page poster: clears the form and goes on to its next stage. */
void func_005616D0(void) {
    func_0056E280();
    D_0023C090[1]++;
    D_0023C090[2] = 0;
    D_0023C05C = 0;
}

/* Runs the step within the page poster's first stage. */
void func_00561710(void) {
    jtbl_005E1950[D_0023C090[2]]();
}

/* Fills the post's two fields and sends it to its address; when a field or the address is empty, goes to the last stage
   instead. */
void func_00561740(void) {
    if (D_0023C098->first[0] != 0 && func_0056E070(D_005F2F68, (char *)D_0023C098->first) >= 0
        && D_0023C098->second[0] != 0 && func_0056E070(D_005F2F70, (char *)D_0023C098->second) >= 0
        && D_0023C098->url[0] != 0) {
        BsUrlSet(D_0023C08C->unk4F97C, D_0023C098->url);
        func_0056DFE0(D_0023C08C->unk4F97C);
        D_0023C05C = 0;
#ifdef VERSION_F2
        f2_D_0024B328 = 1;
#endif
        D_0023C090[2] = 5;
    } else {
        D_0023C090[1] = 2;
    }
}

/* The browser's mode 2 (the third entry of gBrowserTopModes, the browser's mode table; the page poster is mode 1): runs
   the current stage of the page reader, a second poster that sends no form. No code in either game sets the browser
   to mode 2, so it may never run. */
void func_005619A0(void) {
    jtbl_005E1970[D_0023C090[1]]();
}

/* The page reader's first stage: clears D_0023C05C and goes on to its next stage, step 0. */
void func_005619D0(void) {
    D_0023C05C = 0;
    D_0023C090[1]++;
    D_0023C090[2] = 0;
}

/* The page reader's second stage: runs its current step. */
void func_005619F0(void) {
    jtbl_005E1980[D_0023C090[2]]();
}

/* The page reader's first step: asks the browser for the page whose address the browser keeps at offset 0x4F7A0 of
   its work, then goes on a step. */
void func_00561A20(void) {
    BsUrlSet(D_0023C08C->unk4F97C, (u8 *)D_0023C08C + 0x4F7A0);
    D_0023C090[2]++;
}
