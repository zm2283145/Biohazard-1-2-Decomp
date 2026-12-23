/* BOTH GAMES | online > lobby > network settings > network_screens.c */
/* NETWK.BIN: the network screens' common layer ("Ncm"), shared by connecting, the DNAS check and the save dialog.

   net_common_w holds the screens' state. Its word at 0x2C has a bit for each part of the screen that is drawn (the
   background, the title, the dialog windows, the menus, the connecting window, the progress bar, the DNAS window); the
   Ncm_spr_* functions set and clear those bits, and the Ncm_*_disp_req functions queue the messages and menu items
   drawn this frame. The rest reads the pad (confirm, cancel, the yes/no cursor), plays the menu sounds and runs the
   full-screen fades. The names and order follow Monster Hunter's net/netwk04.c to netwk06.c and net/ncmreq01.c,
   whose code is the same; Outbreak has one more screen part, so its part bits are one higher. */
#include "common.h"
#include "capcom/net_save.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "task.h"
#include "pad.h"

extern s8 D_0023C0CC;
void reset_net_screens(s32 unused);
void Net_work_init_all(void);
void Net_demo_camera_set(void);
extern u8 D_0068C601[];
extern s32 gNetCommonFlags[];
void Ncm_spr_kill_all(void);


/* The network screens' work (net_common_w), as far as this file uses it. */
typedef struct {
    u8 unk0;
    u8 step;                        /* 0x01 */
    u8 unk2[2];
    s16 wait;                       /* 0x04 */
    s16 fade;                       /* 0x06 */
    s16 cursor;                     /* 0x08 */
    u8 unkA[0x2C - 0xA];
    s32 parts;                      /* 0x2C: a bit for each part drawn; 1 is the background */
    u8 dialogSize;                  /* 0x30: 0 large, 1 middle, 2 small */
    u8 unk31[7];
    u8 unk38[6];                    /* 0x38: the connecting window's */
} NetCommonWork;
extern NetCommonWork net_common_w;
void Ncm_mssage_disp_req(u8);
void Net_fade_kill(void);
void Net_setBGcolor();
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_D_MENU_set(s8, s8);
void empty_network_screen_step(void);
s32 read_pad_presses(void);
void play_cursor_sound(void);
s32 is_confirm_pressed(void);
void Ncm_spr_kill(u32);
s32 is_cancel_pressed(void);
void Ncm_spr_kill_all_ex_BG(void);
void configure_stream_channel_level_ramp(s32, s32, s32);
s32 Net_fade_execute(s16, s32, s16);
int Net_fade_check(void);
void stop_three_stream_channels(void);
extern u8 CNFile[];             /* the settings block */
#define NETWORK_UP_ONCE BY_GAME(0xC7E, 0xC81)    /* its flag: the network has been brought up */
extern u8 D_0068C5F1[];             /* the step */
extern u8 D_0068C5F2[];
extern s16 D_0068C5F4[];
extern s16 D_0068C5F8[];
extern u8 D_0068C618[];
void Ncm_spr_BG_set(void);
s32 dnas_connect_state_machine(void);
extern s8 D_0068C749[];
extern s8 D_0068C74A[];
int request_bank12_sound_by_event();
extern s32 gMenuPad[];
extern s32 D_003063F8[];
int func_0058D450();
extern u8 D_0068C619[];
void draw_net_screens(void);
extern s32 D_0023C0D4;
int FullFade_IsRunning();
void clear_fullscreen_fade(void);
extern u32 D_0023B620[2];
void FullFade_Start(s32, u32, s32);
int release_scene_subsystems();
int load_font_and_start_text_list();
int go_to_front_end();
int McActInit();
extern u8 D_0068C62E[], D_0068C62F[];
extern s8 D_0068C61A[];
extern s8 D_0068C61B[];
extern s8 D_0068C624[];
extern s8 D_0068C625[];
extern s8 D_0068C626[];
extern s8 D_0068C627[];
extern s8 D_0068C628[];
extern s8 D_0068C629[];
extern s8 D_0068C62A[];
extern s8 D_0068C62B[];
extern s8 D_0068C62C[];
extern s8 D_0068C62D[];

/* The two lists of messages to draw, up to 8 in each: a message's number and its kind. */
typedef struct {
    u8 unk0[2];
    s8 countA;                  /* 0x02 */
    s8 countB;                  /* 0x03 */
    u8 unk4[0xC];
    u8 idA[8];                  /* 0x10 */
    u8 kindA[8];                /* 0x18 */
    u8 idB[8];                  /* 0x20 */
    u8 kindB[8];                /* 0x28 */
} NetMsgQueues;

extern NetMsgQueues D_0068C620;
extern u32 gOptionsWorkMemory[];
void *memset(void *, int, int);
extern s32 D_0068C700[];
#ifdef VERSION_F2
extern u8 *gNetCnfWork;             /* File 2's settings screens' work; the pictures' textures are at 0x110 */
#endif
s32 flReloadTexture(s32 n, s32 *handles);
s32 Render_ApplyState(u8 cmd, u32 arg);

/* Once the network screens are set up, stops drawing all their parts and returns 1; returns 2 before that.
   Both games. */
s32 close_net_screens_when_ready(void) {
    if (!(D_0068C601[0] & 1)) {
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
   Both games. */
s32 net_ready_flag_get(void) {
    return (D_0068C601[0] & 1) == 0 ? 2 : 1;
}

#ifndef VERSION_F2
extern s8 D_0023BD3C;
extern u8 D_0068C600[];
void Ncm_spr_TITLE_set(void);
void Ncm_spr_MESS_SET(void);
void Ncm_spr_MENU_SET(s8 a, s8 b);
void Ncm_menu_disp_req(u8 id);

/* The network start screen's three-way menu: opens once the screens are ready, moves the cursor up and down over
   the entries that are on (the second needs the network to have been up once, the third CNFile's byte 0x960), and
   on confirm returns the entry picked plus 1; -1 for cancel. The settings block is read through a pointer kept for the
   whole function, as the original keeps it in a saved register.
   File 1 only. */
s32 run_net_start_menu(void) {
    s8 *cfg = (s8 *)CNFile;
    s32 r = 0;
    s32 pad;
    s32 c;

    switch (net_common_w.step) {
    case 0:
        if (close_net_screens_when_ready() != 0) {
            D_0068C600[0] = 0;
            net_common_w.step++;
            Net_fade_kill();
            Net_setBGcolor(0);
        }
        break;
    case 1:
        if (net_ready_flag_get() != 0) {
            net_common_w.step++;
            net_common_w.wait = 0xA;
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
        if (net_common_w.wait == 0) {
            pad = read_pad_presses();
            if (pad & 2) {
                c = net_common_w.cursor;
                for (;;) {
                    c++;
                    switch (c) {
                    case 1:
                        if (cfg[NETWORK_UP_ONCE] != 0) {
                            play_cursor_sound();
                            net_common_w.cursor = c;
                            goto moved;
                        }
                        continue;
                    case 2:
                        if (cfg[0x960] != 0) {
                            play_cursor_sound();
                            net_common_w.cursor = c;
                            goto moved;
                        }
                        continue;
                    }
                    break;
                }
            } else if (pad & 1) {
                c = net_common_w.cursor;
                for (;;) {
                    c--;
                    switch (c) {
                    case 0:
                        play_cursor_sound();
                        net_common_w.cursor = c;
                        goto moved;
                    case 1:
                        if (cfg[NETWORK_UP_ONCE] != 0) {
                            play_cursor_sound();
                            net_common_w.cursor = c;
                            goto moved;
                        }
                        continue;
                    }
                    break;
                }
            }
        moved:
            Ncm_mssage_disp_req(net_common_w.cursor + 0x2D);
            if (is_confirm_pressed() != 0) {
                D_0023BD3C = 0;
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
            net_common_w.wait--;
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
#endif
#ifndef VERSION_F2
extern u8 D_0068C5D8[];         /* a copy of the 11 bytes at 0x960 of the settings block */
extern u8 D_0068C5C8[];         /* a copy of the 9 at 0x96B */
extern u8 D_8B90A0[];
void Net_McWorkInit(void);
void Ncm_spr_kill2(s32 mask);
void Ncm_spr_set_diarog_m(void);
void Ncm_spr_set_diarog_s(void);
void queue_net_item_kind2(u8 id);
void *memcpy(void *, const void *, int);

#define NET_CHOICE (*(s16 *)&net_common_w.unkA[0])   /* 0x0A: the yes or no cursor */

/* Asks yes or no and, on yes, clears the 20 bytes at 0x960 of the settings block (keeping a copy) and runs the
   DNAS connection; when that fails, the bytes are put back. After it succeeds a message shows for 90 frames (the
   last 60 can be skipped with confirm). Returns 1 when done, -1 for no, cancel or a failed connection.
   File 1 only. */
s32 run_dnas_reconnect_yes_no(void) {
    u8 *cfg = CNFile;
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
        if (net_ready_flag_get() != 0) {
            Ncm_mssage_disp_req(0x36);
            net_common_w.step++;
            net_common_w.wait = 0xA;
            NET_CHOICE = 1;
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
        if (net_common_w.wait == 0) {
            pad = read_pad_presses();
            if (pad & 1) {
                if (NET_CHOICE != 0) {
                    play_cursor_sound();
                    NET_CHOICE = 0;
                }
            } else if ((pad & 2) && NET_CHOICE != 1) {
                play_cursor_sound();
                NET_CHOICE = 1;
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (NET_CHOICE == 0) {
                    net_common_w.step++;
                } else {
                    net_common_w.step = 100;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                Ncm_spr_kill(2);
                net_common_w.step = 100;
            }
        } else {
            net_common_w.wait--;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x36);
        Net_McWorkInit();
        memcpy(D_0068C5D8, cfg + 0x960, 0xB);
        memcpy(D_0068C5C8, cfg + 0x96B, 9);
        memset(cfg + 0x960, 0, 0xB);
        memset(cfg + 0x96B, 0, 9);
        memset(D_8B90A0, 0, 0x9C);
        net_common_w.unk2[0] = 0;
        net_common_w.step++;
        Ncm_spr_set_diarog_m();
        break;
    case 4:
        Ncm_mssage_disp_req(0x36);
        switch (dnas_connect_state_machine()) {
        case 0:
            break;
        case 1:
            net_common_w.step++;
            Ncm_spr_set_diarog_s();
            net_common_w.wait = 0x5A;
            break;
        case -1:
            net_common_w.step = 100;
            memcpy(cfg + 0x960, D_0068C5D8, 0xB);
            memcpy(cfg + 0x96B, D_0068C5C8, 9);
            break;
        }
        break;
    case 5:
        Ncm_mssage_disp_req(0x36);
        Ncm_mssage_disp_req(0x1A);
        if (--net_common_w.wait <= 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
        } else if (net_common_w.wait < 0x3C && is_confirm_pressed() != 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
        }
        break;
    case 6:
        r = 1;
        break;
    case 100:
        net_common_w.step++;
    case 101:
        r = -1;
        break;
    }
    return r;
}

extern s8 LoadedDeviceType;      /* the network device the driver was loaded for: 1 modem, 2 Ethernet */
extern char *D_0023B618;
extern char D_0068C5A0[];
extern char D_0068C654[];        /* net_common_w + 0x64: the 21-byte name being edited */
extern char D_005F4B80[];
s32 net_yesno_operation_move(void);
s32 run_net_settings_save_menu(void);
s32 func_0058E1E0(void);
void func_0058E1F0(void);
void func_0058E200(s32 x, s32 y, char *text, s32 len, s32 kind);
s32 func_005A8E20(char *text);
void open_first_window(void);
void set_unused_net_part(void);
int sprintf(char *, const char *, ...);
int strlen(const char *);

/* The four-way network settings menu: the device's connection settings (each entry needs its device to be the one
   loaded), the third only once the network has been up, and the fourth the name, with a keyboard to edit it, a check
   that it can be sent, and the save menu. Returns the entry picked plus 1 when the screen closes, -1 for cancel.
   File 1 only. */
s32 run_net_settings_menu(void) {
    s8 *cfg = (s8 *)CNFile;
    s32 r = 0;
    s32 pad;
    s32 c;

    switch (net_common_w.step) {
    case 0:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
            Net_setBGcolor(0);
            Net_fade_kill();
            gNetCommonFlags[0] = 0;
        }
        break;
    case 1:
        if (net_ready_flag_get() != 0) {
            D_0068C600[0] = 0;
            net_common_w.wait = 0xA;
            net_common_w.cursor = 0;
            net_common_w.step++;
            Ncm_spr_BG_set();
            Ncm_spr_TITLE_set();
            Ncm_spr_MESS_SET();
            Ncm_spr_MENU_SET(1, 0);
            set_unused_net_part();
            if (D_0068C601[0] != 0) {
                Net_fade_execute(0, 0xA, 0);
            }
            empty_network_screen_step();
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (net_common_w.wait == 0) {
            pad = read_pad_presses();
            if (pad & 2) {
                play_cursor_sound();
                net_common_w.cursor++;
                net_common_w.cursor %= 4;
                if (net_common_w.cursor == 2 && cfg[NETWORK_UP_ONCE] == 0) {
                    net_common_w.cursor++;
                    net_common_w.cursor %= 4;
                }
            } else if (pad & 1) {
                play_cursor_sound();
                net_common_w.cursor += 3;
                net_common_w.cursor %= 4;
                if (net_common_w.cursor == 2 && cfg[NETWORK_UP_ONCE] == 0) {
                    net_common_w.cursor += 3;
                    net_common_w.cursor %= 4;
                }
            }
            Ncm_mssage_disp_req(net_common_w.cursor + 0x29);
            if (is_confirm_pressed() != 0) {
                D_0023BD3C = 0;
                Ncm_spr_kill(0x200);
                switch (net_common_w.cursor) {
                case 0:
                    if (LoadedDeviceType == 2) {
                        net_common_w.unk2[0] = 0;
                        net_common_w.step = 0xA;
                        Ncm_spr_set_diarog_s();
                        NET_CHOICE = 0;
                        net_common_w.fade = 0x5A;
                        net_common_w.wait = 0x1E;
                        break;
                    }
                    goto wrong_device;
                case 1:
                    if (LoadedDeviceType == 1) {
                        net_common_w.unk2[0] = 0;
                        net_common_w.step = 0xA;
                        Ncm_spr_set_diarog_s();
                        net_common_w.fade = 0x5A;
                        net_common_w.wait = 0x1E;
                        NET_CHOICE = 1;
                        break;
                    }
                wrong_device:
                    net_common_w.unk2[0] = 0;
                    net_common_w.step++;
                    Ncm_spr_set_diarog_s();
                    net_common_w.fade = 0x5A;
                    net_common_w.wait = 0x1E;
                    break;
                case 2:
                    if (cfg[NETWORK_UP_ONCE] == 1) {
                        if (LoadedDeviceType == 2) {
                            net_common_w.unk2[0] = 0;
                            net_common_w.step = 0xA;
                            Ncm_spr_set_diarog_s();
                            NET_CHOICE = 0;
                            net_common_w.fade = 0x5A;
                            net_common_w.wait = 0x1E;
                            break;
                        }
                    } else {
                        if (LoadedDeviceType == 1) {
                            net_common_w.unk2[0] = 0;
                            net_common_w.step = 0xA;
                            Ncm_spr_set_diarog_s();
                            net_common_w.fade = 0x5A;
                            net_common_w.wait = 0x1E;
                            NET_CHOICE = 1;
                            break;
                        }
                    }
                    net_common_w.unk2[0] = 0;
                    net_common_w.step++;
                    Ncm_spr_set_diarog_s();
                    net_common_w.fade = 0x5A;
                    net_common_w.wait = 0x1E;
                    break;
                case 3:
                    net_common_w.step = 0x14;
                    net_common_w.wait = 0xA;
                    memset(D_0068C654, 0, 0x15);
                    memcpy(D_0068C654, D_0023B618 + 0x88, 0x80);
                    break;
                }
            } else if (is_cancel_pressed() != 0) {
                net_common_w.step = 0x1E;
                Net_fade_execute(0, 0x14, 1);
            }
        } else {
            net_common_w.wait--;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x35);
        if (--net_common_w.fade == 0) {
            net_common_w.step++;
            Ncm_spr_kill(0x400);
            Ncm_spr_kill(0x80);
            Ncm_spr_kill(0x100);
            break;
        }
        switch (net_common_w.cursor) {
        case 0:
            Ncm_mssage_disp_req(0x11);
            break;
        case 1:
            Ncm_mssage_disp_req(0x1C);
            break;
        case 2:
            if (cfg[NETWORK_UP_ONCE] == 1) {
                Ncm_mssage_disp_req(0x11);
            } else {
                Ncm_mssage_disp_req(0x1C);
            }
            break;
        }
        if (net_common_w.wait == 0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.step++;
                Ncm_spr_kill(0x400);
                Ncm_spr_kill(0x80);
                Ncm_spr_kill(0x100);
            } else {
                Ncm_menu_disp_req(0);
            }
        } else {
            net_common_w.wait--;
            Ncm_menu_disp_req(0);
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
        if (NET_CHOICE == 0) {
            Ncm_mssage_disp_req(0x12);
        } else {
            Ncm_mssage_disp_req(0x1D);
        }
        if (net_common_w.wait == 0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.step = 2;
                Ncm_spr_kill(0x400);
                open_first_window();
            } else {
                Ncm_menu_disp_req(0);
            }
        } else {
            net_common_w.wait--;
            Ncm_menu_disp_req(0);
        }
        break;
    case 0x14:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (net_common_w.wait == 0) {
            c = func_0058E1E0();
            if (c != 0) {
                if (c != -1) {
                    net_common_w.step++;
                    net_common_w.wait = 0xA;
                    NET_CHOICE = 1;
                    memset(D_0068C5A0, 0, 0x28);
                    sprintf(D_0068C5A0, D_005F4B80, 0);
                    func_005A8E20(D_0068C5A0);
                    memset(D_0068C654, 0, 0x15);
                    sprintf(D_0068C654, D_005F4B80, D_0068C5A0);
                    Ncm_spr_set_diarog_m();
                    Ncm_spr_D_MENU_set(0xC, 0);
                } else {
                    net_common_w.step = 2;
                    open_first_window();
                }
                func_0058E1F0();
            }
        } else if (--net_common_w.wait == 0) {
            func_0058E200(0x4C, 0x12A, D_0068C654, 0x14, 2);
        }
        break;
    case 0x15:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(0x6C);
        queue_net_item_kind2(7);
        Ncm_menu_disp_req(0xC);
        if (net_common_w.wait == 0) {
            pad = read_pad_presses();
            if (pad & 1) {
                if (NET_CHOICE != 0) {
                    play_cursor_sound();
                    NET_CHOICE--;
                }
            } else if (pad & 2) {
                if (NET_CHOICE != 2) {
                    play_cursor_sound();
                    NET_CHOICE++;
                }
            }
            NET_CHOICE %= 3;
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                Ncm_spr_kill(0x400);
                switch (NET_CHOICE) {
                case 0:
                    if (D_0068C654[0] == 0) {
                        net_common_w.step = 0x19;
                        net_common_w.wait = 0xA;
                    } else {
                        net_common_w.step++;
                        net_common_w.wait = 0xA;
                        memset(D_0023B618 + 0x88, 0, 0x80);
                        memcpy(D_0023B618 + 0x88, D_0068C654, strlen(D_0068C654));
                    }
                    break;
                case 1:
                    net_common_w.step = 0x14;
                    net_common_w.wait = 0xA;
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
            net_common_w.wait--;
        }
        break;
    case 0x16:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (--net_common_w.wait <= 0) {
            net_common_w.step++;
            net_common_w.wait = 0xA;
            Ncm_spr_set_diarog_m();
            Ncm_spr_D_MENU_set(0, 2);
        }
        break;
    case 0x17:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(0x74);
        Ncm_menu_disp_req(4);
        if (net_common_w.wait == 0) {
            switch (net_yesno_operation_move()) {
            case 1:
                net_common_w.unk2[0] = 0;
                net_common_w.unk2[1] = 0;
                net_common_w.wait = 0;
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
            net_common_w.wait--;
        }
        break;
    case 0x18:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        switch (run_net_settings_save_menu()) {
        case 1:
            Ncm_spr_kill(0x400);
            net_common_w.wait = 0;
            net_common_w.step = 2;
            open_first_window();
            break;
        case -1:
            Ncm_spr_kill(0x400);
            net_common_w.wait = 0;
            net_common_w.step = 2;
            open_first_window();
            break;
        }
        break;
    case 0x19:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        if (--net_common_w.wait <= 0) {
            net_common_w.step++;
            net_common_w.wait = 0x96;
            Ncm_spr_set_diarog_m();
        }
        break;
    case 0x1A:
        Ncm_mssage_disp_req(0x35);
        Ncm_menu_disp_req(0);
        queue_net_item_kind2(6);
        Ncm_mssage_disp_req(0x77);
        if (net_common_w.wait == 0) {
            Ncm_spr_kill(0x400);
            net_common_w.step = 0x14;
            net_common_w.wait = 0xA;
            memset(D_0068C654, 0, 0x15);
            memcpy(D_0068C654, D_0023B618 + 0x88, strlen(D_0023B618 + 0x88));
        } else if (--net_common_w.wait < 0x78 && is_confirm_pressed() != 0) {
            Ncm_spr_kill(0x400);
            net_common_w.step = 0x14;
            net_common_w.wait = 0xA;
            memset(D_0068C654, 0, 0x15);
            memcpy(D_0068C654, D_0023B618 + 0x88, strlen(D_0023B618 + 0x88));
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
#ifndef VERSION_F2
extern s32 D_0068C670[];
extern s32 D_0023C244;
s32 Net_LoadOverlay();
void Ncm_spr_DNAS_set(void);
void Ncm_spr_PRG_BAR_set(void);
void Ncm_spr_DNAS_ERR_set(void);
s32 start_cancel_check(s16 *heldFrames);
s32 func_007437E0(s8 *step, s16 *time, s16 *progress, s8 install);

#define NET_DNAS_STEP (*(s8 *)&net_common_w.unk2[1])  /* 0x03: the DNAS check's own step */
#define NET_DNAS_STATE net_common_w.unkA[0xB]          /* 0x15 */

#ifdef NON_MATCHING /* 1 word off (355 against 354): the original loads the 1 of the step test into a0 in the delay slot
                       of the test for 2; mine loads it into v1 after a nop */
/* The DNAS disc check screen: loads the overlay, fades in, shows the DNAS window and progress bar while
   func_007437E0 runs the check (holding cancel stops it), then fades out. Returns 1 when the check passed, -1 after
   the error message when it failed.
   File 1 only. */
s32 func_0058B3D0(void) {
    s32 r = 0;
    s32 res;

    switch (net_common_w.step) {
    case 0:
        if (Net_LoadOverlay() != 0) {
            net_common_w.step++;
            Net_setBGcolor(0);
            Net_fade_kill();
            net_common_w.fade = 0x1E;
        }
        break;
    case 1:
        if (--net_common_w.fade == 0) {
            NET_DNAS_STEP = 0;
            net_common_w.step++;
            net_common_w.wait = 0;
            NET_DNAS_STATE = 0;
        }
        break;
    case 2:
        if (close_net_screens_when_ready() != 0) {
            net_common_w.step++;
        }
        break;
    case 3:
        if (net_ready_flag_get() != 0) {
            net_common_w.step++;
        }
        break;
    case 4:
        if (Net_fade_execute(0, 0x14, 0) != 0) {
            net_common_w.wait = 0;
            net_common_w.step = 0xA;
            net_common_w.fade = 0xA;
            NET_DNAS_STEP = 0;
            D_0068C670[0] = 0;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_set();
            Ncm_spr_PRG_BAR_set();
        }
        break;
    case 0xA:
        if (--net_common_w.fade <= 0) {
            net_common_w.step = 5;
            NET_DNAS_STATE = 1;
            net_common_w.fade = 0;
            NET_CHOICE = 0;
        }
        break;
    case 5:
        if (start_cancel_check(&NET_CHOICE) != 0) {
            net_common_w.fade = 0x1E;
        }
        res = func_007437E0(&NET_DNAS_STEP, &net_common_w.fade, &net_common_w.wait, 0);
        if (res < 0) {
            net_common_w.unk2[0] = 0;
            net_common_w.step = 0xF;
            net_common_w.fade = 0x38;
            NET_DNAS_STATE = 2;
            NET_DNAS_STEP = 0;
            D_0068C670[0] = D_0023C244;
        } else if (res > 0) {
            net_common_w.unk2[0] = 0;
            net_common_w.step = 0xB;
            net_common_w.fade = 0x18;
            NET_DNAS_STATE = 3;
            NET_DNAS_STEP = 0;
        }
        break;
    case 9:
        if (--net_common_w.fade <= 0) {
            net_common_w.step = 8;
            net_common_w.fade = 0xA;
            net_common_w.wait = 0;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x2000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0xB:
        if (--net_common_w.fade <= 0) {
            net_common_w.step = 0x14;
            net_common_w.wait = 0;
            net_common_w.fade = 0;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 8:
        if (--net_common_w.fade <= 0) {
            net_common_w.step = 100;
            net_common_w.wait = 0x13B;
            net_common_w.fade = 0xD2;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 0xF:
        if (--net_common_w.fade <= 0) {
            net_common_w.wait = 0;
            net_common_w.step = 9;
            net_common_w.fade = 0x2D;
            NET_DNAS_STATE = 3;
        }
        break;
    case 100:
        if (--net_common_w.wait <= 0) {
            net_common_w.step++;
        } else if (net_common_w.wait <= net_common_w.fade && is_confirm_pressed() != 0) {
            net_common_w.step++;
        }
        break;
    case 0x65:
        if (Net_fade_execute(0, 0x14, 1) != 0) {
            net_common_w.step++;
        }
        break;
    case 0x66:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 0x67:
        r = -1;
        break;
    case 0x14:
        if (Net_fade_execute(0, 0x14, 1) != 0) {
            net_common_w.step++;
        }
        break;
    case 0x15:
        if (Net_fade_check() != 0) {
            break;
        }
        net_common_w.step++;
        Ncm_spr_kill_all();
    case 0x16:
        r = 1;
        break;
    }
    return r;
}
#endif
#endif
/* The join screen's yes or no question: opens the dialog once the screens are ready, with the cursor on no, moves it
   with up and down, and fades the screen out on yes. Returns 1 for yes, -1 for no or cancel, 0 while the dialog is
   open.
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
        if (net_ready_flag_get() != 0) {
            net_common_w.step++;
            net_common_w.wait = 0xA;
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
        if (net_common_w.wait == 0) {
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
                net_common_w.fade = 0xF;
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
            net_common_w.wait--;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x13);
        Ncm_mssage_disp_req(0x14);
        Ncm_mssage_disp_req(0x16);
        if (--net_common_w.fade <= 0) {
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
   Both games. */
s32 run_network_start_steps(void) {
    u8 *settings = CNFile;
    s32 done = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        if ((s8)settings[NETWORK_UP_ONCE] == 1 && D_0068C618[0] == 0) {
            D_0068C5F1[0] = 6;
            break;
        }
        settings[NETWORK_UP_ONCE] = 1;
        D_0068C5F1[0]++;
        /* fallthrough */
    case 1:
        if (close_net_screens_when_ready() != 0) {
            D_0068C5F8[0] = 0;
            D_0068C5F1[0]++;
            Net_setBGcolor(0);
            Net_fade_kill();
        }
        break;
    case 2:
        if (net_ready_flag_get() != 0) {
            D_0068C5F1[0]++;
            D_0068C5F4[0] = 10;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Net_fade_execute(0, 0x14, 0);
            D_0068C5F2[0] = 0;
        }
        break;
    case 3:
        D_0068C5F1[0]++;
        break;
    case 4:
        D_0068C5F1[0]++;
        break;
    case 5:
        switch (dnas_connect_state_machine()) {
        case 0:
            break;
        case 1:
            D_0068C618[0] = 0;
            /* fallthrough */
        case -1:
            D_0068C5F1[0]++;
            Net_fade_execute(0, 0x14, 1);
            break;
        }
        break;
    case 6:
        if (Net_fade_check() != 0) {
            break;
        }
        D_0068C5F1[0]++;
        Ncm_spr_kill_all();
        /* fallthrough */
    case 7:
        done = 1;
        break;
    }
    return done;
}

#ifndef VERSION_F2
extern s8 D_0068C74B[];          /* the update check's own step */
extern s8 D_0068C66E[];          /* which error message to show, from 0x51 */
extern s8 D_0068C66F[];          /* 1 when the update patch on the card is not this disc's */
extern s8 D_0068C669[];
extern s32 D_0068C674[];         /* the size of the patch being checked */
extern s32 D_0023C0D0;
extern s32 D_0023C0E4;
extern char D_00639ACC[];        /* this disc's patch name, 10 characters */
extern char D_00639ADC[];        /* and its 4-character version */
extern s32 D_00639AC8[];
extern u8 gUpdatePatchInfo[];    /* the patch's name and version, and its size at 0x14 */
extern u8 gUpdatePatch[0x8000];
extern u8 gUpdatePatchWork[0x8000];
s32 load_net_settings_from_card(void);
s32 run_card_screen(void);
void apply_overlay_patch(s32 a);
void PatchInitCS(void);
int McActSave0Set();
void McActMain(void);
int McActResult();
s32 func_00593730(s32 port);
s32 func_743F50(s8 *step, s16 *count, u8 *data, s32 size, s32 bufSize);
s32 func_743E10(s8 *step, s16 *count, u8 *data, s32 size, s32 bufSize);
s32 func_7437E0(s8 *step, s16 *count, s16 *wait, s32 mode);
int strncmp(const char *, const char *, int);
char *strncpy(char *, const char *, int);

#define PS_STEP (*(u8 *)D_0068C749)     /* this screen's step */
#define PS_SUB (*(u8 *)D_0068C74A)

/* The update patch screen run at the network start: loads the settings and the patch from the card, checks the
   patch (the DNAS check) and applies it; when the card has none, or another disc's, it offers to fetch the patch
   over DNAS, checks it, saves it to the card and applies it. Returns 1 once the patch is in, -1 when given up.
   File 1 only. */
s32 run_net_patch_screen(void) {
    s32 r = 0;
    u8 *info = gUpdatePatchInfo;
    s32 res;

    switch (PS_STEP) {
    case 0:
        switch (PS_SUB) {
        case 0:
            PS_SUB++;
            break;
        default:
            PS_STEP++;
            PS_SUB = 0;
            NET_DNAS_STATE = 0;
            D_0068C66E[0] = 0;
            D_0068C670[0] = 0;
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
            PS_STEP++;
        }
        break;
    case 2:
        if (net_ready_flag_get() != 0) {
            PS_STEP++;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            net_common_w.wait = 0xA;
        }
        break;
    case 3:
        if (--net_common_w.wait <= 0) {
            PS_SUB = 0;
            PS_STEP++;
            D_0068C74B[0] = 0;
            net_common_w.unk2[0] = 0;
            net_common_w.unk2[1] = 0;
            net_common_w.wait = 0;
        }
        break;
    case 4:
        switch (load_net_settings_from_card()) {
        case 0:
            break;
        case 1:
            if (strncmp(D_00639ACC, (char *)info, 10) == 0) {
                D_0068C66F[0] = 0;
                PS_STEP++;
            } else {
                PS_STEP = 0x14;
                D_0068C66F[0] = 1;
            }
            D_0023C0D0 = D_0023C0E4;
            net_common_w.wait = 0xA;
            D_0068C601[0] = 1;
            Net_fade_execute(0, 0x14, 1);
            break;
        case -1:
            PS_STEP = 0x32;
            net_common_w.wait = 0xA;
            break;
        }
        break;
    case 5:
        if (Net_fade_check() == 0) {
            PS_STEP++;
            D_0068C601[0] = 1;
            Ncm_spr_kill_all();
        }
        break;
    case 6:
        if (Net_LoadOverlay(1) != 0) {
            PS_STEP++;
            net_common_w.wait = 0x1E;
        }
        break;
    case 7:
        if (--net_common_w.wait == 0) {
            PS_STEP++;
        }
        break;
    case 8:
        if (close_net_screens_when_ready() != 0) {
            PS_STEP++;
        }
        break;
    case 9:
        if (net_ready_flag_get() != 0) {
            PS_STEP++;
            net_common_w.wait = 0xA;
            Ncm_spr_BG_set();
            Ncm_spr_set_diarog_b();
            Net_fade_execute(0, 0x14, 0);
        }
        break;
    case 0xA:
        Ncm_mssage_disp_req(0x51);
        queue_net_item_kind2(9);
        if (--net_common_w.wait <= 0) {
            D_0068C74B[0] = 0;
            PS_STEP++;
            D_0068C674[0] = *(s32 *)(info + 0x14);
            NET_DNAS_STATE = 1;
            net_common_w.fade = 0;
            D_0068C670[0] = 0;
            memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
        }
        break;
    case 0xB:
        if (D_0068C66F[0] == 0) {
            Ncm_mssage_disp_req(0x51);
            queue_net_item_kind2(9);
        } else {
            Ncm_mssage_disp_req(0x5B);
        }
        res = func_743F50(D_0068C74B, &net_common_w.fade, gUpdatePatchWork, D_0068C674[0], 0x8000);
        if (0 < res) {
            apply_overlay_patch(0);
            PS_SUB = 0;
            net_common_w.wait = 0x5A;
            NET_DNAS_STATE = 3;
            D_0068C74B[0] = 0;
            net_common_w.fade = 0;
            PS_STEP++;
        } else if (res < 0) {
            net_common_w.wait = 0;
            PS_STEP = 0x2C;
            net_common_w.fade = 0x20;
            NET_DNAS_STATE = 2;
            PS_SUB = 0;
            D_0068C74B[0] = 0;
            D_0068C670[0] = D_0023C244;
        }
        break;
    case 0xC:
        if (D_0068C66F[0] == 0) {
            Ncm_mssage_disp_req(0x51);
            queue_net_item_kind2(9);
        } else {
            Ncm_mssage_disp_req(0x5B);
        }
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            Net_fade_execute(0, 0x14, 1);
        } else if (net_common_w.wait < 0x3C && is_confirm_pressed() != 0) {
            PS_STEP++;
            Net_fade_execute(0, 0x14, 1);
        }
        break;
    case 0xD:
        if (Net_fade_check() != 0) {
            break;
        }
        PS_STEP++;
        Ncm_spr_kill_all();
    case 0xE:
        r = 1;
        break;
    case 0x14:
        if (Net_fade_check() == 0) {
            PS_STEP++;
            D_0068C601[0] = 1;
            Ncm_spr_kill_all();
        }
        break;
    case 0x15:
        if (Net_LoadOverlay(1) != 0) {
            PS_STEP++;
            net_common_w.wait = 0x1E;
        }
        break;
    case 0x16:
        if (--net_common_w.wait == 0) {
            PS_STEP++;
        }
        break;
    case 0x17:
        if (close_net_screens_when_ready() != 0) {
            PS_STEP++;
        }
        break;
    case 0x18:
        if (net_ready_flag_get() != 0) {
            NET_CHOICE = 0;
            net_common_w.wait = 0xF;
            PS_STEP++;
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
        if (--net_common_w.wait <= 0) {
            NET_CHOICE = 0;
            net_common_w.wait = 0xE10;
            PS_STEP++;
        }
        break;
    case 0x1A:
        Ncm_mssage_disp_req(0x52);
        Ncm_menu_disp_req(4);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.wait <= 0) {
            NET_CHOICE = 0;
            PS_STEP = 0x46;
            net_common_w.wait = 0xA;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            res = read_pad_presses();
            if (res & 1) {
                if (NET_CHOICE != 0) {
                    NET_CHOICE = 0;
                    play_cursor_sound();
                }
            } else if (res & 2) {
                if (NET_CHOICE != 1) {
                    NET_CHOICE = 1;
                    play_cursor_sound();
                }
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (NET_CHOICE == 0) {
                    PS_STEP++;
                    net_common_w.wait = 0xA;
                } else {
                    PS_STEP = 0x46;
                    net_common_w.wait = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                PS_STEP = 0x46;
                net_common_w.wait = 0xA;
            }
        }
        break;
    case 0x1B:
        Ncm_mssage_disp_req(0x52);
        queue_net_item_kind2(0xA);
        queue_net_item_kind2(0xB);
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            net_common_w.wait = 0xA;
        }
        break;
    case 0x1C:
        Ncm_mssage_disp_req(0x53);
        if (--net_common_w.wait <= 0) {
            D_0068C74B[0] = 0;
            PS_STEP++;
            Net_McWorkInit();
            McActInit(0);
        }
        break;
    case 0x1D:
        Ncm_mssage_disp_req(0x53);
        if (func_00593730(1) != 0) {
            PS_STEP++;
            D_0068C669[0] = D_0023C0D0;
            McActSave0Set(D_0068C669[0], gOptionsWorkMemory[0] + 0x31F000, 0);
        }
        break;
    case 0x1E:
        Ncm_mssage_disp_req(0x53);
        McActMain();
        switch (McActResult()) {
        case -0xFB:
        case 0:
            PS_STEP++;
            net_common_w.wait = 0xA;
            Ncm_spr_kill_all_ex_BG();
            break;
        case -0xFE:
        case -0x100:
        case -0xFD:
        case -0xFC:
            PS_STEP = 0x2A;
            net_common_w.wait = 0xA;
            D_0068C66E[0] = 6;
            break;
        case -0xFF:
            PS_STEP = 0x28;
            net_common_w.wait = 0xA;
            D_0068C66E[0] = 5;
            break;
        }
        break;
    case 0x1F:
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            net_common_w.wait = 0xA;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 0x20:
        if (--net_common_w.wait <= 0) {
            D_0068C74B[0] = 0;
            PS_STEP++;
            NET_DNAS_STATE = 1;
            net_common_w.wait = 0;
            net_common_w.fade = 0;
            NET_CHOICE = 0;
            D_0068C670[0] = 0;
            Ncm_spr_DNAS_set();
            Ncm_spr_PRG_BAR_set();
        }
        break;
    case 0x21:
        if (start_cancel_check(&NET_CHOICE) != 0) {
            net_common_w.fade = 0x1E;
        }
        res = func_7437E0(D_0068C74B, &net_common_w.fade, &net_common_w.wait, 1);
        if (res < 0) {
            PS_SUB = 0;
            PS_STEP = 0x2C;
            net_common_w.fade = 0x20;
            NET_DNAS_STATE = 2;
            D_0068C74B[0] = 0;
            net_common_w.wait = 0;
            D_0068C670[0] = D_0023C244;
        } else if (res > 0) {
            PS_SUB = 0;
            D_0068C74B[0] = 0;
            net_common_w.fade = 0;
            PS_STEP++;
            D_0068C674[0] = D_00639AC8[0];
            memcpy(gUpdatePatch, gUpdatePatchWork, 0x8000);
        }
        break;
    case 0x22:
        res = func_743E10(D_0068C74B, &net_common_w.fade, gUpdatePatch, D_0068C674[0], 0x8000);
        if (0 < res) {
            net_common_w.wait = res;
            PS_STEP = 0x23;
            net_common_w.fade = 0x72;
            NET_DNAS_STATE = 3;
            PS_SUB = 0;
            D_0068C74B[0] = 0;
            *(s32 *)(info + 0x14) = res;
        } else if (res < 0) {
            net_common_w.wait = 0;
            PS_STEP = 0x2C;
            net_common_w.fade = 0x20;
            NET_DNAS_STATE = 2;
            PS_SUB = 0;
            D_0068C74B[0] = 0;
            D_0068C670[0] = D_0023C244;
        }
        break;
    case 0x23:
        if (--net_common_w.fade <= 0) {
            PS_STEP++;
            net_common_w.wait = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x2000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        } else if (net_common_w.fade < 0x3D && is_confirm_pressed() != 0) {
            PS_STEP++;
            net_common_w.wait = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x2000000);
            Ncm_spr_kill(0x2000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x24:
        if (--net_common_w.wait <= 0) {
            net_common_w.unk2[0] = 0;
            PS_STEP++;
            net_common_w.unk2[1] = 0;
            Ncm_spr_set_diarog_b();
            strncpy((char *)info, D_00639ACC, 10);
            strncpy((char *)info + 0xA, D_00639ADC, 4);
        }
        break;
    case 0x25:
        switch (run_card_screen()) {
        case 1:
            D_0068C74B[0] = 0;
            PS_STEP = 0xB;
            D_0068C674[0] = *(s32 *)(info + 0x14);
            net_common_w.fade = 0;
            memcpy(gUpdatePatchWork, gUpdatePatch, 0x8000);
            D_0068C670[0] = 0;
            NET_DNAS_STATE = 1;
            break;
        case -1:
            PS_STEP = 0x26;
            net_common_w.wait = 0xA;
            break;
        }
        break;
    case 0x26:
        if (--net_common_w.wait <= 0) {
            NET_CHOICE = 0;
            PS_STEP = 0x19;
            net_common_w.wait = 0xA;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x28:
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            net_common_w.wait = 0x96;
            D_0068C66E[0] = 5;
        }
        break;
    case 0x29:
        Ncm_mssage_disp_req(D_0068C66E[0] + 0x51);
        if (--net_common_w.wait <= 0) {
            PS_STEP = 0x32;
            net_common_w.wait = 0xA;
        } else if (net_common_w.wait < 0x5B && is_confirm_pressed() != 0) {
            PS_STEP = 0x32;
            net_common_w.wait = 0xA;
        }
        break;
    case 0x2A:
        if (--net_common_w.wait <= 0) {
            PS_STEP = 0x29;
            net_common_w.wait = 0x96;
            D_0068C66E[0] = 6;
        }
        break;
    case 0x2B:
        if (--net_common_w.wait <= 0) {
            PS_STEP = 0x29;
            net_common_w.wait = 0x96;
            D_0068C66E[0] = 7;
        }
        break;
    case 0x2C:
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            NET_DNAS_STATE = 3;
            net_common_w.wait = 0x2D;
            Ncm_spr_kill(0x2000);
        }
        break;
    case 0x2D:
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            net_common_w.wait = 0xA;
            Ncm_spr_kill(0x4000);
            Ncm_spr_kill(0x8000);
            Ncm_spr_kill(0x2000000);
            Ncm_spr_kill(0x400);
        }
        break;
    case 0x2E:
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            net_common_w.wait = 5;
            Ncm_spr_set_diarog_b();
            Ncm_spr_DNAS_ERR_set();
        }
        break;
    case 0x2F:
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            net_common_w.wait = 0x13B;
            net_common_w.fade = 0xD2;
        }
        break;
    case 0x30:
        if (--net_common_w.wait <= 0) {
            NET_CHOICE = 0;
            PS_STEP = 0x46;
            net_common_w.wait = 0xA;
            Ncm_spr_kill(0x4000000);
        } else if (net_common_w.wait <= net_common_w.fade && is_confirm_pressed() != 0) {
            PS_STEP = 0x46;
            net_common_w.wait = 0xA;
            Ncm_spr_kill(0x4000000);
        }
        break;
    case 0x46:
        if (--net_common_w.wait <= 0) {
            NET_CHOICE = 0;
            PS_STEP++;
            net_common_w.wait = 0xF;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x47:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            net_common_w.wait = 0xE10;
        }
        break;
    case 0x48:
        Ncm_mssage_disp_req(0x54);
        Ncm_menu_disp_req(4);
        if (--net_common_w.wait <= 0) {
            NET_CHOICE = 0;
            net_common_w.wait = 0xA;
            PS_STEP++;
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
        } else {
            res = read_pad_presses();
            if (res & 1) {
                if (NET_CHOICE != 0) {
                    NET_CHOICE = 0;
                    play_cursor_sound();
                }
            } else if (res & 2) {
                if (NET_CHOICE != 1) {
                    NET_CHOICE = 1;
                    play_cursor_sound();
                }
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (NET_CHOICE == 0) {
                    Ncm_spr_kill(0x400);
                    PS_STEP++;
                    net_common_w.wait = 0xA;
                } else {
                    PS_STEP = 0x4B;
                    net_common_w.wait = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                PS_STEP = 0x4B;
                net_common_w.wait = 0xA;
            }
        }
        break;
    case 0x49:
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            Ncm_spr_kill_all();
            PatchInitCS();
        }
        break;
    case 0x4A:
        r = -1;
        break;
    case 0x4B:
        if (--net_common_w.wait <= 0) {
            NET_CHOICE = 0;
            PS_STEP = 0x19;
            net_common_w.wait = 0xA;
            Ncm_spr_D_MENU_set(0xB, 2);
        }
        break;
    case 0x32:
        if (--net_common_w.wait <= 0) {
            NET_CHOICE = 0;
            PS_STEP++;
            net_common_w.wait = 0xA;
            Ncm_spr_D_MENU_set(0xB, 1);
        }
        break;
    case 0x33:
        Ncm_mssage_disp_req(0x55);
        Ncm_menu_disp_req(4);
        if (--net_common_w.wait <= 0) {
            PS_STEP++;
            net_common_w.wait = 0xE10;
        }
        break;
    case 0x34:
        Ncm_mssage_disp_req(0x55);
        Ncm_menu_disp_req(4);
        if (--net_common_w.wait <= 0) {
            Ncm_spr_kill(0x80000);
            Ncm_spr_kill(0x100000);
            Ncm_spr_kill2(0x200000);
            NET_CHOICE = 0;
            net_common_w.wait = 0xA;
            PS_STEP++;
            Net_fade_execute(0, 0x14, 1);
        } else {
            res = read_pad_presses();
            if (res & 1) {
                if (NET_CHOICE != 0) {
                    NET_CHOICE = 0;
                    play_cursor_sound();
                }
            } else if (res & 2) {
                if (NET_CHOICE != 1) {
                    NET_CHOICE = 1;
                    play_cursor_sound();
                }
            }
            if (is_confirm_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill(0x200000);
                if (NET_CHOICE == 0) {
                    PS_STEP++;
                    net_common_w.wait = 0xA;
                    Net_fade_execute(0, 0x14, 1);
                } else {
                    PS_STEP = 0x37;
                    net_common_w.wait = 0xA;
                }
            } else if (is_cancel_pressed() != 0) {
                Ncm_spr_kill(0x80000);
                Ncm_spr_kill(0x100000);
                Ncm_spr_kill2(0x200000);
                PS_STEP = 0x37;
                net_common_w.wait = 0xA;
            }
        }
        break;
    case 0x35:
        if (Net_fade_check() == 0) {
            PS_STEP++;
            Ncm_spr_kill_all();
            PatchInitCS();
        }
        break;
    case 0x36:
        r = -1;
        break;
    case 0x37:
        if (--net_common_w.wait <= 0) {
            PS_STEP = 3;
            net_common_w.wait = 0xF;
        }
        break;
    }
    return r;
}
#endif
/* Clears two steps of the network screens and marks the screens as ready.
   Both games. */
void ms_net_patch_set_init(void) {
    D_0068C749[0] = 0;
    D_0068C74A[0] = 0;
    D_0068C601[0] = 1;
}

/* Always 1.
   Both games. */
s32 is_fade_step_done(s32 unused) {
    return 1;
}

/* Plays the sound of a moved cursor.
   Both games. */
void play_cursor_sound(void) {
    request_bank12_sound_by_event(0);
}

/* Plays the sound of confirm.
   Both games. */
void play_confirm_sound(void) {
    request_bank12_sound_by_event(1);
}

/* read_pad_presses: read controller presses.
   Every button pressed this frame, with the repeats of held ones.
   Both games. */
s32 read_pad_presses(void) {
    return gMenuPad[0] | D_003063F8[0];
}

/* LoginPad_Held: login controller, held.
   The buttons pressed this frame on controller 1 (both of its pressed words), or 0 for another controller. The name
   is Monster Hunter 2's and says held, but the words read are the pressed ones.
   File 1 only. */
u32 LoginPad_Held(s8 pad) {
    if (pad != 0) {
        return 0;
    }
    return gPadInputPorts->pressed | gPadInputPorts->pressed2;
}

/* net_shot_ok_ck: check net shot ok.
   Whether confirm (circle) was pressed this frame; plays the confirm sound when it was.
   Both games. */
s32 net_shot_ok_ck(s32 unused) {
    if (gPadInputPorts->pressed & 0x20) {
        play_confirm_sound();
        return 1;
    }
    return 0;
}

/* Whether cancel (cross) was pressed this frame; plays the cancel sound when it was.
   Both games. */
s32 net_shot_ng_ck(s32 unused) {
    if (gPadInputPorts->pressed & 0x10) {
        func_0058D450();
        return 1;
    }
    return 0;
}

/* Whether confirm was pressed, with its sound.
   Both games. */
s32 is_confirm_pressed(void) {
    return net_shot_ok_ck(0);
}

/* Whether cancel was pressed, with its sound.
   Both games. */
s32 is_cancel_pressed(void) {
    return net_shot_ng_ck(0);
}

/* The cursor after the directions in pad: 1 moves it up and 2 down, from 0 to max.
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
   Both games. */
s32 net_yesno_operation_move(void) {
    u16 pad = read_pad_presses();
    s32 old = D_0068C619[0];

    D_0068C619[0] = cursor_index_step(pad, old, 1);
    if (old != D_0068C619[0]) {
        play_cursor_sound();
        return 0;
    }
    if (is_confirm_pressed()) {
        return D_0068C619[0] ? -1 : 1;
    }
    return -(is_cancel_pressed() != 0);
}

/* Empty.
   Both games. */
void Net_work_move(void) {
}

/* The network screens' draw step for one frame.
   Both games. */
void Net_trans_set(void) {
    draw_net_screens();
}

/* Whether the full-screen fade is still going on.
   match: int here, as run_join_yes_no takes the result unextended; is_fade_idle's file declares it s8
   Both games. */
int Net_fade_check(void) {
    D_0023C0D4 = FullFade_IsRunning();
    return (s8) D_0023C0D4;
}

/* Clears the fade state and the pause work.
   Both games. */
void Net_fade_kill(void) {
    D_0023C0D4 = 0;
    clear_fullscreen_fade();
}

/* Starts a full-screen fade of one of two colours, picked by id: `in` 1 fades towards the colour and 0 away from it,
   over half of `frames`.
   Both games. */
s32 Net_fade_execute(s16 id, s32 frames, s16 in) {
    s32 color = D_0023B620[id];
    s32 half = frames / 2;

    FullFade_Start(in, color, half);
    return 1;
}

/* Releases the scene and loads font 6 for a page of text.
   Both games. */
void load_text_page(void) {
    release_scene_subsystems();
    load_font_and_start_text_list(6);
    go_to_front_end();
}

/* Draws no part of the network screens any more.
   Both games. */
void Net_all_reset(void) {
    Ncm_spr_kill_all();
}

/* Clears everything the network screens draw with (Net_all_reset).
   Both games. */
void reset_net_screens(s32 unused) {
    Net_all_reset();
}

/* Empty.
   Both games. */
void Net_work_init_all(void) {
}

/* Empty.
   Both games. */
void Net_setBGcolor(void) {
}

/* Sets the memory card work up, with 1.
   Both games. */
void Net_McWorkInit(void) {
    McActInit(1);
}

/* Empty.
   File 1 only. */
void func_0058D760(void) {
}

/* Empty.
   Both games. */
void Net_demo_camera_set(void) {
}

#ifndef VERSION_F2
/* Where each of the settings screen's text fields is drawn, four halfwords a field: x (-1 to centre it), y, the
   font size and the colour. */
extern s16 D_005E4B30[12 * 4];
extern s16 D_005E4B32[], D_005E4B34[], D_005E4B36[];   /* the same table from its second, third and fourth halfword */
#define FIELD_X(k) D_005E4B30[k]                /* k: the field number times 4 */
#define FIELD_Y(k) D_005E4B32[k]
#define FIELD_SIZE(k) D_005E4B34[k]
#define FIELD_COLOR(k) D_005E4B36[k]
extern s32 D_005E4B10[];         /* the colours */
extern char D_005F4D00[];        /* "%s", then two of the screen's words */
extern char D_005F4D10[];
extern char D_005F4D20[];
extern char D_005F4D08[], D_005F4D18[], D_005F4D28[], D_005F4D38[];   /* the words after them */
extern char D_0068C606[];
extern char D_0068C613[];
extern char D_0068C678[];
extern s8 gNetMode[];
void Text_WidenToDoubleByte(char *src, char *dst);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
void set_active_font_render_flag(s32 on);
void set_active_font_draw_order_second_entry(s32 order);
void set_second_font_clut(s32 clut);
void set_second_font_color(s32 color);
void set_font_glyph_sizes(s32 w, s32 h);
s32 ncm_center_x(u8 *s, s32 width);
void set_active_font_cursor_xy_second_entry(s32 x, s32 y);
void draw_text_no_shadow(char *s);

/* Built at -O4,s, unlike the rest of the file. */
#pragma optimization_level 4
#pragma optimize_for_size on
/* Draws text field `id` of the network settings screens: the name, the settings block's ID and a star for each
   character of its password, the mode, the ID number, the countdown, the server's message, the name being edited,
   the error code and the patch version, each at its place in D_005E4B30.
   File 1 only. */
void NetScreens_DrawField(s32 id) {
    s8 *cfg = (s8 *)CNFile;
    char text[0x80];
    char num[0x14];
    char id5[0xA];
    char count[0xA];
    char ver[0xB];
    s16 n;
    s32 i;
    s32 k;

    memset(text, 0, 0x80);
    switch (id) {
    case 0:
        memset(num, 0, 0x14);
        sprintf(num, D_005F4D00, D_0068C606);
        Text_WidenToDoubleByte(num, text);
        break;
    case 1:
        strcpy(text, (char *)cfg + 0x960);
        break;
    case 2:
        n = strlen((char *)cfg + 0x96B);
        if (n != 0) {
            for (i = 0; i < n; i++) {
                text[i] = '*';
            }
        }
        break;
    case 3:
        if (gNetMode[0] == 0) {
            strcpy(text, D_005F4D08);
        } else {
            strcpy(text, D_005F4D10);
        }
        break;
    case 4:
        if (gNetMode[0] != 0) {
            memset(id5, 0, 0xA);
            sprintf(id5, D_005F4D00, D_0068C613);
            Text_WidenToDoubleByte(id5, text);
        }
        break;
    case 5:
        memset(count, 0, 0xA);
        sprintf(count, D_005F4D18, net_common_w.wait);
        Text_WidenToDoubleByte(count, text);
        strcat(text, D_005F4D20);
        break;
    case 6:
        memcpy(text, D_0068C678, 0x80);
        break;
    case 7:
        memcpy(text, D_0068C654, 0x15);
        break;
    case 8:
        sprintf(text, D_005F4D28, D_0068C670[0]);
        break;
    case 9:
    case 10:
    case 11:
        memset(ver, 0, 0xB);
        strncpy(ver, D_00639ADC, 1);
        strcat(ver, D_005F4D38);
        strncpy(ver + 2, D_00639ADC + 1, 3);
        Text_WidenToDoubleByte(ver, text);
        break;
    }
    k = id * 4;
    set_active_font_render_flag(1);
    set_active_font_draw_order_second_entry(-2);
    set_second_font_clut(0);
    set_second_font_color(D_005E4B10[FIELD_COLOR(k)]);
    set_font_glyph_sizes(FIELD_SIZE(k), FIELD_SIZE(k) - 2);
    if (FIELD_X(k) == -1) {
        set_active_font_cursor_xy_second_entry(ncm_center_x((u8 *)text, FIELD_SIZE(k)), FIELD_Y(k));
    } else {
        set_active_font_cursor_xy_second_entry(FIELD_X(k), FIELD_Y(k));
    }
    draw_text_no_shadow(text);
    set_active_font_render_flag(0);
}
#pragma optimize_for_size reset
#pragma optimization_level reset
#endif
/* Draws nothing more.
   Both games. */
// src: MH1 0x0026C3E0
void Ncm_spr_kill_all(void) {
    net_common_w.parts = 0;
}

/* Draws nothing but the background.
   Both games. */
// src: MH1 0x0026C3F0
void Ncm_spr_kill_all_ex_BG(void) {
    net_common_w.parts = 1;
}

/* Stops drawing the parts in flag. The windows 0x200 and 0x200000 each have a part for closing, which this starts.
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
   Both games. */
// src: MH1 0x0026C490
void Ncm_spr_kill2(s32 mask) {
    net_common_w.parts &= ~mask;
}

/* Empty.
   Both games. */
void Ncm_spr_BG_set(void) {
}

/* Draws the title.
   Both games. */
// src: MH1 0x0026C4D0
void Ncm_spr_TITLE_set(void) {
    net_common_w.parts |= 2;
}

/* Draws the large dialog.
   Both games. */
// src: MH1 0x0026C4F0
void Ncm_spr_set_diarog_b(void) {
    net_common_w.dialogSize = 0;
    net_common_w.parts |= 0x400;
}

/* Draws the middle dialog.
   Both games. */
// src: MH1 0x0026C510
void Ncm_spr_set_diarog_m(void) {
    net_common_w.parts |= 0x400;
    net_common_w.dialogSize = 1;
}

/* Draws the small dialog.
   Both games. */
// src: MH1 0x0026C540
void Ncm_spr_set_diarog_s(void) {
    net_common_w.parts |= 0x400;
    net_common_w.dialogSize = 2;
}

/* Draws the messages.
   Both games. */
// src: MH1 0x0026C570
void Ncm_spr_MESS_SET(void) {
    net_common_w.parts |= 4;
}

/* Opens the first menu's window from the start of its opening animation; a and b are kept for the draw step, and
   what they set in the window is not worked out.
   Both games. */
void Ncm_spr_MENU_SET(s8 a, s8 b) {
    D_0068C624[0] = b;
    D_0068C625[0] = a;
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    gNetCommonFlags[0] |= 0x80;
    gNetCommonFlags[0] |= 0x100;
    gNetCommonFlags[0] |= 0x200;
}

/* Draws part 0x200, the first window, from the start of its opening.
   File 1 only. */
void open_first_window(void) {
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    gNetCommonFlags[0] |= 0x200;
}

/* Opens the second menu's window from the start of its opening animation, keeping a and b for the draw step as
   Ncm_spr_MENU_SET does for the first menu.
   Both games. */
void Ncm_spr_D_MENU_set(s8 a, s8 b) {
    D_0068C626[0] = b;
    D_0068C627[0] = a;
    D_0068C61A[0] = 0;
    D_0068C61B[0] = 0;
    gNetCommonFlags[0] |= 0x80000;
    gNetCommonFlags[0] |= 0x100000;
    gNetCommonFlags[0] |= 0x200000;
}

/* Draws the connecting window from its start.
   Both games. */
// src: MH1 0x0026C640
void Ncm_spr_CON_AN_set(s32 unused) {
    net_common_w.unk38[0] = 0;
    net_common_w.unk38[1] = 0;
    net_common_w.unk38[2] = 0;
    net_common_w.unk38[3] = 0;
    net_common_w.unk38[4] = 0;
    net_common_w.unk38[5] = 0;
    net_common_w.parts |= 0x1000;
}

/* Shows the progress bar.
   Both games. */
void Ncm_spr_PRG_BAR_set(void) {
    gNetCommonFlags[0] |= 0x2000;
}

/* Shows the DNAS disc check's screen, with its animations restarted.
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
   Both games. */
void Ncm_spr_DNAS_ERR_set(void) {
    gNetCommonFlags[0] |= 0x04000000;
}

/* Shows the screen's save-game part (Capcom spells it SVAE).
   Both games. */
void Ncm_spr_SVAE_GAME_set(void) {
    gNetCommonFlags[0] |= 0x10000;
}

/* Sets a part bit (0x20) that the draw routine never tests, so it shows nothing.
   File 1 only. */
void set_unused_net_part(void) {
    gNetCommonFlags[0] |= 0x20;
}

/* Has message id drawn this frame, as kind 0: 0x1F and 0x29 to 0x38 go to the first list, the others up to 0x98
   (File 2: 0x99) to the second.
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
#if defined(VERSION_F2) || defined(VERSION_F1_US)
    case 0x99:
#endif
#ifdef VERSION_F1_US
    case 0x9A: case 0x9B: case 0x9C: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: case 0xA6: case 0xA7:
    case 0xA8: case 0xA9: case 0xAA:
#endif
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 0;
            D_0068C620.countB++;
        }
        break;
    case 0x1F: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
    case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
    case 0x38:
#ifdef VERSION_F1_US
    case 0x9D: case 0x9E: case 0x9F: case 0xA0: /* US File 1's messages run to 0xAA (SLUS_207.65 0x5F7910) */
#endif
        if (D_0068C620.countA < 8) {
            D_0068C620.idA[D_0068C620.countA] = id;
            D_0068C620.kindA[D_0068C620.countA] = 0;
            D_0068C620.countA++;
        }
        break;
    }
}

/* Has error message id, 1 to 13, drawn this frame: kind 3 in the second list. US File 1 has two more, 14 and 15
   (SLUS_207.65 0x5F79E0).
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
#ifdef VERSION_F1_US
    case 14:
    case 15:
#endif
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 3;
            D_0068C620.countB++;
        }
        break;
    }
}

/* Ncm_menu_disp_req: layer shared by the network screens, menu draw request.
   Has item id drawn this frame as kind 1: 0 to 2 go to the first list, 3 to 12 to the second. US File 1 has four
   more: 13 and 14 go to the first list, 15 and 16 to the second (SLUS_207.65 0x5F7A60).
   Both games. */
void Ncm_menu_disp_req(u8 id) {
    switch (id) {
    case 0:
    case 1:
    case 2:
#ifdef VERSION_F1_US
    case 13:
    case 14:
#endif
        if (D_0068C620.countA < 8) {
            D_0068C620.idA[D_0068C620.countA] = id;
            D_0068C620.kindA[D_0068C620.countA] = 1;
            D_0068C620.countA++;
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
#ifdef VERSION_F1_US
    case 15:
    case 16:
#endif
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 1;
            D_0068C620.countB++;
        }
        break;
    }
}

/* Queues menu item id to be drawn this frame as kind 2: items 3, 4 and 6 go in the first list, the others up to 11
   in the second. What kind 2 looks like is not worked out.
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
        if (D_0068C620.countB < 8) {
            D_0068C620.idB[D_0068C620.countB] = id;
            D_0068C620.kindB[D_0068C620.countB] = 2;
            D_0068C620.countB++;
        }
        break;
    case 3:
    case 4:
    case 6:
        if (D_0068C620.countA < 8) {
            D_0068C620.idA[D_0068C620.countA] = id;
            D_0068C620.kindA[D_0068C620.countA] = 2;
            D_0068C620.countA++;
        }
        break;
    }
}

/* Always 0.
   File 1 only. */
s32 func_0058E1D0(void) {
    return 0;
}

/* Always 1.
   File 1 only. */
s32 func_0058E1E0(void) {
    return 1;
}

/* Empty.
   File 1 only. */
void func_0058E1F0(void) {
}

/* Empty.
   File 1 only. */
void func_0058E200(s32 x, s32 y, char *text, s32 len, s32 kind) {
}

/* Clears the load buffer's copy of the saved network settings, 7148 bytes.
   File 1 only. */
void clear_settings_load_buffer(void) {
    memset((void *)(gOptionsWorkMemory[0] + 0x40000), 0, NET_SAVE_SIZE);
}

/* Ends the screens' fade at once: the test it asks, is_fade_step_done, always says the fade is done.
   Both games. */
void end_net_fade(void) {
    if (D_0023C0D4 != 0) {
        if (D_0023C0D4 == 1) {
            if (is_fade_step_done(0) != 0) {
                D_0023C0D4 = 0;
            }
        } else if (is_fade_step_done(1) != 0) {
            D_0023C0D4 = 0;
        }
    }
}

/* Makes picture i of the network screens the texture drawn with; returns 0 when it is not loaded. File 2 keeps the
   pictures in the settings screens' work.
   Both games. */
s32 use_net_picture(s32 i) {
    s32 tex;

#ifdef VERSION_F2
    tex = ((s32 *)(gNetCnfWork + 0x110))[i];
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
