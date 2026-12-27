// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* BOTH GAMES | online > lobby > network settings > settings_menu_steps.c */
/* NETWK.BIN: the network settings screens' frame step, which sets them up, offers the stored settings and runs the
   settings list (settings_list_steps.c) and the questions on leaving. Built with an older compiler (3.0.3) than the
   rest. */
#include "common.h"
#include "netwk_ver.h"
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "netwk_ext_decls.h"
extern u32 gOptionsWorkMemory[];
#include "settings_menu_steps_externs.h"
#include "netwk_ext_decls.h"

/* One frame of the network settings screens: sets them up, offers the stored settings, runs the settings list and
   the questions on leaving. Returns 0 while they run, 1 or 2 when a setting was chosen and -1 when the player left.
   File 1 JP/US + File 2 only.
   Both games. */
s32 run_settings_screens(void) {
    clear_keyboard_shown();
    switch (gNetSettingsStep) {
    case 0:
        skip_net_frontend_audio_init();
        gNetSettingsWork = (ObYnWork *)gOptionsWorkMemory[0];
        memset(gNetSettingsWork, 0, 0x1AF00);
        load_netcnf_modules(gNetSettingsWork->unk1180);
        gNetSettingsWork->unk8 = D_0068C740[0];
        gNetSettingsWork->unkC = D_0068C744[0];
        shutdown_net_interface();
        yn_proxy_wk_load();
        if (D_0023C22C == 0) {
            flSetRenderState(0x14, 0xFF000000);
            gNetSettingsStep = 1;
        } else {
            gNetSettingsStep = 2;
        }
        Lobby_InitKeyboard();
        gNetSettingsWork->msg = 0x38;
        break;
    case 1:
        gNetSettingsWork->timer++;
        switch (read_settings_list()) {
        case 0:
            break;
        case 1:
            gNetSettingsStep = 5;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = 0;
            break;
        case -1:
            gNetSettingsStep = 5;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = 0;
            break;
        case -2:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 6;
            gNetSettingsWork->unk1F = 0;
            eft26_e();
            break;
        case -3:
            gNetSettingsStep = 9;
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->unk1F = 0;
            gNetSettingsWork->msg = 0x1D;
            eft26_e();
            gNetSettingsWork->unk4A = 1;
            gNetSettingsWork->buttonSet = 4;
            gNetSettingsWork->unk4C = 1;
            gNetSettingsWork->screen = 1;
            gNetSettingsWork->help = 1;
            gNetSettingsWork->helpVariant = 0;
            break;
        }
        break;
    case 2:
        gNetSettingsWork->timer++;
        switch (offer_stored_settings()) {
        case 1:
            gNetSettingsStep = 6;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->unk4A = 0;
            gNetSettingsWork->buttonSet = 0;
            gNetSettingsWork->unk4C = 0;
            gNetSettingsWork->screen = 0;
            gNetSettingsWork->help = 0;
            gNetSettingsWork->helpVariant = 0;
            break;
        case -1:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 0x2B;
            eft26_e();
            break;
        case -2:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 6;
            eft26_e();
            break;
        case -3:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 5;
            eft26_e();
            break;
        case -4:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 0x2B;
            eft26_e();
            break;
        case -5:
            gNetSettingsStep = 8;
            gNetSettingsWork->msg = 0x1D;
            eft26_e();
            break;
        }
        break;
    case 3:
        yn_scecom_reboot();
        break;
    case 5:
        gNetSettingsWork->timer++;
        gNetSettingsWork->numEditing = 0;
        Yn_KeepRepeat(&gMenuPad);
        switch (Yn_NetcnfMenuMove()) {
        case 0:
            break;
        case 1:
            gNetSettingsStep = 6;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->unk4A = 0;
            gNetSettingsWork->buttonSet = 0;
            gNetSettingsWork->unk4C = 0;
            gNetSettingsWork->screen = 0;
            gNetSettingsWork->help = 0;
            gNetSettingsWork->helpVariant = 0;
            break;
        case 2:
            gNetSettingsStep = 3;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->msg = 0x1A;
            gNetSettingsWork->unk1F = 0;
            eft26_e();
            break;
        case -1:
            gNetSettingsStep = 7;
            gNetSettingsWork->step = 0;
            gNetSettingsWork->msg = 0x1A;
            gNetSettingsWork->listDetail = 0;
            gNetSettingsWork->unk1F = 0;
            eft26_e();
            break;
        case -2:
            gNetSettingsStep = 1;
            gNetSettingsWork->step = 0;
            break;
        }
        break;
    case 6:
        end_settings_screens();
        return gNetSettingsWork->changed + 1;
    case 7:
        gNetSettingsWork->timer++;
        if (gMenuPad.pressed & NET_PAD_BACK) {
            gNetSettingsWork->msg = 0;
            request_network_menu_sound_event_one();
            gNetSettingsStep = 5;
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            if (gNetSettingsWork->unk1F != 0) {
                request_net_menu_sound_0a();
                end_settings_screens();
                return -1;
            }
            gNetSettingsWork->msg = 0;
            request_network_menu_sound_event_one();
            gNetSettingsStep = 5;
        } else if (gMenuPad.pressed & 3) {
            if (gMenuPad.pressed & 1) {
                gNetSettingsWork->unk1F--;
            }
            if (gMenuPad.pressed & 2) {
                gNetSettingsWork->unk1F++;
            }
            gNetSettingsWork->unk1F = (gNetSettingsWork->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 8:
        gNetSettingsWork->timer++;
        if ((gMenuPad.pressed & NET_PAD_OK) || (gMenuPad.pressed & NET_PAD_BACK)) {
            request_net_menu_sound_0a();
            end_settings_screens();
            gNetCommonCursor[0] = 0;
            return -1;
        }
        break;
    case 9:
        if ((gMenuPad.pressed & NET_PAD_OK) || (gMenuPad.pressed & NET_PAD_BACK)) {
            gNetSettingsStep = 5;
            gNetSettingsWork->msg = 0;
            request_net_menu_sound_0a();
        }
        break;
    }
    if (gNetSettingsStep == 3) {
        return 0;
    }
    gNetSettingsWork->textMode = yn_get_halftype();
    yn_set_halftype(1);
    yn_set_pal(0x80808080);
    yn_set_size(0x16, 0x14);
    yn_set_z(-0x20);
    yn_title_font();
    yn_message_font();
    yn_button_font();
    yn_dialog_font_sub();
    yn_help_font();
    draw_screen_pictures();
    if (D_0023C228 != 0) {
        DispSoftkeyboard(0);
    }
    yn_set_halftype(gNetSettingsWork->textMode);
    return 0;
}
