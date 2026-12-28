/* BOTH GAMES | engine > controllers and keyboard > usbkb.c */
/* USB keyboard set-up (for chat), on Sony's libusbkb. Started at boot; run one step per call,
   returns 0 once done (with or without a keyboard). */
#include "common.h"

typedef struct {
    s32 maxConnect;
    s32 nowConnect;
    u8 status[8];
} UsbKbInfo;

s32 sceUsbKbInit(s32 *max);
s32 sceUsbKbGetInfo(UsbKbInfo *info);
s32 sceUsbKbSetLEDMode(s32 no, s32 mode);
s32 sceUsbKbSetRepeat(s32 no, s32 a, s32 b);
s32 sceUsbKbSetCodeType(s32 no, s32 a);
s32 sceUsbKbSetArrangement(s32 no, s32 a);
s32 sceUsbKbSync(s32 mode, s32 *result);
s32 sceUsbKbSetReadMode(s32 no, s32 a);

#ifdef VERSION_F2   /* File 2's names for the read buffers and steps */
#define D_00219080 D_0021FCC0
#define localTaskNum D_0024AECC
#define D_003225A0 D_0032FCE0
#define D_003226C0 D_0032FE00
#define D_00322590 D_0032FCD0
#define D_00322598 D_0032FCD8
#define D_0023BC98 D_0024AED8
#define jtbl_00219060 jtbl_0021FCA0
#define UsbKb_RunSetupStep func_001DBDC0
#define UsbKb_SkipStep func_001DBDF0
#endif
extern s8 localTaskNum;       /* step */
extern s8 gUsbKbLibStarted;       /* library started */
extern s8 gUsbKbSetUp;       /* a keyboard is ready */
extern s16 gUsbKbReady;
extern s32 gUsbKbLastResult;
extern s32 D_0023BCA0;
extern s32 D_0023BCA4;
extern UsbKbInfo gUsbKbInfo;

typedef s32 (*KbStep)(s8 *step);
extern KbStep jtbl_00219060[];  /* the start-up steps: UsbKb_SkipStep, UsbKb_StartLibrary, ... */
extern KbStep D_00219080[];     /* the same without the first two steps (read_usb_keyboard runs it) */

/* sceUsbKbRead's data */
typedef struct {
    u32 led;
    u32 mkey;
    u32 len;            /* 0x8: key codes read */
    u16 keycode[0x3E];  /* 0xC */
} UsbKbData;            /* 0x88 */

extern UsbKbData D_003225A0;
extern u8 D_003226C0[];
extern u8 D_00322590[];
extern void *D_00322598[];
extern s32 D_0023BC98;
s32 usbKbConnectChk(s32 port);
s32 sceUsbKbRead(s32 no, void *data);

#ifndef VERSION_F2
s32 UsbKb_Configure(s8 *step);

s32 UsbKb_FinishSetup(s8 *step);

s32 UsbKb_SetLeds(s8 *step);

s32 UsbKb_SkipStep(s8 *step);

s32 UsbKb_StartLibrary(s8 *step);

s32 UsbKb_WaitForKeyboard(s8 *step);
#endif

#ifndef VERSION_F2
KbStep jtbl_00219060[6] = {
    (s32 (*)(s8 *step))UsbKb_SkipStep, (s32 (*)(s8 *step))UsbKb_StartLibrary,
    (s32 (*)(s8 *step))UsbKb_WaitForKeyboard, (s32 (*)(s8 *step))UsbKb_SetLeds, (s32 (*)(s8 *step))UsbKb_Configure,
    (s32 (*)(s8 *step))UsbKb_FinishSetup,
};
#endif

#ifdef VERSION_F2
s32 UsbKb_Configure(s8 *step);

s32 UsbKb_FinishSetup(s8 *step);

s32 UsbKb_SetLeds(s8 *step);

s32 UsbKb_StartLibrary(s8 *step);

s32 UsbKb_WaitForKeyboard(s8 *step);

s32 func_001DBDF0(s8 *step);
#endif

#ifdef VERSION_F2
KbStep jtbl_0021FCA0[8] = {
    (s32 (*)(s8 *step))func_001DBDF0, (s32 (*)(s8 *step))UsbKb_StartLibrary, (s32 (*)(s8 *step))UsbKb_WaitForKeyboard,
    (s32 (*)(s8 *step))UsbKb_SetLeds, (s32 (*)(s8 *step))UsbKb_Configure, (s32 (*)(s8 *step))UsbKb_FinishSetup, NULL,
    NULL,
};
#endif

/* Start the library: done (0) if it can't or no keyboard can connect.
   Both games. */
// src: MH1 0x0023D3C0
s32 UsbKb_StartLibrary(s8 *step) {
    s32 max;

    if (gUsbKbLibStarted == 0) {
        if (sceUsbKbInit(&max) != 0) {
            *step = 0;
            return 0;
        }
        if (max == 0) {
            *step = 0;
            return 0;
        }
        gUsbKbLastResult = 0;
        gUsbKbLibStarted = 1;
        (*step)++;
        return 1;
    }
    *step = 0;
    return 0;
}

/* UsbKb_WaitForKeyboard: USB keyboard, wait for keyboard.
   Start-up step: waits until the library reports a keyboard plugged in; ends the start-up when there is none.
   Both games. */
// src: MH1 0x0023D450
s32 UsbKb_WaitForKeyboard(s8 *step) {
    s32 r;

    r = sceUsbKbGetInfo(&gUsbKbInfo);
    if (r != 0) {
        *step = 0;
        return 0;
    }
    gUsbKbLastResult = sceUsbKbSync(0, &r);
    if (gUsbKbLastResult == 0) {
        if (r == 0) {
            if (gUsbKbInfo.nowConnect == 0) {
                *step = 0;
                return 0;
            }
            (*step)++;
        }
    }
    return 1;
}

/* Start-up step: turns key repeat off and sets the code type, the key arrangement and the read mode.
   Both games. */
// src: MH1 0x0023D4F0
s32 UsbKb_Configure(s8 *step) {
    s32 a, b, c, d;

    if (gUsbKbInfo.status[0] == 0) {
        *step = 0;
        return 0;
    }
    a = sceUsbKbSetRepeat(0, 0, 0);
    b = sceUsbKbSetCodeType(0, 0);
    D_0023BCA4 = 1;
    c = sceUsbKbSetArrangement(0, 1);
    D_0023BCA0 = 0;
    d = sceUsbKbSetReadMode(0, 0);
    if (a == 0 && b == 0 && c == 0 && d == 0) {
        (*step)++;
    }
    return 1;
}

/* Sets the USB keyboard's LED mode and moves to the next step once it takes effect.
   Both games. */
// src: MH1 0x0023D5D0
s32 UsbKb_SetLeds(s8 *step) {
    s32 r;

    r = sceUsbKbSetLEDMode(0, 2);
    if (r == 0) {
        gUsbKbLastResult = sceUsbKbSync(0, &r);
        if (gUsbKbLastResult == 0 && r == 0) {
            (*step)++;
        }
    }
    return 1;
}

/* UsbKb_FinishSetup: USB keyboard, finish setup.
   The last step: marks a keyboard as ready.
   Both games. */
s32 UsbKb_FinishSetup(s8 *step) {
    *step = 0;
    gUsbKbReady = 1;
    gUsbKbSetUp = 1;
    return 0;
}

/* Reads the keyboard once it's set up (running the set-up step until then): returns its keys as
   {modifiers, LEDs, 7 key codes}, or 0.
   @bug: the seventh key code lands on the low byte of the pointer D_00322598.
   Both games. */
u8 *read_usb_keyboard(void) {
    s32 result;
    s32 i;

    if (gUsbKbLibStarted == 0) {
        return NULL;
    }
#if defined(VERSION_F2) && !defined(VERSION_F2_PAL)
    memset(D_003226C0, 0, sizeof(UsbKbData));
#endif
    if (gUsbKbReady == 0) {
        D_00219080[localTaskNum](&localTaskNum);
        return NULL;
    }
    if (usbKbConnectChk(0) == -1) {
        return NULL;
    }
    sceUsbKbRead(0, &D_003225A0);
    memcpy(D_003226C0, &D_003225A0, sizeof(UsbKbData));
    sceUsbKbSync(0, &result);
#ifdef VERSION_F2_PAL
    memcpy(D_003226C0, D_003226C0, sizeof(UsbKbData));
#endif
    if (D_003225A0.len == 0) {
        return NULL;
    }
    D_00322598[0] = &D_0023BC98;
    D_00322590[0] = D_003225A0.mkey;
    D_00322590[1] = D_003225A0.led;
#ifdef VERSION_F2_PAL
    for (i = 0; i <= 6; i++) {
#else
    for (i = 6; i >= 0; i--) {
#endif
        D_00322590[2 + i] = D_003225A0.keycode[i];
    }
    return D_00322590;
}

/* UsbKb_RunSetupStep: USB keyboard, run setup step.
   Runs the current step of the USB keyboard start-up.
   Both games. */
// src: MH1 0x0023D370
s32 UsbKb_RunSetupStep(void) {
    return jtbl_00219060[localTaskNum](&localTaskNum);
}

/* UsbKb_SkipStep: USB keyboard, skip step.
   Moves the keyboard start-up to its next step.
   Both games. */
s32 UsbKb_SkipStep(s8 *step) {
    (*step)++;
    return 1;
}

KbStep D_00219080[4] = { UsbKb_WaitForKeyboard, UsbKb_SetLeds, UsbKb_Configure, UsbKb_FinishSetup };
