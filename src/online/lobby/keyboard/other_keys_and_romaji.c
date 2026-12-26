/* BOTH GAMES | online > lobby > keyboard > other_keys_and_romaji.c */
/* The USB keyboard's other keys, and typing romaji.
   hk_kbd_input runs once for each newly pressed key (HardKeyboard_move, keyboard/usb_keys.c) and hands it to the
   function for that key: Enter presses the key under the cursor on the free-key and phrase palettes, or else enters
   the text; Caps Lock hk_key_eisuu,
   F6 and F7 hk_key_f6 and hk_key_f7, End hk_key_end, the arrow keys hk_key_r_cursor, hk_key_l_cursor, hk_key_u_cursor
   and hk_key_d_cursor, Katakana/Hiragana hk_key_kata_hira, the conversion and no-conversion keys hk_key_henkan and
   hk_key_muhenkan; usb_keys.c has the rest. Any other key types its own character (sk_cmd_input; the USB keyboard
   takes the keyboard over first, so that types the USB key, not the on-screen one). hk_roma_ck turns the romaji just
   typed into kana; hk_kbd_input_sub types an ordinary key's character. kbd_disp_input draws the text line being typed
   (a draft).
   Names: Capcom's, from Monster Hunter's symbol list, where the same functions come in the same order. The code was
   first written from Monster Hunter's decomp (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/hk/f_hk.c. */
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#include "netwk_ver.h"
#include "src/online/lobby/japanese_typing/ask_engine.h"
#include "open_source_newlib_decls.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "other_keys_and_romaji_decls.h"
#include "f_sk_d_decls.h"

void *memset(void *, int, int);
u32 strlen(const char *);

/* IsSjisLead: is Shift-JIS text lead.
   True for the first byte of a two-byte (Shift JIS) character.
   File 1 JP/US + File 2 only.
   Both games. */
static inline s32 IsSjisLead(u8 c) {
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
}

/* hk_key_eisuu: hard keyboard, key letters and digits.
   The Caps Lock key (英数, alphanumeric): from a kana board, goes to the first alphabet board the input mode allows;
   with Shift, on an alphabet board, switches between capitals and small letters, unless the input mode forbids it.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
// File 1 JP/US only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
static inline s32 CursorBefore(u16 pos, char *text) {
    return pos < strlen(text);
}

/* The Right arrow: on the key grid, moves the key cursor; else moves the cursor along the letters typed, or along the
   text when none are (with Ctrl, to the end). While converting, goes to the next clause; with Shift, or when the
   pad has the keyboard (sk_cursor_mv calls it from the pad), it makes the clause longer instead.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US only.
   File 1 only. */
void hk_key_han_zen(void) {
    sk_zen_han_chg();
}
#endif

/* Ctrl+Backspace: removes everything before the cursor (pos), shows the cursor at once and returns how many bytes
   went.
   File 1 JP/US + File 2 only.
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

#include "other_keys_and_romaji_decls.h"
extern char small_tsu_hira[], small_tsu_kata[], small_tsu_half[];

/* Returns the length of the string.
   File 1 JP/US + File 2 only.
   Both games. */
static inline u32 StrLen(char *s) {
    return strlen(s);
}

/* Takes the romaji typed just before the cursor and, when it spells a syllable in roma_tbl, replaces it in the
   letters typed with that syllable's kana in the form asked for (KBD_KANA_*). src holds one cell per letter: an ASCII
   letter and a padding byte; a Shift JIS lead byte means it is not romaji. A doubled consonant leaves a small tsu
   (っ, ッ, or the one-byte half-width ｯ).
   File 1 JP/US + File 2 only.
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
    for (i = 0; i < BY_GAME(238, 240); i++) {
        char *t = roma_tbl[i].spell;
        /* match: the length is taken from the table entry, not from t; through t the pointer and the table offset
           swap registers. */
        s32 tlen = strlen(roma_tbl[i].spell);

        if (tlen == blen && strncmp(buf, t, blen) == 0) {
            lpSKey->kana[lpSKey->kanaPos - len] = 0;
            e = roma_tbl[i].kana[mode];
            for (j = 127; (sk = lpSKey)->kanaPos < j; j--) {
                /* match: the original reads the byte unsigned here */
                sk->kana[j] = ((u8 *)&sk->kana[j])[-1];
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

/* hk_roma_ck: hard keyboard, check romaji (Latin letters).
   Turns the romaji just typed into kana in the form asked for (mode: KBD_KANA_HIRA, _KATA or _HALF): tries the last
   three, two and one letters against roma_tbl, then an N not followed by Y becomes ん. Returns 1 when it changed the
   letters typed.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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

/* match: the character width is a float local (charWidth), and each column's x is `x + col * charWidth`: with the
   literal 10.0f the compiler gives the column's conversion and the width each other's float registers at four of
   the five places (nm-3b, 24 Dec). Also as the original does: &firstShown taken in each branch of the two scroll
   tests, with its own pointer for each test; the text's length read before the first-shown test; the kana pointer
   taken before its test, read as u8 (as f_hk.c does); the terminator stored before the 43 limit is computed; and
   the original's sharing of locals between the blocks (off: the scroll distance, then the bytes to skip; col: the
   '*' loop, then the column), which register choice follows (nm-3). */
/* Draws the line being typed at (x, y): scrolls it so the cursor stays in view (44 characters wide), masks a
   password with '*', then draws the letters not yet converted, or while converting the clauses before, being and
   after conversion in their own colours, and the blinking cursor.
   Capcom's name (Monster Hunter's symbols, next after sk_yn_kigou_func).
   File 1 JP/US + File 2 only.
   Both games. */
void kbd_disp_input(f32 x, s16 y) {
    char shown[45];
    char line[256];
    SoftKeyboard *kb;
    s32 *first;
    s32 *first2;
    s32 off;
    s32 count;
    s32 col;
    s32 len;
    u8 inputMode;
    char *kana;
    f32 charWidth = 10.0f;

    set_font_glyph_sizes(20, 20);
    kb = lpSKey;
    if (kb->converting == 0) {
        first = &kb->firstShown;
        off = (kb->textPos + kb->kanaPos) - *first;
    } else {
        first = &kb->firstShown;
        off = (kb->textPos + strlen(kb->clauseBefore)) - *first;
    }
    if (off < 2) {
        *first += off - 6;
        if (lpSKey->firstShown < 0) {
            lpSKey->firstShown = 0;
        }
    }
    kb = lpSKey;
    if (kb->converting == 0) {
        first2 = &kb->firstShown;
        off = (kb->textPos + kb->kanaPos) - *first2;
    } else {
        first2 = &kb->firstShown;
        off = (kb->textPos + strlen(kb->clauseBefore) + strlen(kb->clause)) - *first2;
    }
    if (off > 42) {
        *first2 += off - 38;
    }
    len = strlen(lpSKey->text);
    if (lpSKey->firstShown < len) {
        if (lpSKey->firstShown > 0 && sk_letlenU(lpSKey->text, lpSKey->firstShown) < 0) {
            lpSKey->firstShown--;
        }
        strncpy(shown, &lpSKey->text[lpSKey->firstShown], 44);
        shown[44] = 0;
        inputMode = lpSKey->inputMode;
        if (inputMode == 5 || inputMode == 10) {
            len = strlen(shown);
            for (col = 0; col < len; col++) {
                shown[col] = '*';
            }
        }
        if (strlen(shown) == 44 && sk_letlenU(shown, 43) == 2) {
            shown[43] = 0;
        }
        set_second_font_clut(0);
        ui_draw_set_color(0);
        set_active_font_cursor_xy_second_entry(x, y);
        set_active_font_draw_order_second_entry(-26);
        draw_formatted_default_font_text(VER(D_005FA0F8, f2_D_005F8C70), shown);
    }
    kb = lpSKey;
    kana = kb->kana;
    if ((u8)kana[0] != 0) {
        col = kb->textPos - kb->firstShown;
        off = 0;
        if (col < 0) {
            off = kb->firstShown - kb->textPos;
            col = 0;
        }
        if (kb->converting == 0) {
            Han2zen(kana, line);
            if (off < (s32)strlen(line)) {
                count = 44 - col;
                strncpy(shown, &line[off], count);
                shown[count] = 0;
                off = 43 - col;
                if (sk_letlenU(shown, off) == 2) {
                    shown[off] = 0;
                }
                set_second_font_clut(1);
                ui_draw_set_color(5);
                set_active_font_cursor_xy_second_entry(x + col * charWidth, y);
                set_active_font_draw_order_second_entry(-26);
                draw_formatted_default_font_text(VER(D_005FA0F8, f2_D_005F8C70), shown);
            }
        } else {
            if (off < (s32)strlen(kb->clauseBefore)) {
                strcpy(shown, &lpSKey->clauseBefore[off]);
                set_second_font_clut(1);
                ui_draw_set_color(5);
                set_active_font_cursor_xy_second_entry(x + col * charWidth, y);
                set_active_font_draw_order_second_entry(-26);
                draw_formatted_default_font_text(VER(D_005FA0F8, f2_D_005F8C70), shown);
                col += strlen(shown);
                off = 0;
            }
            if (off < (s32)strlen(lpSKey->clause)) {
                count = 44 - col;
                strncpy(shown, &lpSKey->clause[off], count);
                shown[count] = 0;
                off = 43 - col;
                if (sk_letlenU(shown, off) == 2) {
                    shown[off] = 0;
                }
                lpSKey->candCol = col;
                set_second_font_clut(1);
                ui_draw_set_color(3);
                set_active_font_cursor_xy_second_entry(x + col * charWidth, y);
                set_active_font_draw_order_second_entry(-26);
                draw_formatted_default_font_text(VER(D_005FA0F8, f2_D_005F8C70), shown);
                col += strlen(shown);
            }
            if (col < 44) {
                count = 44 - col;
                strncpy(shown, lpSKey->clauseAfter, count);
                shown[count] = 0;
                off = 43 - col;
                if (sk_letlenU(shown, off) == 2) {
                    shown[off] = 0;
                }
                set_second_font_clut(1);
                ui_draw_set_color(5);
                set_active_font_cursor_xy_second_entry(x + col * charWidth, y);
                set_active_font_draw_order_second_entry(-26);
                draw_formatted_default_font_text(VER(D_005FA0F8, f2_D_005F8C70), shown);
            }
        }
    }
    kb = lpSKey;
    if (kb->converting == 0 && kb->cursorShown != 0 && !(kb->blink & 0x20)) {
        set_second_font_clut(0);
        ui_draw_set_color(0);
        set_font_glyph_sizes(4, 22);
        set_active_font_cursor_xy_second_entry(
            (s16)(x + ((lpSKey->textPos + lpSKey->kanaPos) - lpSKey->firstShown) * charWidth), y);
        set_active_font_draw_order_second_entry(-26);
        draw_formatted_default_font_text(VER(D_005FA100, f2_D_005F8C78));
#ifdef VERSION_F2
        set_font_glyph_sizes(22, 22);
#endif
    }
}

#ifdef VERSION_F2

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
   File 1 JP/US only.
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

/* IsAsciiLetter: is the byte an ASCII letter (A to Z or a to z).
   File 1 JP/US + File 2 only.
   Both games. */
static inline s32 IsAsciiLetter(s8 c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

#ifndef VERSION_F2
/* hk_kbd_input_sub: hard keyboard, keyboard input, sub.
   Types the character of the USB key just pressed: a full-width board puts it among the letters not yet converted
   (and turns romaji into kana), a half-width board puts it straight into the text, if the input mode allows it. The
   full-width space goes into the text, and only while nothing waits for conversion.
   File 1 JP/US only.
   File 1 only. */
// src: MH1 0x002647B0 (mh1-xbox src/main/hk/hk_nm.c, MIT: the same function, with Outbreak's own checks)
void hk_kbd_input_sub(u8 *key) {
    char buf[4];
    u8 ch[2];
    u8 pal;
    u8 code;
    u8 shift;
    u8 flags;
    s32 added;
    u8 mode;
    char *wide;

    mode = lpSKey->mode;
    if (mode == SK_PALETTE_FREE || mode == SK_PALETTE_PHRASES) {
        return;
    }
    if (lpSKey->converting != 0) {
        cmd_kakutei_all();
    }
    code = lpSKey->stepKey;
    if (code == USB_KEY_TAB) {
        return;
    }
    if (code == USB_KEY_INTL1) {
        code = 0;
    }
    if (code == USB_KEY_INTL3) {
        code = 1;
    }
    if (code == USB_KEY_BACKSLASH) {
        code = USB_KEY_NONUS_HASH;
    }
    shift = hk_shift_key_ck() != 0;
    pal = plt_index_tbl[lpSKey->board];
    if (sk_zenkaku_ck() != 0 || lpSKey->board == KBD_SET_HALF_KATA) {
        if (lpSKey->board == KBD_SET_HALF_KATA) {
            if (!hk_kanainp_ck()) {
                pal = 4;
            } else {
                pal = 0;
                goto half_width;
            }
        } else if (!hk_kanainp_ck()) {
            if (lpSKey->board <= 1U || (lpSKey->mode == KBD_MODE_PHRASE1 && (lpSKey->freeKeysFailed & 0xF))) {
                pal = 4;
            }
        }
        wide = kbd_zen_dat[pal + shift * 5] + code * 2;
        if (lpSKey->inputMode == SK_INPUT_NAME_FIRST && hk_yn_hardkeyboard_check(wide) == 0) {
            return;
        }
        strncpy(buf, wide, 2);
        if (pal == 4) {
            if (IsAsciiLetter(buf[0])) {
                buf[1] = lpSKey->board + 1;
            }
        }
        buf[2] = 0;
        if (strncmp(buf, D_005FA0F0, 2) == 0) {
            if ((u8)lpSKey->kana[0] != 0) {
                return;
            }
            if (code != USB_KEY_SPACE) {
                return;
            }
            goto into_text;
        }
        added = kbd_insert(lpSKey->kana, buf, lpSKey->kanaPos, 0x2C);
        lpSKey->kanaPos = lpSKey->kanaPos + added;
        if (pal == 4) {
            if (lpSKey->board == KBD_SET_HALF_KATA) {
                if (hk_roma_ck(2) != 0) {
                    cmd_kakutei_all();
                }
            } else {
                hk_roma_ck(lpSKey->board);
            }
        }
    } else {
half_width:
        code = kbd_han_moji[pal + shift * 3][code];
        strchr(num_tbl, code);
        flags = lpSKey->modeFlags;
        if ((flags & KBD_ACCEPT_DIGITS) && (code < '0' || code > '9')) {
            return;
        }
        if ((flags & KBD_ACCEPT_DIGITS_DASH) && (code < '0' || code > '9') && code != '-') {
            return;
        }
        if ((flags & KBD_ACCEPT_DIGITS_UPPER) && (code < '0' || code > '9') && (code < 'A' || code > 'Z')) {
            return;
        }
        if ((flags & KBD_ACCEPT_DIAL)
            && !((code >= '0' && code <= '9') || code == '-' || code == '*' || code == '#')) {
            return;
        }
        if (sk_yn_check() == 1) {
            if (code == ',' || code < ' ' || code > '~') {
                return;
            }
        }
        ch[0] = code;
        ch[1] = 0;
        strcpy(buf, (char *)ch);
into_text:
        added = kbd_insert(lpSKey->text, buf, lpSKey->textPos, lpSKey->maxLen);
        lpSKey->textPos = lpSKey->textPos + added;
    }
    if (added != 0) {
        lpSKey->blink = 0;
    }
    request_bank1_sound_no_owner(0, 0x40);
}
#else
/* hk_kbd_input_sub: hard keyboard, keyboard input, sub.
   Types the character of the USB key just pressed, as File 1's does. File 2's version also treats the half-width
   small katakana board like the half-width katakana one, refuses the percent sign where the input mode says so, and
   refuses some ASCII symbols outright and others outside names.
   File 2 only. */
// src: MH1 0x002647B0 (mh1-xbox src/main/hk/hk_nm.c, MIT: the same function, with Outbreak's own checks)
void hk_kbd_input_sub(u8 *key) {
    char buf[4];
    u8 ch[2];
    u8 pal;
    u8 code;
    u8 shift;
    u8 flags;
    s32 added;
    u8 mode;
    char *wide;
    u8 c;

    mode = lpSKey->mode;
    if (mode == SK_PALETTE_FREE || mode == SK_PALETTE_PHRASES) {
        return;
    }
    if (lpSKey->converting != 0) {
        cmd_kakutei_all();
    }
    code = lpSKey->stepKey;
    if (code == USB_KEY_TAB) {
        return;
    }
    if (code == USB_KEY_INTL1) {
        code = 0;
    }
    if (code == USB_KEY_INTL3) {
        code = 1;
    }
    if (code == USB_KEY_BACKSLASH) {
        code = USB_KEY_NONUS_HASH;
    }
    shift = hk_shift_key_ck() != 0;
    pal = plt_index_tbl[lpSKey->board];
    if (sk_zenkaku_ck() != 0 || lpSKey->board == KBD_SET_HALF_KATA || lpSKey->board == KBD_SET_HALF_SMALL_KATA) {
        if (lpSKey->board == KBD_SET_HALF_KATA || lpSKey->board == KBD_SET_HALF_SMALL_KATA) {
            if (!hk_kanainp_ck()) {
                pal = 4;
            } else {
                pal = 0;
                goto half_width;
            }
        } else if (!hk_kanainp_ck()) {
            if (lpSKey->mode <= 1U || (lpSKey->mode == KBD_MODE_PHRASE1 && (lpSKey->freeKeysFailed & 0xF))) {
                pal = 4;
            }
        }
        wide = kbd_zen_dat[pal + shift * 5] + code * 2;
        if (lpSKey->inputMode == SK_INPUT_NAME_FIRST && hk_yn_hardkeyboard_check(wide) == 0) {
            return;
        }
        if ((lpSKey->modeFlags & KBD_ACCEPT_NO_PERCENT) && strncmp(f2_D_005F8C60, wide, 2) == 0) {
            return;
        }
        strncpy(buf, wide, 2);
        if (pal == 4) {
            if (IsAsciiLetter(buf[0])) {
                buf[1] = lpSKey->mode + 1;
            }
        }
        buf[2] = 0;
        if (strncmp(buf, f2_D_005F8C68, 2) == 0) {
            if ((u8)lpSKey->kana[0] != 0) {
                return;
            }
            if (code != USB_KEY_SPACE) {
                return;
            }
            goto into_text;
        }
        added = kbd_insert(lpSKey->kana, buf, lpSKey->kanaPos, 0x48);
        lpSKey->kanaPos = lpSKey->kanaPos + added;
        if (pal == 4) {
            if (lpSKey->board == KBD_SET_HALF_KATA || lpSKey->board == KBD_SET_HALF_SMALL_KATA) {
                if (hk_roma_ck(2) != 0) {
                    cmd_kakutei_all();
                }
            } else {
                hk_roma_ck(lpSKey->mode);
            }
        }
    } else {
half_width:
        c = kbd_han_moji[pal + shift * 3][code];
        strchr(num_tbl, c);
        /* symbols never typed */
        if (c == '[') {
            return;
        }
        if (c >= ']' && c <= '^') {
            return;
        }
        if (c == '<') {
            return;
        }
        if (c == '>') {
            return;
        }
        if (c == '$') {
            return;
        }
        //! @bug c is unsigned and the half-width katakana brackets and middle dot are signed char constants
        //! (-0x5E, -0x5D, -0x5B), so these three never refuse anything.
        if (c == '\xA2') {
            return;
        }
        if (c == '\xA3') {
            return;
        }
        if (c == '\xA5') {
            return;
        }
        /* symbols typed only into names */
        if (sk_yn_check() == 0) {
            if (c == '`') {
                return;
            }
            if (c >= '{' && c <= '}') {
                return;
            }
            if (c == '\\') {
                return;
            }
        }
        flags = lpSKey->modeFlags;
        if ((flags & KBD_ACCEPT_DIGITS) && (c < '0' || c > '9')) {
            return;
        }
        if ((flags & KBD_ACCEPT_DIGITS_DASH) && (c < '0' || c > '9') && c != '-') {
            return;
        }
        if ((flags & KBD_ACCEPT_DIGITS_UPPER) && (c < '0' || c > '9') && (c < 'A' || c > 'Z')) {
            return;
        }
        if ((flags & KBD_ACCEPT_DIAL) && !((c >= '0' && c <= '9') || c == '-' || c == '*' || c == '#')) {
            return;
        }
        if ((flags & KBD_ACCEPT_NO_PERCENT) && c == '%') {
            return;
        }
        if (sk_yn_check() == 1) {
            if (c == ',' || c < ' ' || c > '~') {
                return;
            }
        }
        ch[0] = c;
        ch[1] = 0;
        strcpy(buf, (char *)ch);
into_text:
        added = kbd_insert(lpSKey->text, buf, lpSKey->textPos, lpSKey->maxLen);
        lpSKey->textPos = lpSKey->textPos + added;
    }
    if (added != 0) {
        lpSKey->blink = 0;
    }
    request_bank12_sound_by_event(6);
}
#endif
