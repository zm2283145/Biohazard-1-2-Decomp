/* BOTH GAMES | online > lobby > network settings > network_screens.c */
/* NETWK.BIN: the network screens' common layer ("Ncm"), shared by connecting, the DNAS check and the save dialog.

   net_common_w holds the screens' state. Its word at 0x2C has a bit for each part of the screen that is drawn (the
   background, the title, the dialog windows, the menus, the connecting window, the progress bar, the DNAS window); the
   Ncm_spr_* functions set and clear those bits, and the Ncm_*_disp_req functions queue the messages and menu items
   drawn this frame. The rest reads the pad (confirm, cancel, the yes/no cursor), plays the menu sounds and runs the
   full-screen fades. The names and order follow Monster Hunter's net/netwk04.c to netwk06.c and net/ncmreq01.c,
   whose code is the same; Outbreak has one more screen part, so its part bits are one higher. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/net_save.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "task.h"
#include "pad.h"
#include "netwk_ext_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "netwk_ext_decls.h"
#include "network_screens_decls.h"

void reset_net_screens(s32 unused);
void Net_work_init_all(void);
void Net_demo_camera_set(void);
void Ncm_spr_kill_all(void);

void Ncm_mssage_disp_req(u8);
void Net_fade_kill(void);
void Net_setBGcolor();
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_D_MENU_set(s8, s8);
s32 read_pad_presses(void);
void play_cursor_sound(void);
s32 is_confirm_pressed(void);
void Ncm_spr_kill(u32);
s32 is_cancel_pressed(void);
void Ncm_spr_kill_all_ex_BG(void);
s32 Net_fade_execute(s16, s32, s16);
int Net_fade_check(void);
#define NETWORK_UP_ONCE BY_GAME(F1_US(0xC7E, 0xE0E), F2_WEST(0xC81, 0xE10))    /* its flag: the network has been brought up */
void Ncm_spr_BG_set(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_MESS_SET(void);
void Ncm_spr_MENU_SET(s8 a, s8 b);

/* The two lists of messages to draw, up to 8 in each: a message's number and its kind. */

void *memset(void *, int, int);

#ifdef VERSION_F2
s16 f2_D_005E3670[16] = {
    0, 0, 0x280, 0x1C0, 0, 0x14, 0x200, 0x1C0, -0x1, -0x1,
};
#else
s16 D_005E4B90[16] = {
    0, 0, 0x280, 0x1C0, 0, 0x14, 0x200, 0x1C0, -0x1, -0x1,
};
#endif

s16 D_005E4BB0[24] = {
    0, 0x14, 0x140, 0x30, 0, 0xA0, 0x100, 0xD0, -0x1, -0x1,
    0x140, 0x14, 0x140, 0x30, 0, 0xD0, 0x100, 0x100, -0x1, -0x1,
};

#ifdef VERSION_F2
u16 f2_D_005E36C0[16] = {
    0xB5, 0xCE, 0x116, 0x24, 0, 0, 0x80, 0x20, 0xFFFF, 0xFFFF,
};

s16 f2_D_005E36E0[32] = {
    0xB4, 0xD0, 0x28, 0x20, 0, 0, 0x20, 0x20, -0x1, -0x1,
    0xDC, 0xD0, 0xC8, 0x20, 0x20, 0, 0x40, 0x20, -0x1, -0x1,
    0x1A4, 0xD0, 0x28, 0x20, 0x40, 0, 0x60, 0x20, -0x1, -0x1,
};
#else
u16 D_005E4BE0[16] = {
    0xB5, 0xCE, 0x116, 0x24, 0, 0, 0x80, 0x20, 0xFFFF, 0xFFFF,
};

s16 D_005E4C00[32] = {
    0xB4, 0xD0, 0x28, 0x20, 0, 0, 0x20, 0x20, -0x1, -0x1,
    0xDC, 0xD0, 0xC8, 0x20, 0x20, 0, 0x40, 0x20, -0x1, -0x1,
    0x1A4, 0xD0, 0x28, 0x20, 0x40, 0, 0x60, 0x20, -0x1, -0x1,
};
#endif

s16 D_005E4C40[32] = {
    0xB4, 0xD0, 0x28, 0x20, 0x60, 0, 0x80, 0x20, -0x1, -0x1,
    0xDC, 0xD0, 0xC8, 0x20, 0x80, 0, 0xA0, 0x20, -0x1, -0x1,
    0x1A4, 0xD0, 0x28, 0x20, 0xA0, 0, 0xC0, 0x20, -0x1, -0x1,
};

#ifdef VERSION_F2
s16 D_005E3760[32] = {
    0, 0x150, 0x50, 0x60, 0, 0x20, 0x40, 0x80, -0x1, -0x1,
    0x50, 0x150, 0x1E0, 0x60, 0x40, 0x20, 0x80, 0x80, -0x1, -0x1,
    0x230, 0x150, 0x50, 0x60, 0x80, 0x20, 0xC0, 0x80, -0x1, -0x1,
};
#else
s16 D_005E4C80[32] = {
    0, 336, 80, 96, 0, 32, 64, 128, -1, -1, 80, 336, 480, 96, 64, 32, 128, 128, -1, -1, 560, 336, 80, 96, 128, 32,
    192, 128, -1, -1, 0, 0,
};
#endif

s16 D_005E4CC0[96] = {
    0, 0, 0x50, 0x40, 0, 0, 0x3F, 0x3F, -0x1, -0x1,
    0x50, 0, 0x1E0, 0x40, 0x40, 0, 0x7F, 0x3F, -0x1, -0x1,
    0x230, 0, 0x50, 0x40, 0x80, 0, 0xBF, 0x3F, -0x1, -0x1,
    0, 0x40, 0x50, 0x140, 0, 0x40, 0x3F, 0x7F, -0x1, -0x1,
    0x50, 0x40, 0x1E0, 0x140, 0x40, 0x40, 0x7F, 0x7F, -0x1, -0x1,
    0x230, 0x40, 0x50, 0x140, 0x80, 0x40, 0xBF, 0x7F, -0x1, -0x1,
    0, 0x180, 0x50, 0x40, 0, 0x80, 0x3F, 0xBF, -0x1, -0x1,
    0x50, 0x180, 0x1E0, 0x40, 0x40, 0x80, 0x7F, 0xBF, -0x1, -0x1,
    0x230, 0x180, 0x50, 0x40, 0x80, 0x80, 0xBF, 0xBF, -0x1, -0x1,
};

s16 D_005E4D80[16] = {
    0xA0, 0x40, 0x140, 0x80, 0, 0, 0xFF, 0x7F, -0x1, -0x1,
};

#ifdef VERSION_F2
s16 D_005E3880[40] = {
    0xA0, 0x156, 0x28, 0x30, 0xC0, 0, 0xE0, 0x30, -0x1, -0x1,
    0xC8, 0x156, 0xF0, 0x30, 0xC0, 0x30, 0xE0, 0x60, -0x1, -0x1,
    0x1B8, 0x156, 0x28, 0x30, 0xE0, 0, 0x100, 0x30, -0x1, -0x1,
    0xB7, 0x156, 0x112, 0x30, 0xE0, 0x30, 0xE8, 0x60, -0x1, -0x1,
};
#else
s16 D_005E4DA0[40] = {
    160, 342, 40, 48, 192, 0, 224, 48, -1, -1, 200, 342, 240, 48, 192, 48, 224, 96, -1, -1, 440, 342, 40, 48, 224, 0,
    256, 48, -1, -1, 183, 342, 274, 48, 224, 48, 232, 96, -1, -1,
};
#endif

s16 D_005E4DF0[16] = {
    0xA0, 0x40, 0x140, 0x80, 0, 0x5A, 0xFF, 0xD9, -0x1, -0x1,
};

#ifdef VERSION_F2
s16 f2_D_005E38F0[24] = {
    0x10A, 0x57, 0x64, 0x5A, 0, 0, 0x64, 0x5A, -0x1, -0x1,
    0x10A, 0x57, 0x64, 0x5A, 0x64, 0, 0xC8, 0x5A, 0xFF, -0x1,
};

s16 D_005E3920[24] = {
    0x154, 0xFC, 0x24, 0x20, 0xC0, 0x60, 0xDF, 0x7F, -0x1, -0x1,
    0x154, 0x128, 0x24, 0x20, 0xE0, 0x60, 0xFF, 0x7F, -0x1, -0x1,
};

s16 f2_D_005E3950[32] = {
    0x50, 0x46, 0x50, 0x30, 0xC0, 0, 0x100, 0x30, -0x1, -0x1,
    0xA0, 0x46, 0x140, 0x30, 0xC0, 0x30, 0x100, 0x60, -0x1, -0x1,
    0x1E0, 0x46, 0x50, 0x30, 0xC0, 0x60, 0x100, 0x90, -0x1, -0x1,
};
#else
s16 D_005E4E10[24] = {
    0x10A, 0x57, 0x64, 0x5A, 0, 0, 0x64, 0x5A, -0x1, -0x1,
    0x10A, 0x57, 0x64, 0x5A, 0x64, 0, 0xC8, 0x5A, 0xFF, -0x1,
};

s16 D_005E4E40[24] = {
    340, 252, 36, 32, 192, 96, 223, 127, -1, -1, 340, 296, 36, 32, 224, 96, 255, 127, -1, -1, 0, 0, 0, 0,
};

s16 D_005E4E70[32] = {
    80, 70, 80, 48, 192, 0, 256, 48, -1, -1, 160, 70, 320, 48, 192, 48, 256, 96, -1, -1, 480, 70, 80, 48, 192, 96,
    256, 144, -1, -1, 0, 0,
};
#endif

s16 D_005E4EB0[32] = {
    0x78, 0x12C, 0x28, 0x20, 0, 0x80, 0x1F, 0x9F, -0x1, -0x1,
    0xA0, 0x12C, 0x140, 0x20, 0x20, 0x80, 0x3F, 0x9F, -0x1, -0x1,
    0x1E0, 0x12C, 0x28, 0x20, 0x40, 0x80, 0x5F, 0x9F, -0x1, -0x1,
};

#ifdef VERSION_F2
s16 f2_D_005E39D0[16] = {
    0x29, 0x9C, 0x230, 0x30, 0xE8, 0x30, 0xF0, 0x60, -0x1, -0x1,
};
#else
s16 D_005E4EF0[16] = {
    41, 156, 560, 48, 232, 48, 240, 96, -1, -1, 0, 0, 0, 0, 0, 0,
};
#endif

s16 D_005E4F10[96] = {
    0x8A, 0x50, 0x50, 0x40, 0x160, 0x140, 0x19F, 0x17F, -0x1, -0x1,
    0xDA, 0x50, 0xCC, 0x40, 0x1A0, 0x140, 0x1BF, 0x17F, -0x1, -0x1,
    0x1A6, 0x50, 0x50, 0x40, 0x1C0, 0x140, 0x1FF, 0x17F, -0x1, -0x1,
    0x8A, 0x90, 0x50, 0x20, 0x160, 0x180, 0x19F, 0x19F, -0x1, -0x1,
    0xDA, 0x90, 0xCC, 0x20, 0x1A0, 0x180, 0x1BF, 0x19F, -0x1, -0x1,
    0x1A6, 0x90, 0x50, 0x20, 0x1C0, 0x180, 0x1FF, 0x19F, -0x1, -0x1,
    0x8A, 0xB0, 0x50, 0x40, 0x160, 0x1A0, 0x19F, 0x1DF, -0x1, -0x1,
    0xDA, 0xB0, 0xCC, 0x40, 0x1A0, 0x1A0, 0x1BF, 0x1DF, -0x1, -0x1,
    0x1A6, 0xB0, 0x50, 0x40, 0x1C0, 0x1A0, 0x1FF, 0x1DF, -0x1, -0x1,
};

#ifdef VERSION_F2
s16 f2_D_005E3AB0[32] = {
    0, 0, 0x280, 0x140, 0, 0, 0x1FF, 0x13F, -0x1, -0x1,
    0x8C, 0x143, 0x3C, 0x40, 0, 0x140, 0x2F, 0x17F, -0x1, -0x1,
    0x1A4, 0x143, 0x78, 0x40, 0x30, 0x140, 0x8F, 0x17F, -0x1, -0x1,
};
#else
s16 D_005E4FD0[32] = {
    0, 0, 0x280, 0x140, 0, 0, 0x1FF, 0x13F, -0x1, -0x1,
    0x8C, 0x143, 0x3C, 0x40, 0, 0x140, 0x2F, 0x17F, -0x1, -0x1,
    0x1A4, 0x143, 0x78, 0x40, 0x30, 0x140, 0x8F, 0x17F, -0x1, -0x1,
};
#endif

s16 D_005E5010[16] = {
    0x64, 0x4A, 0x1B8, 0x28, 0, 0x180, 0x15F, 0x1A7, -0x1, -0x1,
};

s16 D_005E5030[32] = {
    0xB4, 0x108, 0x28, 0x20, 0, 0x80, 0x1F, 0x9F, -0x1, -0x1,
    0xDC, 0x108, 0xC8, 0x20, 0x20, 0x80, 0x3F, 0x9F, -0x1, -0x1,
    0x1A4, 0x108, 0x28, 0x20, 0x40, 0x80, 0x5F, 0x9F, -0x1, -0x1,
};

s16 D_005E5070[16] = {
    0x4E, 0xF2, 0x64, 0x5A, 0, 0, 0x64, 0x5A, -0x1, -0x1,
};

#ifdef VERSION_F2
s32 D_005E3B70[3][4] = {
    { 0xB4, 0xDC, 0x1A4, 0xC8 },
    { 0xA0, 0xC8, 0x1B8, 0xF0 },
    { 0xDC, 0x104, 0x17C, 0x78 },
};

s16 D_005E3BA0[3][4] = {
    { 0, 0x40, 0x140, 0x180 },
    { 0x40, 0x80, 0xC0, 0x140 },
    { 0x80, 0xC0, 0x40, 0x100 },
};

s16 D_005E3BB8[3][2] = {
    { 0xB5, 0x116 },
    { 0x9D, 0x146 },
    { 0xE6, 0xB4 },
};
#else
s32 D_005E5090[3][4] = {
    { 0xB4, 0xDC, 0x1A4, 0xC8 },
    { 0xA0, 0xC8, 0x1B8, 0xF0 },
    { 0xDC, 0x104, 0x17C, 0x78 },
};

s16 D_005E50C0[3][4] = {
    { 0, 0x40, 0x140, 0x180 },
    { 0x40, 0x80, 0xC0, 0x140 },
    { 0x80, 0xC0, 0x40, 0x100 },
};

s16 D_005E50D8[3][2] = {
    { 0xB5, 0x116 },
    { 0x9D, 0x146 },
    { 0xE6, 0xB4 },
};

char D_005F4B80[16] = "%s";
#endif

/* Once the network screens are set up, stops drawing all their parts and returns 1; returns 2 before that.
   File 1 JP/US + File 2 only.
   Both games. */
s32 close_net_screens_when_ready(void) {
    if (!(gNetReadyFlag[0] & 1)) {
        return 2;
    }
    reset_net_screens(0);
    Net_work_init_all();
    Net_demo_camera_set();
    gNetCommonFlags[0] = 0;
    D_0023C0CC = 0;
    return 1;
}

/* 1 once the screens are ready, 2 before that.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Net_ReadyFlagGet(void) {
    return (gNetReadyFlag[0] & 1) == 0 ? 2 : 1;
}

#ifdef VERSION_F1
/* The network screens' four-item menu; the third item is closed until the network has been brought up once. Each of
   the first three shows a notice and is returned, unless its connection kind is the one already loaded
   (LoadedDeviceType), which shows a message and stays in the menu. The fourth edits the name kept in the settings work
   (D_0023B618) with the soft keyboard and offers to save it to the memory card. Returns the chosen item plus one, -1
   on cancel, 0 while the menu is open.
   File 1 JP/US only.
   File 1 only. */
s32 NetMenu_ChooseConnection(void) {
    u8 *settings = CNFile;
    s32 r = 0;
    s32 pad;

    switch (net_common_w.step) {
    case 0:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
            Net_setBGcolor(0);
            Net_fade_kill();
            net_common_w.parts = 0;
        }
        break;
    case 1:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.unk10 = 0;
            net_common_w.timer = 0xA;
            net_common_w.cursor = 0;
            net_common_w.step++;
            Ncm_spr_BG_set();
            Ncm_spr_TITLE_set();
            Ncm_spr_MESS_SET();
            Ncm_spr_MENU_SET(1, 0);
            set_unused_net_part();
            if (net_common_w.unk11 != 0) {
                Net_fade_execute(0, 0xA, 0);
            }
            empty_network_screen_step();
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 2) {
                play_cursor_sound();
                net_common_w.cursor++;
                net_common_w.cursor %= 4;
                if (net_common_w.cursor == 2 && (s8)settings[NETWORK_UP_ONCE] == 0) {
                    net_common_w.cursor++;
                    net_common_w.cursor %= 4;
                }
            } else if (pad & 1) {
                play_cursor_sound();
                net_common_w.cursor += 3;
                net_common_w.cursor %= 4;
                if (net_common_w.cursor == 2 && (s8)settings[NETWORK_UP_ONCE] == 0) {
                    net_common_w.cursor += 3;
                    net_common_w.cursor %= 4;
                }
            }
            Ncm_mssage_disp_req(net_common_w.cursor + 0x29);
            if (is_confirm_pressed() != 0) {
                gBrowserKeepAccount = 0;
                Ncm_spr_kill(0x200);
                switch (net_common_w.cursor) {
                case 0:
                    if (LoadedDeviceType == 2) {
                        net_common_w.sub = 0;
                        net_common_w.step = 0xA;
                        Ncm_spr_set_diarog_s();
                        net_common_w.unkA = 0;
                        net_common_w.wait = 0x5A;
                        net_common_w.timer = 0x1E;
                        break;
                    }
                    goto notice;
                case 1:
                    if (LoadedDeviceType == 1) {
                        net_common_w.sub = 0;
                        net_common_w.step = 0xA;
                        Ncm_spr_set_diarog_s();
                        net_common_w.wait = 0x5A;
                        net_common_w.timer = 0x1E;
                        net_common_w.unkA = 1;
                        break;
                    }
                notice:
                    net_common_w.sub = 0;
                    net_common_w.step++;
                    Ncm_spr_set_diarog_s();
                    net_common_w.wait = 0x5A;
                    net_common_w.timer = 0x1E;
                    break;
                case 2:
                    if ((s8)settings[NETWORK_UP_ONCE] == 1) {
                        if (LoadedDeviceType == 2) {
                            net_common_w.sub = 0;
                            net_common_w.step = 0xA;
                            Ncm_spr_set_diarog_s();
                            net_common_w.unkA = 0;
                            net_common_w.wait = 0x5A;
                            net_common_w.timer = 0x1E;
                            break;
                        }
                    } else if (LoadedDeviceType == 1) {
                        net_common_w.sub = 0;
                        net_common_w.step = 0xA;
                        Ncm_spr_set_diarog_s();
                        net_common_w.wait = 0x5A;
                        net_common_w.timer = 0x1E;
                        net_common_w.unkA = 1;
                        break;
                    }
                    net_common_w.sub = 0;
                    net_common_w.step++;
                    Ncm_spr_set_diarog_s();
                    net_common_w.wait = 0x5A;
                    net_common_w.timer = 0x1E;
                    break;
                case 3:
                    net_common_w.step = 0x14;
                    net_common_w.timer = 0xA;
                    memset(net_common_w.unk64, 0, 0x15);
                    memcpy(net_common_w.unk64, D_0023B618->unk88, 0x80);
                    break;
                }
            } else if (is_cancel_pressed() != 0) {
                net_common_w.step = 0x1E;
                Net_fade_execute(0, 0x14, 1);
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.wait == 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
            Ncm_spr_kill(0x80);
            Ncm_spr_kill(0x100);
        } else {
            switch (net_common_w.cursor) {
            case 0:
                Ncm_mssage_disp_req(0x11);
                break;
            case 1:
                Ncm_mssage_disp_req(0x1C);
                break;
            case 2:
                if ((s8)settings[NETWORK_UP_ONCE] == 1) {
                    Ncm_mssage_disp_req(0x11);
                } else {
                    Ncm_mssage_disp_req(0x1C);
                }
                break;
            }
            if (net_common_w.timer == 0) {
                if (is_confirm_pressed() != 0) {
                    net_common_w.step++;
                    Ncm_spr_kill(0x400);
                    Ncm_spr_kill(0x80);
                    Ncm_spr_kill(0x100);
                } else {
                    Ncm_menu_disp_req(0);
                }
            } else {
                net_common_w.timer--;
                Ncm_menu_disp_req(0);
            }
        }
        break;
    case 4:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill(0x20);
    case 5:
        r = net_common_w.cursor + 1;
        break;
    case 0xA:
        Ncm_mssage_disp_req(0x35);
        if (net_common_w.unkA == 0) {
            Ncm_mssage_disp_req(0x12);
        } else {
            Ncm_mssage_disp_req(0x1D);
        }
        if (net_common_w.timer == 0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.step = 2;
                Ncm_spr_kill(0x400);
                open_first_window();
            } else {
                Ncm_menu_disp_req(0);
            }
        } else {
            net_common_w.timer--;
            Ncm_menu_disp_req(0);
        }
        break;
    case 0x14:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (net_common_w.timer == 0) {
            pad = func_0058E1E0();
            if (pad != 0) {
                if (pad != -1) {
                    net_common_w.step++;
                    net_common_w.timer = 0xA;
                    net_common_w.unkA = 1;
                    memset(D_0068C5A0, 0, 0x28);
                    sprintf(D_0068C5A0, D_005F4B80, 0);
                    Chat_CanSend(D_0068C5A0);
                    memset(net_common_w.unk64, 0, 0x15);
                    sprintf(net_common_w.unk64, D_005F4B80, D_0068C5A0);
                    Ncm_spr_set_diarog_m();
                    Ncm_spr_D_MENU_set(0xC, 0);
                } else {
                    net_common_w.step = 2;
                    open_first_window();
                }
                func_0058E1F0();
            }
        } else if (--net_common_w.timer == 0) {
            func_0058E200(0x4C, 0x12A, net_common_w.unk64, 0x14, 2);
        }
        break;
    case 0x15:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(NET_MSG(0x6C));
        queue_net_item_kind2(7);
        Ncm_menu_disp_req(0xC);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 1) {
                if (net_common_w.unkA != 0) {
                    play_cursor_sound();
                    net_common_w.unkA--;
                }
            } else if ((pad & 2) && net_common_w.unkA != 2) {
                play_cursor_sound();
                net_common_w.unkA++;
            }
            net_common_w.unkA %= 3;
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x400);
                switch (net_common_w.unkA) {
                case 0:
                    if (net_common_w.unk64[0] == 0) {
                        net_common_w.step = 0x19;
                        net_common_w.timer = 0xA;
                    } else {
                        net_common_w.timer = 0xA;
                        net_common_w.step++;
                        memset(D_0023B618->unk88, 0, 0x80);
                        memcpy(D_0023B618->unk88, net_common_w.unk64, strlen(net_common_w.unk64));
                    }
                    break;
                case 1:
                    net_common_w.step = 0x14;
                    net_common_w.timer = 0xA;
                    break;
                case 2:
                    net_common_w.step = 2;
                    open_first_window();
                    break;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                Ncm_spr_kill(0x400);
                net_common_w.step = 2;
                open_first_window();
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x16:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            net_common_w.timer = 0xA;
            Ncm_spr_set_diarog_m();
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x17:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(NET_MSG(0x74));
        Ncm_menu_disp_req(4);
        if (net_common_w.timer == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.sub = 0;
                net_common_w.unk3 = 0;
                net_common_w.timer = 0;
                net_common_w.step++;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                break;
            case -1:
                net_common_w.step = 2;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                if (is_confirm_pressed() != 0) {
                    Ncm_spr_kill(0x200000);
                } else {
                    Ncm_spr_kill2(0x200000);
                }
                Ncm_spr_kill(0x400);
                open_first_window();
                break;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 0x18:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        switch (NetFile_SaveToCard()) {
        case 1:
            Ncm_spr_kill(0x400);
            net_common_w.timer = 0;
            net_common_w.step = 2;
            open_first_window();
            break;
        case -1:
            Ncm_spr_kill(0x400);
            net_common_w.timer = 0;
            net_common_w.step = 2;
            open_first_window();
            break;
        }
        break;
    case 0x19:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            net_common_w.timer = 0x96;
            Ncm_spr_set_diarog_m();
        }
        break;
    case 0x1A:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(NET_MSG(0x77));
        if (net_common_w.timer == 0) {
            Ncm_spr_kill(0x400);
            net_common_w.step = 0x14;
            net_common_w.timer = 0xA;
            memset(net_common_w.unk64, 0, 0x15);
            memcpy(net_common_w.unk64, D_0023B618->unk88, strlen(D_0023B618->unk88));
        } else if (--net_common_w.timer < 0x78 && is_confirm_pressed() != 0) {
            Ncm_spr_kill(0x400);
            net_common_w.step = 0x14;
            net_common_w.timer = 0xA;
            memset(net_common_w.unk64, 0, 0x15);
            memcpy(net_common_w.unk64, D_0023B618->unk88, strlen(D_0023B618->unk88));
        }
        break;
    case 0x1E:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 0x1F:
        r = -1;
        break;
    }
    return r;
}
#endif

/* The network screens' three-item menu: the cursor skips the items that are closed (the second until the network has
   been brought up once, the third until an account login is saved). Returns the chosen item plus one, -1 on cancel,
   0 while the menu is open.
   File 1 JP/US + File 2 only.
   Both games. */
s32 NetMenu_Run(void) {
    u8 *settings = CNFile;
    s32 r = 0;
    s32 pad;
    s32 cursor;

    switch (net_common_w.step) {
    case 0:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.unk10 = 0;
            net_common_w.step++;
            Net_fade_kill();
            Net_setBGcolor(0);
        }
        break;
    case 1:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.step++;
            net_common_w.timer = 0xA;
            Ncm_spr_BG_set();
            Ncm_spr_TITLE_set();
            Ncm_spr_MESS_SET();
            Ncm_spr_MENU_SET(2, 0);
            empty_network_screen_step();
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x36);
        Ncm_menu_disp_req(1);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 2) {
                cursor = net_common_w.cursor;
                for (;;) {
                    cursor++;
                    switch (cursor) {
                    case 1:
                        if ((s8)settings[NETWORK_UP_ONCE] == 0) {
                            continue;
                        }
                        play_cursor_sound();
                        net_common_w.cursor = cursor;
                        break;
                    case 2:
                        if ((s8)settings[F1_US(0x960, 0xAF0)] == 0) {     /* the saved login */
                            continue;
                        }
                        play_cursor_sound();
                        net_common_w.cursor = cursor;
                        break;
                    }
                    break;
                }
            } else if (pad & 1) {
                cursor = net_common_w.cursor;
                for (;;) {
                    cursor--;
                    switch (cursor) {
                    case 0:
                        play_cursor_sound();
                        net_common_w.cursor = cursor;
                        break;
                    case 1:
                        if ((s8)settings[NETWORK_UP_ONCE] == 0) {
                            continue;
                        }
                        play_cursor_sound();
                        net_common_w.cursor = cursor;
                        break;
                    }
                    break;
                }
            }
            Ncm_mssage_disp_req(net_common_w.cursor + 0x2D);
            if (is_confirm_pressed() != 0) {
#ifdef VERSION_F1_US    /* US File 1 fades the music out unless the third entry is chosen */
                if (net_common_w.cursor != 2) {
                    configure_stream_channel_level_ramp(0, 0, 0xA);
                }
#endif
                gBrowserKeepAccount = 0;
                Ncm_spr_kill(0x200);
                Ncm_spr_kill(2);
                Ncm_spr_kill(4);
                switch (net_common_w.cursor) {
                case 0:
                case 1:
                case 2:
                    net_common_w.step++;
                    break;
                }
            } else if (is_cancel_pressed() != 0) {
                net_common_w.step = 0x1E;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        net_common_w.step++;
    case 4:
        r = net_common_w.cursor + 1;
        Ncm_spr_kill(0x80);
        Ncm_spr_kill(0x100);
        break;
    case 5:
        net_common_w.step++;
        Ncm_spr_kill(0x80);
        Ncm_spr_kill(0x100);
    case 6:
        r = -1;
        break;
    case 0x1E:
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 0x1F:
        r = -1;
        break;
    }
    return r;
}

/* Asks whether to erase the saved account login, the cursor on no. On yes it clears the login id and password in the
   settings and saves them (putting them back if the save fails), then shows the done message for up to 90 frames.
   Returns 1 once erased, -1 on no, cancel or a failed save, 0 while working. File 2 has one more step (0x14), the
   done message again, that nothing here leads to.
   File 1 JP/US + File 2 only.
   Both games. */
s32 NetMenu_EraseLogin(void) {
    u8 *settings = CNFile;
    s32 r = 0;
    s32 pad;

    switch (net_common_w.step) {
    case 0:
        Ncm_spr_TITLE_set();
        Ncm_mssage_disp_req(0x36);
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
            Net_fade_kill();
        }
        break;
    case 1:
        if (Net_ReadyFlagGet() != 0) {
            Ncm_mssage_disp_req(0x36);
            net_common_w.step++;
            net_common_w.timer = 0xA;
            net_common_w.unkA = 1;
            Ncm_spr_set_diarog_m();
            Ncm_spr_D_MENU_set(4, 2);
            empty_network_screen_step();
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x36);
        Ncm_mssage_disp_req(0x17);
        Ncm_mssage_disp_req(0x18);
        Ncm_mssage_disp_req(0x19);
        queue_net_item_kind2(1);
        queue_net_item_kind2(2);
        Ncm_menu_disp_req(5);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 1) {
                if (net_common_w.unkA != 0) {
                    play_cursor_sound();
                    net_common_w.unkA = 0;
                }
            } else if ((pad & 2) && net_common_w.unkA != 1) {
                play_cursor_sound();
                net_common_w.unkA = 1;
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    net_common_w.step++;
                } else {
                    net_common_w.step = 0x64;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                Ncm_spr_kill(2);
                net_common_w.step = 0x64;
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x36);
        Net_McWorkInit();
#ifdef VERSION_F1_US    /* US File 1 keeps one 0x10-byte login at 0xAF0 and no password */
        memcpy(keep_mmbb_id, settings + 0xAF0, 0xB);
        memset(settings + 0xAF0, 0, 0x10);
#else
        memcpy(keep_mmbb_id, settings + 0x960, 0xB);
        memcpy(keep_mmbb_password, settings + 0x96B, 9);
        memset(settings + 0x960, 0, 0xB);
        memset(settings + 0x96B, 0, 9);
#endif
        memset(gLobbyRecord, 0, BY_GAME(F1_US(0x9C, 0xA0), 0xA4));
        net_common_w.sub = 0;
        net_common_w.step++;
        Ncm_spr_set_diarog_m();
        break;
    case 4:
        Ncm_mssage_disp_req(0x36);
        switch (SaveNetFile()) {
        case 0:
            break;
        case 1:
            net_common_w.step++;
            Ncm_spr_set_diarog_s();
            net_common_w.timer = 0x5A;
            break;
        case -1:
            net_common_w.step = 0x64;
#ifdef VERSION_F1_US
            memcpy(settings + 0xAF0, keep_mmbb_id, 0x10);
#else
            memcpy(settings + 0x960, keep_mmbb_id, 0xB);
            memcpy(settings + 0x96B, keep_mmbb_password, 9);
#endif
            break;
        }
        break;
    case 5:
        Ncm_mssage_disp_req(0x36);
        Ncm_mssage_disp_req(0x1A);
        if (--net_common_w.timer <= 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
        } else if (net_common_w.timer < 0x3C && is_confirm_pressed() != 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
        }
        break;
    case 6:
        r = 1;
        break;
#ifdef VERSION_F2
    case 0x14:
        Ncm_mssage_disp_req(0x36);
        Ncm_mssage_disp_req(0x1A);
        if (--net_common_w.timer <= 0) {
            net_common_w.step = 6;
            Ncm_spr_kill(0x400);
        } else if (net_common_w.timer < 0x3C && is_confirm_pressed() != 0) {
            net_common_w.step = 6;
            Ncm_spr_kill(0x400);
        }
        break;
#endif
    case 0x64:
        net_common_w.step++;
    case 0x65:
        r = -1;
        break;
    }
    return r;
}

/* The join screen's yes or no question: opens the dialog once the screens are ready, with the cursor on no, moves it
   with up and down, and fades the screen out on yes. Returns 1 for yes, -1 for no or cancel, 0 while the dialog is
   open.
   File 1 JP/US + File 2 only.
   Both games. */
s32 run_join_yes_no(void) {
    s32 r = 0;
    s32 pad;

    switch (net_common_w.step) {
    case 0:
        Ncm_mssage_disp_req(0x36);
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
            Net_fade_kill();
            Net_setBGcolor(0);
        }
        break;
    case 1:
        Ncm_mssage_disp_req(0x36);
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.step++;
            net_common_w.timer = 0xA;
            net_common_w.cursor = 1;
            Ncm_spr_set_diarog_b();
            Ncm_spr_D_MENU_set(3, 2);
            empty_network_screen_step();
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x13);
        Ncm_mssage_disp_req(0x14);
        Ncm_mssage_disp_req(0x16);
        Ncm_mssage_disp_req(0x15);
        if (net_common_w.timer == 0) {
            pad = read_pad_presses();
            if (pad & 2) {
                if (net_common_w.cursor != 1) {
                    play_cursor_sound();
                    net_common_w.cursor = 1;
                }
            } else if ((pad & 1) && net_common_w.cursor != 0) {
                play_cursor_sound();
                net_common_w.cursor = 0;
            }
            if (is_confirm_pressed() != 0) {
                net_common_w.step++;
                net_common_w.wait = 0xF;
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
            } else if (is_cancel_pressed() != 0) {
                net_common_w.step = 6;
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
            }
        } else {
            net_common_w.timer--;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x13);
        Ncm_mssage_disp_req(0x14);
        Ncm_mssage_disp_req(0x16);
        if (--net_common_w.wait <= 0) {
            if (net_common_w.cursor == 0) {
                Ncm_spr_kill_all_ex_BG();
                net_common_w.step++;
                configure_stream_channel_level_ramp(0, 0, 0xA);
                Net_fade_execute(0, 0x14, 1);
            } else {
                Ncm_spr_kill(0x400);
                net_common_w.step = 6;
            }
        }
        break;
    case 4:
        if (Net_fade_check() != 0) {
            break;
        }
        stop_three_stream_channels();
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 5:
        r = 1;
        break;
    case 6:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
    case 7:
        r = -1;
        break;
    }
    return r;
}

/* Brings up the network before its screens. The first time, it runs the DNAS disc check with its screen and fades;
   once the network has been up, it skips the check. Returns 1 when done.
   File 1 JP/US + File 2 only.
   Both games. */
s32 run_network_start_steps(void) {
    u8 *settings = CNFile;
    s32 done = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        if ((s8)settings[NETWORK_UP_ONCE] == 1 && gNetcnfSessionOpen[0] == 0) {
            gNetCommonStep[0] = 6;
            break;
        }
        settings[NETWORK_UP_ONCE] = 1;
        gNetCommonStep[0]++;
        /* fallthrough */
    case 1:
        if (close_net_screens_when_ready() != 0) {
            gNetCommonCursor[0] = 0;
            gNetCommonStep[0]++;
            Net_setBGcolor(0);
            Net_fade_kill();
        }
        break;
    case 2:
        if (Net_ReadyFlagGet() != 0) {
            gNetCommonStep[0]++;
            gNetCommonTimer[0] = 10;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Net_fade_execute(0, 0x14, 0);
            gNetCommonSub[0] = 0;
        }
        break;
    case 3:
        gNetCommonStep[0]++;
        break;
    case 4:
        gNetCommonStep[0]++;
        break;
    case 5:
        switch (SaveNetFile()) {
        case 0:
            break;
        case 1:
            gNetcnfSessionOpen[0] = 0;
            /* fallthrough */
        case -1:
            gNetCommonStep[0]++;
            Net_fade_execute(0, 0x14, 1);
            break;
        }
        break;
    case 6:
        if (Net_fade_check() != 0) {
            break;
        }
        gNetCommonStep[0]++;
        Ncm_spr_kill_all();
        /* fallthrough */
    case 7:
        done = 1;
        break;
    }
    return done;
}

/* Clears two steps of the network screens and marks the screens as ready.
   File 1 JP/US + File 2 only.
   Both games. */
#ifdef VERSION_F1_US
void set_active_font_render_flag(s32);
void set_active_font_no_shadow(s32);
#endif
void ms_net_patch_set_init(void) {
    D_0068C749[0] = 0;
    D_0068C74A[0] = 0;
    gNetReadyFlag[0] = 1;
#ifdef VERSION_F1_US
    load_font_and_start_text_list(7);
    set_active_font_render_flag(0);
    set_active_font_no_shadow(1);
#endif
}

#ifdef VERSION_F2
/* File 2's update patch steps at the network start (Monster Hunter's ms_net_patch_set), one a frame: asks whether to
   look for a patch, loads the DNAS installer, downloads the patch through the main program's three patch pointers
   (the patch, its work copy 0x8000 bytes on, its record 0x8000 after that), saves it to the memory card and applies
   it; each failure shows its message. The result is 0 while it runs, 1 or -1 once the pointers are back on the
   built-in patch.
   File 2 only. */
// src: MH1 ms_net_patch_set (mh1-xbox, MIT), as File 1's
s32 ms_net_patch_set(void) {
    s32 r;
    s32 result;
    UpdatePatchRecord *info;

    info = (UpdatePatchRecord *)gCurrentUpdatePatchInfo[0];
    result = 0;
    switch (net_common_w.unk158[1]) {
    case 0:
        switch (net_common_w.unk158[2]) {
        case 0:
            net_common_w.unk158[2]++;
            net_common_w.unk15 = 0;
            net_common_w.message = 0;
            net_common_w.unk80 = 0;
            reset_net_screens(0);
            Net_work_init_all();
            Net_setBGcolor(0);
            Net_fade_kill();
            break;
        case 1:
            if (close_net_screens_when_ready() != 0) {
                net_common_w.unk158[2]++;
            }
            break;
        case 2:
            if (Net_ReadyFlagGet() != 0) {
                net_common_w.unk158[1]++;
                net_common_w.unk158[2] = 0;
                Ncm_spr_BG_set();
                Ncm_spr_set_diarog_b();
                net_common_w.unkA = 1;
                Ncm_spr_D_MENU_set(0xB, 2);
                net_common_w.timer = 0xA;
            }
            break;
        }
        break;
    case 1:
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.timer = 0xE10;
            net_common_w.unkA = 1;
            net_common_w.unk158[3] = 0;
            net_common_w.sub = 0;
            net_common_w.unk158[1]++;
            net_common_w.unk3 = 0;
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    net_common_w.unkA = 0;
                    play_cursor_sound();
                }
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                    Ncm_spr_kill_all_ex_BG();
                } else {
                    net_common_w.unk158[1] = 0x32;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x32;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 3:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_set_diarog_b();
            Net_ScreensStartStop(1);
        }
        break;
    case 4:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.wait = 0x18;
            net_common_w.unk15 = 1;
            net_common_w.unk158[3] = 0;
            net_common_w.timer = 0;
            net_common_w.unkA = 0;
            net_common_w.unk80 = 0;
            Ncm_spr_DNAS_set();
            Ncm_spr_PRG_BAR_set();
        }
        break;
    case 5:
        if (--net_common_w.wait <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.wait = 0;
        }
        break;
    case 6:
        if (count_held_button(&net_common_w.unkA) != 0) {
            net_common_w.wait = 0x1F;
        }
        r = InetDNAS2ConnectInstall((s8 *)&net_common_w.unk158[3], &net_common_w.wait, &net_common_w.timer);
        if (r < 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 0x22;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[3] = 0;
            net_common_w.timer = 0;
            net_common_w.unk80 = InetDNAS2ConnectGetError();
        } else if (r > 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 0x14;
            net_common_w.unk158[3] = 0;
            net_common_w.wait = 0;
            *(s32 *)net_common_w.unk84 = D_006357C8[0];
            gCurrentUpdatePatch[0] = gOptionsWorkMemory[0];
            gCurrentUpdatePatchWork[0] = gCurrentUpdatePatch[0] + 0x8000;
            gCurrentUpdatePatchInfo[0] = gCurrentUpdatePatchWork[0] + 0x8000;
            memcpy((void *)gCurrentUpdatePatch[0], D_00672AB0, 0x8000);
        }
        break;
    case 0x14:
        Net_ScreensStartStop(2);
        net_common_w.unk158[1]++;
        net_common_w.unk158[2] = 0;
        break;
    case 0x15:
        r = InetDNAS2ConnectNetStart((s8 *)&net_common_w.unk158[3], &net_common_w.wait,
                gCurrentUpdatePatch[0], *(s32 *)net_common_w.unk84, 0x8000);
        if (0 < r) {
            net_common_w.timer = r;
            net_common_w.unk158[1] = 0x16;
            net_common_w.wait = 0x72;
            net_common_w.unk15 = 3;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            info->size = r;
        } else if (r < 0) {
            net_common_w.timer = 0;
            net_common_w.unk158[1] = 0x22;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.unk80 = InetDNAS2ConnectGetError();
        }
        break;
    case 0x16:
        if (--net_common_w.wait <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        } else if (net_common_w.wait < 0x3D && is_confirm_pressed() != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x17:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.sub = 0;
            net_common_w.unk3 = 0;
            Ncm_spr_set_diarog_b();
            strncpy(info->id, D_006357CC, 0xA);
            strncpy(info->unkA, D_006357DC, 4);
            Card_SetUpScreenF2(4, 1);
        }
        break;
    case 0x18:
        if (SaveScreen_RunF2(0x18) == 0) {
            result = McActResult();
            if (result == 0) {
                memcpy(gUpdatePatch, (void *)gCurrentUpdatePatch[0], 0x8000);
                memset(gUpdatePatchInfo, 0, 0x40);
                memcpy(gUpdatePatchInfo, (void *)gCurrentUpdatePatchInfo[0], 0x18);
                gCurrentUpdatePatch[0] = (s32)gUpdatePatch;
                gCurrentUpdatePatchWork[0] = (s32)gUpdatePatchWork;
                gCurrentUpdatePatchInfo[0] = (s32)gUpdatePatchInfo;
                memcpy((void *)gCurrentUpdatePatchWork[0], (void *)gCurrentUpdatePatch[0], 0x8000);
                net_common_w.unk158[3] = 0;
                net_common_w.unk158[1] = 0x46;
                *(s32 *)net_common_w.unk84 = info->size;
                net_common_w.unk15 = 1;
                net_common_w.wait = 0;
                net_common_w.unk80 = 0;
            } else {
                net_common_w.unk158[1] = 0x19;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x19:
        if (--net_common_w.timer <= 0) {
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_D_MENU_set(0xB, 2);
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 1;
            net_common_w.timer = 0xA;
            net_common_w.unkA = 1;
        }
        break;
    case 0x22:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk15 = 3;
            net_common_w.timer = 0x2D;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 0x23:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x24:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 5;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 0x25:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x13B;
            net_common_w.wait = 0xD2;
        }
        break;
    case 0x26:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
            net_common_w.unkA = 0;
            Ncm_spr_kill(0x04000000);
        } else if (net_common_w.timer <= net_common_w.wait && is_confirm_pressed() != 0) {
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x04000000);
        }
        break;
    case 0x32:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xF;
            net_common_w.unkA = 1;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x33:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xE10;
        }
        break;
    case 0x34:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            r = read_pad_presses();
            if (r & 1 && net_common_w.unkA != 0) {
                net_common_w.unkA = 0;
                play_cursor_sound();
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            } else if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    Ncm_spr_kill(0x400);
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                } else {
                    net_common_w.unk158[1] = 0x37;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x37;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x35:
        if (--net_common_w.timer <= 0) {
            Ncm_spr_kill_all();
            memset(D_00672AB0, 0, 0x8000);
            gCurrentUpdatePatch[0] = (s32)gUpdatePatch;
            gCurrentUpdatePatchWork[0] = (s32)gUpdatePatchWork;
            gCurrentUpdatePatchInfo[0] = (s32)gUpdatePatchInfo;
            result = -1;
        }
        break;
    case 0x36:
        gCurrentUpdatePatch[0] = (s32)gUpdatePatch;
        gCurrentUpdatePatchWork[0] = (s32)gUpdatePatchWork;
        gCurrentUpdatePatchInfo[0] = (s32)gUpdatePatchInfo;
        result = -1;
        break;
    case 0x37:
        if (--net_common_w.timer <= 0) {
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_D_MENU_set(0xB, 2);
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 1;
            net_common_w.timer = 0xA;
            net_common_w.unkA = 1;
        }
        break;
    case 0x46:
        r = func_006AF1D0((s8 *)&net_common_w.unk158[3], &net_common_w.wait,
                gCurrentUpdatePatchWork[0], *(s32 *)net_common_w.unk84, 0x8000);
        if (0 < r) {
            memcpy(D_002F87F0, info->id, 0xA);
            apply_overlay_patch(0);
            apply_overlay_patch(4);
            if (is_overlay_loaded(9, 1) != 0) {
                apply_overlay_patch(0xA);
            } else if (is_overlay_loaded(8, 1) != 0) {
                apply_overlay_patch(9);
            }
            net_common_w.unk158[2] = 0;
            net_common_w.timer = 0x18;
            net_common_w.unk15 = 3;
            net_common_w.unk158[3] = 0;
            net_common_w.unk158[1]++;
            net_common_w.wait = 0;
        } else if (r < 0) {
            net_common_w.timer = 0;
            net_common_w.unk158[1] = 0x22;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.unk80 = InetDNAS2ConnectGetError();
        }
        break;
    case 0x47:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            Net_fade_execute(0, 0x14, 1);
        }
        break;
    case 0x48:
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_kill_all();
        }
        break;
    case 0x49:
        gCurrentUpdatePatch[0] = (s32)gUpdatePatch;
        gCurrentUpdatePatchWork[0] = (s32)gUpdatePatchWork;
        gCurrentUpdatePatchInfo[0] = (s32)gUpdatePatchInfo;
        result = 1;
        break;
    }
    return result;
}
#else
/* The update patch's steps at the network start, one a frame (Monster Hunter's ms_net_patch_set): loads the settings
   file, compares its patch record with the one in memory, runs the DNAS check, downloads the patch with the DNAS
   program's functions and applies it, saves the new record to the memory card, and shows each failure's message
   until a button or its time ends. Returns what its last steps leave in the result: 0 while it runs. The step, the
   sub-step and the DNAS step are the work's unk158[1], [2] and [3].
   File 1 JP/US only.
   File 1 only. */
// src: MH1 ms_net_patch_set (mh1-xbox, MIT), by its place after ms_net_patch_set_init and the same steps
s32 ms_net_patch_set(void) {
    s32 r;
    s32 result;
    UpdatePatchRecord *info;

    result = 0;
    info = (UpdatePatchRecord *)gUpdatePatchInfo;
    switch (net_common_w.unk158[1]) {
    case 0:
        switch (net_common_w.unk158[2]) {
        case 0:
            net_common_w.unk158[2]++;
            break;
        default:
            net_common_w.unk158[1]++;
            net_common_w.unk158[2] = 0;
            net_common_w.unk15 = 0;
            net_common_w.message = 0;
            net_common_w.unk80 = 0;
            reset_net_screens(0);
            Net_work_init_all();
            Net_setBGcolor(0);
            Net_fade_kill();
            memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
            break;
        }
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 2:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            net_common_w.timer = 0xA;
        }
        break;
    case 3:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.sub = 0;
            net_common_w.unk3 = 0;
            net_common_w.timer = 0;
        }
        break;
    case 4:
        r = NetAutoLoad();
        switch (r) {
        case 0:
            break;
        case 1:
            if (strncmp(D_00639ACC, info->id, 0xA) == 0) {
                net_common_w.unk158[1]++;
                net_common_w.unk7F = 0;
            } else {
                net_common_w.unk158[1] = 0x14;
                net_common_w.unk7F = 1;
            }
            D_0023C0D0 = D_0023C0E4;
            net_common_w.timer = 0xA;
            net_common_w.unk11 = 1;
            Net_fade_execute(0, 0x14, 1);
            break;
        case -1:
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
        }
        break;
    case 5:
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk11 = 1;
            Ncm_spr_kill_all();
        }
        break;
    case 6:
        if (Net_LoadOverlay(1) != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x1E;
        }
        break;
    case 7:
        if (--net_common_w.timer == 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 8:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 9:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Net_fade_execute(0, 0x14, 0);
        }
        break;
    case 10:
        Ncm_mssage_disp_req(0x51);
        queue_net_item_kind2(9);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            *(s32 *)net_common_w.unk84 = info->size;
            net_common_w.unk15 = 1;
            net_common_w.wait = 0;
            net_common_w.unk80 = 0;
            memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
        }
        break;
    case 11:
        if ((s8)net_common_w.unk7F == 0) {
            Ncm_mssage_disp_req(0x51);
            queue_net_item_kind2(9);
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x5B));
        }
        r = func_00743F50((s8 *)&net_common_w.unk158[3], &net_common_w.wait,
                          gUpdatePatchWork, *(s32 *)net_common_w.unk84, 0x8000);
        if (0 < r) {
            apply_overlay_patch(0);
            net_common_w.unk158[2] = 0;
            net_common_w.timer = 0x5A;
            net_common_w.unk15 = 3;
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            net_common_w.wait = 0;
        } else if (r < 0) {
            net_common_w.timer = 0;
            net_common_w.unk158[1] = 0x2C;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.unk80 = D_0023C244;
        }
        break;
    case 12:
        if ((s8)net_common_w.unk7F == 0) {
            Ncm_mssage_disp_req(0x51);
            queue_net_item_kind2(9);
        } else {
            Ncm_mssage_disp_req(NET_MSG(0x5B));
        }
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            Net_fade_execute(0, 0x14, 1);
        } else if (net_common_w.timer < 0x3C && is_confirm_pressed() != 0) {
            net_common_w.unk158[1]++;
            Net_fade_execute(0, 0x14, 1);
        }
        break;
    case 13:
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_kill_all();
        case 14:
            result = 1;
        }
        break;
    case 0x14:
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk11 = 1;
            Ncm_spr_kill_all();
        }
        break;
    case 0x15:
        if (Net_LoadOverlay(1) != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x1E;
        }
        break;
    case 0x16:
        if (--net_common_w.timer == 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 0x17:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.unk158[1]++;
        }
        break;
    case 0x18:
        if (Net_ReadyFlagGet() != 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xF;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_D_MENU_set(0xB, 2);
            Net_fade_execute(0, 0x14, 0);
        }
        break;
    case 0x19:
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xE10;
        }
        break;
    case 0x1A:
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x46;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    net_common_w.unkA = 0;
                    play_cursor_sound();
                }
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                } else {
                    net_common_w.unk158[1] = 0x46;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x46;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x1B:
        Ncm_mssage_disp_req(0x52);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
        }
        break;
    case 0x1C:
        Ncm_mssage_disp_req(0x53);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            Net_McWorkInit();
            McActInit(0);
        }
        break;
    case 0x1D:
        Ncm_mssage_disp_req(0x53);
        if (func_00593730(1) != 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk79 = D_0023C0D0;
            McActSave0Set(net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000, 0);
        }
        break;
    case 0x1E:
        Ncm_mssage_disp_req(0x53);
        McActMain();
        r = McActResult();
        switch (r) {
        case -251:
        case 0:
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill_all_ex_BG();
            break;
        case -254:
        case -256:
        case -253:
        case -252:
            net_common_w.unk158[1] = 0x2A;
            net_common_w.timer = 0xA;
            net_common_w.message = 6;
            break;
        case -255:
            net_common_w.unk158[1] = 0x28;
            net_common_w.timer = 0xA;
            net_common_w.message = 5;
            break;
        }
        break;
    case 0x1F:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 0x20:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            net_common_w.unk15 = 1;
            net_common_w.timer = 0;
            net_common_w.wait = 0;
            net_common_w.unkA = 0;
            net_common_w.unk80 = 0;
            Ncm_spr_DNAS_set();
            Ncm_spr_PRG_BAR_set();
        }
        break;
    case 0x21:
        if (start_cancel_check(&net_common_w.unkA) != 0) {
            net_common_w.wait = 0x1E;
        }
        r = func_007437E0((s8 *)&net_common_w.unk158[3], &net_common_w.wait, &net_common_w.timer, 1);
        if (r < 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1] = 0x2C;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[3] = 0;
            net_common_w.timer = 0;
            net_common_w.unk80 = D_0023C244;
        } else if (r > 0) {
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[1]++;
            net_common_w.unk158[3] = 0;
            net_common_w.wait = 0;
            *(s32 *)net_common_w.unk84 = D_00639AC8[0];
            memcpy(gUpdatePatch, gUpdatePatchWork, 0x8000);
        }
        break;
    case 0x22:
        r = func_00743E10((s8 *)&net_common_w.unk158[3], &net_common_w.wait,
                          gUpdatePatch, *(s32 *)net_common_w.unk84, 0x8000);
        if (0 < r) {
            net_common_w.timer = r;
            net_common_w.unk158[1] = 0x23;
            net_common_w.wait = 0x72;
            net_common_w.unk15 = 3;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            info->size = r;
        } else if (r < 0) {
            net_common_w.timer = 0;
            net_common_w.unk158[1] = 0x2C;
            net_common_w.wait = 0x20;
            net_common_w.unk15 = 2;
            net_common_w.unk158[2] = 0;
            net_common_w.unk158[3] = 0;
            net_common_w.unk80 = D_0023C244;
        }
        break;
    case 0x23:
        if (--net_common_w.wait <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        } else if (net_common_w.wait < 0x3D && is_confirm_pressed() != 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x24:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.sub = 0;
            net_common_w.unk3 = 0;
            Ncm_spr_set_diarog_b();
            strncpy(info->id, D_00639ACC, 0xA);
            strncpy(info->unkA, D_00639ADC, 4);
        }
        break;
    case 0x25:
        r = run_card_screen();
        switch (r) {
        case 1:
            net_common_w.unk158[3] = 0;
            net_common_w.unk158[1] = 0xB;
            *(s32 *)net_common_w.unk84 = info->size;
            net_common_w.wait = 0;
            memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
            net_common_w.unk80 = 0;
            net_common_w.unk15 = 1;
            break;
        case -1:
            net_common_w.unk158[1] = 0x26;
            net_common_w.timer = 0xA;
        }
        break;
    case 0x26:
        if (--net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x19;
            net_common_w.timer = 0xA;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x28:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x96;
            net_common_w.message = 5;
        }
        break;
    case 0x29:
        Ncm_mssage_disp_req((net_common_w.message + 0x51) & 0xFF);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
        } else if (net_common_w.timer < 0x5B && is_confirm_pressed() != 0) {
            net_common_w.unk158[1] = 0x32;
            net_common_w.timer = 0xA;
        }
        break;
    case 0x2A:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 0x29;
            net_common_w.timer = 0x96;
            net_common_w.message = 6;
        }
        break;
    case 0x2B:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 0x29;
            net_common_w.timer = 0x96;
            net_common_w.message = 7;
        }
        break;
    case 0x2C:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unk15 = 3;
            net_common_w.timer = 0x2D;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 0x2D:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x02000000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x2E:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 5;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 0x2F:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0x13B;
            net_common_w.wait = 0xD2;
        }
        break;
    case 0x30:
        if (--net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x46;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x04000000);
        } else if (net_common_w.timer <= net_common_w.wait && is_confirm_pressed() != 0) {
            net_common_w.unk158[1] = 0x46;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x04000000);
        }
        break;
    case 0x46:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xF;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x47:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xE10;
        }
        break;
    case 0x48:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    net_common_w.unkA = 0;
                    play_cursor_sound();
                }
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    Ncm_spr_kill(0x400);
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                } else {
                    net_common_w.unk158[1] = 0x4B;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x4B;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x49:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_kill_all();
            PatchInitCS();
        }
        break;
    case 0x4A:
        result = -1;
        break;
    case 0x4B:
        if (--net_common_w.timer <= 0) {
            net_common_w.unkA = 0;
            net_common_w.unk158[1] = 0x19;
            net_common_w.timer = 0xA;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x32:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xA;
            Ncm_spr_D_MENU_set(0xB, 1);
        }
        break;
    case 0x33:
        Ncm_mssage_disp_req(0x55);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1]++;
            net_common_w.timer = 0xE10;
        }
        break;
    case 0x34:
        Ncm_mssage_disp_req(0x55);
        Ncm_menu_disp_req(4);
        if (--net_common_w.timer <= 0) {
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            net_common_w.unk158[1]++;
            net_common_w.unkA = 0;
            net_common_w.timer = 0xA;
            Net_fade_execute(0, 0x14, 1);
        } else {
            r = read_pad_presses();
            if (r & 1) {
                if (net_common_w.unkA != 0) {
                    net_common_w.unkA = 0;
                    play_cursor_sound();
                }
            } else if (r & 2 && net_common_w.unkA != 1) {
                net_common_w.unkA = 1;
                play_cursor_sound();
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (net_common_w.unkA == 0) {
                    net_common_w.unk158[1]++;
                    net_common_w.timer = 0xA;
                    Net_fade_execute(0, 0x14, 1);
                } else {
                    net_common_w.unk158[1] = 0x37;
                    net_common_w.timer = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                net_common_w.unk158[1] = 0x37;
                net_common_w.timer = 0xA;
            }
        }
        break;
    case 0x35:
        if (Net_fade_check() == 0) {
            net_common_w.unk158[1]++;
            Ncm_spr_kill_all();
            PatchInitCS();
        }
        break;
    case 0x36:
        result = -1;
        break;
    case 0x37:
        if (--net_common_w.timer <= 0) {
            net_common_w.unk158[1] = 3;
            net_common_w.timer = 0xF;
        }
        break;
    }
    return result;
}
#endif

/* Always 1.
   File 1 JP/US + File 2 only.
   Both games. */
s32 is_fade_step_done(s32 unused) {
    return 1;
}

/* Plays the sound of a moved cursor.
   File 1 JP/US + File 2 only.
   Both games. */
void play_cursor_sound(void) {
    request_bank12_sound_by_event(0);
}

/* Plays the sound of confirm.
   File 1 JP/US + File 2 only.
   Both games. */
void play_confirm_sound(void) {
    request_bank12_sound_by_event(1);
}

/* read_pad_presses: read controller presses.
   Every button pressed this frame, with the repeats of held ones.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_pad_presses(void) {
    return gMenuPad.pressed | gMenuPad.repeat;
}

/* LoginPad_Held: login controller, held.
   The buttons pressed this frame on controller 1 (both of its pressed words), or 0 for another controller. The name
   is Monster Hunter 2's and says held, but the words read are the pressed ones.
   File 1 JP/US only.
   File 1 only. */
u32 LoginPad_Held(s8 pad) {
    if (pad != 0) {
        return 0;
    }
#ifdef VERSION_F1_US    /* US File 1 goes by the buttons held */
    return gPadInputPorts->cur | gPadInputPorts->pressed2;
#else
    return gPadInputPorts->pressed | gPadInputPorts->pressed2;
#endif
}

/* net_shot_ok_ck: check net shot ok.
   Whether confirm (circle) was pressed this frame; plays the confirm sound when it was.
   File 1 JP/US + File 2 only.
   Both games. */
s32 net_shot_ok_ck(s32 unused) {
    if (gPadInputPorts->pressed & PAD_OK) {
        play_confirm_sound();
        return 1;
    }
    return 0;
}

/* Whether cancel (cross) was pressed this frame; plays the cancel sound when it was.
   File 1 JP/US + File 2 only.
   Both games. */
s32 net_shot_ng_ck(s32 unused) {
    if (gPadInputPorts->pressed & BY_GAME(NET_PAD_BACK, F2_WEST(NET_PAD_BACK, PAD_BACK))) {
        Lobby_PlayCancelSound();
        return 1;
    }
    return 0;
}

/* Whether confirm was pressed, with its sound.
   File 1 JP/US + File 2 only.
   Both games. */
s32 is_confirm_pressed(void) {
    return net_shot_ok_ck(0);
}

/* Whether cancel was pressed, with its sound.
   File 1 JP/US + File 2 only.
   Both games. */
s32 is_cancel_pressed(void) {
    return net_shot_ng_ck(0);
}

/* The cursor after the directions in pad: 1 moves it up and 2 down, from 0 to max.
   File 1 JP/US + File 2 only.
   Both games. */
static s32 cursor_index_step(u16 pad, s32 cur, s32 max) {
    if ((pad & 1) && cur != 0) {
        return cur - 1;
    }
    if ((pad & 2) && cur != max) {
        return cur + 1;
    }
    return cur;
}

/* Moves the cursor of a yes or no list with up and down. Returns 1 when the first entry was confirmed, -1 when the
   second was confirmed or cancel was pressed, and 0 otherwise.
   File 1 JP/US + File 2 only.
   Both games. */
s32 net_yesno_operation_move(void) {
    u16 pad = read_pad_presses();
    s32 old = gNetCommonYesNo[0];

    gNetCommonYesNo[0] = cursor_index_step(pad, old, 1);
    if (old != gNetCommonYesNo[0]) {
        play_cursor_sound();
        return 0;
    }
    if (is_confirm_pressed()) {
        return gNetCommonYesNo[0] ? -1 : 1;
    }
    return -(is_cancel_pressed() != 0);
}

/* Empty.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_work_move(void) {
}

/* The network screens' draw step for one frame.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_trans_set(void) {
    draw_net_screens();
}

/* Whether the full-screen fade is still going on.
   match: int here, as run_join_yes_no takes the result unextended; is_fade_idle's file declares it s8
   File 1 JP/US + File 2 only.
   Both games. */
int Net_fade_check(void) {
    gNetFadeRunning = FullFade_IsRunning();
    return (s8) gNetFadeRunning;
}

/* Clears the fade state and the full-screen fade (clear_fullscreen_fade clears gFullscreenFade).
   File 1 JP/US + File 2 only.
   Both games. */
void Net_fade_kill(void) {
    gNetFadeRunning = 0;
    clear_fullscreen_fade();
}

/* Starts a full-screen fade of one of two colours, picked by id: `in` 1 fades towards the colour and 0 away from it,
   over half of `frames`.
   File 1 JP/US + File 2 only.
   Both games. */
s32 Net_fade_execute(s16 id, s32 frames, s16 in) {
    s32 color = D_0023B620[id];
    s32 half = frames / 2;

    FullFade_Start(in, color, half);
    return 1;
}

/* Goes back to the front end: releases the scene, loads font 6 and starts the text list, then go_to_front_end.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_ReturnToFrontEnd(void) {
    release_scene_subsystems();
    load_font_and_start_text_list(6);
    go_to_front_end();
}

/* Draws no part of the network screens any more.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_all_reset(void) {
    Ncm_spr_kill_all();
}

/* Clears everything the network screens draw with (Net_all_reset).
   File 1 JP/US + File 2 only.
   Both games. */
void reset_net_screens(s32 unused) {
    Net_all_reset();
}

/* Empty.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_work_init_all(void) {
}

/* Empty.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_setBGcolor(void) {
}

/* Sets the memory card work up, with 1.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_McWorkInit(void) {
    McActInit(1);
}

/* Empty.
   File 1 JP/US only.
   File 1 only. */
void func_0058D760(void) {
}

/* Empty.
   File 1 JP/US + File 2 only.
   Both games. */
void Net_demo_camera_set(void) {
}

/* Draws nothing more.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C3E0
void Ncm_spr_kill_all(void) {
    net_common_w.parts = 0;
}

/* Draws nothing but the background.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C3F0
void Ncm_spr_kill_all_ex_BG(void) {
    net_common_w.parts = 1;
}

/* Stops drawing the parts in flag. The windows 0x200 and 0x200000 each have a part for closing, which this starts.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_spr_kill(u32 flag) {
    gNetCommonFlags[0] &= ~flag;
    if (flag == 0x200) {
        D_0068C62E[0] = 0;
        gNetCommonFlags[0] |= 0x800000;
        D_0068C62F[0] = 1;
    } else if (flag == 0x200000) {
        D_0068C62E[0] = 0;
        gNetCommonFlags[0] |= 0x1000000;
        D_0068C62F[0] = 1;
    }
}

/* Stops drawing the parts in mask.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C490
void Ncm_spr_kill2(s32 mask) {
    net_common_w.parts &= ~mask;
}

/* Empty.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_spr_BG_set(void) {
}

/* Draws the title.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C4D0
void Ncm_spr_TITLE_set(void) {
    net_common_w.parts |= 2;
}

/* Draws the large dialog.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C4F0
void Ncm_spr_set_diarog_b(void) {
    net_common_w.dialogSize = 0;
    net_common_w.parts |= 0x400;
}

/* Draws the middle dialog.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C510
void Ncm_spr_set_diarog_m(void) {
    net_common_w.parts |= 0x400;
    net_common_w.dialogSize = 1;
}

/* Draws the small dialog.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C540
void Ncm_spr_set_diarog_s(void) {
    net_common_w.parts |= 0x400;
    net_common_w.dialogSize = 2;
}

/* Draws the messages.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C570
void Ncm_spr_MESS_SET(void) {
    net_common_w.parts |= 4;
}

/* Opens the first menu's window from the start of its opening animation; a and b are kept for the draw step, and
   what they set in the window is not worked out.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_spr_MENU_SET(s8 a, s8 b) {
    D_0068C624[0] = b;
    D_0068C625[0] = a;
    gNetCommonBlink[0] = 0;
    gNetCommonCursorFrame[0] = 0;
    gNetCommonFlags[0] |= 0x80;
    gNetCommonFlags[0] |= 0x100;
    gNetCommonFlags[0] |= 0x200;
}

/* Draws part 0x200, the first window, from the start of its opening.
   File 1 JP/US only.
   File 1 only. */
void open_first_window(void) {
    gNetCommonBlink[0] = 0;
    gNetCommonCursorFrame[0] = 0;
    gNetCommonFlags[0] |= 0x200;
}

/* Opens the second menu's window from the start of its opening animation, keeping a and b for the draw step as
   Ncm_spr_MENU_SET does for the first menu.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_spr_D_MENU_set(s8 a, s8 b) {
    D_0068C626[0] = b;
    D_0068C627[0] = a;
    gNetCommonBlink[0] = 0;
    gNetCommonCursorFrame[0] = 0;
    gNetCommonFlags[0] |= 0x80000;
    gNetCommonFlags[0] |= 0x100000;
    gNetCommonFlags[0] |= 0x200000;
}

/* Draws the connecting window from its start.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x0026C640
void Ncm_spr_CON_AN_set(s32 unused) {
#ifdef VERSION_F1_US
    if (unused == 0) {
        net_common_w.parts |= 0x1000;
    } else {
        net_common_w.parts |= 0x10000000;
    }
    net_common_w.unk38[0] = 0;
    net_common_w.unk38[1] = 0;
    net_common_w.unk38[2] = 0;
    net_common_w.unk38[3] = 0;
    net_common_w.unk38[4] = 0;
    net_common_w.unk38[5] = 0;
#else
    net_common_w.unk38[0] = 0;
    net_common_w.unk38[1] = 0;
    net_common_w.unk38[2] = 0;
    net_common_w.unk38[3] = 0;
    net_common_w.unk38[4] = 0;
    net_common_w.unk38[5] = 0;
    net_common_w.parts |= 0x1000;
#endif
}

/* Shows the progress bar.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_spr_PRG_BAR_set(void) {
    gNetCommonFlags[0] |= 0x2000;
}

/* Shows the DNAS disc check's screen, with its animations restarted.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_spr_DNAS_set(void) {
    D_0068C628[0] = 0;
    D_0068C629[0] = 0;
    D_0068C62A[0] = 0;
    D_0068C62B[0] = 0;
    D_0068C62C[0] = 0;
    D_0068C62D[0] = 0;
    gNetCommonFlags[0] |= 0x4000;
    gNetCommonFlags[0] |= 0x8000;
    gNetCommonFlags[0] |= 0x02000000;
}

/* Shows the DNAS disc check's error.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_spr_DNAS_ERR_set(void) {
    gNetCommonFlags[0] |= 0x04000000;
}

/* Shows the screen's save-game part (Capcom spells it SVAE).
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_spr_SVAE_GAME_set(void) {
    gNetCommonFlags[0] |= 0x10000;
}

/* Sets a part bit (0x20) that the draw routine never tests, so it shows nothing.
   File 1 JP/US only.
   File 1 only. */
void set_unused_net_part(void) {
    gNetCommonFlags[0] |= 0x20;
}

/* Has message id drawn this frame, as kind 0: 0x1F and 0x29 to 0x38 go to the first list, the others up to 0x98
   (File 2: 0x99) to the second.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_mssage_disp_req(u8 id) {
    switch (id) {
    case 0:
        break;
    case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: case 0x08:
    case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F: case 0x10:
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
    case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x20: case 0x21:
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x39:
    case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F: case 0x40: case 0x41:
    case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
    case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51:
    case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59:
    case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F: case 0x60: case 0x61:
    case 0x62: case 0x63: case 0x64: case 0x65: case 0x66: case 0x67: case 0x68: case 0x69:
    case 0x6A: case 0x6B: case 0x6C: case 0x6D: case 0x6E: case 0x6F: case 0x70: case 0x71:
    case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: case 0x78: case 0x79:
    case 0x7A: case 0x7B: case 0x7C: case 0x7D: case 0x7E: case 0x7F: case 0x80: case 0x81:
    case 0x82: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87: case 0x88: case 0x89:
    case 0x8A: case 0x8B: case 0x8C: case 0x8D: case 0x8E: case 0x8F: case 0x90: case 0x91:
    case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: case 0x97: case 0x98:
#if defined(VERSION_F2) && !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL) || defined(VERSION_F1_US)
    case 0x99:
#endif
#ifdef VERSION_F1_US
    case 0x9A: case 0x9B: case 0x9C: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: case 0xA6: case 0xA7:
    case 0xA8: case 0xA9: case 0xAA:
#endif
#ifdef VERSION_F2_US
    case 0x9D: case 0x9E: case 0x9F: case 0xA0: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: case 0xA6:
    case 0xA8: case 0xA9: case 0xAA: case 0xAB:
#endif
        if (gNetMsgQueues.countB < 8) {
            gNetMsgQueues.idB[gNetMsgQueues.countB] = id;
            gNetMsgQueues.kindB[gNetMsgQueues.countB] = 0;
            gNetMsgQueues.countB++;
        }
        break;
    case 0x1F: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
    case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
    case 0x38:
#ifdef VERSION_F1_US
    case 0x9D: case 0x9E: case 0x9F: case 0xA0:
#endif
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    case 0x99: case 0x9A: case 0x9B: case 0x9C:
#endif
        if (gNetMsgQueues.countA < 8) {
            gNetMsgQueues.idA[gNetMsgQueues.countA] = id;
            gNetMsgQueues.kindA[gNetMsgQueues.countA] = 0;
            gNetMsgQueues.countA++;
        }
        break;
    }
}

/* Has error message id, 1 to 13, drawn this frame: kind 3 in the second list.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_err_mssage_disp_req(u8 id) {
    switch (id) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
    case 14:
    case 15:
#endif
        if (gNetMsgQueues.countB < 8) {
            gNetMsgQueues.idB[gNetMsgQueues.countB] = id;
            gNetMsgQueues.kindB[gNetMsgQueues.countB] = 3;
            gNetMsgQueues.countB++;
        }
        break;
    }
}

/* Ncm_menu_disp_req: layer shared by the network screens, menu draw request.
   Has item id drawn this frame as kind 1: 0 to 2 go to the first list, 3 to 12 to the second.
   File 1 JP/US + File 2 only.
   Both games. */
void Ncm_menu_disp_req(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
#if defined(VERSION_F1_US) || defined(VERSION_F2_PAL)
    case 13:
    case 14:
#endif
        if (gNetMsgQueues.countA < 8) {
            gNetMsgQueues.idA[gNetMsgQueues.countA] = id;
            gNetMsgQueues.kindA[gNetMsgQueues.countA] = 1;
            gNetMsgQueues.countA++;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
    case 15:
    case 16:
#endif
        if (gNetMsgQueues.countB < 8) {
            gNetMsgQueues.idB[gNetMsgQueues.countB] = id;
            gNetMsgQueues.kindB[gNetMsgQueues.countB] = 1;
            gNetMsgQueues.countB++;
        }
        break;
    }
}

/* Queues menu item id to be drawn this frame as kind 2: items 3, 4 and 6 go in the first list, the others up to 11
   in the second. What kind 2 looks like is not worked out.
   File 1 JP/US + File 2 only.
   Both games. */
void queue_net_item_kind2(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
#ifdef VERSION_F1_US    /* five more messages */
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
#endif
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
#ifdef VERSION_F2_PAL
    case 21:
#endif
#endif
        if (gNetMsgQueues.countB < 8) {
            gNetMsgQueues.idB[gNetMsgQueues.countB] = id;
            gNetMsgQueues.kindB[gNetMsgQueues.countB] = 2;
            gNetMsgQueues.countB++;
        }
        break;
    case 3:
    case 4:
    case 6:
        if (gNetMsgQueues.countA < 8) {
            gNetMsgQueues.idA[gNetMsgQueues.countA] = id;
            gNetMsgQueues.kindA[gNetMsgQueues.countA] = 2;
            gNetMsgQueues.countA++;
        }
        break;
    }
}

/* Always 0.
   File 1 JP/US only.
   File 1 only. */
s32 func_0058E1D0(void) {
    return 0;
}

/* Always 1.
   File 1 JP/US only.
   File 1 only. */
s32 func_0058E1E0(void) {
    return 1;
}

/* Empty.
   File 1 JP/US only.
   File 1 only. */
void func_0058E1F0(void) {
}

/* Empty.
   File 1 JP/US only.
   File 1 only. */
void func_0058E200(s32 x, s32 y, char *text, s32 size, s32 mode) {
}

/* Clears the load buffer's copy of the saved network settings, 7148 bytes.
   File 1 JP/US only.
   File 1 only. */
void clear_settings_load_buffer(void) {
    memset((void *)(gOptionsWorkMemory[0] + 0x40000), 0, NET_SAVE_SIZE);
}

/* Ends the screens' fade at once: the test it asks, is_fade_step_done, always says the fade is done.
   File 1 JP/US + File 2 only.
   Both games. */
void end_net_fade(void) {
    if (gNetFadeRunning != 0) {
        if (gNetFadeRunning == 1) {
            if (is_fade_step_done(0) != 0) {
                gNetFadeRunning = 0;
            }
        } else if (is_fade_step_done(1) != 0) {
            gNetFadeRunning = 0;
        }
    }
}

#pragma push
/* match: built at optimisation level 4 (File 2 keeps gNetCnfWork and the message count's address in the original's
   registers only at this level; File 1 is the same at 3 and 4). */
#pragma optimization_level 4
#ifdef VERSION_F1_US
s32 SoftKeyboard_alive_check(void);
void DispSoftkeyboard(s32);
#endif

/* Draws the network screens for one frame: steps the blink and cursor frames, then each screen part whose bit is set,
   in layers, with the messages queued this frame in between (Monster Hunter's net_connect_draw).
   File 1 JP/US + File 2 only.
   Both games. */
void draw_net_screens(void) {
    s32 i;

    if ((NET_WORK.blink += 2) > 4) {
        NET_WORK.blink = 0;
        if ((NET_WORK.cursorFrame += 2) >= 0x10) {
            NET_WORK.cursorFrame = 0;
        }
    }
    Render_ApplyState(0xE, -1);
    Render_ApplyState(0xC, 0);
    Render_ApplyState(0x62, 0);
    Render_ApplyState(0xD, 0);
    Render_ApplyState(0x5F, 4);
    Render_ApplyState(0x60, 0);
    Render_ApplyState(0x5E, 0x32);
    Render_ApplyState(0x63, 0);
    Render_ApplyState(0x6C, 0);
    if (NET_WORK.parts & 1) {
        disp_spr_sub(1);
    }
    Render_ApplyState(0x63, 0x10000);
    if (NET_WORK.parts & 2) {
        disp_spr_sub(2);
    }
    if (NET_WORK.parts & 4) {
        disp_spr_sub(4);
    }
#ifdef VERSION_F1_US    /* US File 1 has two more parts */
    if (NET_WORK.parts & 0x8000000) {
        disp_spr_sub(0x8000000);
    }
#endif
    if (NET_WORK.parts & 0x80) {
        disp_spr_sub(0x80);
    }
    if (NET_WORK.parts & 0x100) {
        disp_spr_sub(0x100);
    }
    if (NET_WORK.parts & 0x200) {
        disp_spr_sub(0x200);
    }
    if (NET_WORK.parts & 0x800000) {
        disp_spr_sub(0x800000);
    }
    set_active_font_draw_order_second_entry(-2);
    for (i = 0; i < NET_WORK.msgCountA; i++) {
        switch (NET_WORK.msgKindA[i]) {
        case 0:
            draw_help_page(NET_WORK.msgIdA[i]);
            break;
        case 1:
            draw_menu_page_lines(NET_WORK.msgIdA[i]);
            break;
        case 2:
            Net_disp_net_name(NET_WORK.msgIdA[i]);
            break;
        case 3:
            draw_short_help_page(NET_WORK.msgIdA[i]);
            break;
        }
    }
    NET_WORK.msgCountA = 0;
    Render_ApplyState(0x6C, 0);
    func_1B5EE0(2);
    Render_ApplyState(0x6C, 0);
    if (NET_WORK.parts & 0x400) {
        disp_spr_sub(0x400);
    }
    Render_ApplyState(0x63, 0);
    if (NET_WORK.parts & 0x1000) {
        disp_spr_sub(0x1000);
    }
#ifdef VERSION_F1_US
    if (NET_WORK.parts & 0x10000000) {
        disp_spr_sub(0x10000000);
    }
#endif
    Render_ApplyState(0x63, 0x10000);
    if (NET_WORK.parts & 0x2000) {
        disp_spr_sub(0x2000);
    }
    Render_ApplyState(0x63, 0);
    if (NET_WORK.parts & 0x4000) {
        disp_spr_sub(0x4000);
    }
    if (NET_WORK.parts & 0x8000) {
        disp_spr_sub(0x8000);
    }
    if (NET_WORK.parts & 0x2000000) {
        disp_spr_sub(0x2000000);
    }
    if (NET_WORK.parts & 0x4000000) {
        disp_spr_sub(0x4000000);
    }
    if (NET_WORK.parts & 0x10000) {
        disp_spr_sub(0x10000);
    }
    Render_ApplyState(0x63, 0x10000);
    if (NET_WORK.parts & 0x80000) {
        disp_spr_sub(0x80000);
    }
    if (NET_WORK.parts & 0x100000) {
        disp_spr_sub(0x100000);
    }
    if (NET_WORK.parts & 0x200000) {
        disp_spr_sub(0x200000);
    }
    if (NET_WORK.parts & 0x1000000) {
        disp_spr_sub(0x1000000);
    }
    set_active_font_draw_order_second_entry(-0x12);
    for (i = 0; i < NET_WORK.msgCountB; i++) {
        switch (NET_WORK.msgKindB[i]) {
        case 0:
            draw_help_page(NET_WORK.msgIdB[i]);
            break;
        case 1:
            draw_menu_page_lines(NET_WORK.msgIdB[i]);
            break;
        case 2:
            Net_disp_net_name(NET_WORK.msgIdB[i]);
            break;
        case 3:
            draw_short_help_page(NET_WORK.msgIdB[i]);
            break;
        }
    }
    NET_WORK.msgCountB = 0;
    Render_ApplyState(0x6C, 0);
    func_1B5EE0(1);
    set_active_font_draw_order_second_entry(-0x32);
    func_1B5EE0(0);
#ifdef VERSION_F1_US    /* US File 1 draws the soft keyboard here */
    if (SoftKeyboard_alive_check() != 0) {
        DispSoftkeyboard(0);
    }
#endif
    end_net_fade();
    Render_ApplyState(0x5F, 4);
    Render_ApplyState(0x60, 0);
    Render_ApplyState(0x5E, 0x32);
    Render_ApplyState(0x6C, 1);
    Render_ApplyState(0x63, 0);
}
#pragma pop

/* Makes picture i of the network screens the texture drawn with; returns 0 when it is not loaded. File 2 keeps the
   pictures in the settings screens' work.
   File 1 JP/US + File 2 only.
   Both games. */
s32 use_net_picture(s32 i) {
    s32 tex;

#ifdef VERSION_F2
    tex = gNetCnfWork->tex[i];
#else
    tex = D_0068C700[i];
#endif
    if (tex == 0) {
        return 0;
    }
    flReloadTexture(1, &tex);
    Render_ApplyState(4, tex);
    return 1;
}

#pragma push
#pragma optimization_level 4
/* disp_spr_sub: display sprites, sub.
   Draws one part of the network screens, picked by its bit in the work's parts: the background, the frames, the menu
   rows around the cursor and the lit row under it (two menus), the cursor with its animated texture and the row that
   grows across the screen when it is chosen, the dialog box at one of three sizes, the blinking connection pictures
   with their messages, the progress bar, the two status pictures that fade by the connection's result, and the
   message for a connection error. Each menu layout has its own rows; File 2 steps the status fades by two.
   File 1 JP/US + File 2 only. */
/* match: the game's code needs the compiler's optimization level 4 for this function */
/* likely: the cursor's "no row" mark is -0x8000 but the tests compare with 0x8000, which a 16-bit value never
   equals, so the cursor is drawn (far off the screen) when no row is chosen
   File 1 JP/US + File 2 only.
   Both games. */
// src: mh1-xbox src/main/net/f_disp.c disp_spr_sub (MIT): the same function with Monster Hunter's rows and pictures
void disp_spr_sub(s32 part) {
    s16 buf[90];
    s16 w;
    s16 h;
    s8 idx;
    s32 c;

    switch (part) {
    case 0x1:
        if (use_net_picture(0) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4B90, f2_D_005E3670), 1, 0);
        }
        break;
    case 0x2:
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(D_005E4BB0, 2, 0);
        }
        break;
    case 0x4:
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4C80, D_005E3760), 3, 0);
        }
        break;
    case 0x8:
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4E70, f2_D_005E3950), 3, 0);
        }
        break;
    case 0x10:
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(D_005E4EB0, 3, 0);
        }
        break;
    case 0x20:
        if (use_net_picture(2) != 0) {
            Sprites_DrawShifted(D_005E5030, 3, 0);
        }
        break;
    case 0x40:
        if (use_net_picture(7) != 0) {
            Sprites_DrawShifted(D_005E5010, 1, 0);
        }
        break;
    case 0x80:
        if (use_net_picture(2) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, D_005E4C40, 0x3C);
            buf[0] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][0];
            buf[10] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][1];
            buf[12] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][3];
            buf[20] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][2];
            switch (NET_WORK.unk34[1]) {
            case 0:
                if (NET_WORK.yesNo != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.yesNo != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 1:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                break;
            case 2:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 3:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 4:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 5:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                if (NET_WORK.cursor != 4) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 6:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 7:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA != 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 8:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 9:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 10:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, -66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, -22);
                }
                break;
            case 11:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 12:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 22);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 2) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            }
        }
        break;
    case 0x100:
        if (use_net_picture(2) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4C00, f2_D_005E36E0), 0x3C);
            buf[0] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][0];
            buf[10] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][1];
            buf[12] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][3];
            buf[20] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[0]][2];
            switch (NET_WORK.unk34[1]) {
            case 0:
                if (NET_WORK.yesNo == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.yesNo == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 1:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                break;
            case 2:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 3:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 4:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 5:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                if (NET_WORK.cursor == 4) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 6:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 7:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA == 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 8:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 9:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 10:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, -66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, -22);
                }
                break;
            case 11:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 12:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 22);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 2) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            }
        }
        break;
    case 0x200:
        if (use_net_picture(1) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4BE0, f2_D_005E36C0), 0x14);
            buf[0] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][0];
            buf[2] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][1];
            if (NET_WORK.cursorFrame < 8) {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4];
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6];
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + NET_WORK.cursorFrame * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + NET_WORK.cursorFrame * 32;
            } else {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4] + 0x80;
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6] + 0x80;
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + (NET_WORK.cursorFrame - 8) * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + (NET_WORK.cursorFrame - 8) * 32;
            }
            NET_WORK.unk60 = -0x8000;
            switch (NET_WORK.unk34[1]) {
            case 0:
                if (NET_WORK.yesNo == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.yesNo == 1) {
                    NET_WORK.unk60 = 110;
                }
                break;
            case 1:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = -52;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk60 = -16;
                }
                if (NET_WORK.cursor == 3) {
                    NET_WORK.unk60 = 20;
                }
                break;
            case 2:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = -16;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk60 = 56;
                }
                break;
            case 3:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = 110;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = 154;
                }
                break;
            case 4:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 110;
                }
                break;
            case 5:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = -52;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk60 = -16;
                }
                if (NET_WORK.cursor == 3) {
                    NET_WORK.unk60 = 20;
                }
                if (NET_WORK.cursor == 4) {
                    NET_WORK.unk60 = 56;
                }
                break;
            case 6:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = 110;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk60 = 154;
                }
                break;
            case 7:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 110;
                }
                if (NET_WORK.unkA == 2) {
                    NET_WORK.unk60 = 154;
                }
                break;
            case 8:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 110;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 154;
                }
                break;
            case 9:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk60 = 110;
                }
                break;
            case 10:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = -66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = -22;
                }
                break;
            case 11:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 110;
                }
                break;
            case 12:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk60 = 22;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk60 = 66;
                }
                if (NET_WORK.unkA == 2) {
                    NET_WORK.unk60 = 110;
                }
                break;
            }
            if (NET_WORK.unk60 != 0x8000) {
                Sprites_DrawShifted(buf, 1, NET_WORK.unk60);
            }
        }
        break;
    case 0x800000:
        if (use_net_picture(1) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4BE0, f2_D_005E36C0), 0x14);
            buf[0] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][0];
            buf[2] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][1];
            if (NET_WORK.cursorFrame < 8) {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4];
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6];
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + NET_WORK.cursorFrame * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + NET_WORK.cursorFrame * 32;
            } else {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4] + 0x80;
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6] + 0x80;
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + (NET_WORK.cursorFrame - 8) * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + (NET_WORK.cursorFrame - 8) * 32;
            }
            if (++NET_WORK.unk3E[0] > 10) {
                NET_WORK.parts &= ~0x800000;
                break;
            }
            w = buf[2];
            w = (w + NET_WORK.unk3E[0] * (0x230 - w) / 10) / 2;
            buf[0] = 0x140 - w;
            buf[2] = w * 2;
            if (++NET_WORK.unk3E[1] > 6) {
                NET_WORK.unk3E[1] = 6;
            }
            h = (0x20 - NET_WORK.unk3E[1] * 30 / 6) / 2;
            if (h <= 0) {
                h = 1;
            }
            buf[1] = 0xE0 - h;
            buf[3] = h * 2;
            Sprites_DrawShifted(buf, 1, NET_WORK.unk60);
        }
        break;
    case 0x400:
        if (use_net_picture(3) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, D_005E4CC0, 0xB4);
            buf[1] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][0];
            buf[11] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][0];
            buf[21] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][0];
            buf[31] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][1];
            buf[41] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][1];
            buf[51] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][1];
            buf[33] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][2];
            buf[43] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][2];
            buf[53] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][2];
            buf[61] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][3];
            buf[71] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][3];
            buf[81] = BY_GAME(D_005E50C0, D_005E3BA0)[NET_WORK.dialogSize][3];
            Sprites_DrawShifted(buf, 9, 0);
        }
        break;
    case 0x800:
        if (use_net_picture(7) != 0) {
            Sprites_DrawShifted(D_005E4F10, 9, 0);
        }
        break;
    case 0x1000:
        memset(buf, 0, 0xB4);
        memcpy(buf, D_005E4D80, 0x14);
        if (use_net_picture(4) != 0) {
            if (++NET_WORK.unk38[0] > 60) {
                NET_WORK.unk38[0] = 0;
                if (NET_WORK.unk38[1] == 0) {
                    NET_WORK.unk38[1] = 1;
                } else {
                    NET_WORK.unk38[1] = 0;
                }
            }
            if (NET_WORK.unk38[1] != 0) {
                buf[5] = 0x80;
                buf[7] = 0xFF;
            }
            Sprites_DrawShifted(buf, 1, 0);
            if (++NET_WORK.unk38[2] > 90) {
                NET_WORK.unk38[2] = 0;
                if (NET_WORK.unk38[3] == 0) {
                    NET_WORK.unk38[3] = 1;
                } else {
                    NET_WORK.unk38[3] = 0;
                }
            }
            if (++NET_WORK.unk38[4] > 120) {
                NET_WORK.unk38[4] = 0;
                if (BY_GAME(D_0023C0B0, NET_WORK.unkC) == 1) {
                    if (++NET_WORK.unk38[5] >= 5) {
                        NET_WORK.unk38[5] = 0;
                    }
                } else {
                    if (++NET_WORK.unk38[5] >= 7) {
                        NET_WORK.unk38[5] = 0;
                    }
                }
            }
            Ncm_mssage_disp_req(NET_WORK.unk38[3] + 0x39);
            Ncm_mssage_disp_req(NET_WORK.unk38[5] + 0x3B);
        }
        break;
    case 0x2000:
        if (use_net_picture(3) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4DA0, D_005E3880), 0x50);
            if (NET_WORK.timer > 100) {
                NET_WORK.timer = 100;
            }
            buf[32] = (u32)(buf[32] * NET_WORK.timer) / 100;
            Sprites_DrawShifted(buf, 4, 0);
            queue_net_item_kind2(5);
        }
        break;
    case 0x4000:
        if (use_net_picture(6) != 0) {
            Sprites_DrawShifted(D_005E4DF0, 1, 0);
            if (NET_WORK.unk15 == 1) {
                if (++NET_WORK.unk38[2] >= 60) {
                    NET_WORK.unk38[2] = 0;
                    NET_WORK.unk38[3]++;
                    NET_WORK.unk38[3] &= 1;
                }
            } else if (NET_WORK.unk15 != 0) {
                NET_WORK.unk38[3] = 0;
            }
            if (NET_WORK.unk38[3] == 0) {
                Ncm_mssage_disp_req(0x1B);
            } else {
                Ncm_mssage_disp_req(NET_MSG(0x89));
            }
        }
        break;
    case 0x8000:
        if (use_net_picture(6) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4E10, f2_D_005E38F0), 0x28);
            switch (NET_WORK.unk38[0]) {
            case 0:
                if (NET_WORK.unk15 == 1) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                }
                buf[8] = 0xFF;
                buf[18] = 0xFF;
                break;
            case 1:
                if ((NET_WORK.unk38[1] += BY_GAME(1, 2)) > 48) {
                    NET_WORK.unk38[0]++;
                    buf[8] = -1;
                    buf[18] = 0xFF;
                    break;
                }
                buf[8] = (buf[8] & 0xFF) | ((u8)(NET_WORK.unk38[1] * 255 / 48) << 8);
                buf[18] = 0xFF;
                break;
            case 2:
                switch (NET_WORK.unk15) {
                case 2:
                    NET_WORK.unk38[0] = 5;
                    NET_WORK.unk38[1] = 0;
                    break;
                case 3:
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                    break;
                }
                buf[8] = -1;
                buf[18] = 0xFF;
                break;
            case 3:
                if ((NET_WORK.unk38[1] += BY_GAME(1, 2)) > 48) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                    buf[8] = 0xFF;
                } else {
                    buf[8] = (buf[8] & 0xFF) | ((u8)((48 - NET_WORK.unk38[1]) * 255 / 48) << 8);
                }
                buf[18] = 0xFF;
                break;
            case 4:
                buf[8] = 0xFF;
                buf[18] = 0xFF;
                break;
            case 5:
                if ((NET_WORK.unk38[1] += BY_GAME(1, 2)) > 16) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                    buf[8] = 0xFF;
                    buf[18] = -1;
                    break;
                }
                buf[8] = (buf[8] & 0xFF) | ((u8)((16 - NET_WORK.unk38[1]) * 255 / 16) << 8);
                buf[18] = (buf[18] & 0xFF) | ((u8)(NET_WORK.unk38[1] * 255 / 16) << 8);
                break;
            case 6:
                if (NET_WORK.unk15 != 2) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                }
                buf[8] = 0xFF;
                buf[18] = -1;
                break;
            case 7:
                if ((NET_WORK.unk38[1] += BY_GAME(1, 2)) > 48) {
                    NET_WORK.unk38[0]++;
                    NET_WORK.unk38[1] = 0;
                    buf[18] = 0xFF;
                } else {
                    buf[18] = (buf[18] & 0xFF) | ((u8)((48 - NET_WORK.unk38[1]) * 255 / 48) << 8);
                }
                buf[8] = 0xFF;
                break;
            case 8:
                buf[8] = 0xFF;
                buf[18] = 0xFF;
                break;
            }
            Sprites_DrawShifted(buf, 2, 0);
        }
        break;
    case 0x2000000:
        if (use_net_picture(6) != 0) {
            Sprites_DrawShifted(D_005E5070, 1, 0);
            Ncm_mssage_disp_req(NET_MSG(0x79));
            Ncm_mssage_disp_req(NET_MSG(0x7A));
        }
        break;
    case 0x4000000:
        c = NET_WORK.unk80;
        if (c == -101) {
            idx = 0;
        } else if (c == -102) {
            idx = 1;
        } else if (c == -103) {
            idx = 2;
        } else if (c == -104) {
            idx = 3;
        } else if (c == -105) {
            idx = 4;
        } else if (c == -106) {
            idx = 5;
        } else if (c == -107) {
            idx = 6;
        } else if (c == -108) {
            idx = 7;
        } else if (c < -200 && c >= -204) {
            idx = 8;
        } else if (c < -400 && c >= -404) {
            idx = 9;
        } else if (c < -600 && c >= -626) {
            idx = 10;
        } else if (c < -700 && c >= -703) {
            idx = 11;
        } else if (c < -805 && c >= -1055) {
            idx = 12;
        } else if (c <= -1 && c >= -99) {
            idx = 12;
        } else if (c == 127) {
            idx = 14;
        } else {
            idx = 13;
        }
        Ncm_mssage_disp_req(idx + 0x42);
        if (idx != 14) {
            queue_net_item_kind2(8);
        }
        break;
    case 0x10000:
        if (use_net_picture(3) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4E40, D_005E3920), 2, 0);
        }
        break;
    case 0x20000:
        if (use_net_picture(7) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4FD0, f2_D_005E3AB0), 3, 0);
        }
        break;
    case 0x40000:
        if (use_net_picture(3) != 0) {
            Sprites_DrawShifted(BY_GAME(D_005E4EF0, f2_D_005E39D0), 1, 0);
        }
        break;
    case 0x80000:
        if (use_net_picture(2) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, D_005E4C40, 0x3C);
            buf[0] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][0];
            buf[10] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][1];
            buf[12] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][3];
            buf[20] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][2];
            switch (NET_WORK.unk34[3]) {
            case 0:
                if (NET_WORK.yesNo != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.yesNo != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 1:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                break;
            case 2:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 3:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 4:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 5:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor != 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                if (NET_WORK.cursor != 4) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 6:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor != 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 7:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA != 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 8:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 9:
                if (NET_WORK.cursor != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 10:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, -66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, -22);
                }
                break;
            case 11:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 12:
                if (NET_WORK.unkA != 0) {
                    Sprites_DrawShifted(buf, 3, 22);
                }
                if (NET_WORK.unkA != 1) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA != 2) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            }
        }
        break;
    case 0x100000:
        if (use_net_picture(2) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4C00, f2_D_005E36E0), 0x3C);
            buf[0] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][0];
            buf[10] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][1];
            buf[12] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][3];
            buf[20] = BY_GAME(D_005E5090, D_005E3B70)[NET_WORK.unk34[2]][2];
            switch (NET_WORK.unk34[3]) {
            case 0:
                if (NET_WORK.yesNo == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.yesNo == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 1:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                break;
            case 2:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 3:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 4:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 5:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, -88);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, -52);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, -16);
                }
                if (NET_WORK.cursor == 3) {
                    Sprites_DrawShifted(buf, 3, 20);
                }
                if (NET_WORK.cursor == 4) {
                    Sprites_DrawShifted(buf, 3, 56);
                }
                break;
            case 6:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.cursor == 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 7:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA == 2) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 8:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 154);
                }
                break;
            case 9:
                if (NET_WORK.cursor == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.cursor == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 10:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, -66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, -22);
                }
                break;
            case 11:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            case 12:
                if (NET_WORK.unkA == 0) {
                    Sprites_DrawShifted(buf, 3, 22);
                }
                if (NET_WORK.unkA == 1) {
                    Sprites_DrawShifted(buf, 3, 66);
                }
                if (NET_WORK.unkA == 2) {
                    Sprites_DrawShifted(buf, 3, 110);
                }
                break;
            }
        }
        break;
    case 0x200000:
        if (use_net_picture(1) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4BE0, f2_D_005E36C0), 0x14);
            buf[0] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[2]][0];
            buf[2] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[2]][1];
            if (NET_WORK.cursorFrame < 8) {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4];
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6];
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + NET_WORK.cursorFrame * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + NET_WORK.cursorFrame * 32;
            } else {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4] + 0x80;
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6] + 0x80;
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + (NET_WORK.cursorFrame - 8) * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + (NET_WORK.cursorFrame - 8) * 32;
            }
            NET_WORK.unk62 = -0x8000;
            switch (NET_WORK.unk34[3]) {
            case 0:
                if (NET_WORK.yesNo == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.yesNo == 1) {
                    NET_WORK.unk62 = 110;
                }
                break;
            case 1:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = -52;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk62 = -16;
                }
                if (NET_WORK.cursor == 3) {
                    NET_WORK.unk62 = 20;
                }
                break;
            case 2:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = -16;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk62 = 56;
                }
                break;
            case 3:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = 110;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = 154;
                }
                break;
            case 4:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 110;
                }
                break;
            case 5:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = -88;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = -52;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk62 = -16;
                }
                if (NET_WORK.cursor == 3) {
                    NET_WORK.unk62 = 20;
                }
                if (NET_WORK.cursor == 4) {
                    NET_WORK.unk62 = 56;
                }
                break;
            case 6:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = 110;
                }
                if (NET_WORK.cursor == 2) {
                    NET_WORK.unk62 = 154;
                }
                break;
            case 7:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 110;
                }
                if (NET_WORK.unkA == 2) {
                    NET_WORK.unk62 = 154;
                }
                break;
            case 8:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 110;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 154;
                }
                break;
            case 9:
                if (NET_WORK.cursor == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.cursor == 1) {
                    NET_WORK.unk62 = 110;
                }
                break;
            case 10:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = -66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = -22;
                }
                break;
            case 11:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 110;
                }
                break;
            case 12:
                if (NET_WORK.unkA == 0) {
                    NET_WORK.unk62 = 22;
                }
                if (NET_WORK.unkA == 1) {
                    NET_WORK.unk62 = 66;
                }
                if (NET_WORK.unkA == 2) {
                    NET_WORK.unk62 = 110;
                }
                break;
            }
            if (NET_WORK.unk62 != 0x8000) {
                Sprites_DrawShifted(buf, 1, NET_WORK.unk62);
            }
        }
        break;
    case 0x1000000:
        if (use_net_picture(1) != 0) {
            memset(buf, 0, 0xB4);
            memcpy(buf, BY_GAME(D_005E4BE0, f2_D_005E36C0), 0x14);
            buf[0] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][0];
            buf[2] = BY_GAME(D_005E50D8, D_005E3BB8)[NET_WORK.unk34[0]][1];
            if (NET_WORK.cursorFrame < 8) {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4];
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6];
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + NET_WORK.cursorFrame * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + NET_WORK.cursorFrame * 32;
            } else {
                buf[4] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[4] + 0x80;
                buf[6] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[6] + 0x80;
                buf[5] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[5] + (NET_WORK.cursorFrame - 8) * 32;
                buf[7] = BY_GAME(D_005E4BE0, f2_D_005E36C0)[7] + (NET_WORK.cursorFrame - 8) * 32;
            }
            if (++NET_WORK.unk3E[0] > 10) {
                NET_WORK.parts &= ~0x1000000;
                break;
            }
            w = buf[2];
            w = (w + NET_WORK.unk3E[0] * (0x230 - w) / 10) / 2;
            buf[0] = 0x140 - w;
            buf[2] = w * 2;
            if (++NET_WORK.unk3E[1] > 6) {
                NET_WORK.unk3E[1] = 6;
            }
            h = (0x20 - NET_WORK.unk3E[1] * 30 / 6) / 2;
            if (h <= 0) {
                h = 1;
            }
            buf[1] = 0xE0 - h;
            buf[3] = h * 2;
            Sprites_DrawShifted(buf, 1, NET_WORK.unk62);
        }
        break;
    }
}
#pragma pop
