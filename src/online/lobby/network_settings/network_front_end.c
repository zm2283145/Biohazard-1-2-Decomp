/* BOTH GAMES | online > lobby > network settings > network_front_end.c */
/* NETWK.BIN: the network front end's tasks: connecting to and disconnecting from the
   network, the portal page, going on to the lobby, saving the settings to the memory card, loading the screens'
   pictures, and the small movie that plays behind the menus. */
#include "common.h"
#include "capcom/net_save.h"
#include "capcom/types_4.h"
#include "netwk_ver.h"
#include "task.h"

int Ncm_spr_kill_all();
void Ncm_spr_set_diarog_b(void);
extern u8 gNetCommonStep[], gNetCommonSub[];
extern s16 D_0031F866[], D_0031F868[];
void InetConnectInitialize(void);
void Ncm_spr_CON_AN_set(s32 unused);
extern s16 gNetCommonTimer[];
extern s16 gMenuPadHeld[];
s32 InetConnectAll(void);
extern u8 D_0031F86D[];
s32 func_00598B80(void);
extern u8 CNFile[];
extern u8 D_0068C5FC[], D_0068C600[], D_0068C602[];
extern s32 D_0023C0B0;
typedef struct { u8 unk0[F1_US(0xC7E, 0xE0E)]; s8 unkC7E; } NetSaveFlag;  /* the byte is at 0xE0E on US File 1 */
void Net_fade_kill(void);
extern s32 gOptionsWorkMemory[];
void *memset(void *, int, int);
void Browser_SetWorkArea();
extern char gBrowserStartUrl[];
extern char D_005F80B0[];
extern s8 gBrowserKeepAccount;
extern s8 gBrowserTopMode;
void Browser_Start(u8 mode);
s32 Browser_RunFrame(void);
extern u8 *gBrowserState;
void close_browser_and_restore_font(void);
void Portal_CloseBrowser(void);
char *strcpy(char *, const char *);
void empty_adjacent_archive_startup_hook(void);
void clr_set_work(void);
void FrontEnd_Reset(void);
s32 Lobby_RunFrame(void);
void AreaFade_ResetAndClearPause(void);
void AreaFade_Start(s32);
extern s16 gNetCountdown[];
void stop_frontend_movie(void);
void InetDisconnect_ClearState();
s32 InetDisconnect_Poll();
int McActInit();
int McActSave0Set();
int McActMain();
int McActResult();
void McActLoadSet(s32 port, s32 buf);
void *memcpy(void *, const void *, int);
void check_sum_set_cn_file(void *);
void McActSaveSet(int, void *);
int McActCheckSet();
s32 McActConChk(s32 port);
int McActFormatSet();
int compute_card_clusters_needed();
extern u8 D_005F80E0[], D_0035C580[];
void load_nested_archive_partition(u8 *, u8 *, s32, s32);
void run_front_end_frame();
void init_front_end_task(); /* the task */
void set_session_byte_3243CD(void);
void set_callback_slot_cleanup(s32, u8 *);
void load_font_and_start_text_list(s32);
void begin_immediate_text_list(void);
void load_named_assets_pair(void);
void configure_network_backend(void);
void Lobby_InitKeyboard(void);
void func_00540080(void);
void load_lobby_dictionary_into_workspace(void);
extern u8 clear_effect_work_callback[];
extern s32 D_0023C270;
extern u8 gAccountList[];
extern u8 D_00306659[];
extern s32 gFrontMovieOn;
extern s32 gFrontMovieFrames;
void pause_frontend_movie(void);
void restart_frontend_movie(void);
void kbdExecServer_flag_clear(void);
void kbdExecServer(void);
void run_net_screens(void *);
void init_net_frontend_reentry(); /* the task */
void Obj_FreeAll(Task *t);
void leave_online_session(void);
s32 close_lobby_socket(void);
extern u16 gOptionsScenario[];
extern char D_005F8110[];
s32 gfx_decode_image_dispatch(char *, s32, s32, s32);
void lz_decompress_halfwords();
s32 rescache_lookup_current(s32);
void rescache_alloc_load_variantA();
void load_single_resource();
int flCompact();
int release_assets_by_key_range();
s32 LobbyDialog_GetGrow(void);
s32 func_0034B0C0(s32);
s32 get_selected_room_field(s32);
s32 func_005BE100(void);
s32 func_005BE130(void);
void clear_frame_callbacks(void);
void go_to_game(void);
extern u8 gBootInfo[];
extern u8 D_002F88B2[], D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
extern s16 D_002F88C0[];
extern u8 D_003065C2[];
extern s16 D_0023BB98;
int Movie_PlaySmallLoop();
void Movie_Destroy(void);

#ifndef VERSION_F2
s32 connect_to_network(void);

s32 disconnect_from_network(void);

s32 func_00596D80(void);

s32 func_00598800(void);

s32 go_to_lobby(void);

s32 leave_net_menus(void);

s32 open_portal_page(void);

s32 set_network_start_flags(void);
void NetFile_RunScreen();
void NetMenu_ChooseConnection();
void NetMenu_EraseLogin();
void NetMenu_Run();
void NetSettings_RunSession();
void NetSetup_Dnas();
void Netcnf_CloseScreens();
void TitleNotice_Run();
void run_join_yes_no();
void run_network_start_steps();
#endif

#ifdef VERSION_F2
/* The lobby archive's name, which network_front_end.c loads. (The words before it are draw_menu_page_lines'
   switch table, which its C now makes.) */
u8 D_005F80E0[12] = "lobby.afs";
#else
u32 D_005E6AC0[44] = {
    (u32)Netcnf_CloseScreens, (u32)TitleNotice_Run, (u32)NetFile_RunScreen, (u32)NetMenu_ChooseConnection,
    (u32)NetMenu_Run, (u32)run_join_yes_no, (u32)NetSettings_RunSession, (u32)connect_to_network,
    (u32)NetMenu_EraseLogin, (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80,
    (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80,
    (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80,
    (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80, (u32)set_network_start_flags, (u32)func_00596D80,
    (u32)func_00596D80, (u32)func_00596D80, (u32)func_00596D80, (u32)run_network_start_steps, (u32)func_00596D80,
    (u32)NetSetup_Dnas, (u32)func_00596D80, (u32)open_portal_page, (u32)func_00596D80, (u32)go_to_lobby,
    (u32)func_00596D80, (u32)func_00598800, (u32)disconnect_from_network, (u32)disconnect_from_network,
    (u32)disconnect_from_network, (u32)leave_net_menus,
};

char D_005F80B0[48] = "https://www01.kddi-mmbb.jp/00000002/CRS-top.jsp";

u8 D_005F80E0[16] = {
    0x6C, 0x6F, 0x62, 0x62, 0x79, 0x2E, 0x61, 0x66, 0x73, 0, 0, 0, 0, 0, 0, 0,
};

char D_005F8110[32] = {
    "\144\141\164\141\134\162\157\155\134\156\145\164\167\153\134\156\145\164\167\153"
    "\056\164\145\170"
};
#endif

/* Always 1.
   File 1 only. */
s32 func_00596D80(void) {
    return 1;
}

extern u8 net_common_w[];
extern s8 gNetReadyFlag[];
extern s16 gNetCommonCursor[];
extern u8 D_0068C5FE[];
extern s8 D_0035EEEE[];
extern u32 D_005E6AC0[];            /* each network screen's step function */
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
void set_active_font_render_flag(s32 on);
void request_stream_or_prior_transition(s32 a, s32 b, s32 c);
void stop_three_stream_channels(void);
void Net_work_move(s32 a);
void Net_trans_set(s32 a);
void start_frontend_movie(void);

#define NET_SCREEN (net_common_w[0])
#define NET_GO(n) (gNetCommonStep[0] = 0, NET_SCREEN = (n), gNetReadyFlag[0] = 0)

/* One frame of the network screens: runs the current screen's step (D_005E6AC0), and when it ends picks the next
   screen from its result; then moves and draws the menus unless bits 0 and 1 of D_0068C5FE stop them. Returns 1
   once the screens are done (screen 39), -1 or 0 when they are left, else 0.
   File 1 only. */
s32 ms_network_sub(void) {
    s32 ret = 0;
    s32 r;

    r = ((s32 (*)(void))D_005E6AC0[NET_SCREEN])();
    if (r != 0) {
        switch (NET_SCREEN) {
        case 0:
            gNetReadyFlag[0] = 1;
            NET_SCREEN = 1;
            break;
        case 1:
            if (r == 1) {
                gNetCommonStep[0] = 0;
                NET_SCREEN = 2;
                gNetReadyFlag[0] = 0;
            } else {
                configure_stream_channel_level_ramp(0, 0, 8);
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x2B;
                gNetReadyFlag[0] = 0;
            }
            break;
        case 2:
            if (r == 1) {
                D_0023C0B0 = 1;
                NET_SCREEN = 4;
                gNetCommonStep[0] = 0;
                gNetReadyFlag[0] = 0;
                if (D_0035EEEE[0] == 0) {
                    gNetCommonCursor[0] = 0;
                } else {
                    gNetCommonCursor[0] = 1;
                }
            } else {
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x2B;
                gNetReadyFlag[0] = 0;
            }
            break;
        case 3:
            switch (r) {
            case 1:
                NET_SCREEN = 4;
                D_0023C0B0 = 1;
                gNetCommonStep[0] = 0;
                gNetReadyFlag[0] = 0;
                break;
            case 2:
                gNetCommonStep[0] = 0;
                D_0023C0B0 = 0;
                NET_SCREEN = 9;
                gNetReadyFlag[0] = 0;
                break;
            case 3:
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x1A;
                gNetReadyFlag[0] = 0;
                break;
            default:
                gNetCommonStep[0] = 0;
                gNetReadyFlag[0] = 0;
                NET_SCREEN = 0x2A;
                ret = -1;
                break;
            }
            break;
        case 4:
            switch (r) {
            case 1:
                gNetCommonStep[0] = 0;
                NET_SCREEN = 5;
                gNetReadyFlag[0] = 0;
                break;
            case 3:
                gNetCommonStep[0] = 0;
                NET_SCREEN = 8;
                gNetReadyFlag[0] = 0;
                break;
            case 2:
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x1A;
                gNetReadyFlag[0] = 0;
                break;
            default:
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x2A;
                gNetReadyFlag[0] = 0;
                break;
            }
            break;
        case 5:
            switch (r) {
            case 1:
                stop_frontend_movie();
                gNetCommonStep[0] = 0;
                NET_SCREEN = 6;
                D_0068C5FE[0] = 3;
                gNetReadyFlag[0] = 0;
                Movie_Destroy();
                break;
            default:
                if (D_0068C600[0] == 0) {
                    gNetCommonStep[0] = 0;
                    NET_SCREEN = 4;
                    gNetReadyFlag[0] = 0;
                    gNetCommonCursor[0] = 0;
                } else {
                    gNetCommonCursor[0] = 1;
                    NET_SCREEN = 4;
                    gNetCommonStep[0] = 0;
                    gNetReadyFlag[0] = 0;
                }
                break;
            }
            break;
        case 6:
            if (r == 1) {
                set_active_font_render_flag(0);
                gNetCommonStep[0] = 0;
                NET_SCREEN = 7;
                gNetReadyFlag[0] = 1;
                D_0068C5FE[0] = 0;
            } else {
                set_active_font_render_flag(0);
                start_frontend_movie();
                gNetCommonStep[0] = 0;
                NET_SCREEN = 4;
                gNetReadyFlag[0] = 1;
                D_0068C5FE[0] = 0;
                request_stream_or_prior_transition(0, 0x3B, 0);
            }
            break;
        case 7:
            if (r == 1) {
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x1F;
                gNetReadyFlag[0] = 0;
            } else {
                start_frontend_movie();
                gNetCommonStep[0] = 0;
                NET_SCREEN = 4;
                gNetReadyFlag[0] = 1;
                request_stream_or_prior_transition(0, 0x3B, 0);
            }
            break;
        case 8:
            if (r == 1) {
                gNetCommonStep[0] = 0;
                NET_SCREEN = 4;
                gNetReadyFlag[0] = 0;
                if (D_0068C600[0] == 0) {
                    gNetCommonCursor[0] = 0;
                } else {
                    gNetCommonCursor[0] = 1;
                }
            } else {
                gNetCommonStep[0] = 0;
                NET_SCREEN = 4;
                gNetCommonCursor[0] = 2;
                gNetReadyFlag[0] = 0;
            }
            break;
        case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        case 20: case 21: case 22: case 23: case 24: case 25: case 27: case 28: case 29: case 30: case 32:
        case 34: case 36: case 38:
            break;
        case 26:
            if (r == 1) {
                gNetCommonStep[0] = 0;
                NET_SCREEN = 5;
                gNetReadyFlag[0] = 0;
            } else {
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x10;
                gNetReadyFlag[0] = 0;
            }
            break;
        case 31:
            stop_frontend_movie();
            gNetCommonStep[0] = 0;
            NET_SCREEN = 0x21;
            gNetReadyFlag[0] = 1;
            break;
        case 33:
            if (r == 1) {
                gNetReadyFlag[0] = 1;
                NET_SCREEN = 0x23;
                gNetCommonStep[0] = 0;
            } else {
                gNetReadyFlag[0] = 1;
                NET_SCREEN = 0x28;
                gNetCommonStep[0] = 0;
            }
            break;
        case 35:
            if (r == 1) {
                gNetReadyFlag[0] = 1;
                NET_SCREEN = 0x25;
                gNetCommonStep[0] = 0;
            } else {
                gNetReadyFlag[0] = 1;
                NET_SCREEN = 0x28;
                gNetCommonStep[0] = 0;
            }
            break;
        case 37:
            if (r == 1) {
                stop_three_stream_channels();
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x27;
            } else {
                gNetCommonStep[0] = 0;
                NET_SCREEN = 0x28;
            }
            break;
        case 39:
            ret = 1;
            break;
        case 40:
            gNetCommonStep[0] = 0;
            NET_SCREEN = 0x2A;
            return 0;
        case 41:
            gNetCommonStep[0] = 0;
            NET_SCREEN = 0x2A;
            return 0;
        case 42:
        case 43:
            return -1;
        }
    }
    if (!(D_0068C5FE[0] & 1)) {
        Net_work_move(0);
    }
    if (!(D_0068C5FE[0] & 2)) {
        Net_trans_set(0);
    }
    return ret;
}
/* Brings the network up: shows the connecting window, then connects until it is up or has failed.
   File 1 only. */
#ifdef VERSION_F1_US
extern s16 gNetFrontPadHeld[];
#define gMenuPadHeld gNetFrontPadHeld
#endif
s32 connect_to_network(void) {
    s32 result = 0;
    s32 state;

    switch (gNetCommonStep[0]) {
    case 0:
        InetConnectInitialize();
        Ncm_spr_CON_AN_set(0);
        Ncm_spr_PRG_BAR_set();
        Ncm_spr_set_diarog_b();
        gNetCommonTimer[0] = 0;
        gNetCommonStep[0]++;
        break;
    case 1:
        if (*(u32 *)gMenuPadHeld & 0x8000) {
            D_0031F866[0] += 2;
        } else {
            D_0031F866[0] = 0;
        }
        state = InetConnectAll();
        gNetCommonTimer[0] = D_0031F86D[0];
        switch (state) {
        case 2:
#ifdef VERSION_F1_US    /* US File 1 stops the music and ends in a step of its own */
            Ncm_spr_kill_all();
            begin_immediate_text_list();
            stop_music();
            gNetCommonStep[0] = 10;
#else
            gNetCommonStep[0]++;
#endif
            break;
        case 4:
            gNetCommonSub[0] = 0;
            gNetCommonStep[0] = 3;
            break;
        }
        result = 0;
        break;
#ifdef VERSION_F1_US
    case 10:
        Ncm_spr_kill_all();
        result = 1;
        begin_immediate_text_list();
        break;
    case 2:
        Ncm_spr_kill_all();
        result = 1;
        begin_immediate_text_list();
        break;
#else
    case 2:
        Ncm_spr_kill_all();
        result = 1;
        break;
#endif
    case 3:
        if (func_00598B80() != 0) {
            gNetCommonStep[0]++;
        }
        break;
    case 4:
        Ncm_spr_kill_all();
        result = -1;
#ifdef VERSION_F1_US
        begin_immediate_text_list();
#endif
        break;
    }
    return result;
}
#ifdef VERSION_F1_US
#undef gMenuPadHeld
#endif

/* Sets the network screens' start-up flags from the saved network byte, and returns it. 1 there means the network
   has been brought up (network_screens.c); 2 is a second state, not yet known, that clears two of the flags and sets
   a third. The settings screens then start in mode 1. File 2 has its own copy in cnf_work_f2.c,
   on its byte.
   File 1 only. */
s32 set_network_start_flags(void) {
    NetSaveFlag *p = (NetSaveFlag *)CNFile;

    if (((NetSaveFlag *)CNFile)->unkC7E == 2) {
        D_0068C5FC[0] = 0;
        D_0023C0B0 = 0;
        D_0068C602[0] = 1;
    } else {
        D_0068C5FC[0] = 1;
        D_0023C0B0 = 1;
    }
    D_0068C600[0] = 1;
    return p->unkC7E;
}

/* Opens the portal's top page in the browser and runs the browser until it ends: 1 or 2 when it was left with or
   without a reason in page, -1 when it failed.
   File 1 only. */
s32 open_portal_page(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
#ifdef VERSION_F1_US    /* US File 1 clears the text list first */
        begin_immediate_text_list();
#endif
        gNetCommonStep[0]++;
        gNetCommonTimer[0] = 0xA;
    case 1:
        if (--gNetCommonTimer[0] == 0) {
            Net_fade_kill();
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(gBrowserStartUrl, 0, 0x100);
        strcpy(gBrowserStartUrl, D_005F80B0);
        gBrowserKeepAccount = 0;
        gBrowserTopMode = 0;
        Browser_Start(0);
        gNetCommonStep[0]++;
        break;
    case 3:
        switch (Browser_RunFrame()) {
        case 0:
            break;
#ifdef VERSION_F1_US
#define CLOSE_PORTAL_BROWSER() Portal_CloseBrowser()
#else
#define CLOSE_PORTAL_BROWSER() close_browser_and_restore_font()
#endif
        case 1:
            if (gBrowserState[0x2E] == 0) {
                gBrowserKeepAccount = 0;
                CLOSE_PORTAL_BROWSER();
                result = 2;
            } else {
                gBrowserKeepAccount = 1;
                CLOSE_PORTAL_BROWSER();
                result = 1;
            }
            break;
        case -1:
            gBrowserKeepAccount = 0;
            CLOSE_PORTAL_BROWSER();
            result = -1;
            break;
        }
        break;
    }
    return result;
}

/* Goes on to the lobby: after the wait its caller set, in frames, releases the network screens' pictures and starts
   the lobby, then runs the lobby's frame each call and returns what that returns.
   File 1 only. */
s32 go_to_lobby(void) {
    s32 r = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        gNetCommonStep[0]++;
        empty_adjacent_archive_startup_hook();
        break;
    case 1:
        if (--gNetCommonSub[0] == 0) {
            clr_set_work();
            gNetCommonStep[0]++;
            FrontEnd_Reset();
        }
        break;
    case 2:
        r = Lobby_RunFrame();
        break;
    }
    return r;
}

/* Always 1.
   File 1 only. */
s32 func_00598800(void) {
    return 1;
}

/* Leaves the menus (a fade, the small movie behind them stopped), then disconnects from the network; 1 once the
   disconnection has finished.
   File 1 only. */
s32 disconnect_from_network(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        AreaFade_Start(7);
        gNetCountdown[0] = 0x14;
        gNetCommonStep[0]++;
        break;
    case 1:
        if (--gNetCountdown[0] == 0) {
            stop_frontend_movie();
            gNetCountdown[0] = 0xA;
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        if (--gNetCountdown[0] == 0) {
            AreaFade_ResetAndClearPause();
            Net_work_init_all();
            InetDisconnect_ClearState();
            gNetCommonStep[0]++;
        }
        break;
    case 3:
        if (InetDisconnect_Poll() == 1) {
            gNetCommonStep[0]++;
        }
        break;
    case 4:
        result = 1;
        break;
    }
    return result;
}

/* Leaves the menus: starts fade 7, stops the small movie after 20 frames and ends the fade 10 frames later; 1 once
   done.
   File 1 only. */
s32 leave_net_menus(void) {
    s32 result = 0;

    switch (gNetCommonStep[0]) {
    case 0:
        AreaFade_Start(7);
        gNetCountdown[0] = 0x14;
        gNetCommonStep[0]++;
        break;
    case 1:
        if (--gNetCountdown[0] == 0) {
            stop_frontend_movie();
            gNetCountdown[0] = 0xA;
            gNetCommonStep[0]++;
        }
        break;
    case 2:
        if (--gNetCountdown[0] == 0) {
            AreaFade_ResetAndClearPause();
            result = 1;
        }
        break;
    }
    return result;
}

/* Sets the memory card work up, with 1.
   Both games. */
void init_card_work(void) {
    McActInit(1);
}

/* Starts saving `data` to the memory card in slot 1, as a new save (libmc's McActSave0Set).
   Both games. */
void start_card_save(int data) {
    McActSave0Set(0, data, 0);
}

/* Runs the memory card job for a frame.
   Both games. */
void run_card_job(void) {
    McActMain();
    McActResult();
}

/* Starts loading from the memory card in slot 1 into `data` (McActLoadSet).
   File 1 only. */
void start_card_load(s32 data) {
    McActLoadSet(0, data);
}

/* Copies the network settings to dst, puts their flags right and starts saving them.
   Both games. */
void save_net_settings(void *dst) {
    memcpy(dst, CNFile, NET_SAVE_SIZE);
    check_sum_set_cn_file(dst);
    McActSaveSet(0, dst);
}

/* Starts the check of the memory card.
   Both games. */
void start_card_check(void) {
    McActCheckSet();
}

/* Runs one step of the memory card job and returns the card check's result for slot 1.
   Both games. */
s32 step_card_check(void) {
    McActMain();
    return McActConChk(0);
}

/* Starts formatting the memory card in slot 1.
   File 1 only. */
void start_card_format(void) {
    McActFormatSet(0);
}

/* Works out how much room the save needs.
   File 1 only. */
void measure_save_size(void) {
    compute_card_clusters_needed();
}

/* Opens the archive lobby.afs.
   Both games. */
void open_lobby_afs(void) {
    load_nested_archive_partition(D_005F80E0, D_0035C580, 2, 1);
}

/* The front end's task: its set-up, then its frames.
   File 1 only. */
void run_front_end_task(Task *t) {
    switch (t->step) {
    case 0:
        init_front_end_task(t);
        break;
    case 1:
        run_front_end_frame(t);
        break;
    }
}

/* The front end task's set-up: fonts, textures, network, sound archive, dictionary and the browser's work, with the
   network settings cleared.
   File 1 only. */
void init_front_end_task(Task *t) {
    set_session_byte_3243CD();
    t->step++;
    set_callback_slot_cleanup(4, clear_effect_work_callback);
    load_font_and_start_text_list(7);
    begin_immediate_text_list();
    load_named_assets_pair();
    if (D_0023C270 == 0) {
        configure_network_backend();
        D_0023C270 = 1;
    }
    open_lobby_afs();
    Lobby_InitKeyboard();
    func_00540080();
    load_lobby_dictionary_into_workspace();
    memset(gAccountList, 0, 0xA28);
    memset(CNFile, 0, NET_SAVE_SIZE);
    Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
    D_00306659[0] = 1;
}

/* The front end task's frame: reads the USB keyboard and runs the network screens. The small movie behind them is
   paused after 108000 frames (half an hour) and started again ten frames later.
   File 1 only. */
void run_front_end_frame(void *a) {
    if (gFrontMovieOn == 1) {
        gFrontMovieFrames++;
        if (gFrontMovieFrames == 108000) {
            pause_frontend_movie();
        }
        if (gFrontMovieFrames == 108000 + 10) {
            restart_frontend_movie();
        }
    }
    kbdExecServer_flag_clear();
    kbdExecServer();
    run_net_screens(a);
}

/* The task for coming back to the front end: its set-up, then its frames.
   File 1 only. */
void dispatch_net_frontend_reentry(Task *t) {
    switch (t->step) {
    case 0:
        init_net_frontend_reentry(t);
        break;
    case 1:
        Obj_FreeAll(t);
        break;
    }
}

/* The set-up of coming back to the front end: loads what it needs, closes the connection, then starts the lobby.
   File 1 only. */
void init_net_frontend_reentry(Task *t) {
    s32 r;

    switch (t->sub) {
    case 0:
        t->sub++;
        gOptionsScenario[0] = 0xFFFF;
        memset(gAccountList, 0, 0xA28);
    case 1:
        set_callback_slot_cleanup(4, clear_effect_work_callback);
        load_font_and_start_text_list(7);
        if (D_0023C270 == 0) {
            configure_network_backend();
            D_0023C270 = 1;
        }
        open_lobby_afs();
        leave_online_session();
        t->sub++;
        break;
    case 2:
        if ((r = close_lobby_socket()) != 0) {
            t->step++;
            t->sub = 0;
            D_0031F866[0] = 0x64;
            D_0031F868[0] = r;
            FrontEnd_Reset();
        }
        break;
    }
}

/* Loads the eight pictures of the network screens from one packed file, six into the first cache and two into the
   second, reusing any already cached.
   File 1 only. */
void load_net_pictures(s32 *first, s32 *second) {
    char path[0x100];
    s32 id;
    s32 i;
    u16 saved;
    s32 handle;
    s32 base;
    s32 packed;

    base = gOptionsWorkMemory[0];
    id = 0x4000;
    packed = base + 0x100000;
    saved = gOptionsScenario[0];
    gOptionsScenario[0] = 0xFFFF;
    strcpy(path, D_005F8110);
    if (gfx_decode_image_dispatch(path, base, 0x10001, 0) == 0) {
        gOptionsScenario[0] = saved;
        return;
    }
    lz_decompress_halfwords(base, packed);
    for (i = 0; i < 6; i++, packed += 0x10500, id++) {
        handle = rescache_lookup_current(id);
        if (handle != 0) {
            *first++ = handle;
        } else {
            rescache_alloc_load_variantA(id, packed);
            *first++ = rescache_lookup_current(id);
        }
    }
    for (; i < 8; id++, i++, packed += 0x10500) {
        handle = rescache_lookup_current(id);
        if (handle != 0) {
            *second++ = handle;
        } else {
            rescache_alloc_load_variantA(id, packed);
            *second++ = rescache_lookup_current(id);
        }
    }
#ifdef VERSION_F1_US
    /* US File 1 also loads a ninth picture, 0x30000 bytes further on. */
    if (rescache_lookup_current(id) == 0) {
        rescache_alloc_load_variantA(id, packed + 0x30000);
    }
#endif
    load_single_resource();
}

/* clr_set_work: clear set work.
   Releases the network screens' pictures.
   Both games. */
void clr_set_work(void) {
    release_assets_by_key_range(0x4000, BY_GAME(8, 9));
    release_assets_by_key_range(0x4100, 1);
    flCompact();
}

/* Goes from the lobby back to the offline game's front end, keeping what the room's fields say
   for it. File 2's record is longer, and it applies the option flags itself. */
#ifdef VERSION_F2
s32 func_34E4F0(s32);
void apply_option_flags(void);
void use_one_try(void);
/* Starts the game from the online lobby: copies the room's scenario and settings into the start-up cache the offline
   game reads, releases the lobby's pictures and effects, and switches to the game's task. File 2's record is longer,
   and it applies the option flags itself.
   File 2 only. */
void start_game_from_lobby(void) {
    AreaFade_ResetAndClearPause();
    memset(gBootInfo, 0, 0x36);
    D_002F88B6[0] = LobbyDialog_GetGrow();
    D_002F88B3[0] = func_34E4F0(LobbyDialog_GetGrow());
    D_002F88B8[0] = get_selected_room_field(0);
    D_002F88C0[0] = get_selected_room_field(1);
    D_002F88BC[0] = get_selected_room_field(2);
    D_002F88B2[0] = func_005BE100();
    apply_option_flags();
    use_one_try();
    clr_set_work();
    clear_frame_callbacks();
    D_003065C2[0] = 1;
    D_0023BB98 = 0;
    go_to_game();
}
#else
/* Starts the game from the online lobby: copies the room's scenario and settings into the start-up cache the offline
   game reads, releases the lobby's pictures and effects, and switches to the game's task. File 2's record is longer,
   and it applies the option flags itself.
   File 1 only. */
#ifdef VERSION_F1_US
void release_big_font(void);
#endif
void start_game_from_lobby(void) {
    u8 *p;

    AreaFade_ResetAndClearPause();
    p = gBootInfo;
    memset(p, 0, 0x30);
    D_002F88B6[0] = LobbyDialog_GetGrow();
    D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
    D_002F88B8[0] = get_selected_room_field(0);
    D_002F88C0[0] = get_selected_room_field(1);
    D_002F88BC[0] = get_selected_room_field(2);
    D_002F88B2[0] = func_005BE100();
    if (func_005BE130() != 0) {
        p[1] |= 2;
    } else {
        p[1] &= ~2;
    }
#ifdef VERSION_F1_US
    release_big_font();     /* regional/text/big_font_us_f1.c */
#endif
    clr_set_work();
    clear_frame_callbacks();
    D_003065C2[0] = 1;
    D_0023BB98 = 0;
    go_to_game();
}
#endif

/* Starts the small movie behind the menus, unless it is on.
   File 1 only. */
void start_frontend_movie(void) {
    if (gFrontMovieOn == 0) {
        Movie_PlaySmallLoop();
        gFrontMovieOn = 1;
        gFrontMovieFrames = 1;
    }
}

/* Starts the small movie behind the menus and its frame count.
   File 1 only. */
void restart_frontend_movie(void) {
    Movie_PlaySmallLoop();
    gFrontMovieOn = 1;
    gFrontMovieFrames = 1;
}

/* Stops the small movie, if it is on.
   File 1 only. */
void stop_frontend_movie(void) {
    if (gFrontMovieOn != 0) {
        Movie_Destroy();
        gFrontMovieOn = 0;
        gFrontMovieFrames = 0;
    }
}

/* Stops the small movie but leaves it marked as on, so that run_front_end_frame starts it again; with none on,
   clears its frame count.
   File 1 only. */
void pause_frontend_movie(void) {
    if (gFrontMovieOn == 0) {
        gFrontMovieFrames = 0;
        return;
    }
    Movie_Destroy();
}
