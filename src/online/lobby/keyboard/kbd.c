/* BOTH GAMES | online > lobby > keyboard > kbd.c */
/* The key under the cursor, the size of a Shift JIS character, and the two voicing mark keys.
   sk_get_key_code reads the key number from the layout's grid at the cursor's column and row and keeps that key;
   sk_letlenB and sk_letlenU say whether a character is one byte or two, so the cursor moves by whole characters;
   Han2zen makes typed letters full width; cmd_dakuten and cmd_handakuten are the voicing mark keys; comkan_init opens
   the converter's dictionary.
   Names: Capcom's (Monster Hunter's symbol list). The code was first written from Monster Hunter 2's decomp
   (mh2-decomp, CC0), src/sub_main/kbd.c. */
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "sce.h"
#include "access_ask_kana_kanji_decls.h"

/* match: these functions are built at -O4; the game's -O3 gives other code. */
#pragma optimization_level 4


/* sk_get_key_code: soft keyboard, get key code.
   Finds the key under the cursor: reads its number from the layout's grid, at column * 4 + row, and keeps the key,
   where it is drawn and its extra entry. Returns the key's number.
   File 1 JP/US + File 2 only.
   Both games. */
s8 sk_get_key_code() {
    KbdLayout *layout;

    /* match: the grid is indexed through a byte pointer, column first; indexing it as it is loads the column and the
       row into other registers. */
    lpSKey->keyIdx = *(s8 *)((u8 *)lpSKey->layout->grid + ((lpSKey->col << 2) + lpSKey->row));
    lpSKey->keyPos = lpSKey->layout->cursors + lpSKey->keyIdx;
    lpSKey->key = lpSKey->layout->keys + lpSKey->keyIdx;
    if (lpSKey->layout->extra != 0) {
        lpSKey->keyInfo = lpSKey->layout->extra + (lpSKey->keyIdx - 12) * 16;
    } else {
        lpSKey->keyInfo = 0;
    }
    if (!(lpSKey->layout->boxCount & 0x80)) {
        lpSKey->layoutBoxes = lpSKey->layout->boxCount & 0x7F;
    }
    return lpSKey->keyIdx;
}

/* Opens the kana-to-kanji converter's dictionary for a new entry.
   File 1 JP/US + File 2 only.
   Both games. */
void comkan_init(void) {
    apiask_28_OpenDic();
}

/* Returns the size of the character that ends at byte pos of str.
   File 1 JP/US + File 2 only.
   Both games. */
s32 sk_letlenB(u8 *str, s32 pos) {
    s32 i;
    s32 size = 0;
    s32 len = 0;

    while (*str != 0 && len < pos) {
        size = ((*str >= 0x80 && *str < 0xA0) || (*str >= 0xE0 && *str < 0x100)) ? 2 : 1;
        len += size;
        for (i = 0; i < size; i++) {
            str++;
        }
    }
    return size;
}

/* Returns the size of the character at byte pos of str: 0 for an empty str, -1 when pos is inside a character.
   File 1 JP/US + File 2 only.
   Both games. */
s32 sk_letlenU(char *str, s32 pos) {
    u8 *scan;
    s32 i;
    u8 lead;
    s32 size;

    if (strlen(str) == 0) {
        return 0;
    }
    i = 0;
    scan = (u8 *)str;
    while (*scan != 0 && i < pos) {
        size = ((*scan >= 0x80 && *scan < 0xA0) || (*scan >= 0xE0 && *scan < 0x100)) ? 2 : 1;
        i += size;
        scan += size;
    }
    if (pos < i) {
        return -1;
    }
    lead = str[pos];
    return ((lead >= 0x80 && lead < 0xA0) || (lead >= 0xE0 && lead < 0x100)) ? 2 : 1;
}

/* Han2zen: half-width 2 full-width.
   Copies the two-byte characters of src to dst; a pair that starts with an ASCII letter becomes the full-width
   letter.
   File 1 JP/US + File 2 only.
   Both games. */
void Han2zen(char *src, char *dst) {
    char character;

    while ((character = *src++) != 0) {
        if (character >= 'A' && character <= 'Z') {
            dst[0] = 0x82;
            dst[1] = character + 0x1F;
            src++;
            dst += 2;
        } else if (character >= 'a' && character <= 'z') {
            dst[0] = 0x82;
            dst[1] = character + 0x20;
            src++;
            dst += 2;
        } else {
            dst[0] = character;
            dst[1] = *src;
            src++;
            dst += 2;
        }
    }
    *dst = 0;
}

/* cmd_dakuten: Japanese typing command, voicing mark.
   The dakuten key (゛): on the hiragana, katakana and half-width katakana boards, joins the mark to the kana before
   the cursor; elsewhere, or when that kana takes no mark, it types the key pressed (sk_cmd_input; from the USB
   keyboard that is the USB key). Does nothing while converting. The free-key palette with freeKeysFailed set would
   count as a kana board, but nothing in Outbreak sets it.
   File 1 JP/US + File 2 only.
   Both games. */
void cmd_dakuten(void) {
    if (lpSKey->converting == 0) {
        if (lpSKey->board > 1U && lpSKey->board != KBD_SET_HALF_KATA &&
            (lpSKey->mode != SK_PALETTE_FREE || !(lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED))) {
            sk_cmd_input(lpSKey->key);
        } else if (dakuten_ck_ten() == 0) {
            sk_cmd_input(lpSKey->key);
        }
    }
}

/* cmd_handakuten: Japanese typing command, half-voicing mark.
   The handakuten key (゜): the same as cmd_dakuten, with the p-sound mark.
   File 1 JP/US + File 2 only.
   Both games. */
void cmd_handakuten(void) {
    if (lpSKey->converting == 0) {
        if (lpSKey->board > 1U && lpSKey->board != KBD_SET_HALF_KATA &&
            (lpSKey->mode != SK_PALETTE_FREE || !(lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED))) {
            sk_cmd_input(lpSKey->key);
        } else if (dakuten_ck_han() == 0) {
            sk_cmd_input(lpSKey->key);
        }
    }
}
