/* BOTH GAMES | online > lobby > menus > online_front_end_short.c */
/* NETWK.BIN: short functions of the online front end. */
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
extern s32 gScreenWorkMem[];
extern s32 D_008B90EC[];

int AskRom_SetDictionary();
int load_font_and_start_text_list();
#ifdef VERSION_F2
void load_eighth_font_into_own_block(void);
#endif
int set_active_font_render_flag();
s32 load_lobby_dictionary_into_workspace(void);
int load_missing_lobby_textures();
int load_named_assets_pair();
int clear_overlay_callback_pool();
int LobbyConnect_ResetRetries();
int release_scene_model_motion_caches_and_mode3_service_candidate();
void clear_frame_callbacks(void);
extern s8 gLobbyScreen[];
extern s8 gLobbyScreenStep[];
extern s8 gNetFront[];
extern s8 D_0062EB91[];
extern f32 D_0062EB98[];
extern f32 D_0062EB9C[];

#ifdef VERSION_F1_US
void load_big_font(void);
#endif
/* Loads what the lobby needs: the font, its textures and the dictionary for the soft keyboard (File 2 loads an image
   in place of the font).
   Both games. */
void Lobby_LoadFontAndDictionary(void) {
    s32 temp_v0;

#ifdef VERSION_F2
    load_eighth_font_into_own_block();
#elif defined(VERSION_F1_US)
    load_big_font();
#else
    load_font_and_start_text_list(7);
#endif
    set_active_font_render_flag(1);
    load_missing_lobby_textures(0, 0, 0);
    load_named_assets_pair();
#ifndef VERSION_F2_PAL
    temp_v0 = load_lobby_dictionary_into_workspace();
    if (temp_v0 != 0) {
        AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, F2_WEST(0x32100, 0x38000)), temp_v0);
        return;
    }
    AskRom_SetDictionary(0, 0);
#endif
}

extern s8 gLobbyScreenStep[], gNetFront[];
extern u8 gBrowserLeaving;
void set_background_colour(s32);
void Lobby_GetTimeLimit(s8 *);

/* The front end's first screen: loads the font, then the dictionary for the soft keyboard, and goes on to screen 1
   with its countdown set.
   File 1 only. */
void func_005402C0(void) {
    s8 *w = gNetFront;
    s32 r;

    switch (gLobbyScreenStep[0]) {
    case 0:
        set_background_colour(0);
#ifdef VERSION_F1_US    /* US File 1 calls a function of its main program that takes nothing (SLUS_207.65 0x1B4A60) */
        load_big_font();
#else
        load_font_and_start_text_list(7);
#endif
        set_active_font_render_flag(1);
        w[0x41B]++;
        break;
    case 1:
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            AskRom_SetDictionary(gScreenWorkMem[0] + 0x47640, r);
        } else {
            AskRom_SetDictionary(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + NFU(0x53C)) = 0xE10;
        Lobby_GetTimeLimit(w + NFU(0x540));
        gBrowserLeaving = 0;
        break;
    }
}

extern s32 gCtrl[];
extern s32 gCtrlCur[];
extern s32 gCtrlRepeat[];
extern s32 gNetPad[];
extern s32 gNetPadPressed[];
extern s32 gNetPadRepeat[];
extern s8 D_0062E67A[];
void populate_lobby_keyboard_snapshot_adapter(void);
void AccountPage_Run(void);
void run_account_screens_frame(void);
void func_005400D0(void);
void func_005402C0(void);
void func_005404A0(void);
void func_005404B0(void);
s32 LobbyConnect_RunStep(void);
void InetDisconnect_Run(void);
void func_005BC370(void);

/* NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/lobby_frame_f2.c. */
/* The lobby's frame: takes the pad words, then runs the screen gLobbyScreen names (0 to 9). Only screen 5 passes its
   result on.
   File 1 only. */
s32 Lobby_RunFrame(void) {
    populate_lobby_keyboard_snapshot_adapter();
    D_0062E67A[0] = 0;
    gNetPadPressed[0] = gCtrl[0];
    gNetPad[0] = gCtrlCur[0];
    gNetPadRepeat[0] = gCtrlRepeat[0];
    switch (gLobbyScreen[0]) {
    case 6:
        AccountPage_Run();
        break;
    case 7:
        run_account_screens_frame();
        break;
    case 3:
        func_005400D0();
        break;
    case 0:
        func_005402C0();
        break;
    case 1:
        func_005404A0();
        break;
    case 4:
        func_005404B0();
        break;
    case 5:
        return LobbyConnect_RunStep();
    case 8:
        InetDisconnect_Run();
        break;
    case 9:
        func_005BC370();
        break;
    }
    return 0;
}

/* Releases the scene and the widgets and goes to screen 5.
   File 1 only. */
void func_005404B0(void) {
    release_scene_model_motion_caches_and_mode3_service_candidate();
    clear_overlay_callback_pool();
    clear_frame_callbacks();
    LobbyConnect_ResetRetries();
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 5;
    D_008B90EC[0] = 0;
}

/* Sets D_0062EB91 while the front end is in screen 5 of its work.
   Both games. */
void mark_mode_five_session_notice_state_one(void) {
    if ((gNetFront[0] != 6) && (gNetFront[0] == 5)) {
        D_0062EB91[0] = 1;
    }
}

/* Moves the progress bar on by its step, up to 100.
   Both games. */
void progress_gauge_advance(void) {
    f32 temp_f1;

    if (D_0062EB9C[0] <= 200.0f) {
        temp_f1 = D_0062EB9C[0] + D_0062EB98[0];
        D_0062EB9C[0] = temp_f1;
        if (!(temp_f1 < 100.0f)) {
            D_0062EB9C[0] = 100.0f;
        }
    }
}

typedef struct ObDlRow {
    f32 f0;
    f32 f1;
    f32 f2;
} ObDlRow;

extern ObDlRow D_005FFEC0[];
extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[];
s32 cnLBS_Get_FileDownloadInfo();
void *memset(void *, int, int);
int memcpy();           /* declared this way: the original loads the source before the length */

/* The download list's reply: keeps its rows and the file they describe.
   File 1 only. */
void Download_TakeList(NET_RES(res)) {
    NET_RES_TAKE(res)
    u8 count;
    ObDlRow *rows;
    s32 i;

    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            cnLBS_Get_FileDownloadInfo(&count, &rows);
            for (i = 0; i < count; i++) {
                D_005FFEC0[i] = *rows;
                rows++;
            }
            memset((u8 *)(gScreenWorkMem[0] + 0x15540), 0, 0x2100);
            memcpy((u8 *)(gScreenWorkMem[0] + 0x15540), *(void **)&D_005FFEC0[0].f2, *(s32 *)&D_005FFEC0[0].f0);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else if (res.val == -1) {
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}
