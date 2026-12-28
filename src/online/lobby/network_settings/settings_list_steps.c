// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | online > lobby > network settings > settings_list_steps.c */
/* NETWK.BIN: the settings list screen's state machine (one step per frame). Its own file: it was built with 3.0b38
   (or b22) at level 4, unlike settings_menu_steps.c beside it (3.0.3) and the rest of the overlay (3.0b52 -O3). The
   original writes `slt $at` before `lui $at`, which 3.0.3 never does, and matches only at level 4. */
#include "common.h"
#include "netwk_ver.h"
#include "ctrl.h" /* match: gMenuPad as the Ctrl struct it is (ctrl.h says why) */
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "settings_menu_steps_externs.h"
#include "settings_list_steps_externs.h"

#define W gNetSettingsWork

/* One frame of the settings list screen. Returns 0 while it stays open, 1 to use the chosen setting, 2 to start the
   game disc's network setup guide, -1 when cancel was pressed (a question whether to leave follows) and -2 when the
   memory card changed and the list must be read again.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Yn_NetcnfMenuMove(void) {
    s32 i;
    s32 r;
    s8 old;
    ObYnWork *w;

    if ((W->step >= 6 && W->step <= 8) || (W->step >= 12 && W->step <= 13)) {
        if (is_card_slot_lost() != 0) {
            W->step = 15;
            W->msg = 7;
            eft26_e();
        }
    }
    w = W;
    switch (w->step) {
    case 0:
        W->step++;
        i = 1;
        do {
            (&W->listDetail)[i] = 0;
            i++;
        } while (i < 16);
        reset_card_screen(&W->cardCheck);
        yn_proxy_wk_load();
    case 1:
        W->unk4A = 1;
        W->buttonSet = !(W->listDetail >= 2) ? 2 : 4;
        W->unk4C = 1;
        W->screen = 1;
        W->help = 1;
        r = W->listDetail;
        if (r >= 2) {
            r = 2;
        }
        W->helpVariant = r;
        if (is_card_slot_lost() != 0) {
            return -2;
        }
        if (gMenuPad.pressed & NET_PAD_BACK) {
            return -1;
        }
        if (gMenuPad.pressed & NET_PAD_OK) {
            switch (W->listDetail) {
            case 0:
                W->step = 19;
                W->msg = 0x37;
                W->unk1F = 0;
                break;
            case 1:
                W->step = 2;
                break;
            default:
                W->step = 18;
                break;
            }
            request_net_menu_sound_0a();
            break;
        }
        if (gMenuPad.pressed & 0x200) {
            if (W->listDetail >= 2) {
                W->backStep = W->step;
                W->step = 13;
                W->msg = 0x19;
                request_net_menu_sound_0a();
            }
        } else if (gMenuPad.pressed & 3) {
            if (W->listDetail >= 2) {
                if (W->cursor > 0 && (gMenuPad.pressed & 1)) {
                    W->cursor--;
                }
                if (W->cursor < W->entryCount - 1 && (gMenuPad.pressed & 2)) {
                    W->cursor++;
                }
                if (W->cursor - W->listTop < 0 && W->listTop > 0 && (gMenuPad.pressed & 1)) {
                    W->listTop--;
                }
                if (W->cursor >= 2) {
                    if (W->listTop < W->entryCount - 2 && (gMenuPad.pressed & 2)) {
                        W->listTop++;
                    }
                }
            }
            if (W->listDetail > 0 && (gMenuPad.pressed & 1)) {
                W->listDetail--;
                request_net_menu_sound_2b();
            }
            if (W->listDetail < W->entryCount + 1 && (gMenuPad.pressed & 2)) {
                W->listDetail++;
                request_net_menu_sound_2b();
            }
        }
        break;
    case 2:
        W->step++;
        i = 0;
        do {
            if (i != 0 && i != 3 && i != 4) {
                (&W->listDetail)[i] = 0;
            }
            i++;
        } while (i < 16);
        W->step = 13;
        W->backStep = 6;
        W->msg = 0x17;
        yn_proxy_wk_load();
        break;
    case 3:
        w->unk4A = 3;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = 0x15;
        W->help = 0x1E;
        W->helpVariant = 0;
        if (yn_mc_device_check_all(&W->cardCheck) >= 0) {
            W->cardSlots |= ((((u8 *)W)[0x10DA] | ((u8 *)W)[0x10DB]) >> 1) & 3;
            if (W->cardSlots != 0) {
                W->step++;
                /* the first slot that holds a card, else slot 1 */
                for (i = 0; i < 2; i++) {
                    if (W->cardSlots & (1 << i)) {
                        break;
                    }
                }
                if (i == 2) {
                    i = 0;
                }
                W->unk11 = i;
            } else {
                W->step = 15;
                W->msg = 6;
                eft26_e();
            }
        }
        break;
    case 4:
        if (gMenuPad.pressed & NET_PAD_BACK) {
            go_to_settings_screen(14);
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            W->step++;
            request_net_menu_sound_0a();
            yn_mc_set_current((u8 *)W + 0x10D8, W->unk11);
            yn_mc_gmfile_current_set((u8 *)W + 0x10D8);
        } else if (gMenuPad.pressed & 3) {
            /* match: two reads, not `i = old = W->unk11` */
            i = W->unk11;
            old = W->unk11;
            do {
                if (gMenuPad.pressed & 1) {
                    i--;
                }
                if (gMenuPad.pressed & 2) {
                    i++;
                }
                i = (i + 2) % 2;
            } while (!(W->cardSlots & (1 << i)) && i != W->unk11);
            if (old != i) {
                request_net_menu_sound_2b();
            }
            W->unk11 = i;
        }
        break;
    case 5:
        if ((r = Yn_McGmfileCheck((u8 *)W + 0x10D8)) != -2) {
            eft26_e();
            switch (r) {
            case -1:
                W->step = 13;
                W->backStep = 6;
                W->msg = 0x17;
                break;
            case -7:
                W->step = 15;
                W->msg = 0x2C;
                break;
            case -5:
                W->step = 16;
                W->msg = 10;
                W->unk1F = 0;
                eft26_e();
                break;
            default:
                W->step = 15;
                W->msg = 0x22;
                break;
            }
        }
        break;
    case 6:
        W->unk4A = 15;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = 0x16;
        W->help = 0x1F;
        W->helpVariant = 0;
        if (gMenuPad.pressed & NET_PAD_BACK) {
            go_to_settings_screen(14);
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            W->proxyUse = 1 - W->proxyCursor;
            request_net_menu_sound_0a();
        } else if (gMenuPad.pressed & 8) {
            request_net_menu_sound_2a();
            if (W->proxyUse != 0) {
                W->step = 7;
                W->backStep = W->step;
            } else {
                W->backStep = W->step;
                W->step = 8;
                W->msg = 0x18;
            }
        } else if (gMenuPad.pressed & 3) {
            if (gMenuPad.pressed & 1) {
                W->proxyCursor--;
            }
            if (gMenuPad.pressed & 2) {
                W->proxyCursor++;
            }
            W->proxyCursor = (W->proxyCursor + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 7:
        W->unk4A = 16;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->screen = 0x17;
        W->help = 0x20;
        W->helpVariant = W->menuCursor;
        if (gMenuPad.pressed & NET_PAD_BACK) {
            go_to_settings_screen(14);
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            request_net_menu_sound_0a();
            switch (W->menuCursor) {
            case 0:
                W->step = 11;
                yn_keyboard_init(1, (char *)W + 0xED8);
                break;
            case 1:
                W->step = 12;
                yn_port_init((u16 *)((u8 *)W + 0xED4));
                break;
            case 2:
                W->step = 11;
                yn_keyboard_init(1, (char *)W + 0xFD8);
                break;
            case 3:
                W->step = 12;
                yn_port_init((u16 *)((u8 *)W + 0xED6));
                break;
            }
        } else if (gMenuPad.pressed & 4) {
            W->step = 6;
            request_net_menu_sound_2a();
        } else if (gMenuPad.pressed & 8) {
            if (W->proxyHttp == 0 || W->proxyHttpPort == 0) {
                request_network_menu_sound_event_three();
            } else {
                W->step = 8;
                W->msg = 0x18;
                request_net_menu_sound_2a();
            }
        } else if (gMenuPad.pressed & 3) {
            if (gMenuPad.pressed & 1) {
                W->menuCursor--;
            }
            if (gMenuPad.pressed & 2) {
                W->menuCursor++;
            }
            W->menuCursor = (W->menuCursor + 4) % 4;
            request_net_menu_sound_2b();
        }
        break;
    case 8:
        if (gMenuPad.pressed & NET_PAD_BACK) {
            W->step = 6;
            W->msg = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            if (W->unk1F != 0) {
                W->step++;
                request_net_menu_sound_0a();
                W->step = 10;
                W->msg = 0x32;
                yn_proxy_wk_save();
            } else {
                W->step = 6;
                W->msg = 0;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad.pressed & 3) {
            if (gMenuPad.pressed & 1) {
                W->unk1F--;
            }
            if (gMenuPad.pressed & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 9:
        if ((r = yn_mc_gmfile_save((u8 *)W + 0x10D8)) != -2) {
            eft26_e();
            switch (r) {
            case -1:
                W->step = 10;
                W->msg = 0x13;
                break;
            case -3:
            case -7:
                W->step = 13;
                W->msg = 0x14;
                break;
            case -6:
                W->step = 13;
                W->msg = 0x1F;
                break;
            case -5:
                W->step = 13;
                W->msg = 9;
                break;
            default:
                W->step = 13;
                W->msg = 0x22;
                break;
            }
        }
        break;
    case 10:
        if (gMenuPad.pressed & NET_PAD_OK) {
            W->step = 0;
            W->msg = 0;
            request_net_menu_sound_0a();
            return -2;
        }
        break;
    case 11:
        if (run_soft_keyboard() != 0) {
            W->step = W->backStep;
        }
        break;
    case 12:
        W->numEditing = 2;
        if (gMenuPad.pressed & NET_PAD_BACK) {
            W->step = W->backStep;
            *W->numTarget = W->numBackup;
            W->numDigitPos = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            W->step = W->backStep;
            W->numDigitPos = 0;
            request_net_menu_sound_0a();
        } else if (gMenuPad.pressed & 0xC) {
            if (gMenuPad.pressed & 4) {
                if (W->numStep != 10000) {
                    W->numStep *= 10;
                    W->numDigitPos++;
                }
            }
            if (gMenuPad.pressed & 8) {
                if (W->numStep != 1) {
                    W->numStep /= 10;
                    W->numDigitPos--;
                }
            }
            request_net_menu_sound_2b();
        } else {
            /* match: the pad (pressed or repeating) written out at each test, and the number read from *numTarget
               each time: with locals for them the registers differ */
            if ((gMenuPad.pressed | W->unk30) & 3) {
                u16 step = W->numStep;
                u32 digit = *W->numTarget / step % 10;
                s32 base = *W->numTarget - step * digit;

                do {
                    if ((gMenuPad.pressed | W->unk30) & 1) {
                        digit = (digit + 9) % 10;
                    }
                    if ((gMenuPad.pressed | W->unk30) & 2) {
                        digit = (digit + 11) % 10;
                    }
                } while ((u32)(base + digit * step) >= 0x10000);
                *W->numTarget = base + digit * step;
                request_net_menu_sound_2b();
            }
        }
        break;
    case 13:
        if ((gMenuPad.pressed & NET_PAD_OK) || (gMenuPad.pressed & NET_PAD_BACK)) {
            W->step = W->backStep;
            W->msg = 0;
            request_net_menu_sound_0a();
        }
        break;
    case 14:
        if (gMenuPad.pressed & NET_PAD_BACK) {
            W->step = W->backStep;
            W->msg = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            if (W->unk1F != 0) {
                W->step = 0;
                request_net_menu_sound_0a();
                W->msg = 0;
                return -2;
            } else {
                W->step = W->backStep;
                W->msg = 0;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad.pressed & 3) {
            if (gMenuPad.pressed & 1) {
                W->unk1F--;
            }
            if (gMenuPad.pressed & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 15:
        if (gMenuPad.pressed & NET_PAD_OK) {
            W->step = 0;
            W->msg = 0;
            request_net_menu_sound_0a();
            return -2;
        }
        break;
    case 16:
        if (gMenuPad.pressed & NET_PAD_BACK) {
            W->step = 2;
            W->msg = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            if (W->unk1F != 0) {
                W->step = 17;
                W->msg = 11;
                request_net_menu_sound_0a();
                reset_card_screen(&W->cardCheck);
            } else {
                W->step = 2;
                W->msg = 0;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad.pressed & 3) {
            if (gMenuPad.pressed & 1) {
                W->unk1F--;
            }
            if (gMenuPad.pressed & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 17:
        switch (Yn_McFormat((u8 *)W + 0x10D8)) {
        case -2:
            break;
        case -1:
            W->step = 13;
            W->backStep = 5;
            W->msg = 12;
            reset_card_screen(&W->cardCheck);
            eft26_e();
            break;
        default:
            W->step = 13;
            W->backStep = 2;
            W->msg = 13;
            reset_card_screen(&W->cardCheck);
            eft26_e();
            break;
        }
        break;
    case 18:
        yn_strcpy((char *)W + 0x1ACB4,
                  yn_netcnf_search_usr_name((YnNetcnf *)W->unk1180, (char *)W + W->cursor * 0x1340 + 0xAF00));
        {
            char *name = (char *)W + 0x1ACB4;

            if (name == NULL || *name == 0) {
                W->step = 13;
                W->backStep = 1;
                W->msg = 0x33;
                eft26_e();
                break;
            }
        }
#ifdef VERSION_F2
        /* File 2 refuses an entry of state 1 whose settings have a telephone number, interface type 2 and PPPoE
           0xFF. match: the offset and the work pointer as locals of their own, added offset first */
        if (W->entries[W->cursor].state == 1) {
            s32 off = W->cursor * 0x1340;

            w = W;
            if (HAS_PHONE((u8 *)(off + (s32)w)) != 0 && IFC_TYPE((u8 *)(off + (s32)w)) == 2 &&
                PPPOE((u8 *)(off + (s32)w)) == 0xFF) {
                W->step = 13;
                W->backStep = 1;
                W->msg = 0x1B;
                eft26_e();
                break;
            }
        }
#endif
        if (W->entries[W->cursor].id < 0) {
            W->step = 13;
            W->backStep = 1;
            W->msg = 5;
            eft26_e();
        } else if (yn_hard_type_check(W->entries[W->cursor].id) < 0) {
            W->step = 13;
            W->backStep = 1;
            W->msg = 5;
            eft26_e();
        } else if (yn_netcnf_magicno_check((YnNetcnf *)W->unk1180) != 0) {
            W->step = 15;
            W->msg = 0x1D;
            eft26_e();
        } else {
            if (yn_netcnf_pastproxy_check((u8 *)&W->proxyUse, D_0035F920) < 0) {
                W->changed = 1;
            }
            if (yn_netcnf_pastdata_check(
                    (YnConfig *)D_0035EF00, (YnCombo *)&W->entries[W->cursor], 1) < 0) {
                W->changed = 1;
            }
            yn_backup_allwork((NetcnfData *)W->entries[W->cursor].config);
            yn_setup_allwork((NetcnfData *)W->entries[W->cursor].config);
            return 1;
        }
        break;
    case 19:
        if (gMenuPad.pressed & NET_PAD_BACK) {
            W->step = 1;
            W->msg = 0;
            request_network_menu_sound_event_one();
        } else if (gMenuPad.pressed & NET_PAD_OK) {
            if (W->unk1F != 0) {
                W->step = 0;
                W->msg = 0;
                request_net_menu_sound_0a();
                return 2;
            } else {
                W->step = 1;
                W->msg = 0;
                request_network_menu_sound_event_one();
            }
        } else if (gMenuPad.pressed & 3) {
            if (gMenuPad.pressed & 1) {
                W->unk1F--;
            }
            if (gMenuPad.pressed & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    }
    return 0;
}
