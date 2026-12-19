// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | online > lobby > menus > front_subscreen_f1.c */
/* NETWK.BIN: a step of the front end that runs the sub-screen at unk8D0 and leaves it when it asks to go back. */
#include "common.h"
#include "netwk_front.h"

s32 func_005A9A20(NetFrontWork *w, u8 *sub);
void *memset(void *dst, s32 c, u32 n);

/* Runs the sub-screen at unk8D0: clears its work and starts it, then steps it; when it returns -2 the front end goes
   back to step 0 (from mode 4, to sub-step 6).
   File 1 only. */
/* match: this unit's switch indexes with addi, which mwcc 3.0.3-020716 emits and the default 3.0b52 does not. */
void func_005A9930(NetFrontWork *w) {
    switch (w->step) {
    case 0:
        w->step = 1;
        memset(w->unk8D0, 0, 0x20);
        func_005A9A20(w, w->unk8D0);
        break;
    case 1:
        switch (func_005A9A20(w, w->unk8D0)) {
        case -2:
            w->unk456 = 1;
            w->unk1 = 0;
            if (w->unk0 == 4) {
                w->step = 0;
                w->step2 = 6;
                w->step3 = 0;
                w->step4 = 0;
            } else {
                w->step = 0;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
            }
            break;
        case -1:
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        }
        break;
    case 2:
        break;
    }
}
