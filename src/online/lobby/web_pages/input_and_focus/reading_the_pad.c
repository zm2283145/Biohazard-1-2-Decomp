/* BOTH GAMES | online > lobby > web pages > input and focus > reading_the_pad.c */
/* NETWK.BIN: reads the pad for the browser once a frame.
   One function, Browser_ReadPad: it copies the buttons from the game's pad and turns each stick into a tilt of 0 to 3
   and a direction in 16 steps. Monster Hunter 2's browser has the same step (src/lobby/browser_util.c in its decomp),
   written as a loop over the two sticks with other tilt limits. */
#include "common.h"
#include "pad.h"
#include "netwk_browser.h"
#include "reading_the_pad_decls.h"

/* Browser_ReadPad: browser read controller.
   Copies this frame's buttons from the first pad, and sets each stick's tilt (3 from 126 on, 2 from 90, 1 from 40,
   else 0) and its direction: 4 less its angle in sixteenths of a turn, so counted the other way from a quarter turn.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_ReadPad(void) {
    s16 tilt;
    s16 angle;

    gBrowserWork->padPrevHeld = gBrowserWork->padHeld;
    gBrowserWork->padHeld = gPadInputPorts->cur;
    gBrowserWork->padPressed = gPadInputPorts->pressed;
    gBrowserWork->padReleased = gPadInputPorts->released;
    gBrowserWork->stickTilt = 3;
    gBrowserWork->stick2Tilt = 3;
    tilt = gPadInputPorts->right.mag;
    if (tilt < 0) {
        tilt = -tilt;
    }
    if (tilt < 126) {
        gBrowserWork->stickTilt = 2;
        if (tilt < 90) {
            gBrowserWork->stickTilt = 1;
            if (tilt < 40) {
                gBrowserWork->stickTilt = 0;
            }
        }
    }
    angle = 0.5f + 65536.0f * gPadInputPorts->right.rad / kTwoPi;
    gBrowserWork->stickDir = (u8)(4 - ((u32)(u16)angle >> 12)) & 0xF;
    tilt = gPadInputPorts->left.mag;
    if (tilt < 0) {
        tilt = -tilt;
    }
    if (tilt < 126) {
        gBrowserWork->stick2Tilt = 2;
        if (tilt < 90) {
            gBrowserWork->stick2Tilt = 1;
            if (tilt < 40) {
                gBrowserWork->stick2Tilt = 0;
            }
        }
    }
    angle = 0.5f + 65536.0f * gPadInputPorts->left.rad / kTwoPi;
    gBrowserWork->stick2Dir = (u8)(4 - ((u32)(u16)angle >> 12)) & 0xF;
}
