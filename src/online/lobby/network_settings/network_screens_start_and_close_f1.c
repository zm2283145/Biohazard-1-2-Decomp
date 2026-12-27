/* FILE 1 ONLY | online > lobby > network settings > network_screens_start_and_close_f1.c */
/* NETWK.BIN, File 1: starting and closing the network settings screens. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_ext_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "screens_start_and_close_f1_decls.h"

char D_005F8090[32] = "\203\112\203\176\201\133\203\206\201\105\203\162\203\137\203\223";

/* Runs the network settings screens one step a frame: sets them up, sets the yes/no font, then runs
   run_settings_screens until it ends. 1 once done, -1 when the player gave up, 0 meanwhile.
   File 1 JP/US only.
   File 1 only. */
s32 NetSettings_RunSession(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        gNetCommonStep[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_fade_kill();
        break;
    case 1:
        gNetCommonStep[0]++;
        set_yn_font(D_0068C600[0]);
        break;
    case 2:
        switch (run_settings_screens()) {
        case 0:
            break;
        case 2:
            gNetcnfSessionOpen[0] = 1;
        case 1:
            gNetCommonStep[0] = 3;
            break;
        case -1:
            gNetCommonStep[0] = 4;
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

/* Closes the netcnf screens and, once the network is ready, resets the sequence's state.
   File 1 JP/US only.
   File 1 only. */
#ifdef VERSION_F1_US
extern s8 gUsWrongVersionTries; /* 0x8A54C0: see FrontEnd_WaitTimers */
#endif
s32 Netcnf_CloseScreens(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        gNetCommonStep[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_setBGcolor(0);
        gNetReadyFlag[0] = 1;
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            gNetCommonFlags[0] = 0;
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        if (Net_ReadyFlagGet() != 0) {
            gNetCommonStep[0] = 0;
            gNetCommonSub[0] = 0;
            D_0068C5F3[0] = 0;
            D_0068C602[0] = 0;
            gNetcnfSessionOpen[0] = 0;
            D_0068C605[0] = 0;
            D_0068C5FC[0] = 0;
            D_0023C0B0 = 0;
#ifdef VERSION_F1_US
            gUsWrongVersionTries = 0;
#endif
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
