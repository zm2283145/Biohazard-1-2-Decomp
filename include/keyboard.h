/* BOTH GAMES | include > keyboard.h */
#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "common.h"
#include "ver.h"
#include "capcom/kbd.h"

/*
 * The on-screen keyboard of the online lobby: what is typed, where the cursor is, the kanji conversion and the USB
 * keyboard's keys. There is one, reached through the pointer lpSKey (Capcom's name).
 *
 * Offsets are File 1's, then File 2's where they differ. Monster Hunter 2's KbdEntry (capcom/kbd.h) is the same design
 * at other offsets and gives most member names; each one here was checked in Outbreak's own code (the keyboard and
 * japanese_typing parts: kbd.c, imey_2.c, cmd04.c, f_hk.c, f_sk*.c). The total size is not known: nothing copies or
 * allocates the struct by its size, so only the members' offsets are checked.
 */
typedef struct SoftKeyboard {
    KbdLayout *layout;      /* 0x000: the keyboard layout shown */
    KbdKeyPos *keyPos;      /* 0x004: where the key under the cursor is drawn */
    KbdKey *key;            /* 0x008: the key under the cursor */
    u8 *keyInfo;            /* 0x00C: the key under the cursor's entry in the layout's extra table */
    struct SoftKeyboardSetup *kindConf; /* 0x010: the settings of the kind of text being typed (keyboard_functions.h) */
    f32 keyScale;           /* 0x014: the keys' width scale (disp_keybase, kbd_Disp_KouhoGun) */
    u16 frame;              /* 0x018: counts the frames the keyboard runs (SoftKeyboard_move) */
    u8 unk1A[2];
    u32 repeatKeys;         /* 0x01C: the pad buttons being repeated (sk_key_repeat) */
    s8 repeatWait;          /* 0x020: frames to the next repeat: 10 at first, then 3 (File 2: 2) */
    u8 inputMode;           /* 0x021: the kind of input allowed (sk_init_mode's mode) */
    u8 board;               /* 0x022: the board shown (KBD_SET_*) */
    u8 mode;                /* 0x023: the palette shown (KBD_MODE_*, SK_PALETTE_*) */
    s32 barredBoards;       /* 0x024: one bit per key set the input mode bars (sk_init_mode, from inp_mask_tbl) */
    u8 col;                 /* 0x028: the key cursor's column, 1 to 20 (hk_cursor_mv, sk_cursor_mv) */
    u8 row;                 /* 0x029: its row, 0 to 3 */
    u8 offGrid;             /* 0x02A: 1 while the cursor is off the key grid */
    u8 cursorShown;         /* 0x02B: the cursor is shown (Monster Hunter 2's name); set when the keyboard opens */
    u8 blink;               /* 0x02C: counts up each frame; the cursor hides while bit 0x20 is set */
    s8 boxCount;            /* 0x02D: the layout's box count, copied after each key typed; -1 at an empty open.
                               Nothing in Outbreak reads it */
    u16 textPos;            /* 0x02E: the cursor in the text */
    u16 kanaPos;            /* 0x030: the cursor in the letters typed but not yet converted */
    s8 keyIdx;              /* 0x032: the key under the cursor, by its number in the layout */
    u8 converting;          /* 0x033: nonzero while converting to kanji */
    s8 skbActive;           /* 0x034: set by sk_skb_exec, cleared by sk_skb_kill (Capcom's "skb" is not known) */
    s8 open;                /* 0x035: the keyboard is shown (sk_kbd_act_exec, SoftKeyboard_alive_check) */
    s8 result;              /* 0x036: 1 entered, -1 cancelled */
    u8 modeFlags;           /* 0x037: flags the input mode sets (sk_init_mode); bit 0 stops Caps Lock changing case */
    u8 layoutBoxes;         /* 0x038: the layout's box count (sk_get_key_code); 0 when the keyboard opens */
    u8 freeKeysFailed;      /* 0x039: low 4 bits set when the free keys could not be set up (kbd_free_set) */
    s8 symbolMode;          /* 0x03A: the candidates are symbols, not words */
    s8 polled;              /* 0x03B: the USB keyboard was read this frame */
    s16 y;                  /* 0x03C: where the keyboard is drawn (SoftKeyboard_pos_set) */
    u16 maxLen;             /* 0x03E: the longest text allowed, in bytes (SoftKeyboard_set) */
    s32 firstShown;         /* 0x040: the first character of the text shown (Monster Hunter 2's name) */
    f32 x;                  /* 0x044: where the keyboard is drawn (SoftKeyboard_pos_set) */
#ifdef VERSION_F2
    s32 submitWait;         /* 0x048, File 2 (MH2: submitWait): above 0, Enter is refused; below 0, it is cleared */
#endif
    char text[0x100];       /* 0x048 / 0x04C: the text */
    s32 candIdx;            /* 0x148 / 0x14C: the kanji candidate chosen */
    s32 candPage;           /* 0x14C / 0x150: the page of three candidates it is on */
    s32 candValue;          /* 0x150 / 0x154: the value the conversion engine gave with it */
    s32 candCount;          /* 0x154 / 0x158: the number of candidates */
    s32 candCol;            /* 0x158 / 0x15C: the column the candidate box is drawn at (kbd_Disp_KouhoGun) */
    char kana[0x100];       /* 0x15C / 0x160: the letters typed but not yet kana, or the text to convert */
    char kanaWide[0x100];   /* 0x25C / 0x260: the letters typed, made full width, that the text takes on Enter
                               (cmd_kakutei_all) */
    char clauseBefore[0x100]; /* 0x35C / 0x360: the clauses before the one being converted */
    char clause[0x100];     /* 0x45C / 0x460: the clause being converted */
    char clauseAfter[0x100]; /* 0x55C / 0x560: the clauses after it */
    u8 usbKey;              /* 0x65C / 0x660: the USB key down (its HID usage number, USB_KEY_*) */
    u8 usbPrevKey;          /* 0x65D / 0x661: usbKey last frame */
    u8 usbNewKey;           /* 0x65E / 0x662: usbKey when it changed */
    u8 usbMods;             /* 0x65F / 0x663: the modifier keys down, USB_MOD_* */
    u8 usbPrevMods;         /* 0x660 / 0x664: usbMods last frame */
    u8 usbModsDown;         /* 0x661 / 0x665: the modifier keys pressed this frame */
    u8 kanaInput;           /* 0x662 / 0x666: the keys type kana, not romaji */
    u8 repeat;              /* 0x663 / 0x667: the key repeat */
    u8 stepKey;             /* 0x664 / 0x668: the key seen at the input step's last run */
    u8 stepKeyLast;         /* 0x665 / 0x669: stepKey the run before */
} SoftKeyboard;

OFFSET_CHECK(SoftKeyboard, kindConf, 0x10);
OFFSET_CHECK(SoftKeyboard, keyScale, 0x14);
OFFSET_CHECK(SoftKeyboard, frame, 0x18);
OFFSET_CHECK(SoftKeyboard, repeatKeys, 0x1C);
OFFSET_CHECK(SoftKeyboard, repeatWait, 0x20);
OFFSET_CHECK(SoftKeyboard, inputMode, 0x21);
OFFSET_CHECK(SoftKeyboard, board, 0x22);
OFFSET_CHECK(SoftKeyboard, barredBoards, 0x24);
OFFSET_CHECK(SoftKeyboard, col, 0x28);
OFFSET_CHECK(SoftKeyboard, row, 0x29);
OFFSET_CHECK(SoftKeyboard, offGrid, 0x2A);
OFFSET_CHECK(SoftKeyboard, boxCount, 0x2D);
OFFSET_CHECK(SoftKeyboard, textPos, 0x2E);
OFFSET_CHECK(SoftKeyboard, converting, 0x33);
OFFSET_CHECK(SoftKeyboard, skbActive, 0x34);
OFFSET_CHECK(SoftKeyboard, result, 0x36);
OFFSET_CHECK(SoftKeyboard, modeFlags, 0x37);
OFFSET_CHECK(SoftKeyboard, freeKeysFailed, 0x39);
OFFSET_CHECK(SoftKeyboard, polled, 0x3B);
OFFSET_CHECK(SoftKeyboard, y, 0x3C);
OFFSET_CHECK(SoftKeyboard, maxLen, 0x3E);
OFFSET_CHECK(SoftKeyboard, firstShown, 0x40);
OFFSET_CHECK(SoftKeyboard, x, 0x44);
OFFSET_CHECK(SoftKeyboard, text, VER(0x48, 0x4C));
OFFSET_CHECK(SoftKeyboard, candIdx, VER(0x148, 0x14C));
OFFSET_CHECK(SoftKeyboard, candCount, VER(0x154, 0x158));
OFFSET_CHECK(SoftKeyboard, candCol, VER(0x158, 0x15C));
OFFSET_CHECK(SoftKeyboard, kana, VER(0x15C, 0x160));
OFFSET_CHECK(SoftKeyboard, kanaWide, VER(0x25C, 0x260));
OFFSET_CHECK(SoftKeyboard, clauseBefore, VER(0x35C, 0x360));
OFFSET_CHECK(SoftKeyboard, clause, VER(0x45C, 0x460));
OFFSET_CHECK(SoftKeyboard, clauseAfter, VER(0x55C, 0x560));
OFFSET_CHECK(SoftKeyboard, usbKey, VER(0x65C, 0x660));
OFFSET_CHECK(SoftKeyboard, kanaInput, VER(0x662, 0x666));
OFFSET_CHECK(SoftKeyboard, stepKeyLast, VER(0x665, 0x669));

/* usbKey to stepKeyLast: the USB keyboard's state, which SoftKeyboard_set clears as one. */
#define SK_USB_STATE_SIZE 10
typedef char SK_USB_STATE_SIZE_check[(&((SoftKeyboard *)0)->stepKeyLast + 1 - &((SoftKeyboard *)0)->usbKey
                                      == SK_USB_STATE_SIZE) ? 1 : -1];

/* candIdx to the end of clauseAfter: the conversion's state, which sk_conv_init clears as one. */
#define SK_CONVERSION_SIZE 0x514
typedef char SK_CONVERSION_SIZE_check[
    ((char *)&((SoftKeyboard *)0)->clauseAfter + sizeof(((SoftKeyboard *)0)->clauseAfter)
     - (char *)&((SoftKeyboard *)0)->candIdx == SK_CONVERSION_SIZE) ? 1 : -1];

extern SoftKeyboard *lpSKey;

#endif
