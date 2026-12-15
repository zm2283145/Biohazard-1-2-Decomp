// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* BOTH GAMES | online > lobby > network settings > settings_menu_steps.c */
/* NETWK.BIN: the network settings menu's steps: the first screen, choosing a memory card
   slot, and the state machine that moves between the settings screens. Built with an older compiler than the rest. */
#include "common.h"
#include "netwk_yn.h"
#include "capcom/yn.h"

extern s32 D_0023C230;          /* the step */
extern s32 D_0023C22C;
extern s32 D_0023C228;
extern s32 D_003065DC[];        /* the memory the settings work is cut from */
extern s32 D_0068C740[];
extern s32 D_0068C744[];
extern s16 D_0068C5F8[];
extern s32 D_003063E0[];        /* the pad's buttons pressed */
void clear_keyboard_shown(void);
void skip_net_frontend_audio_init(void);
void *memset(void *dst, s32 c, u32 n);
s32 load_netcnf_modules(u8 *work);
void shutdown_net_interface(void);
void yn_proxy_wk_load(void);
void flSetRenderState(s32 state, u32 value);
void func_00553450(void);
s32 read_settings_list(void);
s32 offer_stored_settings(void);
s32 yn_netcnf_menu_move(void);
void eft26_e(void);
void yn_scecom_reboot(void);
void yn_keep_repeat(s32 *pad);
void end_settings_screens(void);
void request_network_menu_sound_event_one(void);
void request_net_menu_sound_0a(void);
void request_net_menu_sound_2b(void);
void yn_set_pal(u32 colour);
s32 yn_get_halftype(void);
void yn_set_halftype(s32 type);
void yn_set_size(s16 a, s16 b);
void yn_set_z(s32 order);
void yn_title_font(void);
void yn_message_font(void);
void yn_button_font(void);
void yn_dialog_font_sub(void);
void yn_help_font(void);
void draw_screen_pictures(void);
void func_00554E60(s32 mode);
extern u8 D_0035EF00[];
extern u8 D_0035F920[];
s32 is_card_slot_lost(void);
void reset_card_screen(u8 *mc);
s32 periph_async_poll_sm(u8 *mc);
void yn_proxy_wk_save(void);
void yn_backup_allwork(NetcnfData *data);
void yn_setup_allwork(NetcnfData *data);
void go_to_settings_screen(s8 screen);
void yn_port_init(u16 *value);
void yn_keyboard_init(s32 kind, char *text);
s32 run_soft_keyboard(void);
s32 yn_hard_type_check(s32 id);
void yn_mc_set_current(u8 *mc, s32 slot);
s32 yn_mc_gmfile_check(u8 *mc);
s32 yn_mc_format(u8 *mc);
void yn_strcpy(char *dst, char *src);
s32 yn_netcnf_magicno_check(YnNetcnf *n);
s32 yn_netcnf_pastproxy_check(u8 *a, u8 *b);
s32 yn_netcnf_pastdata_check(YnConfig *cfg, YnCombo *combos, s32 n);


void yn_mc_gmfile_current_set(); /* match: the call passes the card block, which the empty function ignores */
s32 yn_mc_gmfile_save();         /* match: the call passes the card block, which the function ignores */
void request_net_menu_sound_2a();
void request_network_menu_sound_event_three();
#define W D_0023C224

/* One frame of the network settings screens: sets them up, offers the stored settings, runs the settings list and
   the questions on leaving. Returns 0 while they run, 1 or 2 when a setting was chosen and -1 when the player left. */
s32 run_settings_screens(void) {
    clear_keyboard_shown();
    switch (D_0023C230) {
    case 0:
        skip_net_frontend_audio_init();
        D_0023C224 = (ObYnWork *)D_003065DC[0];
        memset(D_0023C224, 0, 0x1AF00);
        load_netcnf_modules(D_0023C224->unk1180);
        D_0023C224->unk8 = D_0068C740[0];
        D_0023C224->unkC = D_0068C744[0];
        shutdown_net_interface();
        yn_proxy_wk_load();
        if (D_0023C22C == 0) {
            flSetRenderState(0x14, 0xFF000000);
            D_0023C230 = 1;
        } else {
            D_0023C230 = 2;
        }
        func_00553450();
        D_0023C224->unk4E = 0x38;
        break;
    case 1:
        D_0023C224->unk29++;
        switch (read_settings_list()) {
        case 0:
            break;
        case 1:
            D_0023C230 = 5;
            D_0023C224->unk2C = 0;
            D_0023C224->unk10 = 0;
            D_0023C224->unk4E = 0;
            break;
        case -1:
            D_0023C230 = 5;
            D_0023C224->unk2C = 0;
            D_0023C224->unk10 = 0;
            D_0023C224->unk4E = 0;
            break;
        case -2:
            D_0023C230 = 8;
            D_0023C224->unk4E = 6;
            D_0023C224->unk1F = 0;
            eft26_e();
            break;
        case -3:
            D_0023C230 = 9;
            D_0023C224->unk2C = 0;
            D_0023C224->unk10 = 0;
            D_0023C224->unk1F = 0;
            D_0023C224->unk4E = 0x1D;
            eft26_e();
            D_0023C224->unk4A = 1;
            D_0023C224->buttonSet = 4;
            D_0023C224->unk4C = 1;
            D_0023C224->unk4D = 1;
            D_0023C224->unk4F = 1;
            D_0023C224->unk50 = 0;
            break;
        }
        break;
    case 2:
        D_0023C224->unk29++;
        switch (offer_stored_settings()) {
        case 1:
            D_0023C230 = 6;
            D_0023C224->unk20 = 0;
            D_0023C224->unk4A = 0;
            D_0023C224->buttonSet = 0;
            D_0023C224->unk4C = 0;
            D_0023C224->unk4D = 0;
            D_0023C224->unk4F = 0;
            D_0023C224->unk50 = 0;
            break;
        case -1:
            D_0023C230 = 8;
            D_0023C224->unk4E = 0x2B;
            eft26_e();
            break;
        case -2:
            D_0023C230 = 8;
            D_0023C224->unk4E = 6;
            eft26_e();
            break;
        case -3:
            D_0023C230 = 8;
            D_0023C224->unk4E = 5;
            eft26_e();
            break;
        case -4:
            D_0023C230 = 8;
            D_0023C224->unk4E = 0x2B;
            eft26_e();
            break;
        case -5:
            D_0023C230 = 8;
            D_0023C224->unk4E = 0x1D;
            eft26_e();
            break;
        }
        break;
    case 3:
        yn_scecom_reboot();
        break;
    case 5:
        D_0023C224->unk29++;
        D_0023C224->numEditing = 0;
        yn_keep_repeat(D_003063E0);
        switch (yn_netcnf_menu_move()) {
        case 0:
            break;
        case 1:
            D_0023C230 = 6;
            D_0023C224->unk20 = 0;
            D_0023C224->unk4A = 0;
            D_0023C224->buttonSet = 0;
            D_0023C224->unk4C = 0;
            D_0023C224->unk4D = 0;
            D_0023C224->unk4F = 0;
            D_0023C224->unk50 = 0;
            break;
        case 2:
            D_0023C230 = 3;
            D_0023C224->unk20 = 0;
            D_0023C224->unk10 = 0;
            D_0023C224->unk4E = 0x1A;
            D_0023C224->unk1F = 0;
            eft26_e();
            break;
        case -1:
            D_0023C230 = 7;
            D_0023C224->unk20 = 0;
            D_0023C224->unk4E = 0x1A;
            D_0023C224->unk10 = 0;
            D_0023C224->unk1F = 0;
            eft26_e();
            break;
        case -2:
            D_0023C230 = 1;
            D_0023C224->unk20 = 0;
            break;
        }
        break;
    case 6:
        end_settings_screens();
        return D_0023C224->unk2E + 1;
    case 7:
        D_0023C224->unk29++;
        if (D_003063E0[0] & 0x10) {
            D_0023C224->unk4E = 0;
            request_network_menu_sound_event_one();
            D_0023C230 = 5;
        } else if (D_003063E0[0] & 0x20) {
            if (D_0023C224->unk1F != 0) {
                request_net_menu_sound_0a();
                end_settings_screens();
                return -1;
            }
            D_0023C224->unk4E = 0;
            request_network_menu_sound_event_one();
            D_0023C230 = 5;
        } else if (D_003063E0[0] & 3) {
            if (D_003063E0[0] & 1) {
                D_0023C224->unk1F--;
            }
            if (D_003063E0[0] & 2) {
                D_0023C224->unk1F++;
            }
            D_0023C224->unk1F = (D_0023C224->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 8:
        D_0023C224->unk29++;
        if ((D_003063E0[0] & 0x20) || (D_003063E0[0] & 0x10)) {
            request_net_menu_sound_0a();
            end_settings_screens();
            D_0068C5F8[0] = 0;
            return -1;
        }
        break;
    case 9:
        if ((D_003063E0[0] & 0x20) || (D_003063E0[0] & 0x10)) {
            D_0023C230 = 5;
            D_0023C224->unk4E = 0;
            request_net_menu_sound_0a();
        }
        break;
    }
    if (D_0023C230 == 3) {
        return 0;
    }
    D_0023C224->unk22 = yn_get_halftype();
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
        func_00554E60(0);
    }
    yn_set_halftype(D_0023C224->unk22);
    return 0;
}

#ifdef NON_MATCHING /* registers: the work pointer and the address of unk20 take each other's register, two compares skip $at, and the slot loop hoists in another order */
/* Puts the slot choice on the first slot that holds a card, or on slot 1 when neither does. */
static inline void SelectFirstCardSlot(ObYnWork *w) {
    s32 slot;

    for (slot = 0; slot < 2; slot++) {
        if (w->unk25 & (1 << slot)) {
            break;
        }
    }
    if (slot == 2) {
        slot = 0;
    }
    w->unk11 = slot;
}

/* One frame of the settings list screen. Returns 0 while it stays open, 1 to use the chosen setting, 2 to start the
   game disc's network setup guide, -1 when cancel was pressed (a question whether to leave follows) and -2 when the
   memory card changed and the list must be read again. */
s32 yn_netcnf_menu_move(void) {
    s32 i;
    s32 r;
    s8 old;

    if ((W->unk20 >= 6 && W->unk20 <= 8) || (W->unk20 >= 12 && W->unk20 <= 13)) {
        if (is_card_slot_lost() != 0) {
            W->unk20 = 15;
            W->unk4E = 7;
            eft26_e();
        }
    }
    switch (W->unk20) {
    case 0:
        W->unk20++;
        i = 1;
        do {
            (&W->unk10)[i] = 0;
            i++;
        } while (i < 16);
        reset_card_screen((u8 *)W + 0x10D8);
        yn_proxy_wk_load();
    case 1:
        W->unk4A = 1;
        W->buttonSet = !(W->unk10 >= 2) ? 2 : 4;
        W->unk4C = 1;
        W->unk4D = 1;
        W->unk4F = 1;
        r = W->unk10;
        if (r >= 2) {
            r = 2;
        }
        W->unk50 = r;
        if (is_card_slot_lost() != 0) {
            return -2;
        }
        if (D_003063E0[0] & 0x10) {
            return -1;
        }
        if (D_003063E0[0] & 0x20) {
            switch (W->unk10) {
            case 0:
                W->unk20 = 19;
                W->unk4E = 0x37;
                W->unk1F = 0;
                break;
            case 1:
                W->unk20 = 2;
                break;
            default:
                W->unk20 = 18;
                break;
            }
            request_net_menu_sound_0a();
            break;
        }
        if (D_003063E0[0] & 0x200) {
            if (W->unk10 >= 2) {
                W->unk21 = W->unk20;
                W->unk20 = 13;
                W->unk4E = 0x19;
                request_net_menu_sound_0a();
            }
        } else if (D_003063E0[0] & 3) {
            if (W->unk10 >= 2) {
                if (W->unk13 > 0 && (D_003063E0[0] & 1)) {
                    W->unk13--;
                }
                if (W->unk13 < W->unk24 - 1 && (D_003063E0[0] & 2)) {
                    W->unk13++;
                }
                if (W->unk13 - W->unk14 < 0 && W->unk14 > 0 && (D_003063E0[0] & 1)) {
                    W->unk14--;
                }
                if (W->unk13 >= 2) {
                    if (W->unk14 < W->unk24 - 2 && (D_003063E0[0] & 2)) {
                        W->unk14++;
                    }
                }
            }
            if (W->unk10 > 0 && (D_003063E0[0] & 1)) {
                W->unk10--;
                request_net_menu_sound_2b();
            }
            if (W->unk10 < W->unk24 + 1 && (D_003063E0[0] & 2)) {
                W->unk10++;
                request_net_menu_sound_2b();
            }
        }
        break;
    case 2:
        W->unk20++;
        i = 0;
        do {
            if (i != 0 && i != 3 && i != 4) {
                (&W->unk10)[i] = 0;
            }
            i++;
        } while (i < 16);
        W->unk20 = 13;
        W->unk21 = 6;
        W->unk4E = 0x17;
        yn_proxy_wk_load();
        break;
    case 3:
        W->unk4A = 3;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->unk4D = 0x15;
        W->unk4F = 0x1E;
        W->unk50 = 0;
        if (periph_async_poll_sm((u8 *)W + 0x10D8) >= 0) {
            W->unk25 |= ((((u8 *)W)[0x10DA] | ((u8 *)W)[0x10DB]) >> 1) & 3;
            if (W->unk25 != 0) {
                W->unk20++;
                SelectFirstCardSlot(W);
            } else {
                W->unk20 = 15;
                W->unk4E = 6;
                eft26_e();
            }
        }
        break;
    case 4:
        if (D_003063E0[0] & 0x10) {
            go_to_settings_screen(14);
        } else if (D_003063E0[0] & 0x20) {
            W->unk20++;
            request_net_menu_sound_0a();
            yn_mc_set_current((u8 *)W + 0x10D8, W->unk11);
            yn_mc_gmfile_current_set((u8 *)W + 0x10D8);
        } else if (D_003063E0[0] & 3) {
            i = old = W->unk11;
            do {
                if (D_003063E0[0] & 1) {
                    i--;
                }
                if (D_003063E0[0] & 2) {
                    i++;
                }
                i = (i + 2) % 2;
            } while (!(W->unk25 & (1 << i)) && i != W->unk11);
            if (old != i) {
                request_net_menu_sound_2b();
            }
            W->unk11 = i;
        }
        break;
    case 5:
        if ((r = yn_mc_gmfile_check((u8 *)W + 0x10D8)) != -2) {
            eft26_e();
            switch (r) {
            case -1:
                W->unk20 = 13;
                W->unk21 = 6;
                W->unk4E = 0x17;
                break;
            case -7:
                W->unk20 = 15;
                W->unk4E = 0x2C;
                break;
            case -5:
                W->unk20 = 16;
                W->unk4E = 10;
                W->unk1F = 0;
                eft26_e();
                break;
            default:
                W->unk20 = 15;
                W->unk4E = 0x22;
                break;
            }
        }
        break;
    case 6:
        W->unk4A = 15;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->unk4D = 0x16;
        W->unk4F = 0x1F;
        W->unk50 = 0;
        if (D_003063E0[0] & 0x10) {
            go_to_settings_screen(14);
        } else if (D_003063E0[0] & 0x20) {
            W->unkED0 = 1 - W->unk15;
            request_net_menu_sound_0a();
        } else if (D_003063E0[0] & 8) {
            request_net_menu_sound_2a();
            if (W->unkED0 != 0) {
                W->unk20 = 7;
                W->unk21 = W->unk20;
            } else {
                W->unk21 = W->unk20;
                W->unk20 = 8;
                W->unk4E = 0x18;
            }
        } else if (D_003063E0[0] & 3) {
            if (D_003063E0[0] & 1) {
                W->unk15--;
            }
            if (D_003063E0[0] & 2) {
                W->unk15++;
            }
            W->unk15 = (W->unk15 + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 7:
        W->unk4A = 16;
        W->buttonSet = 2;
        W->unk4C = 0x13;
        W->unk4D = 0x17;
        W->unk4F = 0x20;
        W->unk50 = W->unk16;
        if (D_003063E0[0] & 0x10) {
            go_to_settings_screen(14);
        } else if (D_003063E0[0] & 0x20) {
            request_net_menu_sound_0a();
            switch (W->unk16) {
            case 0:
                W->unk20 = 11;
                yn_keyboard_init(1, (char *)W + 0xED8);
                break;
            case 1:
                W->unk20 = 12;
                yn_port_init((u16 *)((u8 *)W + 0xED4));
                break;
            case 2:
                W->unk20 = 11;
                yn_keyboard_init(1, (char *)W + 0xFD8);
                break;
            case 3:
                W->unk20 = 12;
                yn_port_init((u16 *)((u8 *)W + 0xED6));
                break;
            }
        } else if (D_003063E0[0] & 4) {
            W->unk20 = 6;
            request_net_menu_sound_2a();
        } else if (D_003063E0[0] & 8) {
            if (W->unkED8 != 0 && W->unkED4 != 0) {
                W->unk20 = 8;
                W->unk4E = 0x18;
                request_net_menu_sound_2a();
            } else {
                request_network_menu_sound_event_three();
            }
        } else if (D_003063E0[0] & 3) {
            if (D_003063E0[0] & 1) {
                W->unk16--;
            }
            if (D_003063E0[0] & 2) {
                W->unk16++;
            }
            W->unk16 = (W->unk16 + 4) % 4;
            request_net_menu_sound_2b();
        }
        break;
    case 8:
        if (D_003063E0[0] & 0x10) {
            W->unk20 = 6;
            W->unk4E = 0;
            request_network_menu_sound_event_one();
        } else if (D_003063E0[0] & 0x20) {
            if (W->unk1F != 0) {
                W->unk20++;
                request_net_menu_sound_0a();
                W->unk20 = 10;
                W->unk4E = 0x32;
                yn_proxy_wk_save();
            } else {
                W->unk20 = 6;
                W->unk4E = 0;
                request_network_menu_sound_event_one();
            }
        } else if (D_003063E0[0] & 3) {
            if (D_003063E0[0] & 1) {
                W->unk1F--;
            }
            if (D_003063E0[0] & 2) {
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
                W->unk20 = 10;
                W->unk4E = 0x13;
                break;
            case -3:
            case -7:
                W->unk20 = 13;
                W->unk4E = 0x14;
                break;
            case -6:
                W->unk20 = 13;
                W->unk4E = 0x1F;
                break;
            case -5:
                W->unk20 = 13;
                W->unk4E = 9;
                break;
            default:
                W->unk20 = 13;
                W->unk4E = 0x22;
                break;
            }
        }
        break;
    case 10:
        if (D_003063E0[0] & 0x20) {
            W->unk20 = 0;
            W->unk4E = 0;
            request_net_menu_sound_0a();
            return -2;
        }
        break;
    case 11:
        if (run_soft_keyboard() != 0) {
            W->unk20 = W->unk21;
        }
        break;
    case 12:
        W->numEditing = 2;
        if (D_003063E0[0] & 0x10) {
            W->unk20 = W->unk21;
            *W->numTarget = W->numBackup;
            W->numDigitPos = 0;
            request_network_menu_sound_event_one();
        } else if (D_003063E0[0] & 0x20) {
            W->unk20 = W->unk21;
            W->numDigitPos = 0;
            request_net_menu_sound_0a();
        } else if (D_003063E0[0] & 0xC) {
            if (D_003063E0[0] & 4) {
                if (W->numStep != 10000) {
                    W->numStep *= 10;
                    W->numDigitPos++;
                }
            }
            if (D_003063E0[0] & 8) {
                if (W->numStep != 1) {
                    W->numStep /= 10;
                    W->numDigitPos--;
                }
            }
            request_net_menu_sound_2b();
        } else {
            u32 pad = D_003063E0[0] | W->unk30;

            if (pad & 3) {
                u16 step = W->numStep;
                u16 *target = W->numTarget;
                u16 value = *target;
                u32 digit = value / step % 10;
                s32 base = value - step * digit;

                do {
                    if (pad & 1) {
                        digit = (digit + 9) % 10;
                    }
                    if (pad & 2) {
                        digit = (digit + 11) % 10;
                    }
                } while ((u32)(base + digit * step) >= 0x10000);
                *target = base + digit * step;
                request_net_menu_sound_2b();
            }
        }
        break;
    case 13:
        if ((D_003063E0[0] & 0x20) || (D_003063E0[0] & 0x10)) {
            W->unk20 = W->unk21;
            W->unk4E = 0;
            request_net_menu_sound_0a();
        }
        break;
    case 14:
        if (D_003063E0[0] & 0x10) {
            W->unk20 = W->unk21;
            W->unk4E = 0;
            request_network_menu_sound_event_one();
        } else if (D_003063E0[0] & 0x20) {
            if (W->unk1F != 0) {
                W->unk20 = 0;
                request_net_menu_sound_0a();
                W->unk4E = 0;
                return -2;
            } else {
                W->unk20 = W->unk21;
                W->unk4E = 0;
                request_network_menu_sound_event_one();
            }
        } else if (D_003063E0[0] & 3) {
            if (D_003063E0[0] & 1) {
                W->unk1F--;
            }
            if (D_003063E0[0] & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 15:
        if (D_003063E0[0] & 0x20) {
            W->unk20 = 0;
            W->unk4E = 0;
            request_net_menu_sound_0a();
            return -2;
        }
        break;
    case 16:
        if (D_003063E0[0] & 0x10) {
            W->unk20 = 2;
            W->unk4E = 0;
            request_network_menu_sound_event_one();
        } else if (D_003063E0[0] & 0x20) {
            if (W->unk1F != 0) {
                W->unk20 = 17;
                request_net_menu_sound_0a();
                W->unk4E = 11;
                reset_card_screen((u8 *)W + 0x10D8);
            } else {
                W->unk20 = 2;
                W->unk4E = 0;
                request_network_menu_sound_event_one();
            }
        } else if (D_003063E0[0] & 3) {
            if (D_003063E0[0] & 1) {
                W->unk1F--;
            }
            if (D_003063E0[0] & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    case 17:
        switch (yn_mc_format((u8 *)W + 0x10D8)) {
        case -2:
            break;
        case -1:
            W->unk20 = 13;
            W->unk21 = 5;
            W->unk4E = 12;
            reset_card_screen((u8 *)W + 0x10D8);
            eft26_e();
            break;
        default:
            W->unk20 = 13;
            W->unk21 = 2;
            W->unk4E = 13;
            reset_card_screen((u8 *)W + 0x10D8);
            eft26_e();
            break;
        }
        break;
    case 18:
        yn_strcpy((char *)W + 0x1ACB4,
                  yn_netcnf_search_usr_name((YnNetcnf *)W->unk1180, (char *)W + W->unk13 * 0x1340 + 0xAF00));
        {
            char *name = (char *)W + 0x1ACB4;

            if (name == NULL || *name == 0) {
                W->unk20 = 13;
                W->unk21 = 1;
                W->unk4E = 0x33;
                eft26_e();
                break;
            }
        }
#ifdef VERSION_F2
        /* File 2 refuses an entry of state 1 whose record has a name, type 2 and the mark 0xFF. */
        if (W->entries[W->unk13].state == 1) {
            u8 *record = (u8 *)W + W->unk13 * 0x1340;

            if (*(s8 *)(record + 0xB700) != 0 && *(s32 *)(record + 0xC200) == 2 && *(u8 *)(record + 0xC225) == 0xFF) {
                W->unk20 = 13;
                W->unk21 = 1;
                W->unk4E = 0x1B;
                eft26_e();
                break;
            }
        }
#endif
        if (W->entries[W->unk13].id < 0) {
            W->unk20 = 13;
            W->unk21 = 1;
            W->unk4E = 5;
            eft26_e();
        } else if (yn_hard_type_check(W->entries[W->unk13].id) < 0) {
            W->unk20 = 13;
            W->unk21 = 1;
            W->unk4E = 5;
            eft26_e();
        } else if (yn_netcnf_magicno_check((YnNetcnf *)W->unk1180) != 0) {
            W->unk20 = 15;
            W->unk4E = 0x1D;
            eft26_e();
        } else {
            if (yn_netcnf_pastproxy_check((u8 *)&W->unkED0, D_0035F920) < 0) {
                W->unk2E = 1;
            }
            if (yn_netcnf_pastdata_check(
                    (YnConfig *)D_0035EF00, (YnCombo *)&W->entries[W->unk13], 1) < 0) {
                W->unk2E = 1;
            }
            yn_backup_allwork((NetcnfData *)W->entries[W->unk13].config);
            yn_setup_allwork((NetcnfData *)W->entries[W->unk13].config);
            return 1;
        }
        break;
    case 19:
        if (D_003063E0[0] & 0x10) {
            W->unk20 = 1;
            W->unk4E = 0;
            request_network_menu_sound_event_one();
        } else if (D_003063E0[0] & 0x20) {
            if (W->unk1F != 0) {
                W->unk20 = 0;
                request_net_menu_sound_0a();
                W->unk4E = 0;
                return 2;
            } else {
                W->unk20 = 1;
                W->unk4E = 0;
                request_network_menu_sound_event_one();
            }
        } else if (D_003063E0[0] & 3) {
            if (D_003063E0[0] & 1) {
                W->unk1F--;
            }
            if (D_003063E0[0] & 2) {
                W->unk1F++;
            }
            W->unk1F = (W->unk1F + 2) % 2;
            request_net_menu_sound_2b();
        }
        break;
    }
    return 0;
}
#endif
