/* BOTH GAMES | online > lobby > japanese typing > kana_conversion.c */
/* NETWK.BIN: starting a conversion of typed kana into kanji on the lobby's Japanese keyboard, and counting the
   candidates.  The player types kana (or romaji that the keyboard turns into kana) into the keyboard's `kana` text.
   The convert key (hk_key_henkan, keyboard/f_hk_2.c) runs cmd_henkan: it asks the ASK engine (include/ask_engine.h)
   for the candidates of the first clause, counts them (get_kouho_suu) and has the first page of candidates loaded
   (load_first_page_of_choices, kanji_candidates.c). The no-conversion key (hk_key_muhenkan) runs cmd_muhenkan, which
   goes back from kanji to plain hiragana. On a symbol board the same code lists symbols instead of kanji: cmd_henkan
   then starts the symbol list, handle_convert_key is what the convert key itself does (hk_key_space, the soft
   keyboard's space key and its convert command call it: it starts the conversion, or in a name input mode with
   symbol mode off it enters the letters as typed) and kbd_yn_kigou_kakutei puts the chosen symbol into the text.
   sk_conv_init clears all of this when the keyboard opens and after each chat line. kata_kouho_set runs after every
   change to the clause (conversion start, revert, clause move) and puts the engine's cursor back on the candidate the
   clause had. Names: Capcom's, from Monster Hunter's symbol list, where its keyboard has the same functions in the
   same order. Capcom's words: henkan = convert, muhenkan = no conversion, kouho = candidate, kigou = symbol, yn_ =
   Capcom's prefix on the keyboard's name and symbol checks (docs/GLOSSARY.md), kakutei = settle, kata = katakana,
   hira = hiragana, bun (bunsetu) = clause. */
#define lpSKey lpSKey
#define gSymbolStartText gSymbolStartText
#include "common.h"
#include "libc/string_3.h"
#include "src/online/lobby/japanese_typing/ask_engine.h"
#include "keyboard_functions.h"

extern char gSymbolStartText[];     /* the text a symbol board copies into the typed kana when conversion starts */

char gSymbolStartText[16] = {
    32, 0, 0, 0, 0, 0, 0, 0, 46, 46, 46, 0, 0, 0, 0, 0,
};

/* sk_conv_init: soft keyboard, conversion init.
   Clears the keyboard's conversion state (candIdx to the end of clauseAfter) and its candidate lines, then starts the
   conversion dictionary (comkan_init). Runs when the keyboard opens and after each chat line is sent. The parameter
   is not used.
   Both games. */
void sk_conv_init(char *unused) {
    memset(&lpSKey->candIdx, 0, SK_CONVERSION_SIZE);
    memset(kouhogun, 0, CAND_LINES_SIZE);
#ifndef VERSION_F1_US   /* US File 1 has no kana conversion to reset */
    comkan_init();
#endif
}

/* cmd_henkan: Japanese typing command, kanji conversion.
   cmd_henkan: command, henkan (convert).
   Starts converting the typed kana. On a symbol board it copies the symbol board's text into the kana and counts the
   symbols to pick from. Otherwise it first walks the kana two bytes at a time: where a pair starts with N or n and the
   pair after it does not start with Y or y, the pair is replaced by the two bytes of the kana ん (n) in the pair's
   kana form (nn_tbl, indexed by the form number that follows the letter), then it makes the kana full width and asks
   the engine for the candidates of the first clause. It does nothing when nothing is typed and no conversion is
   running. Last it puts the engine's cursor back on the clause's candidate (kata_kouho_set) and marks the keyboard as
   converting and off the grid.
   Both games. */
void cmd_henkan(void) {
    char *p = lpSKey->kana;
    s8 c;

    if (lpSKey->symbolMode != 0) {
        strcpy(p, gSymbolStartText);
        lpSKey->clause[0] = 0;
        lpSKey->clauseAfter[0] = 0;
        lpSKey->candCount = get_kouho_suu();
    } else {
        if (lpSKey->converting == 0 && (u8)lpSKey->kana[0] == 0) {
            return;
        }
        while ((s8)p[0] != 0) {
            c = p[2];
            if ((s8)p[0] == 'N' || (s8)p[0] == 'n') {
                if (c != 'Y' && c != 'y') {
                    strncpy(p, nn_tbl[(s8)p[1] - 1], 2);
                }
            }
            p += 2;
        }
        Han2zen(lpSKey->kana, lpSKey->kanaWide);
        lpSKey->candCount = apiask_19_Henkan(lpSKey->kanaWide, lpSKey->clause, lpSKey->clauseAfter);
    }
    kata_kouho_set();
    lpSKey->clauseBefore[0] = 0;
    lpSKey->converting = 1;
    lpSKey->offGrid = 1;
}

/* cmd_muhenkan: Japanese typing command, no conversion.
   cmd_muhenkan: command, muhenkan (no conversion).
   Steps the conversion back to plain hiragana: when the clause has more than one candidate, it asks the engine for the
   clause in hiragana, makes katakana the first candidate again, recounts the candidates and loads the first page.
   Otherwise, when the engine's value for the candidate is 1, it moves on to the next candidate and does the same
   recount and reload. Does nothing on a symbol board.
   Both games. */
void cmd_muhenkan(void) {
    if (lpSKey->symbolMode == 0) {
        if (lpSKey->candCount > 1) {
            apiask_38_FirstHenkanToHira(lpSKey->clause, lpSKey->clauseAfter);
            kata_kouho_set();
            lpSKey->candCount = get_kouho_suu();
            load_first_page_of_choices();
            return;
        }
        if (lpSKey->candValue == 1) {
            lpSKey->candValue = apiask_21_NextKouho(lpSKey->clause, lpSKey->clauseAfter);
            lpSKey->candCount = get_kouho_suu();
            load_first_page_of_choices();
        }
    }
}

/* handle_convert_key: handle the convert key.
   What the convert key does. In a name input mode (sk_yn_check says 1) with symbol mode off it acts as Enter: it
   enters the letters as typed (sk_speaking) and plays sound 1. Otherwise it starts the conversion with cmd_henkan,
   counts the candidates again (cmd_henkan has already done it for a symbol board), loads the first page of candidates
   and plays sound 0. Callers: the space key (hk_key_space, softkbd_key_space), the soft keyboard's convert command,
   and the F6, F7 and Henkan keys and sk_yn_kigou_func when symbol mode is on.
   Both games. */
void handle_convert_key(void) {
    if (sk_yn_check() == 1 && lpSKey->symbolMode == 0) {
        sk_speaking();
        request_bank12_sound_by_event(1);
    } else {
        cmd_henkan();
        lpSKey->candCount = get_kouho_suu();
        load_first_page_of_choices();
        request_bank12_sound_by_event(0);
    }
}

/* kbd_yn_kigou_kakutei: keyboard, symbol settle (kakutei = settle).
   Settles the chosen candidate (the clause) into the typed text: inserts it at the cursor, moves the cursor on and
   clears the kana and the conversion mark. Does nothing without a clause or when no conversion is running. Its one
   caller is sk_yn_kigou_func, on a symbol board.
   Both games. */
void kbd_yn_kigou_kakutei(void) {
    int r;

    if (lpSKey->clause[0] != 0 && lpSKey->converting != 0) {
        r = kbd_insert(lpSKey->text, lpSKey->clause, lpSKey->textPos, lpSKey->maxLen);
        lpSKey->textPos = lpSKey->textPos + r;
        memset(lpSKey->kana, 0, sizeof(lpSKey->kana));
        lpSKey->converting = 0;
        lpSKey->offGrid = 0;
        lpSKey->kanaPos = 0;
    }
}

/* kata_kouho_set: katakana candidate set.
   Runs after every change to the clause (conversion start, revert to hiragana, clause move). It asks the engine to
   convert the first clause to katakana (apiask_37_FirstHenkanToKata; the library's own words), then steps through the
   candidates until the text the clause had before the change comes up again or the list comes round, so that the
   engine's cursor is back on the candidate the player had. It overwrites the clause and candValue. Does nothing on a
   symbol board.
   Both games. */
void kata_kouho_set(void) {
    char typed[sizeof(lpSKey->clause)];
    char converted[sizeof(lpSKey->clause)];
    s32 i;

    if (lpSKey->symbolMode != 0) {
        return;
    }
    strcpy(typed, lpSKey->clause);
    apiask_37_FirstHenkanToKata(lpSKey->clause, lpSKey->clauseAfter);
    lpSKey->candValue = apiask_21_NextKouho(lpSKey->clause, lpSKey->clauseAfter);
    strcpy(converted, lpSKey->clause);
    if (strcmp(lpSKey->clause, typed) != 0 && lpSKey->candValue != 0) {
        for (i = 0; i < CAND_STEP_LIMIT; i++) {
            lpSKey->candValue = apiask_21_NextKouho(lpSKey->clause, lpSKey->clauseAfter);
            if (strcmp(lpSKey->clause, typed) == 0) {
                break;
            }
            if (lpSKey->candValue == 0) {
                break;
            }
            if (strcmp(lpSKey->clause, converted) == 0) {
                lpSKey->candValue = 0;
                break;
            }
        }
    }
}

/* get_kouho_suu: get kouho (candidate) count.
   Counts the candidates of the clause: on a symbol board it is the number of symbols to pick from
   (SYMBOLS_NAME_FIRST_INPUT or SYMBOLS_OTHER_INPUT, by the input mode); otherwise it steps the engine through the
   candidates until the typed text comes up again (the count then includes it) or the second candidate comes up again
   (the list has come round: the count is set to 1 and the engine's value to 0). It leaves the engine's cursor moved,
   and overwrites candValue (kata_kouho_set and the callers put the cursor back). It is at least 1.
   Both games. */
s32 get_kouho_suu(void) {
    char typed[sizeof(lpSKey->clause)];
    char second[sizeof(lpSKey->clause)];
    char converted[sizeof(lpSKey->clause)];
    char reading[sizeof(lpSKey->clause)];
    s32 i;
    s32 count;

    if (lpSKey->symbolMode != 0) {
        if (lpSKey->inputMode == SK_INPUT_NAME_FIRST) {
            count = SYMBOLS_NAME_FIRST_INPUT;
        } else {
            count = SYMBOLS_OTHER_INPUT;
        }
    } else {
        strcpy(typed, lpSKey->clause);
        count = 0;
        lpSKey->candValue = apiask_21_NextKouho(converted, reading);
        strcpy(second, converted);
        count++;
        if (strcmp(converted, typed) != 0 && lpSKey->candValue != 0) {
            for (i = 0; i < CAND_STEP_LIMIT; i++) {
                lpSKey->candValue = apiask_21_NextKouho(converted, reading);
                count++;
                if (strcmp(converted, typed) == 0) {
                    break;
                }
                if (lpSKey->candValue == 0) {
                    break;
                }
                if (strcmp(converted, second) == 0) {
                    count = 1;
                    lpSKey->candValue = 0;
                    break;
                }
            }
        }
    }
    if (count == 0) {
        count = 1;
    }
    return count;
}

#ifdef VERSION_F2
#undef D_005E89C8
extern u8 f2_D_005F92D0[];
extern u8 f2_D_005F92D8[];
u32 D_005E89C8[2] = {
    (u32)f2_D_005F92D0, (u32)f2_D_005F92D8,
};
#endif
