/* FILE 1 ONLY | online > lobby > network settings > network_screens_start_and_close_f1.c */
/* NETWK.BIN, File 1: starting and closing the network settings screens. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

void reset_net_screens();
void Net_work_init_all();
void Net_fade_kill();
s32 set_yn_font(s32 value);
s32 run_settings_screens();

/* Opens the netcnf library and reads the settings list; -1 on failure, 1 once done.
   File 1 only. */
s32 func_005982C0(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_fade_kill();
        break;
    case 1:
        D_0068C5F1[0]++;
        set_yn_font(D_0068C600[0]);
        break;
    case 2:
        switch (run_settings_screens()) {
        case 0:
            break;
        case 2:
            D_0068C618[0] = 1;
        case 1:
            D_0068C5F1[0] = 3;
            break;
        case -1:
            D_0068C5F1[0] = 4;
            break;
        }
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = -1;
        break;
    }
    return result;
}

void Net_setBGcolor();
s32 close_net_screens_when_ready();
s32 net_ready_flag_get();
void empty_network_screen_step();
void start_frontend_movie();
void request_stream_or_prior_transition(s32, s32, s32);

/* Closes the netcnf screens and, once the network is ready, resets the sequence's state.
   File 1 only. */
s32 func_00597410(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_setBGcolor(0);
        D_0068C601[0] = 1;
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            gNetCommonFlags[0] = 0;
            D_0068C5F1[0]++;
        }
        break;
    case 2:
        if (net_ready_flag_get() != 0) {
            D_0068C5F1[0] = 0;
            D_0068C5F2[0] = 0;
            D_0068C5F3[0] = 0;
            D_0068C602[0] = 0;
            D_0068C618[0] = 0;
            D_0068C605[0] = 0;
            D_0068C5FC[0] = 0;
            D_0023C0B0 = 0;
            if (D_0068C678[0] == 0) {
                memset(D_0068C678, 0, 0x80);
                sprintf(D_0068C678, D_005F8090);
            }
            Net_work_init_all();
            Net_setBGcolor(0);
            result = 1;
            empty_network_screen_step();
            start_frontend_movie();
            request_stream_or_prior_transition(0, 0x3B, 0);
        }
        break;
    }
    return result;
}
