/* BOTH GAMES | online > lobby > keyboard > palettes_and_boards.c */
/* The on-screen keyboard's palettes and boards, and its Enter and Backspace.
   A palette (SoftKeyboard.mode) is a group of boards: kana, alphabet, symbols, the free keys and the fixed phrases.
   sk_pltchange steps to the next palette the input mode allows (palette_ng_sub says which), sk_zen_han_chg swaps a
   board for its full-width or half-width twin and sk_board_ptr_replace picks the layout shown, with the special
   layouts names use. sk_speaking is Enter and sk_backspace is Backspace, for the pad and the USB keyboard alike.
   kbdExecServer_flag_clear lets the USB keyboard be read again each frame; yn_mask_char_check (and File 2's
   SoftKeyboard_IsKeyRefused) say which keys a name or an input mode refuses.
   Names: Capcom's, from Monster Hunter's symbol list, where the same functions come in the same order. The code was
   first written from Monster Hunter's decomp (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/sk/f_sk.c. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "sce.h"
#include "palettes_and_boards_decls.h"

s8 han_zen_tbl_671[32] = {
    -1, 6, 7, -1, -1, -1, 1, 2, -1, 14, 15, -1, -1, -1, 9, 10, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,
};

s8 daisyo_tbl_1423[32] = {
    8, 9, 10, -1, -1, -1, 14, 15, 0, 1, 2, -1, -1, -1, 6, 7, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0,
};

u8 palette_set_tbl[16] = {
    0, 0, 0, 1, 0, 2, 0, 3, 1, 3, 4, 3, 0, 0, 0, 0,
};

#ifndef VERSION_F2
extern u8 D_005DF4B0[];
extern u8 D_005DF7B0[];
extern u8 D_005DFBF0[];
extern u8 D_005E0070[];
extern u8 D_005E04F0[];
extern u8 D_005E07F0[];
extern u8 D_005E0910[];
extern u8 D_005E0B50[];
extern u8 D_005E0C70[];
extern u8 D_005E0D90[];
#endif
extern u8 moji_tbl_abn[];
extern u8 moji_tbl_abn_h[];
extern u8 moji_tbl_abn_s[];
extern u8 moji_tbl_abn_sh[];
extern u8 moji_tbl_free[];
extern u8 moji_tbl_hira[];
extern u8 moji_tbl_hira_s[];
extern u8 moji_tbl_illust[];
extern u8 moji_tbl_kata[];
extern u8 moji_tbl_kata_h[];
extern u8 moji_tbl_kata_s[];
extern u8 moji_tbl_kata_sh[];
extern u8 moji_tbl_mark[];
#ifdef VERSION_F2
extern u8 D_005DF4B0[];
extern u8 D_005DF7B0[];
extern u8 D_005DEAE0[];
extern u8 D_005DEF60[];
extern u8 D_005DF3E0[];
extern u8 D_005DF6E0[];
extern u8 D_005DF800[];
extern u8 D_005DFA40[];
extern u8 D_005DFB60[];
extern u8 D_005E0D90[];
#endif

#ifdef VERSION_F2
KbdLayout board_tbl[24] = {
    { (KbdKey *)moji_tbl_hira, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0x80, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_kata, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_abn, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_mark, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0x80, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_free, NULL, NULL, NULL, 0x80, 0x18, 0x0C },
    { (KbdKey *)moji_tbl_illust, NULL, NULL, NULL, 0x80, 0x18, 0x0C },
    { (KbdKey *)moji_tbl_kata_h, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_abn_h, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_hira_s, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0x80, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_kata_s, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_abn_s, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_mark, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0x80, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_free, NULL, NULL, NULL, 0x80, 0x18, 0x0C },
    { (KbdKey *)moji_tbl_illust, NULL, NULL, NULL, 0x80, 0x18, 0x0C },
    { (KbdKey *)moji_tbl_kata_sh, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_abn_sh, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005DFB60, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005E0D90, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005DEAE0, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005DEF60, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005DF6E0, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005DFA40, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005DF3E0, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005DF800, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
};
#else
KbdLayout board_tbl[24] = {
    { (KbdKey *)moji_tbl_hira, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0x80, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_kata, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_abn, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_mark, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0x80, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_free, NULL, NULL, NULL, 0x80, 0x18, 0x0C },
    { (KbdKey *)moji_tbl_illust, NULL, NULL, NULL, 0x80, 0x18, 0x0C },
    { (KbdKey *)moji_tbl_kata_h, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_abn_h, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_hira_s, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0x80, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_kata_s, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_abn_s, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_mark, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 0x80, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_free, NULL, NULL, NULL, 0x80, 0x18, 0x0C },
    { (KbdKey *)moji_tbl_illust, NULL, NULL, NULL, 0x80, 0x18, 0x0C },
    { (KbdKey *)moji_tbl_kata_sh, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)moji_tbl_abn_sh, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005E0C70, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005E0D90, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005DFBF0, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005E0070, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005E07F0, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005E0B50, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005E04F0, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
    { (KbdKey *)D_005E0910, (KbdKeyPos *)D_005DF4B0, (s8 *)D_005DF7B0, NULL, 1, 0x48, 0x48 },
};
#endif

/* Enter on the fixed-phrase palette (reibun, Capcom's word for example phrases): types the phrase under the cursor,
   unless the cursor is on the palette's own row (where its palette key sits: palette_set_tbl).
   File 1 JP/US + File 2 only.
   Both games. */
void kbd_reibun_input_sub() {
    u8 row = lpSKey->row;

    if (row != palette_set_tbl[SK_PALETTE_PHRASES * 2 + 1]) {
        sk_set_etc_data(row);
        sk_reibun_input();
    }
}

/* match: static, so sk_zen_han_chg's call keeps the registers the original keeps. The twin is read once as an int
   (what is returned) and once as a byte (the bit tested), as Capcom's code does. */
/* sk_zen_han_check: soft keyboard, check full-width and half-width.
   The full-width or half-width twin of a board, or -1 when it has none or the input mode bars it.
   File 1 JP/US + File 2 only.
   Both games. */
static s8 sk_zen_han_check(u8 board) {
    int twin = han_zen_tbl_671[board];
    s8 twin8 = twin;

    if (twin >= 0 && !(lpSKey->barredBoards & KBD_SET_BIT(twin8))) {
        return twin;
    }
    return -1;
}

/* match: a K&R definition with pal a u8, as palette_ng_sub2 is written (File 2 sets pal to 10 with daddiu, the sign
   of a byte variable); each case's assignments in the order the original makes them; the barred tests nested, each
   leaf storing and returning on its own; the default value set at the default label, which FREE and PHRASES jump to;
   File 2's own cases. The last barred test jumps to one `return 1` after the stores (the original branches straight
   to the epilogue on a barred d and falls into d's store); the locals in the order b, d, a, c (nm-3 and nm-3b). */
/* Switches to palette pal (KBD_MODE_*) if the input mode allows one of its boards: the palette's own, then those
   tied to it (pal | 8, pal + 5, pal + 13 or the digit board); *palette gets pal and *board that board, and 0 comes
   back. 0 at once when pal is already shown; 1 when no board is allowed. The free-key and phrase palettes also need
   the entry kind to have texts for them.
   File 1 JP/US + File 2 only. */
s32 palette_ng_sub(pal, palette, board)
u8 pal;
u8 *palette;
u8 *board; {
    u8 dummy;
    u8 b;
    u8 d;
    u8 a;
    u8 c;

    if (palette == 0) {
        palette = &dummy;
    } else if (pal == *palette) {
        return 0;
    }
    if (board == 0) {
        board = &dummy;
    }
#ifdef VERSION_F2
    c = pal;
#endif
    switch (pal) {
    case KBD_MODE_HIRAGANA:
        b = pal;
        d = pal;
#ifndef VERSION_F2
        c = pal;
#endif
        a = pal | 8;
        break;
    case KBD_MODE_KATAKANA:
        d = b = pal + 5;
        a = pal | 8;
        c = pal + 13;
        break;
    case KBD_MODE_ALNUM:
#ifdef VERSION_F2
        /* File 2: the letters palette opens on the small full-width letters */
        pal = KBD_SET_WIDE_LOWER;
        b = KBD_SET_ASCII_LOWER;
        d = KBD_SET_DIGIT;
        a = KBD_SET_WIDE_UPPER;
        c = KBD_SET_ASCII_UPPER;
#else
        b = pal + 5;
        d = KBD_SET_DIGIT;
        a = pal | 8;
        c = pal + 13;
#endif
        break;
    case KBD_MODE_SYMBOL:
        a = pal;
        d = b = pal + 8;
#ifndef VERSION_F2
        c = pal;
#endif
        break;
    case SK_PALETTE_FREE:
        if (lpSKey->kindConf->freeSet == 0) {
            return 1;
        }
        goto plain;
    case SK_PALETTE_PHRASES:
        if (lpSKey->kindConf->phraseSet == 0) {
            return 1;
        }
    default:
    plain:
        c = pal;
        b = d = a = c;
        break;
    }
    if (lpSKey->barredBoards & (1 << pal)) {
        if (lpSKey->barredBoards & (1 << a)) {
            if (lpSKey->barredBoards & (1 << b)) {
                if (lpSKey->barredBoards & (1 << c)) {
                    if (lpSKey->barredBoards & (1 << d)) {
                        goto barred;
                    }
                    *palette = pal;
                    *board = d;
                    return 0;
                }
                *palette = pal;
                *board = c;
                return 0;
            }
            *palette = pal;
            *board = b;
            return 0;
        }
        *palette = pal;
        *board = a;
        return 0;
    }
    *palette = pal;
    *board = pal;
    return 0;
barred:
    return 1;
}

/* match: an old-style definition, as Capcom's callers pass it different kinds of value. */
/* A palette key's switch: for a palette (KBD_MODE_*, 0 to 5) it makes the switch through palette_ng_sub, writing
   *palette and *board. For a board switch it only says whether it may be made: the width switch (KBD_SWITCH_TO_HALF,
   _TO_FULL) or big and small (KBD_SWITCH_SHIFT, _UNSHIFT), each when the board (*board, or the board shown) has that
   twin. 0: made or allowed; 1: refused.
 * File 1 JP/US + File 2 only. */
int palette_ng_sub2(p, palette, board)
int p;
u8 *palette;
u8 *board; {
    u8 cur;
    u8 q = p;

    if (q < KBD_SWITCH_TO_HALF) {
        return palette_ng_sub(p, palette, board);
    }
    if (board == 0) {
        cur = lpSKey->board;
    } else {
        cur = *board;
    }
    switch (q) {
#ifdef VERSION_F1_US
    /* US File 1 has no width switch (SLUS_207.65 0x5828D0). */
    case KBD_SWITCH_TO_HALF:
    case KBD_SWITCH_TO_FULL:
        break;
#else
    case KBD_SWITCH_TO_HALF:
    case KBD_SWITCH_TO_FULL:
        if (sk_zen_han_check(cur) >= 0) {
            return 0;
        }
        break;
#endif
    case KBD_SWITCH_SHIFT:
        if (sk_daisyo_check(cur) >= 0 && !(lpSKey->board & KBD_SET_SHIFTED)) {
            return 0;
        }
        break;
    case KBD_SWITCH_UNSHIFT:
        if (sk_daisyo_check(cur) >= 0 && (lpSKey->board & KBD_SET_SHIFTED)) {
            return 0;
        }
        break;
    }
    return 1;
}

#ifdef VERSION_F2
/* sk_speaking: soft keyboard, speaking.
   Enter: enters the letters typed, or, with none, enters the text and closes the keyboard; not while the keyboard
   holds Enter back (submitWait). A chat line stays open: SoftKeyboard_move clears the text.
   File 2 only. */
void sk_speaking(void) {
    SoftKeyboard *k = lpSKey;
    s32 *hold;

    if ((u8)k->kana[0] != 0) {
        cmd_kakutei_all();
        request_bank12_sound_by_event(1);
        return;
    }
    hold = &k->submitWait;
    if (*hold != 0) {
        if (*hold < 0) {
            *hold = 0;
        } else {
            request_bank12_sound_by_event(5);
            return;
        }
    }
    lpSKey->result = KBD_RESULT_SUBMIT;
    request_bank12_sound_by_event(1);
}
#else
/* sk_speaking: soft keyboard, speaking.
   Enter: enters the letters typed, or, with none, enters the text and closes the keyboard (a chat line stays open:
   SoftKeyboard_move clears the text).
   File 1 JP/US only.
   File 1 only. */
void sk_speaking(void) {
    SoftKeyboard *k = lpSKey;

    if ((u8)k->kana[0] != 0) {
        cmd_kakutei_all();
    } else {
        k->result = KBD_RESULT_SUBMIT;
    }
}
#endif

/* sk_zen_han_chg: soft keyboard, change full-width and half-width.
   Switches the board to its full-width or half-width twin, keeping the cursor where it is, and enters the letters
   typed (cmd_kakutei_all); the refusal sound when it has no twin.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_zen_han_chg(void) {
    s32 se = 5;
    s8 twin = sk_zen_han_check(lpSKey->board);

    if (twin >= 0) {
        u8 col = lpSKey->col;
        u8 row = lpSKey->row;

        lpSKey->board = twin;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        cmd_kakutei_all();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
        lpSKey->col = col;
        lpSKey->row = row;
        se = 1;
    }
    request_bank12_sound_by_event(se);
}

/* match: -O4 for this function (the second branch keeps lpSKey's buffer in the original's registers); n is an int and
   sk_letlenB takes an int, so the call and the sum use n unmasked. The goto shares the tail (show the cursor, play
   the sound) between the two branches, as Capcom's code does. */
#pragma push
#pragma optimization_level 4
/* sk_backspace: soft keyboard, backspace.
   Backspace: while converting, stops converting; else removes the character before the cursor, of the letters typed
   or of the text. With both empty it enters the text and closes the keyboard, except in the input modes that keep it
   open.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_backspace(s32 unused) {
    s32 n;
    s32 len;
    u8 *s;
    u8 *t;

    if (lpSKey->inputMode != SK_INPUT_KEEP_OPEN1 && lpSKey->inputMode != SK_INPUT_KEEP_OPEN2
        && (u8)lpSKey->kana[0] == 0 && (u8)lpSKey->text[0] == 0) {
        lpSKey->result = KBD_RESULT_SUBMIT;
        request_bank12_sound_by_event(2);
        return;
    }
    if (lpSKey->converting == 0) {
        s = (u8 *)lpSKey->kana;
        if ((u8)lpSKey->kana[0] != 0) {
            n = lpSKey->kanaPos;
            if (n != 0) {
                t = s + n;
                t[-F1_US(2, 1)] = 0;    /* US File 1 types single bytes */
                strcat((char *)s, (char *)t);
                lpSKey->kanaPos -= F1_US(2, 1);
                if (lpSKey->kanaPos == 0) {
                    sk_key_repeat(0, 0);
                }
                goto done;
            }
        } else {
#ifdef VERSION_F1_US
            s = (u8 *)lpSKey->text;
            n = lpSKey->textPos;
#else
            n = lpSKey->textPos;
            s = (u8 *)lpSKey->text;
#endif
            if (n != 0) {
#ifdef VERSION_F1_US
                t = s + n;
                t[-1] = 0;
                strcat((char *)s, (char *)t);
                lpSKey->textPos = lpSKey->textPos - 1;
#else
                len = sk_letlenB(s, n);
                t = s + n;
                t[-len] = 0;
                strcat((char *)s, (char *)t);
                lpSKey->textPos = lpSKey->textPos - len;
#endif
                if (lpSKey->textPos == 0) {
                    sk_key_repeat(0, 0);
                }
            done:
                lpSKey->blink = 0;
                request_bank12_sound_by_event(0);
            }
        }
    } else {
        lpSKey->converting = 0;
        lpSKey->blink = 0;
        lpSKey->offGrid = 0;
        if (lpSKey->symbolMode != 0) {
            lpSKey->kanaPos = 0;
            lpSKey->kana[0] = 0;
        }
        request_bank12_sound_by_event(0);
    }
}
#pragma pop

/* sk_pltchange: soft keyboard, change palette.
   Steps to the next palette (back: the one before) of the four the pad cycles through that the input mode allows;
   sound 5 when none is.
   File 1 JP/US + File 2 only.
   Both games. */
void sk_pltchange(s32 back) {
    s32 tries = 0;
    s32 ok = 0;
    u8 board;
    s8 p;
    u8 palette;

    palette = lpSKey->mode;
    p = palette;
    board = lpSKey->board;

    while (tries < 4) {
        if (back != 0) {
            p--;
        } else {
            p++;
        }
        p = (p + 4) % 4;
        if (palette_ng_sub((u8)p, &lpSKey->mode, &lpSKey->board) == 0) {
            ok = 1;
            break;
        }
        tries++;
    }
    if (ok == 0) {
        lpSKey->board = board;
        lpSKey->mode = palette;
        request_bank12_sound_by_event(5);
    } else {
        lpSKey->freeKeysFailed = 0;
        request_bank12_sound_by_event(1);
    }
    if (lpSKey->board == KBD_SET_PHRASE1) {
        kbd_free_set();
    }
    sk_disp_palette_set();
    sk_palette_cursor_set();
    sk_set_etc_data();
    sk_set_yn_kigou_f();
    if (lpSKey->symbolMode != 0) {
        handle_convert_key();
        sk_key_repeat(0, 0);
    }
}

/* match: the twin is read once as an int and once as a byte, as in sk_zen_han_check. */
/* sk_daisyo_check: soft keyboard, check big and small.
   The twin of a board in big and small (daisyo, Capcom's word for big and small): small or big kana, or small letters
   or capitals (KBD_SET_SHIFTED); -1 when it has none or the input mode bars it.
   File 1 JP/US + File 2 only.
   Both games. */
s8 sk_daisyo_check(u8 board) {
    int twin = daisyo_tbl_1423[board];
    s8 twin8 = twin;

    if (twin >= 0 && !(lpSKey->barredBoards & KBD_SET_BIT(twin8))) {
        return twin;
    }
    return -1;
}

/* Picks the layout shown for the board: names (SK_INPUT_NAME_*) and input modes SK_INPUT_CAPITALS and SK_INPUT_DIAL
   have layouts of their own; in a name the full-width symbol board becomes the half-width one. (A free-key palette
   with freeKeysFailed set would show the first layout, but nothing in Outbreak sets it.)
   File 1 JP/US + File 2 only.
   Both games. */
void sk_board_ptr_replace(void) {
    u8 mode = lpSKey->inputMode;
    u8 board;

    switch (mode) {
    case SK_INPUT_DIAL:
        lpSKey->layout = &board_tbl[KBD_LAYOUT_ASCII_UPPER2];
        break;
    case SK_INPUT_NAME_FIRST:
    case SK_INPUT_NAME_FIRST + 1:
    case SK_INPUT_NAME_LAST:
        board = lpSKey->board;
        switch (board) {
        case KBD_SET_WIDE_UPPER:
            lpSKey->layout = &board_tbl[KBD_LAYOUT_WIDE_UPPER_NOSYM];
            break;
        case KBD_SET_WIDE_LOWER:
            lpSKey->layout = &board_tbl[KBD_LAYOUT_WIDE_LOWER_NOSYM];
            break;
        case KBD_SET_ASCII_UPPER:
            lpSKey->layout = &board_tbl[SK_LAYOUT_NAME_ASCII_UPPER];
            break;
        case KBD_SET_ASCII_LOWER:
            lpSKey->layout = &board_tbl[SK_LAYOUT_NAME_ASCII_LOWER];
            break;
        case KBD_SET_SYMBOL:
            lpSKey->board = KBD_SET_HALF_SYMBOL;
            /* fallthrough */
        case KBD_SET_HALF_SYMBOL:
            lpSKey->layout = &board_tbl[SK_LAYOUT_NAME_SYMBOLS];
            break;
        default:
            lpSKey->layout = &board_tbl[board];
            break;
        }
        break;
    case SK_INPUT_CAPITALS:
        lpSKey->layout = &board_tbl[SK_LAYOUT_CAPITALS];
        break;
    default:
        lpSKey->layout = &board_tbl[lpSKey->board];
        break;
    }
    if (lpSKey->mode == SK_PALETTE_FREE && (lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED)) {
#ifdef VERSION_F1_US
        lpSKey->layout = &board_tbl[7];     /* US File 1 (SLUS_207.65 0x582B90) */
#else
        lpSKey->layout = &board_tbl[0];
#endif
    }
}

/* Going to the free-key palette: enters the letters typed, then asks Softkey_free_0 for the free keys. In Outbreak
   that is an empty stub that returns 0, so no free keys are made and freeKeysFailed is never set.
   File 1 JP/US + File 2 only.
   Both games. */
void kbd_free_set(void) {
    cmd_kakutei_all();
    if (Softkey_free_0(lpSKey->text, &lpSKey->textPos) < 0) {
        lpSKey->freeKeysFailed |= SK_FREE_KEYS_FAILED;
    }
}

/* Lets kbdExecServer read the USB keyboard again: the front end clears the flag once a frame.
   File 1 JP/US + File 2 only.
   Both games. */
void kbdExecServer_flag_clear(void) {
    softkeyboard.polled = 0;
}

/* True for a key a name may not use (sk_moji_input asks while a name is typed): on the hiragana and katakana boards,
   the keys drawn with eleven glyphs (KbdKey.glyph 0x98, 0x99, 0xA8, 0xB5 to 0xB9, 0xE0, 0xE1 and 0xF3). Which
   characters those glyphs show is not yet worked out.
   File 1 JP/US only.
   File 1 only. */
s32 yn_mask_char_check(u8 *key) {
    s32 r = 0;
    u8 board = lpSKey->board;

    if (board == KBD_SET_HIRA || board == KBD_SET_KATA) {
        switch (*key) {
        case 0x98:
        case 0x99:
        case 0xA8:
        case 0xB5:
        case 0xB6:
        case 0xB7:
        case 0xB8:
        case 0xB9:
        case 0xE0:
        case 0xE1:
        case 0xF3:
            r = 1;
            break;
        }
    }
    return r;
}

#if defined(VERSION_F2) || defined(VERSION_F1_US)
s32 softkbd_stub_check_zero(KbdKey *key);
#ifndef VERSION_F2
#define softkbd_char_refused(key) yn_mask_char_check((u8 *)(key))
#endif

/* Whether a key may not be used in the current input mode: no key at all; a palette key whose palette
   the mode bars (palette_ng_sub2); in a name, the convert key or a key yn_mask_char_check refuses; in input mode 15,
   what softkbd_stub_check_zero refuses (File 2 only); in modes 1, 2 and 5, the percent-sign key. The keyboard's
   drawing (DispSoftkeyboard) asks it for each key it draws.
   File 2, and US File 1 (SLUS_207.65 0x582E20), which has it without input mode 15. */
s32 SoftKeyboard_IsKeyRefused(KbdKey *key) {
    s32 r = 0;

    if (key->ch.code == 0) {
        r = 1;
    } else if (key->ch.b[0] == KBD_ACT_SWITCH) {
        if (palette_ng_sub2(key->ch.b[1], 0, 0) != 0) {
            r = 1;
        }
    } else if (sk_yn_check() == 1) {
        if (key->ch.b[0] == KBD_ACT_COMMAND && key->ch.b[1] == KBD_CMD_CONVERT) {
            r = 1;
        } else if (softkbd_char_refused(key) != 0) {
            r = 1;
        }
    } else {
        switch (lpSKey->inputMode) {
#ifdef VERSION_F2
        case 15:
            if (softkbd_stub_check_zero(key) != 0) {
                r = 1;
            }
            break;
#endif
        case 1:
        case 5:
        case 2:
            if (key->glyph == 0xE3) {   /* the percent sign */
                r = 1;
            }
            break;
        }
    }
    return r;
}
#endif
