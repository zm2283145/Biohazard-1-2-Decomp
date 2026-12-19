/* FILE 1 ONLY | online > lobby > talking to the server > net_setup_patch_f1.c */
/* NETWK.BIN, File 1: the login pad check that cancels after Start is held (the same code is in Monster Hunter 2's
   decomp, mh2-decomp, CC0, src/lobby/net_setup_patch.c; the name is Capcom's, from Monster Hunter G's symbols). */
#include "capcom/common_9.h"
#include "capcom/pad_2.h"
#include "capcom/net_mode.h"

/* Counts the frames Start is held on the first pad (back to 0 once it is let go). Returns 1 from the 30th frame, else
   0: the DNAS steps then cancel the check.
   File 1 only. */
// src: MH2 0x007D5150
// src: MHG 0x002128D0
s32 start_cancel_check(s16 *heldFrames) {
    s32 ret;

    ret = 0;
    if (LoginPad_Held(0) & PAD_START) {
        *heldFrames += 1;
        if (*heldFrames >= 30) {
            ret = 1;
        }
    } else {
        *heldFrames = 0;
    }
    return ret;
}
