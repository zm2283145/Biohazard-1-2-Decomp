/* FILE 2 ONLY | online > lobby > talking to the server > cnf_work_f2.c */
/* NETWK.BIN, File 2: the steps of File 2's network front end, which reads the network settings from the memory card,
 * asks before joining, connects, passes the DNAS check, opens KDDI's start page and then runs the lobby. Its work is
 * net_common_w, reached through gNetCnfWork; work.mode picks the step. Start at func_005C97B0; the mode runner
 * (func_005C99F0, at 0x005C99F0) is not decompiled yet, and its modes are named in each step's description. */
#include "netwk_cnfwork.h"

#define NET_CNF_FILE_SIZE 0x1BEC

void Ncm_spr_kill_all_ex_BG(void);
void Ncm_err_mssage_disp_req(u8);
extern s8 D_0031F86F[];
extern f32 D_00249198, D_002491EC;   /* match: float literals in small data, kept as data */
extern u8 f2_D_005E5730[];
extern char D_005FCFC0[];
int sprintf(char *, const char *, ...);
void begin_render_pass_once(void);
void set_blend_mode(s32, s32);
void flSetRenderState(s32 cmd, u32 arg);
s32 flReloadTexture(s32 n, s32 *handles);
void func_00594900(u8 *, f32);
s32 close_net_screens_when_ready(void);
void Net_setBGcolor();
void func_0058AD50(void);
void Ncm_mssage_disp_req(u8);
void func_005CAC90(s32);
s32 func_005CAD30(void);
void AreaFade_Start(s32);
void Ncm_spr_BG_set(void);
void Ncm_spr_TITLE_set(void);
void Ncm_spr_set_diarog_m(void);
void register_unique_render_callback_up(void *);
void unregister_render_callback(void *);
void configure_stream_channel_level_ramp(s32, s32, s32);
void AreaFade_ResetAndClearPause(void);
void func_005BC160(void);
s32 InetDisconnect_Poll(void);
void Ncm_spr_SVAE_GAME_set(); /* match: the call passes 10, which the function ignores */
void Ncm_menu_disp_req(u8 id);
s32 is_confirm_pressed(void);
s32 is_cancel_pressed(void);
void Ncm_spr_kill();
void func_005C99A0(void);
s32 load_network_card_icon_asset(u8 *);
s32 func_005CADF0(void);
void McActMain(void);
extern u8 CNFile[];      /* the settings file in memory */
void *memcpy(void *, const void *, unsigned int);
void check_sum_set_cn_file(void *);
s32 check_option_flags();
void func_005C9870(void);
void Net_trans_set();         /* match: the call passes 0, which the function ignores */
void start_net_screens(void);
s32 func_005C99F0(void);
void load_text_page(void);
void clr_set_work(void);
void FrontEnd_Setup(void);
s32 Lobby_RunFrame(void);
void reset_net_screens(s32);
void Net_work_init_all(void);
void Net_fade_kill(void);
s32 set_yn_font(s32 value);
s32 run_settings_screens(void);
extern u32 D_003063E8[];
extern s16 D_0031F866[];
extern u8 D_0031F86D[];
void InetConnectInitialize(void);
s32 InetConnectAll(void);
void Ncm_spr_CON_AN_set(s32);
void Ncm_spr_set_diarog_b(void);
void Ncm_spr_kill_all(void);
void Ncm_spr_PRG_BAR_set(void);
s32 func_005CAA60(void);
extern s32 gOptionsWorkMemory[];
extern u8 D_0023BD3C, gBrowserTopMode;
extern u8 *D_0023C090;
extern char D_0068C4A0[];
extern char f2_D_005FCFE0[];
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);
void Browser_SetWorkArea();
void Browser_Start(u8 mode);
s32 Browser_RunFrame(void);
void close_browser_and_restore_font(void);
void McActInit(s32);

/* Points the work at net_common_w, then clears it, sets it up and runs its page.
   File 2 only. */
void func_005C97B0(void) {
    gNetCnfWork = &net_common_w;
    switch (gNetCnfWork->unk108) {
    case 0:
        start_net_screens();
        gNetCnfWork->unk108++;
        break;
    case 1:
        if (func_005C99F0() != 0) {
            gNetCnfWork->unk108++;
        }
        break;
    case 2:
        load_text_page();
        break;
    }
}

/* Switches the work to a new mode, step 0.
   File 2 only. */
void func_005C9850(u8 mode) {
    gNetCnfWork->mode = mode;
    gNetCnfWork->step = 0;
}

/* Draws the two scrolling layers of the background texture, each moved on and wrapped at 512.
   File 2 only. */
/* match: only at -O4 is the work pointer for each wrap in v0 */
#pragma push
#pragma optimization_level 4
void func_005C9870(void) {
    s32 tex = gNetCnfWork->tex;

    if (tex != 0) {
        gNetCnfWork->scroll0 += D_00249198;
        if (gNetCnfWork->scroll0 >= 512.0f) {
            gNetCnfWork->scroll0 -= 512.0f;
        }
        gNetCnfWork->scroll1 += D_002491EC;
        if (gNetCnfWork->scroll1 >= 512.0f) {
            gNetCnfWork->scroll1 -= 512.0f;
        }
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        func_00594900(f2_D_005E5730, gNetCnfWork->scroll0);
        func_00594900(f2_D_005E5730, gNetCnfWork->scroll1);
    }
}
#pragma pop

/* The front end's draw callback, set while its pages are up: draws the scrolling background when unk158 is set, and
   the menu text (Net_trans_set) unless bit 1 of unkE is set.
   File 2 only. */
void func_005C99A0(void) {
    if (gNetCnfWork->unk158 != 0) {
        func_005C9870();
    }
    if (!(gNetCnfWork->unkE & 2)) {
        Net_trans_set(0);
    }
}

/* Mode 0, the start: waits for the network screens to be ready, clears the front end's results and puts in the
   default name (D_005FCFC0) if the name is empty; 1 when done, and the front end goes on to mode 1.
   File 2 only. */
s32 func_005C9FE0(void) {
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        gNetCnfWork->unk11 = 1;
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            gNetCnfWork->step++;
        }
        break;
    case 2:
        gNetCnfWork->unk2 = 0;
        gNetCnfWork->unk3 = 0;
        gNetCnfWork->unk12 = 0;
        gNetCnfWork->unk28 = 0;
        gNetCnfWork->unk15 = 0;
        gNetCnfWork->unkC = 0;
        gNetCnfWork->unkC = 0;
        if (gNetCnfWork->unk88[0] == 0) {
            memset(gNetCnfWork->unk88, 0, sizeof(gNetCnfWork->unk88));
            sprintf(gNetCnfWork->unk88, D_005FCFC0);
        }
        Net_work_init_all();
        Net_setBGcolor(0);
        func_0058AD50();
        return 1;
    }
    return 0;
}

/* Mode 1: opens the first yes/no page (message 0x37) and waits; 1 when the player says yes (the front end goes on to
   read the memory card, mode 2), -1 when they cancel (it leaves, mode 0x2B).
   File 2 only. */
s32 func_005CA0E0(void) {
    s32 r = 0;

    switch (gNetCnfWork->step) {
    case 0:
        AreaFade_Start(0xA);
        gNetCnfWork->step++;
        Ncm_spr_BG_set();
        Ncm_spr_TITLE_set();
        Ncm_spr_set_diarog_m();
        gNetCnfWork->unk6 = 0xA;
        register_unique_render_callback_up(func_005C99A0);
        break;
    case 1:
        if (--gNetCnfWork->unk6 == 0) {
            Ncm_spr_SVAE_GAME_set(0xA);
            gNetCnfWork->step++;
        }
        break;
    case 2:
        Ncm_mssage_disp_req(0x37);
        Ncm_mssage_disp_req(1);
        Ncm_menu_disp_req(3);
        if (is_confirm_pressed() != 0) {
            gNetCnfWork->step = 3;
            gNetCnfWork->unk4 = 0xF;
            Ncm_spr_kill(0x10000, 3);
        } else if (is_cancel_pressed() != 0) {
            gNetCnfWork->step = 0xA;
            gNetCnfWork->unk4 = 1;
            Ncm_spr_kill(0x10000, 0xA);
        }
        break;
    case 3:
        Ncm_mssage_disp_req(0x37);
        if (--gNetCnfWork->unk4 != 0) {
            break;
        }
        gNetCnfWork->step++;
        /* fallthrough */
    case 4:
        r = 1;
        break;
    case 10:
        r = -1;
        break;
    }
    return r;
}

/* Mode 2: after a short wait, reads and checks the network settings file on the memory card (func_005CAC90, then
   func_005CAD30 each frame until it stops). 1 when that worked, so the front end goes on to its menu (mode 4); -1
   when unk180 reports a failure, and it leaves (mode 0x2B).
   File 2 only. */
s32 func_005CA2A0(void) {
    s32 r = 0;
    u8 *step;
    u8 *p;

    Ncm_mssage_disp_req(0x38);
    step = &gNetCnfWork->step;
    switch (*step) {
    case 0:
        if (gNetCnfWork->unk4 == 0) {
            (*step)++;
            gNetCnfWork->unk2 = 0;
            gNetCnfWork->unk6 = 0xA;
        } else {
            gNetCnfWork->unk4--;
        }
        break;
    case 1:
        if (gNetCnfWork->unk6 > 0) {
            gNetCnfWork->unk6--;
        } else {
            p = &gNetCnfWork->unk2;
            switch (*p) {
            case 0:
                (*p)++;
                gNetCnfWork->unk8 = 0;
                gNetCnfWork->unkA = 0;
                func_005CAC90(0);
                break;
            case 1:
                if (func_005CAD30() == 0) {
                    r = -1;
                    if (gNetCnfWork->unk180 == 0) {
                        r = 1;
                    }
                    gNetCnfWork->step = 0;
                    gNetCnfWork->unk4 = 0xA;
                    Net_work_init_all();
                    Ncm_spr_kill_all();
                }
                break;
            }
        }
        break;
    }
    Ncm_mssage_disp_req(gNetCnfWork->unk16C[0]);
    return r;
}

/* Mode 6, after the player chose to join: starts the yes/no screen with unk10 (set_yn_font) and
   waits for its answer. 1 (answer 1 or 2; 2 also sets unk28) goes on to connect (mode 7); -1 goes back to the menu
   (mode 4).
   File 2 only. */
s32 func_005CA3D0(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_fade_kill();
        break;
    case 1:
        (*step)++;
        set_yn_font(gNetCnfWork->unk10);
        break;
    case 2:
        switch (run_settings_screens()) {
        case 0:
            break;
        case 2:
            gNetCnfWork->unk28 = 1;
            /* fallthrough */
        case 1:
            gNetCnfWork->step = 3;
            break;
        case -1:
            gNetCnfWork->step = 4;
            break;
        }
        break;
    case 3:
        r = 1;
        break;
    case 4:
        r = -1;
        break;
    }
    return r;
}

/* Mode 7: connects to the network (the same steps as File 1's connect_to_network). 1 when connected, so the front end
   goes on to the DNAS check (mode 0x1F); when the connection fails it shows the error page (func_005CAA60) and
   returns -1, back to the menu (mode 4).
   File 2 only. */
s32 func_005CA4E0(void) {
    s32 r = 0;
    s32 state;

    switch (gNetCnfWork->step) {
    case 0:
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        Ncm_spr_PRG_BAR_set();
        Ncm_spr_set_diarog_b();
        gNetCnfWork->unk4 = 0;
        gNetCnfWork->step++;
        break;
    case 1:
        if (D_003063E8[0] & 0x8000) {
            D_0031F866[0] += 2;
        } else {
            D_0031F866[0] = 0;
        }
        state = InetConnectAll();
        gNetCnfWork->unk4 = D_0031F86D[0];
        switch (state) {
        case 2:
            gNetCnfWork->step++;
            break;
        case 4:
            gNetCnfWork->step = 3;
            gNetCnfWork->unk2 = 0;
            break;
        }
        r = 0;
        break;
    case 2:
        Ncm_spr_kill_all();
        r = 1;
        break;
    case 3:
        if (func_005CAA60() != 0) {
            gNetCnfWork->step++;
        }
        break;
    case 4:
        Ncm_spr_kill_all();
        r = -1;
        break;
    }
    return r;
}

/* Mode 0x1A: reads byte 0xC81 of the network settings file (one of the sixteen choice bytes check_option_flags checks;
   what it chooses is not known) and marks the front end by it (2 clears unkC and sets unk12; any other value sets
   unkC). Returns the byte: 1 goes on to the join question (mode 5); on 2 the runner changes nothing and stays in
   this mode.
   File 2 only. */
s32 func_005CA660(void) {
    u8 *file = CNFile;       /* match: the file's address is taken first */

    if ((s8)CNFile[0xC81] == 2) {
        gNetCnfWork->unk12 = 1;
        gNetCnfWork->unkC = 0;
        gNetCnfWork->unkC = 0;
    } else {
        gNetCnfWork->unkC = 1;
        gNetCnfWork->unkC = 1;
    }
    gNetCnfWork->unk10 = 1;
    return (s8)file[0xC81];
}

/* Mode 0x23: opens KDDI's start page (CRS-top.jsp, the address at f2_D_005FCFE0) in the web browser and waits for
   the browser to finish. 1 when the page set byte 0x2E of the browser's result, and the front end goes on to the
   lobby (mode 0x25); 2 when it did not, or -1 when the browser failed, and it leaves (mode 0x28); the page is opened
   again on -100.
   File 2 only. */
s32 func_005CA6C0(void) {
    s32 r = 0;

    switch (gNetCnfWork->step) {
    case 0:
        gNetCnfWork->step++;
        gNetCnfWork->unk4 = 10;
        /* fallthrough */
    case 1:
        if (--gNetCnfWork->unk4 == 0) {
            Net_fade_kill();
            gNetCnfWork->step++;
        }
        break;
    case 2:
        Browser_SetWorkArea((u8 *)(gOptionsWorkMemory[0] + 0x2FF000));
        memset(D_0068C4A0, 0, 0x100);
        strcpy(D_0068C4A0, f2_D_005FCFE0);
        D_0023BD3C = 0;
        gBrowserTopMode = 0;
        Browser_Start(0);
        gNetCnfWork->step++;
        break;
    case 3:
        switch (Browser_RunFrame()) {
        case 0:
            break;
        case 1:
            if (D_0023C090[0x2E] == 0) {
                D_0023BD3C = 0;
                close_browser_and_restore_font();
                r = 2;
            } else {
                D_0023BD3C = 1;
                close_browser_and_restore_font();
                r = 1;
            }
            break;
        case -1:
            D_0023BD3C = 0;
            close_browser_and_restore_font();
            r = -1;
            break;
        case -100:
            D_0023BD3C = 0;
            close_browser_and_restore_font();
            gNetCnfWork->step = 2;
            break;
        }
        break;
    }
    return r;
}

/* Mode 0x25: after the unk2 frames' wait, clears the settings work (clr_set_work) and runs the lobby, returning
   Lobby_RunFrame's answer each frame: 1 ends the front end (mode 0x27), any other answer but 0 leaves it (mode
   0x28).
   File 2 only. */
s32 func_005CA860(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->step;

    switch (*step) {
    case 0:
        (*step)++;
        break;
    case 1:
        if (--gNetCnfWork->unk2 == 0) {
            clr_set_work();
            gNetCnfWork->step++;
            FrontEnd_Setup();
        }
        break;
    case 2:
        r = Lobby_RunFrame();
        break;
    }
    return r;
}

/* Modes 0x28, 0x2A and 0x2B: leaves the front end. Fades the picture and the sound out and stops its draw callback;
   for mode 0x28 it also waits for InetDisconnect_Poll. 1 when done.
   File 2 only. */
s32 f2_func_005CA910(void) {
    switch (gNetCnfWork->step) {
    case 0:
        AreaFade_Start(7);
        gNetCnfWork->unk6 = 0x14;
        gNetCnfWork->step++;
        break;
    case 1:
        if (--gNetCnfWork->unk6 == 0) {
            unregister_render_callback(func_005C99A0);
            configure_stream_channel_level_ramp(0, 0, 8);
            gNetCnfWork->unk6 = 0xA;
            gNetCnfWork->step++;
        }
        break;
    case 2:
        if (--gNetCnfWork->unk6 == 0) {
            AreaFade_ResetAndClearPause();
            Net_work_init_all();
            if (gNetCnfWork->mode == 0x28) {
                func_005BC160();
                gNetCnfWork->step++;
            } else {
                return 1;
            }
        }
        break;
    case 3:
        if (InetDisconnect_Poll() == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* The connection error page: after 20 frames shows the error dialog with the message for the network library's error
   code (D_0031F86F); the page closes after 0x258 frames, or with a button press after the first 0x78. Returns 1 when
   it has closed.
   File 2 only. */
s32 func_005CAA60(void) {
    s32 r = 0;
    u8 *step = &gNetCnfWork->unk2;

    switch (*step) {
    case 0:
        (*step)++;
        gNetCnfWork->unk4 = 0x14;
        Ncm_spr_kill_all_ex_BG();
        break;
    case 1:
        if (--gNetCnfWork->unk4 <= 0) {
            gNetCnfWork->unk2++;
            gNetCnfWork->unk4 = 0x258;
            Ncm_spr_set_diarog_b();
        }
        break;
    case 2:
        switch (D_0031F86F[0]) {
        case -2:
            Ncm_err_mssage_disp_req(3);
            break;
        case -3:
            Ncm_err_mssage_disp_req(4);
            break;
        case -5:
            Ncm_err_mssage_disp_req(5);
            break;
        case -81:
            Ncm_err_mssage_disp_req(1);
            break;
        case -82:
            Ncm_err_mssage_disp_req(2);
            break;
        case -83:
            Ncm_err_mssage_disp_req(6);
            break;
        case -84:
            Ncm_err_mssage_disp_req(7);
            break;
        case -85:
            Ncm_err_mssage_disp_req(8);
            break;
        case -86:
            Ncm_err_mssage_disp_req(0xC);
            break;
        }
        if (--gNetCnfWork->unk4 <= 0) {
            gNetCnfWork->unk2++;
        } else if (gNetCnfWork->unk4 <= 0x1E0 && is_confirm_pressed() != 0) {
            gNetCnfWork->unk2++;
        }
        break;
    case 3:
        (*step)++;
        /* fallthrough */
    case 4:
        r = 1;
        break;
    }
    return r;
}

#pragma push
#pragma opt_common_subs off /* match: loads the buffer offsets first, reloads the work for each store */
/* Sets the front end up for a memory card job: clears the card job's state, keeps the job's kind (only kind 0 is run
   by func_005CAD30), and points the write, read and icon buffers into the shared work area (gOptionsWorkMemory).
   File 2 only. */
void func_005CAC90(s32 x) {
    gNetCnfWork->unkD = 0;
    gNetCnfWork->unk79 = 0;
    gNetCnfWork->unk160 = 0;
    gNetCnfWork->unk161 = 0;
    gNetCnfWork->unk162 = 0;
    gNetCnfWork->unk163 = 0;
    gNetCnfWork->unk164 = 0;
    gNetCnfWork->unk168 = x;
    gNetCnfWork->unk170 = (u8 *)(gOptionsWorkMemory[0] + 0x2FF000);
    gNetCnfWork->unk174 = (u8 *)(gOptionsWorkMemory[0] + 0x31F000);
    gNetCnfWork->unk178 = (u8 *)(gOptionsWorkMemory[0] + 0x33F000);
    McActInit(1);
}
#pragma pop

/* One frame of the memory card job: for kind 0, starts loading the card icon, then runs the card steps
   (func_005CADF0: the card checks, and taking the settings file read from the card) and the card library
   (McActMain). 1 while the job runs, 0 when it is over.
   File 2 only. */
s32 func_005CAD30(void) {
    s8 *step = (s8 *)&gNetCnfWork->unk160;

    switch (*step) {
    case 0:
        switch (gNetCnfWork->unk168) {
        case 0:
            *step = 1;
            break;
        case 1:
        default:
            return 0;
        }
        gNetCnfWork->unk17C = load_network_card_icon_asset(gNetCnfWork->unk178);
        break;
    case 1:
        if (func_005CADF0() == 0) {
            return 0;
        }
        break;
    case 2:
        return 0;
    }
    McActMain();
    return 1;
}

/* Copies the settings file out to the work's write buffer and sets its checksum.
   File 2 only. */
void func_005CB820(void) {
    memcpy(gNetCnfWork->unk170, CNFile, NET_CNF_FILE_SIZE);
    check_sum_set_cn_file(gNetCnfWork->unk170);
}

/* Takes the network settings file just read from the memory card, if its sixteen choice bytes are valid
   (check_option_flags); 1 when they are not, and the file in memory is left alone.
   File 2 only. */
s32 func_005CB860(void) {
    if (check_option_flags(gNetCnfWork->unk174) != 0) {
        return 1;
    }
    memcpy(CNFile, gNetCnfWork->unk174, NET_CNF_FILE_SIZE);
    return 0;
}
