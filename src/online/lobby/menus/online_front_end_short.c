/* BOTH GAMES | online > lobby > menus > online_front_end_short.c */
/* NETWK.BIN: short functions of the online front end. */
#include "capcom/types_4.h"
#include "netwk_front.h"
extern s32 D_003065F4[];
extern s32 D_008B90EC[];

int func_0059A740();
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
extern s8 D_0062E64A[];
extern s8 D_0062E64B[];
extern s8 gNetFront[];
extern s8 D_0062EB91[];
extern f32 D_0062EB98[];
extern f32 D_0062EB9C[];

/* Loads what the lobby needs: the font, its textures and the dictionary for the soft keyboard (File 2 loads an image
   in place of the font).
   Both games. */
void func_00540240(void) {
    s32 temp_v0;

#ifdef VERSION_F2
    load_eighth_font_into_own_block();
#else
    load_font_and_start_text_list(7);
#endif
    set_active_font_render_flag(1);
    load_missing_lobby_textures(0, 0, 0);
    load_named_assets_pair();
    temp_v0 = load_lobby_dictionary_into_workspace();
    if (temp_v0 != 0) {
        func_0059A740(D_003065F4[0] + BY_GAME(0x47640, 0x32100), temp_v0);
        return;
    }
    func_0059A740(0, 0);
}

extern s8 D_0062E64B[], gNetFront[];
extern u8 D_0023C0BC;
void set_background_colour(s32);
void func_005BE050(s8 *);

/* The front end's first screen: loads the font, then the dictionary for the soft keyboard, and goes on to screen 1
   with its countdown set.
   File 1 only. */
void func_005402C0(void) {
    s8 *w = gNetFront;
    s32 r;

    switch (D_0062E64B[0]) {
    case 0:
        set_background_colour(0);
        load_font_and_start_text_list(7);
        set_active_font_render_flag(1);
        w[0x41B]++;
        break;
    case 1:
        r = load_lobby_dictionary_into_workspace();
        if (r != 0) {
            func_0059A740(D_003065F4[0] + 0x47640, r);
        } else {
            func_0059A740(0, 0);
        }
        w[0x41A] = 1;
        w[0x41B] = 0;
        *(s32 *)(w + 0x53C) = 0xE10;
        func_005BE050(w + 0x540);
        D_0023C0BC = 0;
        break;
    }
}

extern s32 gCtrl[];
extern s32 D_003064D8[];
extern s32 D_003064E8[];
extern s32 gNetPad[];
extern s32 D_0062DCD8[];
extern s32 D_0062DCE0[];
extern s8 D_0062E67A[];
void populate_lobby_keyboard_snapshot_adapter(void);
void AccountPage_Run(void);
void run_account_screens_frame(void);
void func_005400D0(void);
void func_005402C0(void);
void func_005404A0(void);
void func_005404B0(void);
s32 LobbyConnect_RunStep(void);
void func_005BC1E0(void);
void func_005BC370(void);

/* NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/lobby_frame_f2.c. */
/* The lobby's frame: takes the pad words, then runs the screen D_0062E64A names (0 to 9). Only screen 5 passes its
   result on.
   File 1 only. */
s32 Lobby_RunFrame(void) {
    populate_lobby_keyboard_snapshot_adapter();
    D_0062E67A[0] = 0;
    D_0062DCD8[0] = gCtrl[0];
    gNetPad[0] = D_003064D8[0];
    D_0062DCE0[0] = D_003064E8[0];
    switch (D_0062E64A[0]) {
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
        func_005BC1E0();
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
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 5;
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
void func_0054E7A0(NET_RES(res)) {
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
            memset((u8 *)(D_003065F4[0] + 0x15540), 0, 0x2100);
            memcpy((u8 *)(D_003065F4[0] + 0x15540), *(void **)&D_005FFEC0[0].f2, *(s32 *)&D_005FFEC0[0].f0);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else if (res.val == -1) {
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}
