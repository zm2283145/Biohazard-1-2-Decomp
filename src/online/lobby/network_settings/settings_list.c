/* BOTH GAMES | online > lobby > network settings > settings_list.c */
/* NETWK.BIN: the list of saved network settings: reading it from the memory card, going from
   one settings screen to another, and drawing the parts of the current screen. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "netwk_yn.h"
#include "capcom/yn.h"
#include "collection_f2.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "online_lobby_network_settings_types.h"
#include "settings_list_decls.h"

s32 yn_mc_get_current(u8 *);
s32 read_settings_list(void);
s32 offer_stored_settings(void);
void yn_mc_set_current(u8 *, s32);
/* match: the count is taken as a 64-bit value here, which gives the original register use in read_settings_list */
s64 yn_netcnf_get_num(YnNetcnf *n);

/* match: the field is reached through a byte pointer, which gives the original loads and stores in
   read_settings_list */
#define YN_U8(field) (*(u8 *)&gNetSettingsWork->field)
#define W gNetSettingsWork

/* Leaves the settings screens: resets their step and unloads the network configuration modules.
   File 1 JP/US + File 2 only.
   Both games. */
void end_settings_screens(void) {
    set_yn_font(0);
    yn_netcnf_exit((YnNetcnf *)gNetSettingsWork->unk1180);
}

/* Goes to settings screen step `v`, remembering the step it came from, with the confirm sound.
   File 1 JP/US + File 2 only.
   Both games. */
void go_to_settings_screen(s8 v) {
    gNetSettingsWork->backStep = gNetSettingsWork->step;
    gNetSettingsWork->step = v;
    gNetSettingsWork->unk1F = 0;
    gNetSettingsWork->msg = 1;
    request_network_menu_sound_event_one();
}

/* 1 when the memory card being read is no longer in its slot.
   File 1 JP/US + File 2 only.
   Both games. */
s32 is_card_slot_lost(void) {
    s32 seen = 0;
    u8 *mc;

    if (yn_mc_device_check_all(&gNetSettingsWork->cardCheck) >= 0) {
        mc = (u8 *)gNetSettingsWork + 0x10D8;
        seen |= ((mc[2] | mc[3]) >> 1) & 3;
        if (!(seen & (1 << yn_mc_get_current(mc)))) {
            return 1;
        }
    }
    return 0;
}

/* Draws the picture of the current screen's button set.
   File 1 JP/US + File 2 only.
   Both games. */
void draw_step_part(void) {
    s8 set = gNetSettingsWork->buttonSet;

    switch (set) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        yn_sprite_draw_sub(set - 1, 0, 0);
        break;
    case 4:
        yn_sprite_draw_sub(2, 0, 0);
        break;
    case 5:
        yn_sprite_draw_sub(3, 0, 0);
        break;
    }
}

/* Looks on the memory card for the settings used last time and, when found, applies them without asking and waits
   for confirm; returns 1 then. Otherwise -1 when none matches, -2 with no memory card, -3 when the matching
   setting's device cannot be used, -4 when the proxy settings differ from last time and -5 when the card's first
   setting has the wrong magic number. 0 while working.
   File 1 JP/US + File 2 only.
   Both games. */
s32 offer_stored_settings(void) {
    s32 i;
    s32 r;
    s32 k;
    s32 id;

    switch (gNetSettingsWork->step) {
    case 0:
        gNetSettingsWork->step++;
        gNetSettingsWork->slot = 0;
        gNetSettingsWork->triedSlots = 0;
    case 1:
        if (yn_netcnf_pastproxy_check((u8 *)&gNetSettingsWork->proxyUse, (u8 *)D_0035F920) < 0) {
            return -4;
        }
        gNetSettingsWork->step++;
        gNetSettingsWork->scanStep = 0;
        break;
    case 2:
        r = read_settings_list();
        if (r == 1) {
            i = yn_netcnf_pastdata_check((YnConfig *)D_0035EF00, (YnCombo *)gNetSettingsWork->entries,
                                         gNetSettingsWork->entryCount);
            if (i >= 0) {
                /* match: the entry's byte offset is added to the work pointer as an integer (as in MH2's Yn_Connect),
                   which keeps it in one register across the calls */
                k = i * sizeof(YnEntry);
                id = ((ObYnWork *)(k + (s32)gNetSettingsWork))->entries[0].id;
                if (id < 0) {
                    return -3;
                }
                if (yn_hard_type_check(id) < 0) {
                    return -3;
                }
                yn_backup_allwork((NetcnfData *)((ObYnWork *)(k + (s32)gNetSettingsWork))->entries[0].config);
                yn_setup_allwork((NetcnfData *)((ObYnWork *)(k + (s32)gNetSettingsWork))->entries[0].config);
                gNetSettingsWork->step = 5;
                gNetSettingsWork->msg = 0x34;
                eft26_e();
                break;
            }
        } else if (r == -2) {
            return -2;
        } else if (r == 0) {
            break;
        }
        if (yn_netcnf_magicno_check((YnNetcnf *)gNetSettingsWork->unk1180) != 0) {
            return -5;
        }
        gNetSettingsWork->step = 0;
        gNetSettingsWork->msg = 0;
        return -1;
    case 3:
        gNetSettingsWork->step = 0;
        gNetSettingsWork->msg = 0;
        return -1;
    case 4:
        if (gMenuPad.pressed & NET_PAD_OK) {
            gNetSettingsWork->step = 0;
            gNetSettingsWork->msg = 0;
            request_net_menu_sound_0a();
            return 1;
        }
        break;
    case 5:
        if (gMenuPad.pressed & NET_PAD_OK) {
            gNetSettingsWork->step = 0;
            gNetSettingsWork->msg = 0;
            request_net_menu_sound_0a();
            return 1;
        }
        break;
    }
    return 0;
}

/* One frame of reading the settings list: finds a memory card, reads its settings files and fills the entries.
   Returns 0 while busy, 1 when the list is ready, -2 with no card, -1 or -3 when reading fails.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_settings_list(void) {
    s32 found;
    u8 slot;
    s64 count;

    /* The original loads the state and the slot unsigned in this function; ObYnWork declares them signed. */
    switch (YN_U8(scanStep)) {
    case 0:
        YN_U8(scanStep)++;
        gNetSettingsWork->cardSlots = 0;
        gNetSettingsWork->entryCount = 0;
        gNetSettingsWork->unk27 = 0;
        gNetSettingsWork->scanSlot = YN_U8(slot);
        reset_card_screen(&gNetSettingsWork->cardCheck);
        memset(gNetSettingsWork->unk1180, 0, 0x19D40);
        memset(gNetSettingsWork->entries, 0, 0x258);
    case 1:
        if (yn_mc_device_check_all(&gNetSettingsWork->cardCheck) >= 0) {
            u8 *mc = (u8 *)gNetSettingsWork + 0x10D8;
            gNetSettingsWork->cardSlots |= ((mc[2] | mc[3]) >> 1) & 3;
            if (gNetSettingsWork->cardSlots != 0) {
                gNetSettingsWork->scanStep = 2;
            } else {
                gNetSettingsWork->scanStep = 0;
                return -2;
            }
        }
        break;
    case 2:
    case 3:
        do {
            slot = gNetSettingsWork->scanSlot;
            if (gNetSettingsWork->cardSlots & (1 << slot)) {
                break;
            }
            gNetSettingsWork->scanSlot = (slot + 1) % 2;
            slot = gNetSettingsWork->scanSlot;
        } while (slot != YN_U8(slot));
        if (YN_U8(scanStep) == 3 && slot == YN_U8(slot)) {
            gNetSettingsWork->scanStep = 0;
            gNetSettingsWork->slot = gNetSettingsWork->scanSlot;
            yn_mc_set_current((u8 *)gNetSettingsWork + 0x10D8, gNetSettingsWork->scanSlot);
            return -1;
        }
        gNetSettingsWork->scanStep = 4;
        gNetSettingsWork->slot = gNetSettingsWork->scanSlot;
        yn_mc_set_current((u8 *)gNetSettingsWork + 0x10D8, gNetSettingsWork->scanSlot);
        break;
    case 4:
        found = yn_mc_ynfile_check((u8 *)gNetSettingsWork + 0x10D8);
        if (found == -2) {
            break;
        }
        if (found == -1) {
            gNetSettingsWork->scanStep = 5;
            break;
        }
        return -1;
    case 5:
        yn_netcnf_get_filename((YnNetcnf *)gNetSettingsWork->unk1180,
                               yn_mc_get_current((u8 *)gNetSettingsWork + 0x10D8));
        gNetSettingsWork->entryCount = 0;
        if (yn_netcnf_magicno_check((YnNetcnf *)gNetSettingsWork->unk1180) != 0) {
            return -3;
        }
        found = 0;
        yn_netcnf_set_current((YnNetcnf *)gNetSettingsWork->unk1180, 0);
        count = yn_netcnf_get_num((YnNetcnf *)gNetSettingsWork->unk1180);
        gNetSettingsWork->entryCount = count;
        if ((s8)count == 0) {
            found = 1;
        }
        yn_netcnf_get_list((YnNetcnf *)gNetSettingsWork->unk1180);
        yn_netcnf_set_current((YnNetcnf *)gNetSettingsWork->unk1180, 2);
        if (yn_netcnf_get_num((YnNetcnf *)gNetSettingsWork->unk1180) == 0) {
            found = 1;
        }
        yn_netcnf_get_list((YnNetcnf *)gNetSettingsWork->unk1180);
        yn_netcnf_set_current((YnNetcnf *)gNetSettingsWork->unk1180, 1);
        if (yn_netcnf_get_num((YnNetcnf *)gNetSettingsWork->unk1180) == 0) {
            found = 1;
        }
        yn_netcnf_get_list((YnNetcnf *)gNetSettingsWork->unk1180);
        if (found == 0) {
            yn_netcnf_net_allload((YnNetcnf *)gNetSettingsWork->unk1180);
            yn_netcnf_setup_devwork((YnNetcnf *)gNetSettingsWork->unk1180, (YnCombo *)gNetSettingsWork->entries);
            gNetSettingsWork->scanStep = 0;
            return 1;
        }
        gNetSettingsWork->scanStep = 0;
        return -1;
    }
    return 0;
}

/* Draws the parts of the screen that the current screen number shows.
   File 1 JP/US + File 2 only.
   Both games. */
void draw_settings_screen(void) {
    switch (W->unk4A) {
    case 1:
        yn_sprite_draw_sub(5, 0, 0);
        if (W->entryCount > 2) {
            yn_sprite_draw_sub(0x1F, 0, 0);
        }
        if (W->listDetail < 2) {
            yn_sprite_draw_sub(7, 0, (s16)(W->listDetail * 0x1A));
        } else {
            yn_sprite_draw_sub(7, 0, (s16)((W->cursor - W->listTop) * 0x1A + 0x3F));
        }
        break;
    case 2:
        yn_sprite_draw_sub(0x21, 0, 0);
        yn_sprite_draw_sub(8, 0, (s16)(W->listDetail * 0x28));
        break;
    case 3:
        yn_sprite_draw_sub(0xA, 0, 0);
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(9, 0, (s16)(W->unk11 * 0x38));
        break;
    case 4:
        yn_sprite_draw_sub(0xB, 0, 0);
#ifndef VERSION_F1_US   /* US File 1 draws no scroll marks here */
        if (W->unk27 >= 4) {
            yn_sprite_draw_sub(0xE, 0, 0);
            yn_sprite_draw_sub(0xF, 0, 0);
        }
#endif
        yn_sprite_draw_sub(0x12, 0, (s16)((W->unk12 - W->unk1D) * 0x1C));
        break;
    case 17:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xD, 0, 0);
        yn_sprite_draw_sub(0xE, 0, 0);
        yn_sprite_draw_sub(0xF, 0, 0);
        {
            s32 d = W->unk4B8 - W->unk1C;

            if (d >= 0 && d < 3) {
                yn_sprite_draw_sub(0x10, 0, (s16)(d * 0x1C));
            }
        }
        yn_sprite_draw_sub(0x11, 0, (s16)((W->unk1A - W->unk1C) * 0x1C));
        break;
    case 5:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xD, 0, 0);
        yn_sprite_draw_sub(0x13, 0, (s16)(W->unk4B5 * 0x38));
        yn_sprite_draw_sub(0x14, 0, (s16)(W->cursor * 0x38));
        break;
    case 6:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        if (W->unk4BC != 0 && W->unk6BC != 0) {
            yn_sprite_draw_sub(0xD, 0, 0);
        }
        yn_sprite_draw_sub(0x12, 0, (s16)(W->listTop * 0x38));
        break;
    case 7:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        yn_sprite_draw_sub(0xD, 0, 0);
        yn_sprite_draw_sub(F1_US(0x15, 0x18), 0, (s16)(W->unk4B6 * 0x38));
        yn_sprite_draw_sub(F1_US(0x16, 0x19), 0, (s16)(W->proxyCursor * 0x38));
        break;
    case 8:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        if (Yn_IsAddressSet(&W->addrs[0]) != 0 && Yn_IsAddressSet(&W->addrs[4]) != 0 &&
            Yn_IsAddressSet(&W->addrs[8]) != 0) {
            yn_sprite_draw_sub(0xD, 0, 0);
        }
        if (W->numEditing == 0) {
            yn_sprite_draw_sub(0x12, 0, (s16)(W->menuCursor * 0x1C));
        } else {
            yn_sprite_draw_sub(0x17, (s16)(W->numDigitPos * 0x37), (s16)(W->menuCursor * 0x1C));
        }
        break;
    case 9:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        yn_sprite_draw_sub(0xD, 0, 0);
        yn_sprite_draw_sub(0x18, 0, (s16)(W->unk4B7 * 0x38));
        yn_sprite_draw_sub(0x19, 0, (s16)(W->unk17 * 0x38));
        break;
    case 10:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        if (Yn_IsAddressSet(&W->addrs[12]) != 0) {
            yn_sprite_draw_sub(0xD, 0, 0);
        }
        if (W->numEditing == 0) {
            yn_sprite_draw_sub(0x12, 0, (s16)(W->unk18 * 0x38));
        } else {
            yn_sprite_draw_sub(0x17, (s16)(W->numDigitPos * 0x37), (s16)(W->unk18 * 0x38));
        }
        break;
    case 11:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        if (W->unkAD0 != 0) {
            yn_sprite_draw_sub(0xD, 0, 0);
        }
        yn_sprite_draw_sub(0x12, 0, (s16)(0x1C));
        break;
    case 14:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        yn_sprite_draw_sub(0xD, 0, 0);
        yn_sprite_draw_sub(0x12, 0, (s16)(0x1C));
        break;
    case 12:
        yn_sprite_draw_sub(0xA, 0, 0);
        break;
    case 13:
        yn_sprite_draw_sub(0xB, 0, 0);
        if (W->entryCount > 3) {
            yn_sprite_draw_sub(0xE, 0, 0);
            yn_sprite_draw_sub(0xF, 0, 0);
        }
        yn_sprite_draw_sub(0x12, 0, (s16)((W->unk19 - W->unk1E) * 0x1C));
        break;
    case 15:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xD, 0, 0);
        yn_sprite_draw_sub(0x13, 0, (s16)((1 - W->proxyUse) * 0x38));
        yn_sprite_draw_sub(0x14, 0, (s16)(W->proxyCursor * 0x38));
        break;
    case 16:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        if (W->proxyHttp != 0 && W->proxyHttpPort != 0) {
            yn_sprite_draw_sub(0xD, 0, 0);
        }
        switch (W->numEditing) {
        case 0:
        case 1:
            yn_sprite_draw_sub(0x12, 0, (s16)(W->menuCursor * 0x18 - 0xA));
            break;
        case 2:
            yn_sprite_draw_sub(0x1C, (s16)(0x60), (s16)(W->menuCursor * 0x18 - 0x18));
            yn_sprite_draw_sub(0x1D, (s16)(0x76 - W->numDigitPos * 0xB), (s16)(W->menuCursor * 0x18 - 0x18));
            break;
        }
        break;
    default:
        return;
    }
    yn_sprite_draw_sub(4, 0, 0);
    yn_sprite_draw_sub(6, 0, 0);
}
