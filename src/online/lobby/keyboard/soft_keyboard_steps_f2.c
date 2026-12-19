/* FILE 2 ONLY | online > lobby > keyboard > soft_keyboard_steps_f2.c */
/* NETWK.BIN, File 2: the software keyboard's own steps: which characters it refuses, its space, Home and width keys,
   opening it, and reading the USB keyboard. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "keyboard_functions.h"
#include "sce.h"

extern u8 *D_0023C050;
extern char D_005F16A0[];
void request_bank12_sound_by_event(s32);
extern s8 D_0062DE03[], D_0062DE04[], D_0062E777[];
s32 is_typing_key_pressed(void);

extern s32 D_0062DCE8[];

/* Returns 1 for a character the keyboard must not take: some are refused in the first two modes, and a full width
   space in every mode.
   File 2 only. */
s32 softkbd_char_refused(u8 *s) {
    char buf[4];
    s32 r;

    r = 0;
    if (D_0023C050[0x22] == 0 || D_0023C050[0x22] == 1) {
        switch (s[0]) {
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
    strncpy(buf, (char *)s + 2, 2);
    buf[3] = 0;
    if (strncmp(buf, D_005F16A0, 2) == 0) {
        r = 1;
    }
    return r;
}

/* softkbd_stub_check_zero: soft keyboard stub check zero.
   Returns 0: the check for item names refuses nothing in this mode.
   File 2 only. */
s32 softkbd_stub_check_zero(void) {
    return 0;
}

/* softkbd_stub_minus_one: soft keyboard stub minus one.
   Returns -1.
   File 2 only. */
s32 softkbd_stub_minus_one(void) {
    return -1;
}

/* softkbd_key_space: soft keyboard key space.
   The space bar: types a space, starts conversion, or steps to the next candidate (the previous one with Shift).
   File 2 only. */
void softkbd_key_space(s32 which) {
    if (D_0023C050[0x33] == 0) {
        if (D_0023C050[0x160] == 0) {
            if (which == 0) {
                sk_cmd_input(*(u8 **)(D_0023C050 + 8));
                if ((s8)D_0023C050[0x34] == 1) {
                    request_bank12_sound_by_event(1);
                }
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

/* File 2 only. */
static inline void clear_if_set(u16 *p) {
    if (*p != 0) {
        *p = 0;
    }
}

/* softkbd_key_home: soft keyboard key home.
   The Home key: puts the cursor of the letters typed at the start, or the text's cursor when none are typed; while
   converting, neither moves.
   File 2 only. */
void softkbd_key_home(void) {
    if (D_0023C050[0x33] == 0) {
        if (D_0023C050[0x160] != 0) {
            clear_if_set((u16 *)(D_0023C050 + 0x30));
        } else {
            clear_if_set((u16 *)(D_0023C050 + 0x2E));
        }
    }
    D_0023C050[0x2C] = 0;
    request_bank12_sound_by_event(1);
}

/* softkbd_switch_width: soft keyboard switch width.
   Switches between the half width and full width key sets.
   File 2 only. */
void softkbd_switch_width(void) {
    sk_zen_han_chg();
}

/* softkbd_try_open: soft keyboard try open.
   Claims the software keyboard when it is free and the text entry allows it.
   File 2 only. */
s32 softkbd_try_open(void) {
    if (D_0062DE03[0] == 0 && D_0062E777[0] == 0 && is_typing_key_pressed() != 0) {
        D_0062DE04[0] = 0;
        D_0062DE03[0] = 1;
        return 1;
    }
    return 0;
}

/* Returns 0.
   File 2 only. */
s32 unused_return_zero(void) {
    return 0;
}

/* Always returns 0: a stand-in the game keeps.
   File 2 only. */
s32 Softkey_free_1(void) {
    return 0;
}

/* Reads the USB keyboard's keys.
   File 2 only. */
void UsbKbd_Poll(void) {
    hk_get_key_state((u8 *)D_0062DCE8);
}
