/* BOTH GAMES | online > lobby > japanese typing > kanji_candidates.c */
/* Choosing kanji: the on-screen keyboard's candidate list and its conversion commands. When the player converts
   typed kana, ACCESS's ASK engine (libraries/access/ask_kana_kanji) returns the candidates for one clause (a word or
   phrase of the sentence). load_first_page_of_choices fills the first page of CANDS_PER_PAGE (3) candidate lines from
   them, and kouhogun_table_set copies each line into the window, cut to CAND_SHOWN_BYTES (10) bytes. cmd_next_kouho
   and cmd_prev_kouho step through the candidates, turning the page with load_page_of_choices; cmd_next_bun and
   cmd_prev_bun settle the current clause and move to the next or previous one. On a symbol board the candidates come
   from the symbol table instead (yn_kouho_work_set, yn_kigou_inbuf_set). The space bar, the Shift key and the arrow
   keys of keyboard/usb_keys.c and keyboard/f_hk_2.c run these commands. kana_conversion.c starts a conversion and
   counts its candidates. Names: Capcom's, from Monster Hunter's symbol list, where its keyboard has the same
   functions in the same order. Capcom's words: kouho = candidate, bun (bunsetu) = clause, kakutei = settle, kigou =
   symbol, yn_ = Capcom's prefix on the keyboard's name and symbol checks (docs/GLOSSARY.md), zenkaku = full-width,
   inbuf = the keyboard's input text. */
#define gKbdSymbolCands yn_kigou_tbl
#define lpSKey lpSKey
#include "common.h"
#include "libc/string_3.h"
#include "src/online/lobby/japanese_typing/ask_engine.h"
#include "keyboard_functions.h"
#include "netwk_ver.h"

extern u8 gKbdCandText[];           /* kouho_work + 1 */
extern s8 gKbdCandLinesCut[];       /* kouhogun + 13 */
extern char D_005FAA98[];           /* "..." */

/* Entry i of kouho_work: the engine's value for the candidate, then its text. */
#define CAND_VALUE(i) kouho_work[(i) * CAND_ENTRY_SIZE]
#define CAND_TEXT(i) (kouho_work + (i) * CAND_ENTRY_SIZE + 1)

typedef struct { s8 b[0x11]; } ZK;

char *yn_kigou_tbl[36] = {
    "\056",
    "\100",
    "\047",
    "\042",
    "\055",
    "\137",
    "\176",
    "\077",
    "\041",
    "\043",
    "\044",
    "\045",
    "\046",
    "\050",
    "\051",
    "\052",
    "\053",
    "\057",
    "\072",
    "\073",
    "\074",
    "\075",
    "\076",
    "\133",
    "\134",
    "\135",
    "\136",
    "\140",
    "\173",
    "\174",
    "\175",
    "\202\356",
    "\202\357",
    "\203\220",
    "\203\221",
    NULL,
};

ZK lit_913_0034E410 = {
    { 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
};

/* kouhogun_table_set: candidate set table set.
   kouhogun_table_set: kouhogun (the set of candidates), table set.
   Copies candidate i's text to line i of the window unless it is empty; a text longer than CAND_SHOWN_BYTES is cut
   there and ends in three dots (the text ends at byte 13 of the line, after them).
   Both games.
   match: the first text byte and the byte after the dots are reached through symbols of their own; with arrays of
   entries the compiler works out their addresses in another way.
   Both games. */
void kouhogun_table_set(s32 i) {
    s32 off = i << 8;
    s32 entryOff = off + i;
    u8 *line;

    if ((s8)gKbdCandText[entryOff] != 0) {
        line = kouhogun + off;
        strcpy((char *)line, (char *)kouho_work + entryOff + 1);
        if ((u32)strlen((char *)kouhogun + off) > CAND_SHOWN_BYTES) {
            strcpy((char *)line + CAND_SHOWN_BYTES, D_005FAA98);
            gKbdCandLinesCut[off] = 0;      /* ends the line after the three dots (byte 13) */
        }
    }
}

/* yn_kouho_work_set: yn_ (symbol board) candidate work set.
   Makes candidate line `line` the symbol number first + line, for choosing a symbol (the entry's value byte is the
   symbol number, its text the symbol from the symbol table).
   Both games. */
void yn_kouho_work_set(s32 line, s32 first) {
    s32 symbol = line + first;
    u8 *entry = (u8 *)kouho_work + line * CAND_ENTRY_SIZE;

    *entry = symbol;
    strcpy((char *)entry + 1, gKbdSymbolCands[symbol]);
}

/* yn_kigou_inbuf_set: yn_ (symbol board) kigou (symbol), input buffer set.
   On a symbol board: copies the symbol that is highlighted (candIdx) into the current clause and into the typed
   kana.
   Both games. */
void yn_kigou_inbuf_set(void) {
    memset(lpSKey->clause, 0, sizeof(lpSKey->clause));
    strcpy(lpSKey->clause, (char *)kouho_work + (lpSKey->candIdx % CANDS_PER_PAGE) * CAND_ENTRY_SIZE + 1);
    strcpy(lpSKey->kana, lpSKey->clause);
}

#pragma push
/* match: at -O3 the loop and register shapes differ; the whole function is the -O4 one */
#pragma optimization_level 4
/* load_page_of_choices: loads one page of the candidate choices.
   Loads the page of candidates that starts at candidate `start` into kouho_work and the window's lines: forwards
   through the engine's candidates (backwards 0) or backwards (backwards 1, filling the page from its last entry),
   then puts the engine's cursor back on the candidate that was highlighted. On a symbol board the page is read from
   the symbol table and the highlighted symbol is applied (yn_kigou_inbuf_set).
   Both games. */
void load_page_of_choices(int start, int backwards) {
    char w1[sizeof(lpSKey->clause)];
    char w2[sizeof(lpSKey->clause)];
    int n;
    int i;

    memset(kouho_work, 0, CAND_WORK_SIZE);
    memset(kouhogun, 0, CAND_LINES_SIZE);
    if (backwards == 0) {
        if (lpSKey->candCount >= start + CANDS_PER_PAGE) {
            n = CANDS_PER_PAGE;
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
                CAND_VALUE(i) = apiask_21_NextKouho(CAND_TEXT(i), lpSKey->clauseAfter);
            }
            for (i = 0; i < n - 1; i++) {
                apiask_20_PrevKouho(w1, w2);
            }
        }
        for (i = 0; i < CANDS_PER_PAGE; i++) {
            kouhogun_table_set(i);
        }
    } else {
        if (lpSKey->candCount >= start + CANDS_PER_PAGE) {
            n = CANDS_PER_PAGE;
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
                CAND_VALUE(i) = apiask_20_PrevKouho(CAND_TEXT(i), lpSKey->clauseAfter);
            }
            for (i = 0; i < n - 1; i++) {
                apiask_21_NextKouho(w1, w2);
            }
        }
        for (i = CANDS_PER_PAGE - 1; i >= 0; i--) {
            kouhogun_table_set(i);
        }
    }
}
#pragma pop

/* load_first_page_of_choices: loads the first page of the candidate choices.
   Loads the first page of candidates of a new conversion (the first is the clause as it stands, the next ones come
   from the engine) into kouho_work and the window's lines, and highlights the first (candIdx and candPage to 0). On a
   symbol board the page is read from the symbol table and the first symbol is applied (yn_kigou_inbuf_set). Does
   nothing else when there are no candidates.
   Both games. */
void load_first_page_of_choices(void) {
    char w1[sizeof(lpSKey->clause)];
    char w2[sizeof(lpSKey->clause)];
    int n;
    int i;

#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
    if (lpSKey->symbolMode == 0) {
        return;
    }
#endif
    lpSKey->candIdx = 0;
    lpSKey->candPage = 0;
    if (lpSKey->candCount != 0) {
        memset(kouho_work, 0, US_F1(32 * CAND_ENTRY_SIZE, CAND_WORK_SIZE)); /* US File 1 clears 32 entries */
        memset(kouhogun, 0, CAND_LINES_SIZE);
        n = lpSKey->candCount - 1;
        if (lpSKey->candCount > CANDS_PER_PAGE) {
            n = CANDS_PER_PAGE - 1;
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
                CAND_VALUE(i + 1) = apiask_21_NextKouho(CAND_TEXT(i + 1), lpSKey->clauseAfter);
            }
            for (i = 0; i < n; i++) {
                apiask_20_PrevKouho(w1, w2);
            }
        }
        for (i = 0; i < CANDS_PER_PAGE; i++) {
            kouhogun_table_set(i);
        }
    }
}

/* cmd_prev_kouho: command, previous kouho (candidate).
   Steps to the previous candidate (from the first it goes round to the last), turning the page of CANDS_PER_PAGE
   candidates when it leaves it, and copies the chosen candidate's text into the clause and its value into candValue.
   Does nothing unless a conversion is running.
   Both games. */
void cmd_prev_kouho(void) {
    char w1[sizeof(lpSKey->clause)];
    char w2[sizeof(lpSKey->clause)];
    int a;
    int n;

    if (lpSKey->converting != 0 && US_F1(lpSKey->symbolMode != 0, 1)) {
        lpSKey->candIdx = lpSKey->candIdx - 1;
        a = lpSKey->candIdx;
        if (a < 0) {
            lpSKey->candIdx = lpSKey->candCount - 1;
            n = lpSKey->candCount;
            lpSKey->candPage = (n - 1) / CANDS_PER_PAGE;
            load_page_of_choices(lpSKey->candPage * CANDS_PER_PAGE, 1);
        } else if (a < lpSKey->candPage * CANDS_PER_PAGE) {
            lpSKey->candPage = lpSKey->candPage - 1;
            load_page_of_choices(lpSKey->candPage * CANDS_PER_PAGE, 1);
        } else {
            apiask_20_PrevKouho(w1, w2);
        }
        memset(lpSKey->clause, 0, sizeof(lpSKey->clause));
        strcpy(lpSKey->clause, (char *)kouho_work + (lpSKey->candIdx % CANDS_PER_PAGE) * CAND_ENTRY_SIZE + 1);
        lpSKey->candValue = (u8)kouho_work[(lpSKey->candIdx % CANDS_PER_PAGE) * CAND_ENTRY_SIZE];
    }
}

extern u8 D_006B7E70[];

#pragma push
/* match: at -O3 the index address is kept differently (13 instructions) */
#pragma optimization_level 4
/* cmd_next_kouho: Japanese typing command, next candidate.
   cmd_next_kouho: command, next kouho (candidate).
   Steps to the next candidate (from the last it goes round to the first), turning the page of CANDS_PER_PAGE
   candidates when it leaves it, and copies the chosen candidate's text into the clause and its value into candValue.
   Does nothing unless a conversion is running.
   Both games. */
void cmd_next_kouho(void) {
    char w1[sizeof(lpSKey->clause)];
    char w2[sizeof(lpSKey->clause)];
    int a;
    int n;

    if (lpSKey->converting != 0 && US_F1(lpSKey->symbolMode != 0, 1)) {
        lpSKey->candIdx++;
        a = lpSKey->candIdx;
        if (a > lpSKey->candCount - 1) {
            lpSKey->candIdx = 0;
            lpSKey->candPage = 0;
            load_page_of_choices(0, 0);
        } else {
            n = lpSKey->candPage;
            if (n * CANDS_PER_PAGE + CANDS_PER_PAGE <= a) {
                lpSKey->candPage = n + 1;
                load_page_of_choices(lpSKey->candIdx, 0);
            } else {
                apiask_21_NextKouho(w1, w2);
            }
        }
        memset(lpSKey->clause, 0, sizeof(lpSKey->clause));
        strcpy(lpSKey->clause, (char *)kouho_work + (lpSKey->candIdx % CANDS_PER_PAGE) * CAND_ENTRY_SIZE + 1);
        lpSKey->candValue = (u8)kouho_work[(lpSKey->candIdx % CANDS_PER_PAGE) * CAND_ENTRY_SIZE];
    }
}
#pragma pop

/* cmd_prev_bun: command, previous bun (clause).
   Goes back to the previous clause: settles the current one (apiask_25_FirstKakutei writes the settled text to
   D_006B7E70), then calls the engine's choose-previous-clause step twice (the library says only "choose the previous
   clause"; why the first result is dropped is not known), puts the engine's cursor back on the clause's candidate
   (kata_kouho_set), cuts the clause off the end of the text before, recounts the candidates and loads the first page.
   Does nothing unless a conversion is running with a clause before, and not on a symbol board.
   Both games. */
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
            load_first_page_of_choices();
        }
    }
}

/* cmd_next_bun: Japanese typing command, next clause.
   cmd_next_bun: command, next bun (clause).
   Goes on to the next clause: settles the current one (apiask_25_FirstKakutei writes the settled text to D_006B7E70),
   calls the engine's choose-previous-clause step once (the library says only that; why it comes before the move
   forward is not known), then moves to the next clause, puts the engine's cursor back on the clause's candidate
   (kata_kouho_set), recounts the candidates, adds the settled text to the text before and loads the first page. Does
   nothing unless a conversion is running with a clause after, and not on a symbol board.
   Both games. */
void cmd_next_bun(void) {
    s16 x;

    if (lpSKey->converting != 0 && lpSKey->clauseAfter[0] != 0 && lpSKey->symbolMode == 0) {
        apiask_25_FirstKakutei(lpSKey->candValue, D_006B7E70, lpSKey->clause, lpSKey->clauseAfter, &x);
        apiask_35_PrevBunsetu(lpSKey->clause, lpSKey->clauseAfter);
        lpSKey->candCount = apiask_36_NextBunsetu(lpSKey->clause, lpSKey->clauseAfter);
        kata_kouho_set();
        lpSKey->candCount = get_kouho_suu();
        strcat(lpSKey->clauseBefore, (char *)D_006B7E70);
        load_first_page_of_choices();
    }
}

/* sk_zenkaku_ck: soft keyboard, check full-width.
   sk_zenkaku_ck: soft keyboard, zenkaku (full-width) check.
   Tells whether the keyboard's current board types full-width characters: the byte for the board in a table (nonzero
   means yes; it is the table's byte, not 0 or 1).
   Both games.
   match: the table is a 17-byte compiler literal (MH1's @913), copied whole before it is indexed.
   Both games. */
s32 sk_zenkaku_ck(void) {
    ZK z;

    z = lit_913_0034E410;
    return z.b[lpSKey->board];
}
