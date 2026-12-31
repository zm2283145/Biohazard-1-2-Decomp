/* BOTH GAMES | online > lobby > keyboard > usb_keys.c */
/* The USB keyboard in the lobby's text entry: reading it, and what each key does.
   Once a frame kbdExecServer reads the key and the modifier keys (Shift, Ctrl, Alt) that are down. The on-screen
   keyboard's step (SoftKeyboard_move) then runs HardKeyboard_move, which hands a newly pressed key to hk_kbd_input
   (keyboard/other_keys_and_romaji.c). That switch runs one function per key: Esc hk_key_esc, the space bar
   hk_key_space, Backspace hk_key_backspace, the dakuten and handakuten keys hk_key_dakuten and hk_key_handakuten, F1 to
   F4 hk_key_f1 to hk_key_f4, Home hk_key_home, Delete hk_key_delete; the other keys are in other_keys_and_romaji.c.
   hk_kanainp_chg switches between typing kana and typing romaji. File 2 has its own space bar and Home key
   (soft_keyboard_steps_f2.c). */
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "collection_f2.h"
#include "netwk_ext_decls.h"


/* Reads the USB keyboard once a frame: the key and the modifier keys down, and which of them are new.
   File 1 JP/US + File 2 only.
   Both games. */
void kbdExecServer(void) {
    u8 *report;

    if (lpSKey->polled == 0) {
        lpSKey->polled = 1;
        lpSKey->usbPrevKey = lpSKey->usbKey;
        lpSKey->usbPrevMods = lpSKey->usbMods;
        lpSKey->usbMods = 0;
        lpSKey->usbKey = 0;
        lpSKey->usbNewKey = 0;
        report = read_usb_keyboard();
        if (report != 0) {
            lpSKey->usbMods = report[0];
            lpSKey->usbKey = report[2];
            if (lpSKey->usbKey != 0 && lpSKey->usbKey != lpSKey->usbPrevKey) {
                lpSKey->usbNewKey = lpSKey->usbKey;
            }
            lpSKey->usbModsDown = lpSKey->usbMods & ~lpSKey->usbPrevMods;
        }
    }
}

/* hk_get_key_state: hard keyboard, get key state.
   Copies the USB keyboard's state for the lobby's menus: the key down, last frame's and the new one, then the same
   for the modifier keys.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_get_key_state(u8 *state) {
    state[0] = lpSKey->usbKey;
    state[1] = lpSKey->usbPrevKey;
    state[2] = lpSKey->usbNewKey;
    state[3] = lpSKey->usbMods;
    state[4] = lpSKey->usbPrevMods;
    state[5] = lpSKey->usbModsDown;
}

/* match: the original clears the repeat timer after the function's end and jumps back; a plain if puts it in line.
   unused is SoftKeyboard_move's text buffer, passed on to hk_kbd_input and read by neither: without the parameter
   the compiler keeps lpSKey in a0 instead of a1 (14 instructions differ). */
/* The on-screen keyboard's step for the USB keyboard: when a key other than last step's is down, runs what that key
   does (hk_kbd_input). It also sets repeat to 0x9E then, and clears it once its top bit is seen; nothing found so far
   reads it otherwise.
   File 1 JP/US + File 2 only.
   Both games. */
void HardKeyboard_move(char *unused) {
    u8 *repeat;

    lpSKey->stepKeyLast = lpSKey->stepKey;
    lpSKey->stepKey = lpSKey->usbKey;
    repeat = &lpSKey->repeat;
    if (*repeat & 0x80) {
        goto clear;
    }
check:
    if (lpSKey->stepKey != 0 && lpSKey->stepKey != lpSKey->stepKeyLast) {
        lpSKey->repeat = 0x9E;
        hk_kbd_input(unused);
    }
    return;
clear:
    *repeat = 0;
    goto check;
}

/* True while an Alt key is down.
   File 1 JP/US + File 2 only.
   Both games. */
s32 hk_alt_key_ck(void) {
    return lpSKey->usbMods & USB_MOD_ALT;
}

/* hk_shift_key_ck: hard keyboard, check shift key.
   True while a Shift key is down.
   File 1 JP/US + File 2 only.
   Both games. */
s32 hk_shift_key_ck(void) {
    return lpSKey->usbMods & USB_MOD_SHIFT;
}

/* True while a Ctrl key is down.
   File 1 JP/US + File 2 only.
   Both games. */
s32 hk_ctrl_key_ck(void) {
    return lpSKey->usbMods & USB_MOD_CTRL;
}

/* True when the keys type kana, not romaji.
   File 1 JP/US + File 2 only.
   Both games. */
u8 hk_kanainp_ck(void) {
    return lpSKey->kanaInput;
}

/* Switches between typing kana and typing romaji.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_kanainp_chg(void) {
    lpSKey->kanaInput ^= 1;
}

/* Goes back to typing romaji.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_kanainp_clr(void) {
    lpSKey->kanaInput = 0;
}

/* The Esc key: stops converting to kanji (and, for a symbol, drops what was typed), else drops the letters typed,
   else cancels the text entry.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_esc(void) {
    u8 *converting = &lpSKey->converting;

    if (*converting != 0) {
        *converting = 0;
        lpSKey->blink = 0;
        lpSKey->offGrid = 0;
        if (lpSKey->symbolMode != 0) {
            lpSKey->kanaPos = 0;
            lpSKey->kana[0] = 0;
        }
    } else if ((u8)lpSKey->kana[0] != 0) {
        lpSKey->blink = 0;
        lpSKey->kanaPos = 0;
        memset(lpSKey->kana, 0, 4);
    } else {
        lpSKey->result = KBD_RESULT_CANCEL;
    }
    request_bank12_sound_by_event(2);
}

/* hk_key_space: hard keyboard, key space.
   The space bar: with nothing typed, types a space (only from the USB keyboard, not from the pad: sk_cmd_input
   types the USB key while the USB keyboard has the keyboard); with letters typed, starts converting them to kanji
   (handle_convert_key; in a name it enters them as typed instead); while converting, goes to the next candidate,
   or with Shift to the previous one. File 1 only: File 2's space bar is its own copy, softkbd_key_space.
   File 1 JP/US only.
   File 1 only. */
void hk_key_space(s32 fromPad) {
    if (lpSKey->converting == 0) {
        if ((u8)lpSKey->kana[0] == 0) {
            if (fromPad == 0) {
                sk_cmd_input((u8 *)lpSKey->key);
                request_bank12_sound_by_event(1);
            }
        } else {
            handle_convert_key();
        }
    } else {
        request_bank12_sound_by_event(0);
        if (hk_shift_key_ck() != 0) {
            cmd_prev_kouho();
        } else {
            cmd_next_kouho();
        }
    }
}

/* hk_key_backspace: hard keyboard, key backspace.
   The Backspace key: removes the character before the cursor; with Ctrl, everything before it.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_backspace(void) {
    u16 *cursor;
    char *text;

    if (lpSKey->converting != 0 || hk_ctrl_key_ck() == 0) {
        sk_backspace(1);
        return;
    }
    text = lpSKey->kana;
    if (*(u8 *)text != 0) {
        cursor = &lpSKey->kanaPos;
        *cursor = *cursor - backspace_all(text, *cursor);
    } else {
        cursor = &lpSKey->textPos;
        *cursor = *cursor - backspace_all(lpSKey->text, *cursor);
    }
    request_bank12_sound_by_event(1);
}

/* hk_key_dakuten: hard keyboard, key voicing mark.
   The dakuten key (゛, the voicing mark): when the keys type kana, joins the mark to the kana before the cursor
   (cmd_dakuten); else types the key's own character (sk_cmd_input types the USB key). Nothing while converting.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_dakuten(void) {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    /* no voiced marks on the US and PAL discs */
    if (lpSKey->converting == 0) {
        if (!hk_kanainp_ck()) {
            sk_cmd_input((u8 *)lpSKey->key);
        }
    }
#else
    if (lpSKey->converting == 0) {
        if (hk_kanainp_ck()) {
            cmd_dakuten();
            return;
        }
        sk_cmd_input((u8 *)lpSKey->key);
    }
#endif
}

/* hk_key_handakuten: hard keyboard, key half-voicing mark.
   The handakuten key (゜, the p-sound mark): when the keys type kana, joins the mark to the kana before the cursor
   (cmd_handakuten); else types the key's own character. Nothing while converting.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_handakuten(void) {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    /* no voiced marks on the US and PAL discs */
    if (lpSKey->converting == 0) {
        if (!hk_kanainp_ck()) {
            sk_cmd_input((u8 *)lpSKey->key);
        }
    }
#else
    if (lpSKey->converting == 0) {
        if (hk_kanainp_ck()) {
            cmd_handakuten();
            return;
        }
        sk_cmd_input((u8 *)lpSKey->key);
    }
#endif
}

/* hk_key_f1: hard keyboard, key F1.
   The F1 key: the next palette of the on-screen keyboard, unless converting.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_f1(void) {
    if (lpSKey->converting == 0) {
        sk_pltchange(0);
    } else {
        request_bank12_sound_by_event(5);
    }
}

/* hk_key_f2: hard keyboard, key F2.
   The F2 key: the palette before, unless converting.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_f2(void) {
    if (lpSKey->converting == 0) {
        sk_pltchange(1);
    } else {
        request_bank12_sound_by_event(5);
    }
}

/* hk_key_f3: hard keyboard, key F3.
   The F3 key: goes to the free-key palette when this kind of entry has one and the input mode allows it.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_f3(void) {
    s32 se = 5;

    if (lpSKey->converting == 0 && lpSKey->kindConf->freeSet != 0) {
        if (palette_ng_sub(SK_PALETTE_FREE, &lpSKey->mode, &lpSKey->board) == 0) {
            kbd_free_set();
            sk_disp_palette_set();
            sk_palette_cursor_set();
            sk_set_etc_data();
            sk_set_yn_kigou_f();
            se = 1;
        } else {
            lpSKey->freeKeysFailed = 0;
        }
    }
    request_bank12_sound_by_event(se);
}

/* hk_key_f4: hard keyboard, key F4.
   The F4 key: goes to the fixed-phrase palette in the same way, first entering what is typed.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_f4(void) {
    s32 se = 5;

    if (lpSKey->converting == 0 && lpSKey->kindConf->phraseSet != 0) {
        if (palette_ng_sub(SK_PALETTE_PHRASES, &lpSKey->mode, &lpSKey->board) == 0) {
            cmd_kakutei_all();
            lpSKey->freeKeysFailed = 0;
            sk_disp_palette_set();
            sk_palette_cursor_set();
            sk_set_etc_data();
            sk_set_yn_kigou_f();
            se = 1;
        } else {
            lpSKey->freeKeysFailed = 0;
        }
    }
    request_bank12_sound_by_event(se);
}

/* The Home key, while letters are typed: puts the cursor at the start. File 2 has its own (softkbd_key_home). */
// hk_key_home: hard keyboard, key home.
//! @bug File 1's Home moves the text's cursor, not the letters' cursor, and only while letters are typed.
//! File 2's Home (softkbd_key_home) moves the letters' cursor then, and the text's cursor otherwise.
// File 1 JP/US only.
// File 1 only.
void hk_key_home(void) {
    s32 se = 5;
    u16 *cursor;

    if (lpSKey->converting == 0 && (u8)lpSKey->kana[0] != 0) {
        cursor = &lpSKey->textPos;
        if (*cursor != 0) {
            *cursor = 0;
            se = 1;
            lpSKey->blink = 0;
        }
    }
    request_bank12_sound_by_event(se);
}

/* hk_key_delete: hard keyboard, key delete.
   The Delete key: removes the character at the cursor; with Ctrl, everything from there on.
   File 1 JP/US + File 2 only.
   Both games. */
void hk_key_delete(void) {
    s32 se = 5;

    if (lpSKey->converting == 0) {
        se = 1;
        if (hk_ctrl_key_ck() == 0) {
            cmd_delete();
        } else if ((u8)lpSKey->kana[0] != 0) {
            delete_all(lpSKey->kana, lpSKey->kanaPos);
        } else {
            delete_all(lpSKey->text, lpSKey->textPos);
        }
    }
    request_bank12_sound_by_event(se);
}
