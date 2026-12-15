/* FILE 2 ONLY | online > lobby > network settings > network_screens_f2.c */
/* NETWK.BIN, File 2: the network settings screens' own steps: resetting the screens and the two f2_func_001A9030
   calls, counting how long a button has been held, and starting the screens (their work cleared, their pictures
   loaded). */
#include "capcom/types_4.h"
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "pad.h"
#include "gamedecl.h"
#include "capcom/lbnet_proto.h"
#include "netwk_cnfwork.h"

void load_resource_set(s32 *a, s32 *b);

s32 stub_return_zero(void);
void reset_net_screens(s32);
void Net_work_init_all(void);
void load_overlay_5_and_record(void);
void f2_func_001A9030(s32);
extern s32 D_0068C61C[];

/* Mode 0 resets the network screens and loads the web page program; modes 1 and 2 call the main program's
   f2_func_001A9030 with 0 or 1. Always returns 1. */
s32 net_screens_start_stop(s32 mode) {
    if (stub_return_zero() == 0) {
        switch (mode) {
        case 0:
            reset_net_screens(0);
            Net_work_init_all();
            D_0068C61C[0] = 0;
            load_overlay_5_and_record();
            break;
        case 1:
            f2_func_001A9030(0);
            break;
        case 2:
            f2_func_001A9030(1);
            break;
        }
    }
    return 1;
}

/* Returns 1 once one button (bit 0x8000, not identified) has been held for 30 calls in a row; frames counts them. */
s32 count_held_button(s16 *frames) {
    s32 r = 0;

    if (D_0023BAB8->cur & 0x8000) {
        *frames = *frames + 1;
        if (*frames >= 30) {
            r = 1;
        }
    } else {
        *frames = 0;
    }
    return r;
}

/* Always returns 0: a stand-in the game keeps. */
s32 stub_return_zero(void) {
    return 0;
}

/* Clears the network screens' work and loads their pictures: File 2's start_net_screens. */
void start_net_screens(void) {
    NetCnfWork *w;

    memset(D_0024B4E4, 0, sizeof(NetCnfWork));
    w = D_0024B4E4;
    load_resource_set(&w->tex, w->tex2);
}
