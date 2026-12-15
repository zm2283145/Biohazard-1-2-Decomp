/* BOTH GAMES | online > lobby > japanese typing > kanji_candidates.c */
/* Choosing kanji: the on-screen keyboard's candidate list and its conversion commands.
   When the player converts typed kana, ACCESS's ASK engine (libraries/ask_kana_kanji) returns the candidates for one
   clause (a word or phrase of the sentence). Set_KouhoTable fills the first page of three candidate lines from them,
   and kouhogun_table_set copies each line into the window, cut to 10 bytes. cmd_next_kouho and cmd_prev_kouho step
   through the candidates, turning the page with Set_KouhoTableSub; cmd_next_bun and cmd_prev_bun settle the current
   clause and move to the next or previous one. For a symbol the candidates come from the symbol table instead
   (yn_kouho_work_set, yn_kigou_inbuf_set). The space bar, the Shift key and the arrow keys of keyboard/usb_keys.c and
   keyboard/f_hk_2.c run these commands.
   Names: Capcom's, from Monster Hunter's symbol list, where its keyboard has the same functions in the same order.
   Capcom's words: kouho = candidate, bun (bunsetu) = clause, kakutei = settle, kigou = symbol, zenkaku = full-width. */
#define gKbdSymbolCands yn_kigou_tbl
#define lpSKey D_0023C050
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"

extern u8 gKbdCandText[];           /* kouho_work + 1 */
extern s8 gKbdCandLinesCut[];       /* kouhogun + 13 */
extern char D_005FAA98[];           /* "..." */

void *memset(void *, int, int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
unsigned strlen(const char *);

int apiask_20_PrevKouho();
int apiask_25_FirstKakutei();
int apiask_35_PrevBunsetu();
int apiask_36_NextBunsetu();

extern s8 kouho_work[];
extern u8 kouhogun[];               /* the candidate lines the window shows, 0x100 bytes each */

typedef struct { s8 b[0x11]; } ZK;
extern ZK lit_913_0034E410;

/* line i of the three candidate lines: the engine's value, then the text */
#define KOUHO_LINE 0x101

void *memset(void *, int, int);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
unsigned strlen(const char *);

int apiask_20_PrevKouho();
int apiask_25_FirstKakutei();
int apiask_35_PrevBunsetu();
int apiask_36_NextBunsetu();

extern s8 kouho_work[];
extern u8 kouhogun[];               /* the candidate lines the window shows, 0x100 bytes each */

/* Copies candidate i's text to line i of the window unless it is empty; a text longer than 10 bytes is cut there and
   ends in three dots. */
/* match: the first text byte and the byte after the dots are reached through symbols of their own; with arrays of
   entries the compiler works out their addresses in another way. */
void kouhogun_table_set(s32 i) {
    s32 off = i << 8;
    s32 entryOff = off + i;
    u8 *line;

    if ((s8)gKbdCandText[entryOff] != 0) {
        line = kouhogun + off;
        strcpy((char *)line, (char *)kouho_work + entryOff + 1);
        if ((u32)strlen((char *)kouhogun + off) > 10) {
            strcpy((char *)line + 10, D_005FAA98);
            gKbdCandLinesCut[off] = 0;
        }
    }
}

/* Makes candidate line `line` the symbol number first + line, for choosing a symbol. */
void yn_kouho_work_set(s32 line, s32 first) {
    s32 symbol = line + first;
    u8 *entry = (u8 *)kouho_work + line * 257;

    *entry = symbol;
    strcpy((char *)entry + 1, gKbdSymbolCands[symbol]);
}

/* For a symbol: copies the candidate chosen into the current clause and into the typed text. */
void yn_kigou_inbuf_set(void) {
    memset(lpSKey->clause, 0, 0x100);
    strcpy(lpSKey->clause, (char *)kouho_work + (lpSKey->candIdx % 3) * KOUHO_LINE + 1);
    strcpy(lpSKey->kana, lpSKey->clause);
}

int apiask_21_NextKouho();

#pragma push
/* match: at -O3 the loop and register shapes differ; the whole function is the -O4 one */
#pragma optimization_level 4
/* Fills the three candidate lines from entry start on: forwards (rev 0) or backwards through the dictionary. */
void Set_KouhoTableSub(int start, int rev) {
    char w1[0x100];
    char w2[0x100];
    int n;
    int i;

    memset(kouho_work, 0, 0x10100);
    memset(kouhogun, 0, 0x300);
    if (rev == 0) {
        if (lpSKey->candCount >= start + 3) {
            n = 3;
        } else {
            n = lpSKey->candCount - start;
        }
        if (lpSKey->symbolMode != 0) {
            for (i = 0; i < n; i++) {
                yn_kouho_work_set(i, start);
            }
            yn_kigou_inbuf_set();
        } else {
            for (i = 0; i < n; i++) {
                kouho_work[i * KOUHO_LINE] = apiask_21_NextKouho(kouho_work + i * KOUHO_LINE + 1, lpSKey->clauseAfter);
            }
            for (i = 0; i < n - 1; i++) {
                apiask_20_PrevKouho(w1, w2);
            }
        }
        for (i = 0; i < 3; i++) {
            kouhogun_table_set(i);
        }
    } else {
        if (lpSKey->candCount >= start + 3) {
            n = 3;
        } else {
            n = lpSKey->candCount - start;
        }
        if (lpSKey->symbolMode != 0) {
            for (i = n - 1; i >= 0; i--) {
                yn_kouho_work_set(i, start);
            }
            yn_kigou_inbuf_set();
        } else {
            for (i = n - 1; i >= 0; i--) {
                kouho_work[i * KOUHO_LINE] = apiask_20_PrevKouho(kouho_work + i * KOUHO_LINE + 1, lpSKey->clauseAfter);
            }
            for (i = 0; i < n - 1; i++) {
                apiask_21_NextKouho(w1, w2);
            }
        }
        for (i = 2; i >= 0; i--) {
            kouhogun_table_set(i);
        }
    }
}
#pragma pop

/* Fills the first candidate lines of a new conversion. */
void Set_KouhoTable(void) {
    char w1[0x100];
    char w2[0x100];
    int n;
    int i;

    lpSKey->candIdx = 0;
    lpSKey->candPage = 0;
    if (lpSKey->candCount != 0) {
        memset(kouho_work, 0, 0x10100);
        memset(kouhogun, 0, 0x300);
        n = lpSKey->candCount - 1;
        if (lpSKey->candCount > 3) {
            n = 2;
        }
        if (lpSKey->symbolMode != 0) {
            for (i = 0; i < n + 1; i++) {
                yn_kouho_work_set(i, 0);
            }
            yn_kigou_inbuf_set();
        } else {
            strcpy((char *)kouho_work + 1, lpSKey->clause);
            if (lpSKey->candCount > 1) {
                kouho_work[0] = lpSKey->candValue;
            }
            for (i = 0; i < n; i++) {
                kouho_work[(i + 1) * KOUHO_LINE] = apiask_21_NextKouho(kouho_work + (i + 1) * KOUHO_LINE + 1, lpSKey->clauseAfter);
            }
            for (i = 0; i < n; i++) {
                apiask_20_PrevKouho(w1, w2);
            }
        }
        for (i = 0; i < 3; i++) {
            kouhogun_table_set(i);
        }
    }
}

/* Steps to the previous candidate, turning the page of three when it leaves it, and copies it out. */
void cmd_prev_kouho(void) {
    char w1[0x100];
    char w2[0x100];
    int a;
    int n;

    if (lpSKey->converting != 0) {
        lpSKey->candIdx = lpSKey->candIdx - 1;
        a = lpSKey->candIdx;
        if (a < 0) {
            lpSKey->candIdx = lpSKey->candCount - 1;
            n = lpSKey->candCount;
            lpSKey->candPage = (n - 1) / 3;
            Set_KouhoTableSub(lpSKey->candPage * 3, 1);
        } else if (a < lpSKey->candPage * 3) {
            lpSKey->candPage = lpSKey->candPage - 1;
            Set_KouhoTableSub(lpSKey->candPage * 3, 1);
        } else {
            apiask_20_PrevKouho(w1, w2);
        }
        memset(lpSKey->clause, 0, 0x100);
        strcpy(lpSKey->clause, (char *)kouho_work + (lpSKey->candIdx % 3) * KOUHO_LINE + 1);
        lpSKey->candValue = (u8)kouho_work[(lpSKey->candIdx % 3) * KOUHO_LINE];
    }
}

extern u8 D_006B7E70[];
int get_kouho_suu(void);
void kata_kouho_set(void);

#pragma push
/* match: at -O3 the index address is kept differently (13 instructions) */
#pragma optimization_level 4
/* Steps to the next candidate, turning the page of three when it leaves it, and copies it out. */
void cmd_next_kouho(void) {
    char w1[0x100];
    char w2[0x100];
    int a;
    int n;

    if (lpSKey->converting != 0) {
        lpSKey->candIdx++;
        a = lpSKey->candIdx;
        if (a > lpSKey->candCount - 1) {
            lpSKey->candIdx = 0;
            lpSKey->candPage = 0;
            Set_KouhoTableSub(0, 0);
        } else {
            n = lpSKey->candPage;
            if (n * 3 + 3 <= a) {
                lpSKey->candPage = n + 1;
                Set_KouhoTableSub(lpSKey->candIdx, 0);
            } else {
                apiask_21_NextKouho(w1, w2);
            }
        }
        memset(lpSKey->clause, 0, 0x100);
        strcpy(lpSKey->clause, (char *)kouho_work + (lpSKey->candIdx % 3) * KOUHO_LINE + 1);
        lpSKey->candValue = (u8)kouho_work[(lpSKey->candIdx % 3) * KOUHO_LINE];
    }
}
#pragma pop

/* Goes back to the previous clause: settles the current one, converts the previous one again and cuts it off the text
   before. */
void cmd_prev_bun(void) {
    int r;
    int n;
    s16 x;

    if (lpSKey->converting != 0 && lpSKey->clauseBefore[0] != 0 && lpSKey->symbolMode == 0) {
        apiask_25_FirstKakutei(lpSKey->candValue, D_006B7E70, lpSKey->clause, lpSKey->clauseAfter, &x);
        apiask_35_PrevBunsetu(lpSKey->clause, lpSKey->clauseAfter);
        r = apiask_35_PrevBunsetu(lpSKey->clause, lpSKey->clauseAfter);
        lpSKey->candCount = r;
        kata_kouho_set();
        if (r != 0) {
            n = strlen(lpSKey->clauseBefore);
            lpSKey->clauseBefore[n - strlen(lpSKey->clause)] = 0;
            lpSKey->candCount = get_kouho_suu();
            Set_KouhoTable();
        }
    }
}

/* Goes on to the next clause: settles the current one, adds it to the text before and converts the next. */
void cmd_next_bun(void) {
    s16 x;

    if (lpSKey->converting != 0 && lpSKey->clauseAfter[0] != 0 && lpSKey->symbolMode == 0) {
        apiask_25_FirstKakutei(lpSKey->candValue, D_006B7E70, lpSKey->clause, lpSKey->clauseAfter, &x);
        apiask_35_PrevBunsetu(lpSKey->clause, lpSKey->clauseAfter);
        lpSKey->candCount = apiask_36_NextBunsetu(lpSKey->clause, lpSKey->clauseAfter);
        kata_kouho_set();
        lpSKey->candCount = get_kouho_suu();
        strcat(lpSKey->clauseBefore, (char *)D_006B7E70);
        Set_KouhoTable();
    }
}

/* Whether the keyboard's current board types full-width characters, from a table of one byte per board.
   match: the table is a 17-byte compiler literal (MH1's @913), copied whole before it is indexed. */
s32 sk_zenkaku_ck(void) {
    ZK z;

    z = lit_913_0034E410;
    return z.b[lpSKey->board];
}
