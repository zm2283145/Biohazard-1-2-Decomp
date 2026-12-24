/* FILE 2 ONLY | online > lobby > accounts and records > online_results_and_rankings_short_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/online/lobby/accounts_and_records/online_results_and_rankings_short.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* NETWK.BIN: short functions of the online results and rankings. */
#include "capcom/types_4.h"
extern u8 gNetFrontAwaitedRequest[];
extern s8 gNetFrontStep3[];
extern s8 gNetFront[];
extern s8 gNetFrontSubStep[];
extern s8 D_006354A2[];

/* Request callbacks: gNetFront is the screen (6 ignores late answers), gNetFrontAwaitedRequest the request awaited. */

/* The file download's answer (Download_StepFiles in lobby_entry_f2.c): moves its sub-step on.
   File 2 only. */
void advance_download_sub_step(void) {
    if (gNetFront[0] != 6) {
        D_006354A2[0] += 1;
    }
}

/* Request 0xC's answer: moves the screen's step (gNetFrontStep3) on.
   File 2 only. */
void func_005AA770(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xc)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* Request 0xE's answer: moves the screen's step on.
   File 2 only. */
void func_005AA7C0(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xe)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* Moves the screen's sub-step on. File 2 only.
   File 2 only. */
void advance_lobby_sub_step(void) {
    if (gNetFront[0] != 6) {
        gNetFrontSubStep[0] += 1;
    }
}

/* As func_005AA770, for another screen.
   File 2 only. */
void func_005D2EA0(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xc)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* As func_005AA7C0, for another screen.
   File 2 only. */
void func_005D2EF0(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xe)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}
