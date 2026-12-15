/* FILE 2 ONLY | online > lobby > accounts and records > online_results_and_rankings_short_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in
   src/online/lobby/accounts_and_records/online_results_and_rankings_short.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* NETWK.BIN: short functions of the online results and rankings. */
#include "capcom/types_4.h"
extern u8 D_0062E65B[];
extern s8 D_0062E240[];
extern s8 D_0062E230[];
extern s8 D_0062E242[];
extern s8 D_006354A2[];

/* Request callbacks: D_0062E230 is the screen (6 ignores late answers), D_0062E65B the request awaited. */

/* The file download's answer (Download_StepFiles in lobby_entry_f2.c): moves its sub-step on. */
void func_00545B30(void) {
    if (D_0062E230[0] != 6) {
        D_006354A2[0] += 1;
    }
}

/* Request 0xC's answer: moves the screen's step (D_0062E240) on. */
void func_005AA770(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xc)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

/* Request 0xE's answer: moves the screen's step on. */
void func_005AA7C0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xe)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

/* Moves the screen's sub-step (D_0062E242) on. */
void func_005AE320(void) {
    if (D_0062E230[0] != 6) {
        D_0062E242[0] += 1;
    }
}

/* As func_005AA770, for another screen. */
void func_005D2EA0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xc)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

/* As func_005AA7C0, for another screen. */
void func_005D2EF0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xe)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}
