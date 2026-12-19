/* BOTH GAMES | online > lobby > keyboard > f_hk_2.c */
/* The USB keyboard's other keys, and typing romaji.
   hk_kbd_input runs once for each newly pressed key (HardKeyboard_move, keyboard/usb_keys.c) and hands it to the
   function for that key: Enter presses the key under the cursor on the free-key and phrase palettes, or else enters
   the text; Caps Lock hk_key_eisuu,
   F6 and F7 hk_key_f6 and hk_key_f7, End hk_key_end, the arrow keys hk_key_r_cursor, hk_key_l_cursor, hk_key_u_cursor
   and hk_key_d_cursor, Katakana/Hiragana hk_key_kata_hira, the conversion and no-conversion keys hk_key_henkan and
   hk_key_muhenkan; usb_keys.c has the rest. Any other key types its own character (sk_cmd_input; the USB keyboard
   takes the keyboard over first, so that types the USB key, not the on-screen one). hk_roma_ck turns the romaji just
   typed into kana. Not yet in C (docs/unfinished): func_005A5610, which types a USB key's character, and
   func_005A7660, part of the keyboard's drawing.
   Names: Capcom's, from Monster Hunter's symbol list, where the same functions come in the same order. The code was
   first written from Monster Hunter's decomp (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/hk/f_hk.c. */
#define lpSKey D_0023C050
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#include "src/online/lobby/japanese_typing/ask_engine.h"

void *memset(void *, int, int);
char *strcat(char *, const char *);
u32 strlen(const char *);
int strncmp(const char *, const char *, int);
void *strncpy(void *dst, const void *src, u32 n);
void request_bank1_sound_no_owner(s32, s32);
void request_bank12_sound_by_event(s32);

/* IsSjisLead: is Shift-JIS text lead.
   True for the first byte of a two-byte (Shift JIS) character.
   Both games. */
static inline s32 IsSjisLead(u8 c) {
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
}

/* hk_key_eisuu: hard keyboard, key letters and digits.
   The Caps Lock key (英数, alphanumeric): from a kana board, goes to the first alphabet board the input mode allows;
   with Shift, on an alphabet board, switches between capitals and small letters, unless the input mode forbids it.
   Both games. */
void hk_key_eisuu(void) {
    s32 barred;

    switch (lpSKey->board) {
    case KBD_SET_WIDE_UPPER:
    case KBD_SET_ASCII_UPPER:
        if (lpSKey->modeFlags & KBD_ACCEPT_FIXED_CASE) {
            return;
        }
        if (!hk_shift_key_ck()) {
            return;
        }
        if (lpSKey->barredBoards & KBD_SET_BIT(lpSKey->board + KBD_SET_SHIFTED)) {
            return;
        }
        lpSKey->board |= KBD_SET_SHIFTED;
        break;
    case KBD_SET_WIDE_LOWER:
    case KBD_SET_ASCII_LOWER:
        if (lpSKey->modeFlags & KBD_ACCEPT_FIXED_CASE) {
            return;
        }
        if (!hk_shift_key_ck()) {
            return;
        }
        if (lpSKey->barredBoards & KBD_SET_BIT(lpSKey->board - KBD_SET_SHIFTED)) {
            return;
        }
        lpSKey->board ^= KBD_SET_SHIFTED;
        break;
    case KBD_SET_HIRA:
    case KBD_SET_KATA:
    case KBD_SET_HALF_KATA:
    case KBD_SET_SMALL_HIRA:
    case KBD_SET_SMALL_KATA:
    case KBD_SET_HALF_SMALL_KATA:
        if (!hk_shift_key_ck()) {
            barred = lpSKey->barredBoards;
            if (!(barred & KBD_SET_BIT(KBD_SET_WIDE_UPPER))) {
                lpSKey->board = KBD_SET_WIDE_UPPER;
            } else if (!(barred & KBD_SET_BIT(KBD_SET_WIDE_LOWER))) {
                lpSKey->board = KBD_SET_WIDE_LOWER;
            } else if (!(barred & KBD_SET_BIT(KBD_SET_ASCII_UPPER))) {
                lpSKey->board = KBD_SET_ASCII_UPPER;
            } else if (!(barred & KBD_SET_BIT(KBD_SET_ASCII_LOWER))) {
                lpSKey->board = KBD_SET_ASCII_LOWER;
            } else {
                return;
            }
        }
        break;
    default:
        return;
    }
    sk_disp_palette_set();
    sk_palette_cursor_set();
    sk_set_etc_data();
    request_bank12_sound_by_event(1);
}

/* ConvertHira: convert hiragana.
   Converts the clause to hiragana when it has more than one candidate; else steps to the next candidate.
   Both games. */
static inline void ConvertHira(void) {
    if (lpSKey->candCount > 1) {
        apiask_38_FirstHenkanToHira(lpSKey->clause, lpSKey->clauseAfter);
        kata_kouho_set();
        lpSKey->candCount = get_kouho_suu();
        load_first_page_of_choices();
    } else {
        lpSKey->candValue = apiask_21_NextKouho(lpSKey->clause, lpSKey->clauseAfter);
        lpSKey->candCount = get_kouho_suu();
        load_first_page_of_choices();
    }
}

/* match: the gotos share the sound at the end, as Capcom's code does; written with ifs the call is copied. */
/* hk_key_f6: hard keyboard, key F6.
   The F6 key: converts what is typed to hiragana. In a name it enters the letters as typed
   (hk_key_muhenkan), except on a symbol board, where it shows the symbol candidates (handle_convert_key).
   Both games. */
void hk_key_f6(void) {
    s32 se = 5;
    s32 n;

    if (sk_yn_check() == 1) {
        if (lpSKey->symbolMode == 0) {
            hk_key_muhenkan();
            goto sound;
        }
    } else if (!sk_zenkaku_ck() || (u8)lpSKey->kana[0] == 0) {
        goto sound;
    }
    if (lpSKey->converting == 0) {
        if (lpSKey->symbolMode != 0) {
            handle_convert_key();
            return;
        }
        cmd_henkan();
        while ((n = apiask_33_LongerKouho(lpSKey->clause, lpSKey->clauseAfter)) != 0) {
            lpSKey->candCount = n;
        }
        ConvertHira();
        se = 0;
    } else if (lpSKey->symbolMode == 0) {
        ConvertHira();
        se = 0;
    }
sound:
    request_bank12_sound_by_event(se);
}

/* match: as hk_key_f6. */
/* hk_key_f7: hard keyboard, key F7.
   The F7 key: converts what is typed to katakana. In a name it enters the letters as typed
   (hk_key_muhenkan), except on a symbol board, where it shows the symbol candidates (handle_convert_key).
   Both games. */
void hk_key_f7(void) {
    s32 se = 5;
    s32 n;

    if (sk_yn_check() == 1) {
        if (lpSKey->symbolMode == 0) {
            hk_key_muhenkan();
            goto sound;
        }
    } else if (!sk_zenkaku_ck() || (u8)lpSKey->kana[0] == 0) {
        goto sound;
    }
    if (lpSKey->converting == 0) {
        if (lpSKey->symbolMode != 0) {
            handle_convert_key();
            return;
        }
        cmd_henkan();
        while ((n = apiask_33_LongerKouho(lpSKey->clause, lpSKey->clauseAfter)) != 0) {
            lpSKey->candCount = n;
        }
    }
    if (lpSKey->symbolMode == 0) {
        apiask_37_FirstHenkanToKata(lpSKey->clause, lpSKey->clauseAfter);
        kata_kouho_set();
        lpSKey->candCount = get_kouho_suu();
        load_first_page_of_choices();
        se = 0;
    }
sound:
    request_bank12_sound_by_event(se);
}

/* Ctrl+Delete: cuts the text off at the cursor, and shows the cursor at once.
   Both games. */
void delete_all(char *text, s32 pos) {
    if (pos < (s32)strlen(text)) {
        text[pos] = 0;
        lpSKey->blink = 0;
    }
}

#ifdef VERSION_F2
/* hk_key_end: hard keyboard, key end.
   The End key: puts the cursor at the end of the letters typed, or of the text when none are typed.
   File 2 only. */
void hk_key_end(void) {
    if (lpSKey->converting == 0) {
        if ((u8)lpSKey->kana[0] != 0) {
            /* match: the cast moves where the compiler loads kanaPos */
            if (lpSKey->kanaPos < strlen((char *)lpSKey->kana)) {
                lpSKey->kanaPos = strlen(lpSKey->kana);
            }
        } else {
            if (lpSKey->textPos < (u16)strlen(lpSKey->text)) {
                lpSKey->textPos = strlen(lpSKey->text);
            }
        }
    }
    lpSKey->kanaPos = strlen(lpSKey->kana);
    lpSKey->blink = 0;
    request_bank12_sound_by_event(1);
}
#else
/* The End key, while letters are typed: puts the cursor at the end of the text. */
// hk_key_end: hard keyboard, key end.
//! @bug File 1 only: End moves the cursor of the text, not of the letters typed, and only while letters are typed.
//! File 2's End moves the typed letters' cursor, or the text's when no letters are typed.
// File 1 only.
void hk_key_end(void) {
    s32 se = 5;

    if (lpSKey->converting == 0 && (u8)lpSKey->kana[0] != 0) {
        s32 len = strlen(lpSKey->text);
        u16 *cursor = &lpSKey->textPos;

        if (*cursor != len) {
            *cursor = len;
            se = 1;
            lpSKey->blink = 0;
        }
    }
    request_bank12_sound_by_event(se);
}
#endif

/* Moves the on-screen key cursor one step in a direction (KBD_DIR_*) until it is on a different key. The column
   wraps round from 1 to 20; the row stops at 0 and 3.
   Both games. */
void hk_cursor_mv(s16 dir) {
    s8 old = lpSKey->keyIdx;

    do {
        if (dir == KBD_DIR_LEFT) {
            if (lpSKey->col < 2) {
                lpSKey->col = 20;
            } else {
                lpSKey->col--;
            }
        } else if (dir == KBD_DIR_RIGHT) {
            lpSKey->col++;
            if (lpSKey->col > 20) {
                lpSKey->col = 1;
            }
        }
        if (dir == KBD_DIR_UP) {
            if (lpSKey->row <= 0) {
                lpSKey->row = 0;
                break;
            }
            lpSKey->row--;
        } else if (dir == KBD_DIR_DOWN) {
            if (lpSKey->row == 3) {
                break;
            }
            lpSKey->row++;
        }
        sk_get_key_code();
    } while (old == lpSKey->keyIdx);
    request_bank12_sound_by_event(0);
}

/* hk_cursor_check: hard keyboard, check cursor.
   True when the USB arrow keys and Enter act on the on-screen key grid: only while the USB keyboard has the keyboard
   (skbActive clear) and nothing is being converted, on the free-key palette or the phrase palette. (freeKeysFailed
   would rule the free-key palette out, but nothing in Outbreak sets it.)
   Both games. */
s32 hk_cursor_check(void) {
    SoftKeyboard *k = lpSKey;
    s32 palette;

    if (k->skbActive == 0) {
        if (k->converting != 0) {
            return 0;
        }
        palette = k->mode;
        if (palette == SK_PALETTE_FREE && (k->freeKeysFailed & SK_FREE_KEYS_FAILED) == 0) {
            return 1;
        }
        if (palette == SK_PALETTE_PHRASES) {
            return 1;
        }
    }
    return 0;
}

/* True while the cursor is before the end of the typed letters.
   Both games. */
static inline s32 CursorBefore(u16 pos, char *text) {
    return pos < strlen(text);
}

/* The Right arrow: on the key grid, moves the key cursor; else moves the cursor along the letters typed, or along the
   text when none are (with Ctrl, to the end). While converting, goes to the next clause; with Shift, or when the
   pad has the keyboard (sk_cursor_mv calls it from the pad), it makes the clause longer instead.
   Both games. */
void hk_key_r_cursor(void) {
    s32 n;

    if (hk_cursor_check() == 1) {
        hk_cursor_mv(KBD_DIR_RIGHT);
        return;
    }
    if (lpSKey->converting == 0) {
        if ((u8)lpSKey->kana[0] != 0) {
            if (CursorBefore(lpSKey->kanaPos, lpSKey->kana)) {
                if (!hk_ctrl_key_ck()) {
                    lpSKey->kanaPos += 2;
                } else {
                    lpSKey->kanaPos = strlen(lpSKey->kana);
                }
                lpSKey->blink = 0;
                request_bank12_sound_by_event(0);
            }
        } else if (lpSKey->textPos < (u16)strlen(lpSKey->text)) {
            if (!hk_ctrl_key_ck()) {
                u16 *cursor = &lpSKey->textPos;

                *cursor = *cursor + sk_letlenU(lpSKey->text, *cursor);
            } else {
                lpSKey->textPos = strlen(lpSKey->text);
            }
            lpSKey->blink = 0;
            request_bank12_sound_by_event(0);
        }
    } else if (lpSKey->skbActive == 0 && !hk_shift_key_ck()) {
        cmd_next_bun();
        request_bank12_sound_by_event(0);
    } else {
        n = apiask_33_LongerKouho(lpSKey->clause, lpSKey->clauseAfter);
        if (n > 0) {
            lpSKey->candCount = n;
            kata_kouho_set();
            lpSKey->candCount = get_kouho_suu();
            load_first_page_of_choices();
            request_bank12_sound_by_event(0);
        }
    }
}

/* The Left arrow: on the key grid, moves the key cursor; else moves the cursor back along the letters typed, or
   along the text when none are (with Ctrl, to the start). While converting, goes to the previous clause; with Shift,
   or when the pad has the keyboard, it makes the clause shorter instead.
   Both games. */
void hk_key_l_cursor(void) {
    s32 n;

    if (hk_cursor_check() == 1) {
        hk_cursor_mv(KBD_DIR_LEFT);
        return;
    }
    if (lpSKey->converting == 0) {
        if ((u8)lpSKey->kana[0] != 0) {
            if (lpSKey->kanaPos != 0) {
                if (!hk_ctrl_key_ck()) {
                    lpSKey->kanaPos -= 2;
                } else {
                    lpSKey->kanaPos = 0;
                }
                lpSKey->blink = 0;
                request_bank12_sound_by_event(0);
            }
        } else if (lpSKey->textPos != 0) {
            if (!hk_ctrl_key_ck()) {
                u16 *cursor = &lpSKey->textPos;

                *cursor = *cursor - sk_letlenB((u8 *)lpSKey->text, *cursor);
            } else {
                lpSKey->textPos = 0;
            }
            lpSKey->blink = 0;
            request_bank12_sound_by_event(0);
        }
    } else if (lpSKey->skbActive == 0 && !hk_shift_key_ck()) {
        cmd_prev_bun();
        request_bank12_sound_by_event(0);
    } else {
        n = apiask_34_ShorterKouho(lpSKey->clause, lpSKey->clauseAfter);
        if (n > 0) {
            lpSKey->candCount = n;
            kata_kouho_set();
            lpSKey->candCount = get_kouho_suu();
            load_first_page_of_choices();
            request_bank12_sound_by_event(0);
        }
    }
}

/* The Up arrow: on the key grid, moves the key cursor up; while converting, goes to the previous candidate.
   Both games. */
void hk_key_u_cursor(void) {
    if (hk_cursor_check() == 1) {
        hk_cursor_mv(KBD_DIR_UP);
    } else if (lpSKey->converting != 0) {
        cmd_prev_kouho();
        request_bank12_sound_by_event(0);
    }
}

/* The Down arrow: on the key grid, moves the key cursor down; while converting, goes to the next candidate.
   Both games. */
void hk_key_d_cursor(void) {
    if (hk_cursor_check() == 1) {
        hk_cursor_mv(KBD_DIR_DOWN);
    } else if (lpSKey->converting != 0) {
        cmd_next_kouho();
        request_bank12_sound_by_event(0);
    }
}

/* hk_key_kata_hira: hard keyboard, key katakana and hiragana.
   The Katakana/Hiragana key: with Alt, switches between typing kana and typing romaji. Else, with Shift, shows the
   katakana board, and without Shift (or with Shift when katakana is already shown) the hiragana board; nothing on
   the half-width katakana board or when the input mode bars kana.
   Both games. */
void hk_key_kata_hira(void) {
    if (hk_alt_key_ck()) {
        hk_kanainp_chg();
        request_bank12_sound_by_event(1);
        return;
    }
    if (lpSKey->board == KBD_SET_HALF_KATA) {
        return;
    }
    {
        s32 barred = lpSKey->barredBoards;

        if ((barred & KBD_SET_BIT(KBD_SET_KATA)) || (barred & KBD_SET_BIT(KBD_SET_HIRA)) != 0) {
            return;
        }
    }
    if (hk_shift_key_ck() && lpSKey->board != KBD_SET_KATA) {
        lpSKey->board = KBD_SET_KATA;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
    } else if (lpSKey->board != KBD_SET_HIRA) {
        lpSKey->board = KBD_SET_HIRA;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
    }
    request_bank12_sound_by_event(1);
}

/* hk_key_henkan: hard keyboard, key kanji conversion.
   The conversion key (変換): starts converting what is typed to kanji; while converting, goes to the next candidate,
   or with Shift to the previous one. In a name it enters the letters as typed (hk_key_muhenkan), except on a symbol
   board, where it shows the symbol candidates (handle_convert_key).
   Both games. */
void hk_key_henkan(void) {
    if (sk_yn_check() == 1 && lpSKey->symbolMode == 0) {
        hk_key_muhenkan();
        return;
    }
    if (lpSKey->converting == 0) {
        if (lpSKey->symbolMode != 0) {
            handle_convert_key();
            return;
        }
        if ((u8)lpSKey->kana[0] != 0) {
            cmd_henkan();
            lpSKey->candCount = get_kouho_suu();
            load_first_page_of_choices();
            request_bank12_sound_by_event(0);
        }
    } else {
        request_bank12_sound_by_event(0);
        if (hk_shift_key_ck()) {
            cmd_prev_kouho();
        } else {
            cmd_next_kouho();
        }
    }
}

/* hk_key_muhenkan: hard keyboard, key no conversion.
   The no-conversion key (無変換): enters the letters typed as they are; while converting, takes the clause back to
   its kana (cmd_muhenkan). Only on a full-width board with letters typed.
   Both games. */
void hk_key_muhenkan(void) {
    if (sk_zenkaku_ck() != 0 && (u8)lpSKey->kana[0] != 0) {
        request_bank12_sound_by_event(1);
        if (lpSKey->converting == 0) {
            cmd_kakutei_all();
        } else {
            cmd_muhenkan();
        }
    }
}

#ifndef VERSION_F2
/* hk_key_han_zen: hard keyboard, key half-width full-width.
   The half/full-width key: switches the board between full and half width. File 2's own copy is softkbd_switch_width.
   File 1 only. */
void hk_key_han_zen(void) {
    sk_zen_han_chg();
}
#endif

/* Ctrl+Backspace: removes everything before the cursor (pos), shows the cursor at once and returns how many bytes
   went.
   Both games. */
s32 backspace_all(char *text, s32 pos) {
    if (pos == 0) {
        return 0;
    }
    *text = 0;
    strcat(text, text + pos);
    lpSKey->blink = 0;
    return pos;
}

#ifdef NON_MATCHING   /* 7 words off: the spelling pointer and the table offset swap registers (s5, s6) */
/* A romaji spelling and the kana it stands for in each of the three modes. */
typedef struct { char *spell; char *kana[3]; } RomaEntry;
extern RomaEntry roma_tbl[];
#define small_tsu_hira D_005F8B60    /* っ */
#define small_tsu_kata D_005F8B68    /* ッ */
#define small_tsu_half D_005F8B70    /* ｯ, one byte */
extern char small_tsu_hira[], small_tsu_kata[], small_tsu_half[];

/* Both games. */
static inline u32 StrLen(char *s) {
    return strlen(s);
}

/* Takes the romaji typed just before the cursor and, when it spells a syllable in roma_tbl, replaces it in the
   letters typed with that syllable's kana in the form asked for (KBD_KANA_*). src holds one cell per letter: an ASCII
   letter and a padding byte; a Shift JIS lead byte means it is not romaji. A doubled consonant leaves a small tsu
   (っ, ッ, or the one-byte half-width ｯ).
   Both games. */
s32 roma_ck_sub(s32 mode, char *src) {
    char buf[8];
    s32 i;
    s32 len;
    s32 blen;
    s32 j;
    SoftKeyboard *sk;
    s32 n;
    char *d;
    char *a;
    char *e;

    len = strlen(src);
    if (len == 0) {
        return 0;
    }
    d = buf;
    a = src;
    while (*a != 0) {
        if (IsSjisLead(*(u8 *)a)) {
            return 0;
        }
        *d = *a;
        if (*d >= 'A' && *d <= 'Z') {
            *d = *d + ('a' - 'A');
        }
        d++;
        a += 2;
    }
    *d = 0;
    blen = StrLen(buf);
    for (i = 0; i < 238; i++) {
        char *t = roma_tbl[i].spell;

        if (StrLen(t) == blen && strncmp(buf, t, blen) == 0) {
            lpSKey->kana[lpSKey->kanaPos - len] = 0;
            e = roma_tbl[i].kana[mode];
            for (j = 127; (sk = lpSKey)->kanaPos < j; j--) {
                sk->kana[j] = sk->kana[j - 1];
            }
            strcat(lpSKey->kana, e);
            strcat(lpSKey->kana, &lpSKey->kana[lpSKey->kanaPos + 1]);
            if (strncmp(src, src - 2, 2) == 0) {
                switch (mode) {
                case KBD_KANA_HIRA:
                    strncpy(&lpSKey->kana[lpSKey->kanaPos - len - 2], small_tsu_hira, 2);
                    break;
                case KBD_KANA_KATA:
                    strncpy(&lpSKey->kana[lpSKey->kanaPos - len - 2], small_tsu_kata, 2);
                    break;
                case KBD_KANA_HALF:
                    strncpy(&lpSKey->kana[lpSKey->kanaPos - len - 2], small_tsu_half, 1);
                    lpSKey->kana[lpSKey->kanaPos - len - 1] = 0;
                    j = lpSKey->kanaPos - len;
                    strcat(&lpSKey->kana[j - 1], &lpSKey->kana[j]);
                    break;
                }
            }
            n = len - StrLen(e);
            sk = lpSKey;
            sk->kanaPos = sk->kanaPos - n;
            return 1;
        }
    }
    return 0;
}
#endif

/* hk_roma_ck: hard keyboard, check romaji (Latin letters).
   Turns the romaji just typed into kana in the form asked for (mode: KBD_KANA_HIRA, _KATA or _HALF): tries the last
   three, two and one letters against roma_tbl, then an N not followed by Y becomes ん. Returns 1 when it changed the
   letters typed.
   Both games. */
s32 hk_roma_ck(s32 mode) {
    char buf[10];
    u16 len;
    s32 pad;
    s32 count;

    memset(buf, 0, 10);
    len = lpSKey->kanaPos;
    pad = 8 - len;
    if (pad < 0) {
        pad = 0;
    }
    count = 8 - pad;
    strncpy(buf + pad, lpSKey->kana + (len - count), count);
    if (roma_ck_sub(mode, buf + 2)) {
        return 1;
    }
    if (roma_ck_sub(mode, buf + 4)) {
        return 1;
    }
    if (roma_ck_sub(mode, buf + 6)) {
        return 1;
    }
    if (buf[4] != 'N' && buf[4] != 'n') {
        return 0;
    }
    if (buf[6] == 'Y' || buf[6] == 'y') {
        return 0;
    }
    strncpy(lpSKey->kana + (lpSKey->kanaPos - 4), nn_tbl[mode], 2);
    return 1;
}

/* True in the name input modes, where each character is checked.
   Both games. */
s32 sk_yn_check(void) {
    u8 mode = lpSKey->inputMode;

    if (mode >= SK_INPUT_NAME_FIRST && mode <= SK_INPUT_NAME_LAST) {
        return 1;
    }
    return 0;
}

/* In a name, the symbol boards (full-width and half-width) offer their symbols as candidates: sets the mark that says
   so, or clears it on any other board.
   Both games. */
void sk_set_yn_kigou_f(void) {
    s8 symbols = 0;
    u8 board;

    if (sk_yn_check() == 1) {
        board = lpSKey->board;
        switch (board) {
        case KBD_SET_HALF_SYMBOL:
        case KBD_SET_SYMBOL:
            symbols = KBD_SYMBOLS_LISTED;
            break;
        }
    }
    lpSKey->symbolMode = symbols;
}

/* Enter on a name's symbol board: shows the symbol candidates, or while choosing, enters the symbol chosen.
   Both games. */
void sk_yn_kigou_func(void) {
    if (lpSKey->converting == 0) {
        sk_set_etc_data();
        handle_convert_key();
    } else {
        kbd_yn_kigou_kakutei();
        request_bank12_sound_by_event(0);
    }
}

#ifdef VERSION_F2
void softkbd_key_space(s32);    /* File 2's hk_key_space */
void softkbd_switch_width(void);   /* File 2's hk_key_han_zen */
void softkbd_key_home(void);   /* File 2's hk_key_home */

/* A newly pressed key of the USB keyboard: takes the keyboard over from the pad, then runs the function for that
   key. Enter presses the key under the cursor on the free-key and phrase palettes, or else enters the text; any other
   key types its own character. File 2's version: on Enter in the first name input mode it also removes the full-width
   letters from the text. Space, Home and the half/full-width key go to File 2's own copies (softkbd_key_space,
   softkbd_key_home, softkbd_switch_width).
   File 2 only. */
void hk_kbd_input(char *unused) {
    u8 code;
    KbdKey *key;
    s32 moved = 0;
    char *s;
    u8 *at;
    s32 n;
    s32 fullWidth;
    s32 i;
    u8 second;

    lpSKey->offGrid = 1;
    if (lpSKey->skbActive != 0) {
        sk_skb_kill(1);
        hk_kanainp_clr();
    }
    code = lpSKey->stepKey;
    if (code < USB_KEY_A || (code >= USB_KEY_F8 && code <= USB_KEY_PAUSE)
        || (code >= USB_KEY_NUM_LOCK && code <= USB_KEY_KP_EQUAL_AS400) || code >= USB_KEY_INTL6) {
        return;
    }
    switch (code) {
    case USB_KEY_F5:
    case USB_KEY_INSERT:
    case USB_KEY_PAGE_UP:
    case USB_KEY_PAGE_DOWN:
        return;
    case USB_KEY_ENTER:
        if (lpSKey->symbolMode != 0) {
            sk_yn_kigou_func();
            moved = 1;
        } else if (hk_cursor_check() == 1) {
            key = lpSKey->key;
            if (key->ch.b[0] == KBD_ACT_SWITCH) {
                kbd_plt1_move(key, lpSKey);
                moved = 1;
            } else if (lpSKey->mode == SK_PALETTE_FREE) {
                Softkey_free_1(lpSKey->text, &lpSKey->textPos, key->ch.b[1]);
            } else {
                kbd_reibun_input_sub(key, lpSKey);
            }
        } else {
            moved = 1;
            sk_speaking();
            if (lpSKey->inputMode == SK_INPUT_NAME_FIRST) {
                /* full-width letters: lead byte, then 0x60-0x79 (A to Z) or 0x81-0x9A (a to z) */
                for (s = lpSKey->text, i = 0; s[i] != 0;) {
                    fullWidth = 0;
                    at = (u8 *)&s[i];
                    if (IsSjisLead(*at)) {
                        second = at[1];
                        if (second >= 0x60 && second < 0x7A) {
                            fullWidth = 1;
                        } else if (second >= 0x81 && second < 0x9B) {
                            fullWidth = 1;
                        }
                        if (fullWidth) {
                            n = sk_letlenU(lpSKey->text, i);
                            if (i >= (s32)strlen(lpSKey->text) || n == 0) {
                                break;
                            }
                            lpSKey->text[i] = 0;
                            strcat(lpSKey->text + i, lpSKey->text + i + n);
                        } else {
                            i += 2;
                        }
                    } else {
                        i++;
                    }
                }
                lpSKey->textPos = strlen(lpSKey->text);
                lpSKey->kanaPos = 0;
            }
        }
        if (moved == 0) {
            if (lpSKey->result != 0) {
                request_bank12_sound_by_event(6);
                return;
            }
            request_bank12_sound_by_event(1);
            return;
        }
        return;
    case USB_KEY_ESCAPE: hk_key_esc(); return;
    case USB_KEY_BACKSPACE: hk_key_backspace(); return;
    case USB_KEY_SPACE: softkbd_key_space(0); return;
    case USB_KEY_LBRACKET: hk_key_dakuten(); return;
    case USB_KEY_RBRACKET: hk_key_handakuten(); return;
    case USB_KEY_GRAVE: softkbd_switch_width(); return;
    case USB_KEY_CAPS_LOCK: hk_key_eisuu(); return;
    case USB_KEY_F1: hk_key_f1(); return;
    case USB_KEY_F2: hk_key_f2(); return;
    case USB_KEY_F3: hk_key_f3(); return;
    case USB_KEY_F4: hk_key_f4(); return;
    case USB_KEY_F6: hk_key_f6(); return;
    case USB_KEY_F7: hk_key_f7(); return;
    case USB_KEY_HOME: softkbd_key_home(); return;
    case USB_KEY_DELETE: hk_key_delete(); return;
    case USB_KEY_END: hk_key_end(); return;
    case USB_KEY_RIGHT: hk_key_r_cursor(); return;
    case USB_KEY_LEFT: hk_key_l_cursor(); return;
    case USB_KEY_DOWN: hk_key_d_cursor(); return;
    case USB_KEY_UP: hk_key_u_cursor(); return;
    case USB_KEY_KANA: hk_key_kata_hira(); return;
    case USB_KEY_HENKAN: hk_key_henkan(); return;
    case USB_KEY_MUHENKAN: hk_key_muhenkan(); return;
    default:
        sk_cmd_input((u8 *)lpSKey->key);
        break;
    }
}
#else
/* A newly pressed key of the USB keyboard: takes the keyboard over from the pad, then runs the function for that
   key. Enter presses the key under the cursor on the free-key and phrase palettes, or else enters the text; any other
   key types its own character.
   File 1 only. */
void hk_kbd_input(char *unused) {
    s32 moved = 0;
    u8 code;
    KbdKey *key;

    lpSKey->offGrid = 1;
    if (lpSKey->skbActive != 0) {
        sk_skb_kill(1);
        hk_kanainp_clr();
    }
    code = lpSKey->stepKey;
    if (code < USB_KEY_A || (code >= USB_KEY_F8 && code <= USB_KEY_PAUSE)
        || (code >= USB_KEY_NUM_LOCK && code <= USB_KEY_KP_EQUAL_AS400) || code >= USB_KEY_INTL6) {
        return;
    }
    switch (code) {
    case USB_KEY_F5:
    case USB_KEY_INSERT:
    case USB_KEY_PAGE_UP:
    case USB_KEY_PAGE_DOWN:
        return;
    case USB_KEY_ENTER:
        if (lpSKey->symbolMode != 0) {
            sk_yn_kigou_func();
            moved = 1;
        } else if (hk_cursor_check() == 1) {
            key = lpSKey->key;
            if (key->ch.b[0] == KBD_ACT_SWITCH) {
                kbd_plt1_move(key, lpSKey);
                moved = 1;
            } else if (lpSKey->mode == SK_PALETTE_FREE) {
                Softkey_free_1(lpSKey->text, &lpSKey->textPos, key->ch.b[1]);
            } else {
                kbd_reibun_input_sub(key, lpSKey);
            }
        } else {
            sk_speaking();
        }
        if (moved == 0) {
            if (lpSKey->result != 0) {
                request_bank1_sound_no_owner(0, 0x40);
                return;
            }
            request_bank12_sound_by_event(1);
            return;
        }
        return;
    case USB_KEY_ESCAPE: hk_key_esc(); return;
    case USB_KEY_BACKSPACE: hk_key_backspace(); return;
    case USB_KEY_SPACE: hk_key_space(0); return;
    case USB_KEY_LBRACKET: hk_key_dakuten(); return;
    case USB_KEY_RBRACKET: hk_key_handakuten(); return;
    case USB_KEY_GRAVE: hk_key_han_zen(); return;
    case USB_KEY_CAPS_LOCK: hk_key_eisuu(); return;
    case USB_KEY_F1: hk_key_f1(); return;
    case USB_KEY_F2: hk_key_f2(); return;
    case USB_KEY_F3: hk_key_f3(); return;
    case USB_KEY_F4: hk_key_f4(); return;
    case USB_KEY_F6: hk_key_f6(); return;
    case USB_KEY_F7: hk_key_f7(); return;
    case USB_KEY_HOME: hk_key_home(); return;
    case USB_KEY_DELETE: hk_key_delete(); return;
    case USB_KEY_END: hk_key_end(); return;
    case USB_KEY_RIGHT: hk_key_r_cursor(); return;
    case USB_KEY_LEFT: hk_key_l_cursor(); return;
    case USB_KEY_DOWN: hk_key_d_cursor(); return;
    case USB_KEY_UP: hk_key_u_cursor(); return;
    case USB_KEY_KANA: hk_key_kata_hira(); return;
    case USB_KEY_HENKAN: hk_key_henkan(); return;
    case USB_KEY_MUHENKAN: hk_key_muhenkan(); return;
    default:
        sk_cmd_input((u8 *)lpSKey->key);
        break;
    }
}
#endif
