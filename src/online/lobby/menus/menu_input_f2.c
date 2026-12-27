/* FILE 2 ONLY | online > lobby > menus > menu_input_f2.c */
/* NETWK.BIN, File 2: whether a menu button is held, on the pad or on the keyboard (File 1's
   test_requested_held_menu_input_mask only reads the pad). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_ver.h"

extern s32 gNetPad[];
extern u8 gNetUsbKey[];

/* 1 when a pad bit of mask is held (gNetPad), or the key that stands for the button is down: gNetUsbKey holds a key
   code that reads as a USB keyboard usage code (0x28 Return, 0x29 Escape, 0x4F to 0x52 the arrows).
   @bug: only the first button group of mask in the order below is tried against the key, so a mask with two groups
   (such as 0x30, confirm and cancel) never tests the second one's key; input_pressed in File 1 does the same.
   File 2 only. */
s32 test_requested_held_menu_input_mask(s32 mask) {
    if (gNetPad[0] & mask) {
        return 1;
    }
    if (mask & F2_WEST(0x20, 0x10)) {     /* confirm: Cross on the US and PAL discs */
        if (gNetUsbKey[0] == 0x28) {
            return 1;
        }
    } else if (mask & F2_WEST(0x10, 0x200)) {
        if (gNetUsbKey[0] == 0x29) {
            return 1;
        }
    } else if (mask & 0x40004) {
        if (gNetUsbKey[0] == 0x50) {
            return 1;
        }
    } else if (mask & 0x80008) {
        if (gNetUsbKey[0] == 0x4F) {
            return 1;
        }
    } else if (mask & 0x10001) {
        if (gNetUsbKey[0] == 0x52) {
            return 1;
        }
    } else if (mask & 0x20002) {
        if (gNetUsbKey[0] == 0x51) {
            return 1;
        }
    } else if (mask & 0x800) {
        if (gNetUsbKey[0] == 0x4E) {
            return 1;
        }
    } else if (mask & 0x400) {
        if (gNetUsbKey[0] == 0x4B) {
            return 1;
        }
    } else if (mask & 0x80) {
        if (gNetUsbKey[0] == 0x4D) {
            return 1;
        }
    } else if (mask & 0x40) {
        if (gNetUsbKey[0] == 0x4A) {
            return 1;
        }
    } else if (mask & 0x8000) {
        if (gNetUsbKey[0] == 0x3A) {
            return 1;
        }
    } else if (mask & 0x100) {
        if (gNetUsbKey[0] == 0x3B) {
            return 1;
        }
    }
    return 0;
}
