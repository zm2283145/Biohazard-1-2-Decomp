/* BOTH GAMES | online > lobby > network settings > settings_list.c */
/* NETWK.BIN: the list of saved network settings: reading it from the memory card, going from
   one settings screen to another, and drawing the parts of the current screen. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_yn.h"
#include "capcom/yn.h"

int yn_netcnf_exit();
int set_yn_font();
void request_network_menu_sound_event_one(void);
s32 periph_async_poll_sm(u8 *);
s32 yn_mc_get_current(u8 *);
void yn_sprite_draw_sub(s32, s32, s32);
extern u32 gMenuPad[];
typedef struct { u32 a[0x82]; } NetYnProxy;
extern u8 D_0035EF00[];
extern NetYnProxy D_0035F920[];
s32 yn_netcnf_pastproxy_check(u8 *a, u8 *b);
s32 yn_netcnf_magicno_check(YnNetcnf *n);
s32 read_settings_list(void);
s32 yn_hard_type_check(s32 id);
s32 yn_netcnf_pastdata_check(YnConfig *cfg, YnCombo *combos, s32 n);
void yn_setup_allwork(NetcnfData *data);
void eft26_e(s32 v);
void request_net_menu_sound_0a(void);
s32 offer_stored_settings(void);
void *memset(void *, s32, u32);
void reset_card_screen(u8 *);
s32 yn_mc_ynfile_check();
void yn_mc_set_current(u8 *, s32);
/* match: the count is taken as a 64-bit value here, which gives the original register use in read_settings_list */
s64 yn_netcnf_get_num(YnNetcnf *n);
void yn_netcnf_net_allload(YnNetcnf *n);

/* match: the field is reached through a byte pointer, which gives the original loads and stores in
   read_settings_list */
#define YN_U8(field) (*(u8 *)&D_0023C224->field)
#define W D_0023C224

/* Leaves the settings screens: resets their step and unloads the network configuration modules.
   Both games. */
void end_settings_screens(void) {
    set_yn_font(0);
    yn_netcnf_exit((YnNetcnf *)D_0023C224->unk1180);
}

/* Goes to settings screen step `v`, remembering the step it came from, with the confirm sound.
   Both games. */
void go_to_settings_screen(s8 v) {
    D_0023C224->unk21 = D_0023C224->unk20;
    D_0023C224->unk20 = v;
    D_0023C224->unk1F = 0;
    D_0023C224->unk4E = 1;
    request_network_menu_sound_event_one();
}

/* 1 when the memory card being read is no longer in its slot.
   Both games. */
s32 is_card_slot_lost(void) {
    s32 seen = 0;
    u8 *mc;

    if (periph_async_poll_sm((u8 *)D_0023C224 + 0x10D8) >= 0) {
        mc = (u8 *)D_0023C224 + 0x10D8;
        seen |= ((mc[2] | mc[3]) >> 1) & 3;
        if (!(seen & (1 << yn_mc_get_current(mc)))) {
            return 1;
        }
    }
    return 0;
}

/* Draws the picture of the current screen's button set.
   Both games. */
void draw_step_part(void) {
    s8 set = D_0023C224->buttonSet;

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

#ifdef NON_MATCHING   /* 2 words: the first button case fills its branch delay slot with the return 0, the original leaves a nop */
#pragma push
#pragma optimization_level 4
/* Looks on the memory card for the settings used last time and, when found, applies them without asking and waits
   for confirm; returns 1 then. Otherwise -1 when none matches, -2 with no memory card, -3 when the matching
   setting's device cannot be used, -4 when the proxy settings differ from last time and -5 when the card's first
   setting has the wrong magic number. 0 while working.
   Both games. */
s32 offer_stored_settings(void) {
    s32 i;
    s32 r;

    switch (D_0023C224->unk20) {
    case 0:
        D_0023C224->unk20++;
        D_0023C224->unk26 = 0;
        D_0023C224->unk2D = 0;
    case 1:
        if (yn_netcnf_pastproxy_check((u8 *)&D_0023C224->unkED0, (u8 *)D_0035F920) < 0) {
            return -4;
        }
        D_0023C224->unk20++;
        D_0023C224->unk2C = 0;
        break;
    case 2:
        r = read_settings_list();
        if (r == 1) {
            i = yn_netcnf_pastdata_check((YnConfig *)D_0035EF00, (YnCombo *)D_0023C224->entries, D_0023C224->unk24);
            if (i >= 0) {
                if (D_0023C224->entries[i].id < 0) {
                    return -3;
                }
                if (yn_hard_type_check(D_0023C224->entries[i].id) < 0) {
                    return -3;
                }
                yn_backup_allwork((NetcnfData *)D_0023C224->entries[i].config);
                yn_setup_allwork((NetcnfData *)D_0023C224->entries[i].config);
                D_0023C224->unk20 = 5;
                D_0023C224->unk4E = 0x34;
                eft26_e(5);
                return 0;
            }
        } else if (r == -2) {
            return -2;
        } else if (r == 0) {
            break;
        }
        if (yn_netcnf_magicno_check((YnNetcnf *)D_0023C224->unk1180) != 0) {
            return -5;
        }
        D_0023C224->unk20 = 0;
        D_0023C224->unk4E = 0;
        return -1;
    case 3:
        D_0023C224->unk20 = 0;
        D_0023C224->unk4E = 0;
        return -1;
    case 4:
        if (gMenuPad[0] & 0x20) {
            D_0023C224->unk20 = 0;
            D_0023C224->unk4E = 0;
            request_net_menu_sound_0a();
            return 1;
        }
        break;
    case 5:
        if (gMenuPad[0] & 0x20) {
            D_0023C224->unk20 = 0;
            D_0023C224->unk4E = 0;
            request_net_menu_sound_0a();
            return 1;
        }
        break;
    }
    return 0;
}
#pragma pop
#endif

/* One frame of reading the settings list: finds a memory card, reads its settings files and fills the entries.
   Returns 0 while busy, 1 when the list is ready, -2 with no card, -1 or -3 when reading fails.
   Both games. */
s32 read_settings_list(void) {
    s32 found;
    u8 slot;
    s64 count;

    /* The original loads the state and the slot unsigned in this function; ObYnWork declares them signed. */
    switch (YN_U8(unk2C)) {
    case 0:
        YN_U8(unk2C)++;
        D_0023C224->unk25 = 0;
        D_0023C224->unk24 = 0;
        D_0023C224->unk27 = 0;
        D_0023C224->unk2F = YN_U8(unk26);
        reset_card_screen((u8 *)D_0023C224 + 0x10D8);
        memset(D_0023C224->unk1180, 0, 0x19D40);
        memset(D_0023C224->entries, 0, 0x258);
    case 1:
        if (periph_async_poll_sm((u8 *)D_0023C224 + 0x10D8) >= 0) {
            u8 *mc = (u8 *)D_0023C224 + 0x10D8;
            D_0023C224->unk25 |= ((mc[2] | mc[3]) >> 1) & 3;
            if (D_0023C224->unk25 != 0) {
                D_0023C224->unk2C = 2;
            } else {
                D_0023C224->unk2C = 0;
                return -2;
            }
        }
        break;
    case 2:
    case 3:
        do {
            slot = D_0023C224->unk2F;
            if (D_0023C224->unk25 & (1 << slot)) {
                break;
            }
            D_0023C224->unk2F = (slot + 1) % 2;
            slot = D_0023C224->unk2F;
        } while (slot != YN_U8(unk26));
        if (YN_U8(unk2C) == 3 && slot == YN_U8(unk26)) {
            D_0023C224->unk2C = 0;
            D_0023C224->unk26 = D_0023C224->unk2F;
            yn_mc_set_current((u8 *)D_0023C224 + 0x10D8, D_0023C224->unk2F);
            return -1;
        }
        D_0023C224->unk2C = 4;
        D_0023C224->unk26 = D_0023C224->unk2F;
        yn_mc_set_current((u8 *)D_0023C224 + 0x10D8, D_0023C224->unk2F);
        break;
    case 4:
        found = yn_mc_ynfile_check((u8 *)D_0023C224 + 0x10D8);
        if (found == -2) {
            break;
        }
        if (found == -1) {
            D_0023C224->unk2C = 5;
            break;
        }
        return -1;
    case 5:
        yn_netcnf_get_filename((YnNetcnf *)D_0023C224->unk1180, yn_mc_get_current((u8 *)D_0023C224 + 0x10D8));
        D_0023C224->unk24 = 0;
        if (yn_netcnf_magicno_check((YnNetcnf *)D_0023C224->unk1180) != 0) {
            return -3;
        }
        found = 0;
        yn_netcnf_set_current((YnNetcnf *)D_0023C224->unk1180, 0);
        count = yn_netcnf_get_num((YnNetcnf *)D_0023C224->unk1180);
        D_0023C224->unk24 = count;
        if ((s8)count == 0) {
            found = 1;
        }
        yn_netcnf_get_list((YnNetcnf *)D_0023C224->unk1180);
        yn_netcnf_set_current((YnNetcnf *)D_0023C224->unk1180, 2);
        if (yn_netcnf_get_num((YnNetcnf *)D_0023C224->unk1180) == 0) {
            found = 1;
        }
        yn_netcnf_get_list((YnNetcnf *)D_0023C224->unk1180);
        yn_netcnf_set_current((YnNetcnf *)D_0023C224->unk1180, 1);
        if (yn_netcnf_get_num((YnNetcnf *)D_0023C224->unk1180) == 0) {
            found = 1;
        }
        yn_netcnf_get_list((YnNetcnf *)D_0023C224->unk1180);
        if (found == 0) {
            yn_netcnf_net_allload((YnNetcnf *)D_0023C224->unk1180);
            yn_netcnf_setup_devwork((YnNetcnf *)D_0023C224->unk1180, (YnCombo *)D_0023C224->entries);
            D_0023C224->unk2C = 0;
            return 1;
        }
        D_0023C224->unk2C = 0;
        return -1;
    }
    return 0;
}

/* Draws the parts of the screen that the current screen number shows.
   Both games. */
void draw_settings_screen(void) {
    switch (W->unk4A) {
    case 1:
        yn_sprite_draw_sub(5, 0, 0);
        if (W->unk24 > 2) {
            yn_sprite_draw_sub(0x1F, 0, 0);
        }
        if (W->unk10 < 2) {
            yn_sprite_draw_sub(7, 0, (s16)(W->unk10 * 0x1A));
        } else {
            yn_sprite_draw_sub(7, 0, (s16)((W->unk13 - W->unk14) * 0x1A + 0x3F));
        }
        break;
    case 2:
        yn_sprite_draw_sub(0x21, 0, 0);
        yn_sprite_draw_sub(8, 0, (s16)(W->unk10 * 0x28));
        break;
    case 3:
        yn_sprite_draw_sub(0xA, 0, 0);
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(9, 0, (s16)(W->unk11 * 0x38));
        break;
    case 4:
        yn_sprite_draw_sub(0xB, 0, 0);
        if (W->unk27 >= 4) {
            yn_sprite_draw_sub(0xE, 0, 0);
            yn_sprite_draw_sub(0xF, 0, 0);
        }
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
        yn_sprite_draw_sub(0x14, 0, (s16)(W->unk13 * 0x38));
        break;
    case 6:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        if (W->unk4BC != 0 && W->unk6BC != 0) {
            yn_sprite_draw_sub(0xD, 0, 0);
        }
        yn_sprite_draw_sub(0x12, 0, (s16)(W->unk14 * 0x38));
        break;
    case 7:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        yn_sprite_draw_sub(0xD, 0, 0);
        yn_sprite_draw_sub(0x15, 0, (s16)(W->unk4B6 * 0x38));
        yn_sprite_draw_sub(0x16, 0, (s16)(W->unk15 * 0x38));
        break;
    case 8:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        if (Yn_IsAddressSet(&W->addrs[0]) != 0 && Yn_IsAddressSet(&W->addrs[4]) != 0 &&
            Yn_IsAddressSet(&W->addrs[8]) != 0) {
            yn_sprite_draw_sub(0xD, 0, 0);
        }
        if (W->numEditing == 0) {
            yn_sprite_draw_sub(0x12, 0, (s16)(W->unk16 * 0x1C));
        } else {
            yn_sprite_draw_sub(0x17, (s16)(W->numDigitPos * 0x37), (s16)(W->unk16 * 0x1C));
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
        if (W->unk24 > 3) {
            yn_sprite_draw_sub(0xE, 0, 0);
            yn_sprite_draw_sub(0xF, 0, 0);
        }
        yn_sprite_draw_sub(0x12, 0, (s16)((W->unk19 - W->unk1E) * 0x1C));
        break;
    case 15:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xD, 0, 0);
        yn_sprite_draw_sub(0x13, 0, (s16)((1 - W->unkED0) * 0x38));
        yn_sprite_draw_sub(0x14, 0, (s16)(W->unk15 * 0x38));
        break;
    case 16:
        yn_sprite_draw_sub(0xB, 0, 0);
        yn_sprite_draw_sub(0xC, 0, 0);
        if (W->unkED8 != 0 && W->unkED4 != 0) {
            yn_sprite_draw_sub(0xD, 0, 0);
        }
        switch (W->numEditing) {
        case 0:
        case 1:
            yn_sprite_draw_sub(0x12, 0, (s16)(W->unk16 * 0x18 - 0xA));
            break;
        case 2:
            yn_sprite_draw_sub(0x1C, (s16)(0x60), (s16)(W->unk16 * 0x18 - 0x18));
            yn_sprite_draw_sub(0x1D, (s16)(0x76 - W->numDigitPos * 0xB), (s16)(W->unk16 * 0x18 - 0x18));
            break;
        }
        break;
    default:
        return;
    }
    yn_sprite_draw_sub(4, 0, 0);
    yn_sprite_draw_sub(6, 0, 0);
}
