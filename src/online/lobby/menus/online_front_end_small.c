/* BOTH GAMES | online > lobby > menus > online_front_end_small.c */
/* NETWK.BIN: short functions of the online front end. */
#include "common.h"
#include "netwk_config_list.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "object.h"
#include "capcom/sk_g.h"
#include "netwk_personal.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "model.h"
#include "options.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "vu0.h"
#define lpSKey lpSKey
typedef struct { s16 unk0; u8 unk2[2]; f32 unk4[3]; f32 unk10; } NetArea;
struct NetCamSpot;
typedef struct { u8 unk0[4]; struct NetCamSpot *unk4; f32 *unk8; NetArea *unkC; } NetAreaList;
extern NetAreaList *D_0062EAF8[];
#define NULL 0
extern s32 gScreenWorkMem[];

extern s8 gLobbyScreen[];
extern s8 gLobbyScreenStep[];
void func_00540500();
void FrontEnd_RunFirstStep(u8 *o);
int func_00541270();
int reset_to_frontend_mode_11();
void clear_fade_work(void);
extern s32 gNetPad[];
extern s32 D_0062EB70[];
extern s32 D_0062EB74[];
extern s8 gNetBlackOverlay[];
/* match: volatile makes ProgressBar_Draw reload the progress after each use, as the original does. */
extern volatile f32 D_0062EB9C[];

void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
extern u8 gLobbyRecord[];
extern s8 D_0023C290;
extern s8 gBrowserLeaving;
extern u8 D_008B5440[];
extern u8 CNFile[], tmp_friend_data[], Friend_data[];
extern s32 D_005D6080[];
void SoftKeyboard_exit(void);
void func_00540820(NetFrontWork *w);
#ifdef VERSION_F2
void Lobby_StepEnterLevels(NetF2Work *w);
#endif
void set_second_font_color(s32);
void set_font_glyph_sizes(s32, s32);
s32 Net_fade_execute(s16, s32, s16);
int Net_fade_check(void);
s32 read_profile_blob_signed_mode_byte(void);
extern u8 *D_0062EAFC[];
extern s8 gNetBlackOverlay[], D_0062E66E[], gModalCloseId[];
#ifdef VERSION_F2
extern s8 D_0062E237[];
#endif
extern u8 D_005DB040[][24];
extern u8 D_0062DCE8[], gAnnexPlayerCount[], softkeyboard[];
extern u8 gSystemSave[];
extern u8 *lpSKey;
void dispatch_eight_lobby_avatar_action_modes(u8 *);
void set_avatar_action(s8 *, s32);
void run_chosen_popup_item(s8 *);
void load_lobby_sound_bank(s32);
void hk_get_key_state(u8 *);
void stop_stream_channel(s32);
void Cnet_GetAnnexPlayerCount(void *);

char *strcpy(char *, const char *);
void FlushCache(s32);
extern s8 gNetFront[], gNetFrontStep[];
extern u8 gNetFrontServerMessage[];
extern s8 gBrowserTopMode;
extern s32 gOptionsWorkMemory[], gScreenWorkMem[];
extern s32 gNetPadPressed[], gNetPadRepeat[];
extern u8 gNetUsbKey[];
void cnLBS_Get_ServerMessage(void *);
void clear_overlay_callback_pool(void);
void stop_music(void);
void Movie_EndAndLoadFont(void);
void Browser_SetWorkArea();
void Browser_Start(u8 mode);
void fade_screen_in(s32 id, s32 a1);
s32 is_fade_idle(void);
s32 load_lobby_dictionary_into_workspace(void);
void AskRom_SetDictionary(s32, s32);
void cnLBS_Init_LobbyBgProcess(void);
void cnLBS_Init_LobbyBgBurstProcess(void);
s32 rescache_lookup_current(s32);
s32 flReloadTexture(s32 n, s32 *handles);
void flSetRenderState(s32 cmd, u32 arg);
typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;

#define F(T, p, o) (*(T *)((u8 *)(p) + (o)))
void flCalcTransSI();
typedef struct { f32 x, y, z; } VEC3;
s32 find_nearby_interaction_trigger(u8 *);
void Avatar_SetMotion(u8 *, u16, f32, f32);
void set_animation_layer_flags(u8 *);
s32 animation_event_crosses_frame(u8 *, s32, f32, f32);

extern s16 gLobbyDialogGrow[];
#ifdef VERSION_F2
extern u8 D_005D6200[15][0xF];
#else
u8 D_005D6200[15][0xF] = {
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 6, 3, 4, 12, 11, 6, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 9, 2, 3, 4, 5, 10, 12, 11, 6, 7, 7, 0, 0, 0, 0 },
    { 5, 3, 4, 11, 6, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 10, 2, 3, 4, 8, 9, 5, 10, 11, 6, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 3, 11, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 4, 1, 11, 6, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 8, 2, 3, 5, 10, 12, 11, 6, 7, 7, 7, 0, 0, 0, 0 },
};
#endif
extern u8 D_005D62E8[];
void request_bank12_random_actor_sound(u8 *);
void request_bank12_actor_sound(s32, u8 *);
u8 *allocate_first_free_overlay_callback(void);
void Avatar_HoldAction();

typedef struct { f32 x, y, z; } NetCamVec;
extern NetCamVec gCameraPos[], gCameraTarget[];
typedef struct MenuTask { s8 active; s8 unk1; u8 pad2[0xA]; void (*fn)(struct MenuTask *); u8 pad10[0x1C]; s32 unk2C; u8 pad30[4]; s32 unk34; u8 pad38[BY_GAME(0x14, 0x1C)]; } MenuTask;
extern MenuTask D_00639AF0[];
char D_005ED800[] = "data/rom/netwk/biodic.dic";
extern u8 gAvatarMotions[][0x1F44];
extern s8 gNetFront[], gServerMessageBlocked[], gServerNoticeFlag[];
s32 sprintf(char *, const char *, ...);
s32 gfx_decode_image_dispatch(char *, s32, s32, s32);
void release_char_motion_record(void *);
void flCompact(void);
s32 query_stream_channel(s32, s32);
void start_ADXT_archive_member(s32, s32, s32);
typedef struct { char from[8]; char x[0x14]; char msg[0x100]; u8 a, b, c, d; } ChatMsg;
void cnLBS_Get_ChatMessage(ChatMsg *);
void ChatLog_AddMessage(char *, char *, char *, s32, s32, s32, s32);

extern u8 D_006397AC[], D_006397AD[], D_006397BE[];
extern s8 gNetFront[], D_0062EB91[], gServerNoticeFlag[], D_0062E688[];
extern u8 gPlazaList[], gLobbyList[], PlazaInfo[];
void cnLBS_Get_RecvMessage(void *, void *, void *);
void cnetGet_Room_LastRecvNumber(u16 *);
s32 Lobby_ReadPlazaJoinedUsers(u16, void *);
s32 Lobby_ReadLobbyJoinedUsers(u16, void *);
s32 Lobby_ReadRoomName(u16, void *);
s32 Lobby_ReadRoomJoinedUsers(u16, void *);
s32 cnLBS_Get_RoomPasswordInfo(u16, void *);

extern s8 gNetFront[], gServerMessageBlocked[], D_0062E689[], gNetFrontStep2[], D_0062EBA9[];
extern u8 D_0062E682[], D_0062E684[];
extern s32 D_0062EB70[], D_0062EB74[];
void cnLBS_Get_MatchEntryJoinUser(u16, void *, void *);
typedef struct { s32 kind; s32 val; } ChatBinHead;
typedef struct { u8 head[8]; ChatBinHead h; u8 rest[0x300]; } ChatBin;
void cnLBS_Get_ChatBinary(ChatBin *);
void Chat_AppendChunk(ChatBin *);
void enter_screen_mode(s32);
void func_0054F0E0(u8 *);

s32 select_avatar_interaction(u8 *);
s32 select_avatar_half_turn(u8 *);
s32 select_avatar_walk_action(u8 *, s32);
s32 select_avatar_turn_action(u8 *);
void rotate_avatar_heading(u8 *);
f32 distance_between_points_ignoring_y(f32 *, f32 *);
void create_predefined_modal_text_callback();
void create_two_modal_choice_cursor_callbacks(s32, s32, s32);
void draw_header_label(u8 *);

void draw_lobby_text(s32, s32, s8, void *);
typedef struct { u8 pad0; s8 unk1; s8 unk2; char name[0x41]; s32 key; } LbEntry;

/* Both games. */
void func_00540080(void) {
    memset(gLobbyRecord, 0, BY_GAME(0x9C, 0xA4));
    D_0023C290 = 0;
}

typedef struct {
    s8 unk0;
    u8 pad1[0x33];
    u8 *unk34;      /* 0x34 model; its +0x820 is the matrix block */
    u8 pad38[0x18];
    u8 unk50[0x64]; /* 0x50 */
    f32 unkB4[3];   /* 0xB4 scale */
} LbPlayerView;

/* Sets the lobby screen mode (gLobbyScreen, the one Lobby_RunFrame switches on) to 4 and clears gLobbyScreenStep.
   Both games. */
void enter_lobby_screen_mode_4(void) {
    gLobbyScreenStep[0] = 0;
    gLobbyScreen[0] = 4;
}

extern s8 gLobbyScreenStep[], gNetFront[];
void LobbyConnect_Reset(void);
s32 poll_lobby_connect(void);
void arm_screen_state1_mode7(void);
void invoke_overlay_callbacks(void);

/* File 1 only. */
void func_005400D0(void) {
    s8 *w = gNetFront;
    s32 r;

    switch (gLobbyScreenStep[0]) {
    case 0:
        LobbyConnect_Reset();
        w[0x41B]++;
        break;
    case 1:
        r = poll_lobby_connect();
        if (r < 0) {
            clear_overlay_callback_pool();
            arm_screen_state1_mode7();
        } else if (r != 0) {
            w[0x41A] = 0;
            w[0x41B] = 0;
            w[0x41C] = 0;
            w[0x41D] = 0;
            clear_overlay_callback_pool();
        }
        break;
    case 2:
        break;
    }
    invoke_overlay_callbacks();
}

void *memset(void *, int, unsigned int);
extern s8 gNetFront[];
void FrontEnd_ClearFade(void);
void set_background_colour(s32);
void init_lobby_avatar_workspace(void);
void Loading_DrawPictureThrice(void);
void Lobby_LoadFontAndDictionary(void);
void reset_net_session_state(void);
void clear_frame_callbacks(void);
void register_unique_render_callback_up(void (*)(void));
void draw_overlay_pool_and_avatars(void);
void Lobby_InitKeyboard(void);
void func_0059A980(void);
void func_00542E90(void);
void cpn_GetCNData(void);
void func_005BC9E0(void);

/* File 1 only. */
void FrontEnd_Reset(void) {
    *(u8 *)&gOptions = 0;
    memset(gNetFront, 0, US_F1(0x6130, 0xB8B4));
    FrontEnd_ClearFade();
    set_background_colour(0);
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    Loading_DrawPictureThrice();
    Lobby_LoadFontAndDictionary();
    reset_net_session_state();
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    Lobby_InitKeyboard();
    func_0059A980();
    func_00542E90();
    cpn_GetCNData();
    func_005BC9E0();
#ifdef VERSION_F1_US
    gNetFront[0x41A] = 0;
    gNetFront[0x41B] = 0;
#endif
}

/* File 1 only. */
void func_005404A0(void) {
    func_00540500();
}

extern s32 gConnSocket[];
s32 cnLBS_RecvData(s32);
s32 FrontEnd_WaitTimers();
void func_00542B70();
s32 func_005423E0();
void invoke_overlay_callbacks(void);
void update_camera(void);
void run_startup_step();
void func_005407D0();
void FrontEnd_RunSecondScreen();
void run_lobby_subscreen();
void dispatch_joined_room_modes();
void FrontMenu_Run();
void run_game_start_screen();
void func_00540CC0();
void dispatch_handoff_frontend();
void func_00542F40(NetFrontWork *w);
void route_connection_ended_steps();
void run_member_notice();
void enter_lobby_levels();
void func_005407E0();
void service_auto_room_flow();
void open_popup_menu_on_button();
s32 FrontEnd_HandleRequests();
void clear_task_busy_flag();
void run_popup_item_if_chosen();

#ifdef VERSION_F2
void PlazaList_RunStep(s32 w);
void RoomScreen_Run(u8 *w);
s32 DownloadDialog_Run();
s32 NoticeDialog_Run();
void tick_minute_flag(u8 *w);
void FriendTimers_CountDown(void);
#endif

/* The online front end's frame: waits on the network (FrontEnd_WaitTimers), runs the screen's task (w->unk0) or, while a
   dialog is up (unk42C), the dialog's, and counts down the message timer.
   Both games. */
void func_00540500(void) {
    NetFrontWork *w = (NetFrontWork *)gNetFront;

    if (cnLBS_RecvData(gConnSocket[0]) != 0) {
        w->unk53C = 0xE10;
    }
    if (FrontEnd_WaitTimers(w) == 0) {
        func_00542B70(w);
#ifdef VERSION_F2
        tick_minute_flag((u8 *)w);
        FriendTimers_CountDown();
#endif
        if (w->eatFrames != 0) {
            w->eatFrames--;
        }
        w->unk964 = 0;
#ifdef VERSION_F2
        if (DownloadDialog_Run((u8 *)w) != 0) {
            invoke_overlay_callbacks();
        } else if (NoticeDialog_Run((u8 *)w) != 0) {
            invoke_overlay_callbacks();
        } else {
#else
        if (func_005423E0(w) != 0) {
            invoke_overlay_callbacks();
            update_camera();
        } else {
#endif
            w->unk962 = 0;
            if (w->unk42C == 0) {
                switch (w->unk0) {
                case 0:
                    run_startup_step(w);
                    break;
                case 1:
#ifdef VERSION_F2
                    PlazaList_RunStep((s32)w);
#else
                    func_005407D0(w);
#endif
                    break;
                case 2:
                    FrontEnd_RunSecondScreen(w);
                    break;
                case 3:
                    run_lobby_subscreen(w);
                    break;
                case 4:
                    dispatch_joined_room_modes(w);
                    break;
                case 10:
                    FrontMenu_Run(w);
                    break;
                case 5:
                    run_game_start_screen(w);
                    break;
                case 7:
                    func_00540CC0(w);
                    break;
#ifdef VERSION_F2
                case 12:
                    RoomScreen_Run((u8 *)w);
                    break;
                case 14:
                    service_auto_room_flow(w);
                    break;
#else
                case 14:
                    dispatch_handoff_frontend(w);
                    break;
#endif
                case 15:
                    func_00542F40(w);
                    break;
                case 6:
                    route_connection_ended_steps(w);
                    break;
                case 8:
                    run_member_notice(w);
                    break;
                case 11:
                    enter_lobby_levels(w);
                    break;
#ifndef VERSION_F2
                case 12:
                    func_005407E0(w);
                    break;
                case 13:
                    service_auto_room_flow(w);
                    break;
#endif
                }
                invoke_overlay_callbacks();
#ifndef VERSION_F2
                update_camera();
#endif
                open_popup_menu_on_button(w);
            } else {
                switch (w->unk0) {
                case 2:
#ifdef VERSION_F2
                case 3:
                case 4:
                case 12:
#else
                case 4:
                case 14:
                case 12:
                case 13:
#endif
                case 5:
                    if (FrontEnd_HandleRequests(w) != 0) {
                        clear_task_busy_flag(w);
                        invoke_overlay_callbacks();
                    } else {
                        run_popup_item_if_chosen(w);
                        invoke_overlay_callbacks();
                    }
                    break;
                default:
                    run_popup_item_if_chosen(w);
                    invoke_overlay_callbacks();
                    break;
                }
            }
        }
        if (w->unk982 != 0) {
            w->unk982--;
            if (w->unk982 == 0) {
                w->unk981 = 0;
            }
        }
        w->unk420++;
    }
}

/* Both games. */
void reset_screen_object_and_close_keyboard(u8 *o) {
    o[0] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    SoftKeyboard_exit();
}

/* File 1 only. */
void func_005407D0(u8 *o) {
    FrontEnd_RunFirstStep(o);
}

/* File 1 only. */
void func_005407E0(void) {
    func_00541270();
}

/* Both games. */
void FrontEnd_RunFirstStep(u8 *o) {
    switch (((s8 *)o)[BY_GAME(0xE, 0xF)]) {
    case 0:
#ifdef VERSION_F2
        Lobby_StepEnterLevels((NetF2Work *)o);
#else
        func_00540820((NetFrontWork *)o);
#endif
        break;
    }
}

extern s8 gNetFrontStep2[];
extern s8 gNetFrontStep3[];
extern s8 gNetFrontStep4[];
extern s8 gNetFrontSubStep[];
extern u8 gNetFrontAwaitedRequest[];
extern s8 D_008B90A3[];
void init_auto_frontend_mode12(void);
void FrontEnd_RestartSecondScreen(void);
void fade_screen_in(s32, s32);

extern u16 gPlazaCount[];
extern u8 gNetFrontServerMessage[];
s32 Cnet_GetPlazaCount(u16 *count);
s32 cnLBS_Get_PlazaStatus(u16 n, void *status);
s32 Lobby_ReadPlazaJoinedUsers(u16, void *);

/* The plaza list's reply: on success reads the count and each plaza's status and name into gPlazaList (0x15C bytes
   each); on failure keeps the server's message. */
extern u8 ClassInfo_by39[], gLobbyArea[], gLobbyFloor[];
extern s8 D_008B90A3[];
void clear_lobby_avatar_slots(void);
void Movie_PlaySmallLoop(void);
void Lbs_StartPlazaBurst();
void func_00540AD0();
void func_005409C0();
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_PlazaEntry();
void start_request_timeout();
s32 wait_request_or_leave();
void start_music_if_idle(s32);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The plaza list's task: clears the plaza info, asks for the list (func_005409C0) and then enters the plaza the
   floor order gives (func_00540AD0).
   File 1 only. */
void func_00540820(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        clear_lobby_avatar_slots();
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        ClassInfo_by39[0] = 0;
        gLobbyArea[0] = 0;
        gLobbyFloor[0] = 0;
        memset(gPlazaList, 0, 2 * sizeof(NetPlazaInfo));
        for (i = 1; i >= 0; i--) {
            ((NetPlazaInfo *)gPlazaList)[i].unkE = 0;
        }
        w->step2++;
        Movie_PlaySmallLoop();
        start_music_if_idle(0x3D);
        break;
    case 1:
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 3, func_005409C0);
        w->step2++;
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        if (D_008B90A3[0] == 0) {
            ClassInfo_by39[0] = 1;
        } else {
            ClassInfo_by39[0] = 2;
        }
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = 1;
        cnLBS_PlazaEntry((u16)cnLbc_CheckInFloorOrder(0), func_00540AD0);
        break;
    case 4:
        wait_request_or_leave();
        break;
    }
}

/* File 1 only. */
void func_005409C0(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetPlazaCount(gPlazaCount);
            for (i = 0; i < gPlazaCount[0]; i++) {
                u8 *e = gPlazaList + i * 0x15C;

                *(u16 *)e = i + 1;
                cnLBS_Get_PlazaStatus(i + 1, e + 0xE);
                Lobby_ReadPlazaJoinedUsers(i + 1, e + 2);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 3;
            gNetFrontStep3[0] = 0;
        } else {
            gNetFrontStep2[0] = 3;
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* File 1 only. */
void func_00540AD0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 1) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            if (D_008B90A3[0] == 0) {
                init_auto_frontend_mode12();
            } else {
                FrontEnd_RestartSecondScreen();
            }
            fade_screen_in(0, 0xA);
        } else {
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            gNetFrontSubStep[0] = 0;
        }
    }
}

/* Makes the screen object o a kind-7 screen and clears its step counters.
   File 1 only. */
void screen_obj_init_kind7(u8 *o) {
    o[0] = 7;
    o[1] = 0;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Returns the front end to its screen 11.
   File 1 only. */
void return_to_front_end_mode_11(void) {
    reset_to_frontend_mode_11();
}

extern char gBrowserStartUrl[], D_005ED4F0[];
char *strcpy(char *, const char *);
s32 memcmp(const void *, const void *, u32);
void cnLBS_RegistPersonalData();
void create_modal_for_tagged_text(u8 kind, void *arg);
void return_to_front_end_mode_11(void);
#ifdef VERSION_F2
void PlazaScreen_Open(void);
#endif
void func_00540F30();
int LobbyPage_RunBrowserStep();
void fade_screen_out(s32, s32);
void configure_stream_channel_level_ramp(s32, s32, s32);
s32 is_fade_idle(void);
void clear_overlay_callback_pool(void);
void fade_screen_in(s32, s32);
s32 input_pressed(s32);
void start_request_timeout();
s32 wait_request_or_leave();

/* The personal data screen: saves a copy of the data, runs its steps (LobbyPage_RunBrowserStep) and, if the data changed, sends
   it to the server; then shows message 0x14 for up to 300 frames.
   Both games. */
void func_00540CC0(NetFrontWork *w) {
    w->unk964 = 1;
    switch (w->step) {
    case 0:
        w->step++;
        fade_screen_out(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 8);
        break;
    case 1:
        if (is_fade_idle() != 0) {
            w->step++;
            clear_overlay_callback_pool();
#ifdef VERSION_F2
            D_0062E237[0] = 0;
#endif
            D_0064A810 = gPersonalData;
            memset(gBrowserStartUrl, 0, 0x100);
            strcpy(gBrowserStartUrl, D_005ED4F0);
            w->unk963 = 0;
        }
        break;
    case 2:
        switch (LobbyPage_RunBrowserStep(w)) {
        case 0:
            break;
        case 1:
        case -1:
            w->step++;
            fade_screen_out(0, 1);
            break;
        }
        break;
    case 3:
        if (memcmp(&D_0064A810, &gPersonalData, sizeof(NetPersonalData)) != 0) {
            start_request_timeout();
            w->step++;
            cnLBS_RegistPersonalData(&gPersonalData, func_00540F30);
        } else {
            w->step = 8;
        }
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        w->step++;
        clear_overlay_callback_pool();
        w->countdown = 0;
        create_modal_for_tagged_text(0x14, w->unk5C8);
        fade_screen_in(0, 0xA);
        break;
    case 6:
        if (w->countdown++ >= 0x12C || (w->countdown >= 0x1E && input_pressed(0x30) != 0)) {
            w->step++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 7:
        if (is_fade_idle() != 0) {
            w->step++;
            clear_overlay_callback_pool();
        }
        break;
    case 8:
#ifdef VERSION_F2
        PlazaScreen_Open();
#else
        return_to_front_end_mode_11();
#endif
        break;
    }
}

/* Both games. */
void func_00540F30(CNET_RES res) {
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep[0] = 8;
        } else {
            gNetFrontStep[0]++;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

int func_00541050();
int func_00541080();
int start_browser_from_front_end();
int wait_for_fade_then_advance();
int func_00541180();
int advance_screen_step();
int func_00541210();
/* Runs the step byte 0x963 of o selects.
   Both games. */
int LobbyPage_RunBrowserStep(u8 *o) {
    switch (*(s8 *)(o + BY_GAME(NFU(0x963), 0x98B))) {
    case 0:
        return func_00541050(o);
    case 1:
        return func_00541080(o);
    case 2:
        return start_browser_from_front_end(o);
    case 3:
        return wait_for_fade_then_advance(o);
    case 4:
        return func_00541180(o);
    case 5:
        return advance_screen_step(o);
    case 6:
        return func_00541210(o);
    }
    return 0;
}

/* Both games. */
s32 func_00541050(u8 *w) {
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    w[BY_GAME(0x456, 0x45A)] = 0;
    gBrowserLeaving = 0;
    w[BY_GAME(0x449, 0x44D)] = 1;
    return 0;
}

/* Both games. */
s32 func_00541080(u8 *w) {
    clear_overlay_callback_pool();
    Movie_EndAndLoadFont();
    stop_music();
#ifdef VERSION_F2
    ((s8 *)w)[0x447] = 0;
#endif
    ((s8 *)w)[BY_GAME(NFU(0x963), 0x98B)]++;
    return 0;
}

/* Moves the screen on a step, starts a screen fade and opens the in-game browser.
   Both games. */
s32 start_browser_from_front_end(u8 *w) {
    ((s8 *)w)[BY_GAME(NFU(0x963), 0x98B)]++;
    gBrowserTopMode = 0;
    FlushCache(0);
    Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
    Browser_Start(1);
    fade_screen_in(0, 0xA);
    return 0;
}

/* Moves the screen on one step once no screen fade is running.
   Both games. */
s32 wait_for_fade_then_advance(u8 *w) {
    if (is_fade_idle() == 0) {
        return 0;
    }
    ((s8 *)w)[BY_GAME(NFU(0x963), 0x98B)]++;
    return 0;
}

s32 Browser_RunFrame(void);
void close_browser_and_restore_font(void);
void set_active_font_render_flag(s32);

#ifdef VERSION_F2
void LobbyPage_RequestReload(void);
void Screen_GfxReset(void);   /* File 2's own routine here, not close_browser_and_restore_font */
/* File 2 only. */
s32 func_00541180(NetFrontWork *w) {
    switch (Browser_RunFrame()) {
    case 0:
        break;
    case 1:
    case -1:
        Screen_GfxReset();
        w->unk963++;
        break;
    case -0x64:
    default:
        LobbyPage_RequestReload();
        Screen_GfxReset();
        w->unk963++;
        break;
    }
    return 0;
}
#else
/* File 1 only. */
s32 func_00541180(NetFrontWork *w) {
    switch (Browser_RunFrame()) {
    case 0:
        break;
    case 1:
    case -1:
        close_browser_and_restore_font();
        set_active_font_render_flag(1);
        w->unk963++;
        break;
    }
    return 0;
}
#endif

/* Moves the front end screen on one step.
   Both games. */
s32 advance_screen_step(u8 *w) {
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    return 0;
}

/* Both games. */
s32 func_00541210(u8 *w) {
    s32 r;

    w[BY_GAME(NFU(0x963), 0x98B)] = 0;
    w[BY_GAME(0x456, 0x45A)] = 1;
    w[BY_GAME(0x449, 0x44D)] = 0;
    r = load_lobby_dictionary_into_workspace();
    if (r != 0) {
        AskRom_SetDictionary(gScreenWorkMem[0] + BY_GAME(0x47640, 0x32100), r);
    } else {
        AskRom_SetDictionary(0, 0);
    }
    return 1;
}

void func_00541340();
void func_00541380(u8 *w);
void func_005414B0();
void func_00541560();
void CharList_RunTask();
void RoomSettings_AskReturn();
void load_lobby_scene_files();
void init_auto_frontend_mode13();
/* Runs the step byte 0xe of o selects.
   File 1 only. */
int func_00541270(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        func_00541340(o);
        break;
    case 1:
        func_00541380(o);
        break;
    case 2:
        func_005414B0(o);
        break;
    case 3:
        func_00541560(o);
        break;
    case 4:
        load_lobby_scene_files(o);
        (*(s8 *)(o + 0xe))++;
        break;
    case 5:
        init_auto_frontend_mode13(o);
        break;
    case 6:
        CharList_RunTask(o);
        break;
    case 7:
        RoomSettings_AskReturn(o);
        break;
    }
}

/* File 1 only. */
void func_00541340(u8 *o) {
    if (((s8 *)o)[0x439] == 0) {
        ((s8 *)o)[0xE]++;
        o[0xF] = 0;
        o[0x10] = 0;
    } else {
        o[0xE] = 7;
        o[0xF] = 0;
        o[0x10] = 0;
    }
}

void fade_screen_out(s32, s32);
void configure_stream_channel_level_ramp(s32, s32, s32);
void stop_three_stream_channels(void);

void func_00541ED0(u8 *w);
void screen_obj_init_kind7(u8 *o);
void FrontEnd_GoToScreen10(u8 *w);
void *memset(void *, int, unsigned int);
void func_00541380(u8 *w);
void FrontEnd_ClearFade(void);
void enable_special_black_overlay_pass(void);
void Caption_Spawn(s32, s32, void *);
s32 func_00541D60(u8 *w);
void fade_screen_in(s32, s32);
void clear_overlay_callback_pool(void);

/* The front end's top menu: step 0 opens its four-entry list (at 0x8D0); step 1 waits for func_00541D60 and goes to
   screen 2 or 6, FrontEnd_GoToScreen10 or screen_obj_init_kind7 by the entry chosen (0x8D6).
   File 1 only. */
void func_00541380(u8 *w) {
    switch ((s8)w[0xF]) {
    case 0:
        clear_overlay_callback_pool();
        memset(w + 0x8D0, 0, 0x20);
        ((s8 *)w)[0xF]++;
        func_00541ED0(w);
        Caption_Spawn(3, 1, w + 0x8D6);
        enable_special_black_overlay_pass();
        w[0x456] = 1;
        w[0x450] = 1;
        FrontEnd_ClearFade();
        fade_screen_in(0, 1);
        break;
    case 1:
        if (func_00541D60(w) == 1) {
            switch ((s8)w[0x8D6]) {
            case 0:
                w[0xE] = 2;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x456] = 0;
                break;
            case 1:
                w[0xE] = 6;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x456] = 0;
                break;
            case 2:
                FrontEnd_GoToScreen10(w);
                break;
            case 3:
                w[0x456] = 0;
                screen_obj_init_kind7(w);
                break;
            }
        }
        break;
    }
}

/* File 1 only. */
void func_005414B0(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        fade_screen_out(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 8);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 1:
        if (--w->countdown < 0) {
            w->step = 3;
            w->step2 = 0;
            stop_three_stream_channels();
            Movie_EndAndLoadFont();
            clear_overlay_callback_pool();
        }
        break;
    }
}

extern u8 D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
void stop_music(void);
s32 CharSelect_Step(void);
void CharSelect_Init(void);
void DemoWork_Setup(s32);
s32 func_005D4A70(void);
void load_named_assets_pair(void);
u8 LobbyDialog_GetGrow(void);
s8 func_0034B0C0(u8);
void Movie_PlaySmallLoop(void);
void Movie_EndAndLoadFont(void);
s32 resolve_session_profile_blob_workspace(void);
void choose_session_variant_avoiding_previous_choices_candidate(s32);
void select_lobby_song(u8 *, s32);
void start_music_if_idle(s32);

/* A front end screen's task: opens CharSelect_Step's dialog; when it is accepted, remembers the room's settings and
   goes on through func_005D4A70's, when refused, leaves for screen 1.
   File 1 only. */
void func_00541560(NetFrontWork *w) {
    s32 r;

    switch (w->step2) {
    case 0:
        w->unk456 = 1;
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->step2++;
        Movie_EndAndLoadFont();
        stop_music();
        D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
        w->step3 = 0;
        CharSelect_Init();
        fade_screen_in(0, 1);
        break;
    case 1:
        r = CharSelect_Step();
        if (r != 0) {
            if (r < 0) {
                w->step2 = 5;
                w->step3 = 0;
                w->countdown = 8;
            } else {
                w->step2++;
                w->step3 = 0;
                w->unkC = D_002F88B8[0];
                w->unk8 = D_002F88BC[0];
                w->unk9 = 0;
                choose_session_variant_avoiding_previous_choices_candidate(resolve_session_profile_blob_workspace());
                w->unk6 = D_002F88B6[0];
                D_002F88B6[0] = LobbyDialog_GetGrow();
                D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
            }
        }
        break;
    case 2:
        DemoWork_Setup(0);
        w->step2++;
        break;
    case 3:
        if (func_005D4A70() != 0) {
            fade_screen_out(0, 1);
            w->step2++;
            w->unk456 = 0;
        }
        break;
    case 4:
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        w->step = 4;
        w->step2 = 0;
        break;
    case 5:
        if (--w->countdown < 0) {
            w->step = 1;
            w->step2 = 0;
            load_named_assets_pair();
            Movie_PlaySmallLoop();
            start_music_if_idle(0x3D);
            w->unk456 = 0;
        }
        break;
    }
}

extern u8 D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
void request_bank12_sound_by_event(s32);
void stop_three_stream_channels(void);
void create_modal_with_choice_cursor(s32, void *);
void stop_music(void);
void DemoWork_Setup(s32);
s32 func_005D4A70(void);
void load_named_assets_pair(void);
u8 LobbyDialog_GetGrow(void);
s8 func_0034B0C0(u8);
void Movie_PlaySmallLoop(void);
void Movie_EndAndLoadFont(void);
s32 resolve_session_profile_blob_workspace(void);
void choose_session_variant_avoiding_previous_choices_candidate(s32);
void select_lobby_song(u8 *, s32);
void fade_screen_out(s32, s32);
void fade_screen_in(s32, s32);
void clear_overlay_callback_pool(void);
s32 input_pressed(s32);

s32 resolve_current_selection_entry(s8 i);
s32 cursor_nav_byte(u8 *, s32, s32);
u8 read_session_selection_count(s32);
void SubMenu_BuildWidgets(u8 *w);
#define SEL_LIST(w) ((s16 *)(w)->unk49E)                  /* 0x49E: the slots that can be chosen */
#define SEL_COUNT(w) (*(s16 *)&(w)->unk49E[0x80])         /* 0x51E: how many */

/* A front end screen's task: fades out, lists the slots resolve_current_selection_entry finds (none goes back to
   the first screen) and lets the player pick one; the pick is remembered with its settings and goes on through
   func_005D4A70's screen to the room, cancel leaves for the first screen.
   File 1 only. */
void CharList_RunTask(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        switch (w->step3) {
        case 0:
            w->step3++;
            w->countdown = 0xA;
            fade_screen_out(0, 0xA);
            break;
        case 1:
            if (--w->countdown < 0) {
                w->step2++;
                w->step3 = 0;
                w->unk456 = 1;
                Movie_EndAndLoadFont();
            }
            break;
        }
        break;
    case 1:
        switch (w->step3) {
        case 0:
            clear_overlay_callback_pool();
            memset(w->unk8D0, 0, sizeof(w->unk8D0));
            w->step3++;
            memset(SEL_LIST(w), -1, 0x40);
            SEL_COUNT(w) = 0;
            for (i = 0; i < 8; i++) {
                if ((s8)resolve_current_selection_entry(i) >= 0) {
                    *(s16 *)&w->unk49E[SEL_COUNT(w) * 2] = i;
                    SEL_COUNT(w)++;
                }
            }
            if (SEL_COUNT(w) == 0) {
                w->step2 = 4;
                w->unk962 = 0;
                break;
            }
            w->unk8D0[7] = 0;
            SubMenu_BuildWidgets((u8 *)w);
            w->countdown = 0xA;
            fade_screen_in(0, 0xA);
            break;
        case 1:
            if (--w->countdown < 0) {
                w->step2++;
                w->step3 = 0;
            }
            break;
        }
        break;
    case 2:
        w->unk962 = 1;
        if (input_pressed(PAD_OK) != 0) {
            w->step2 = 3;
            request_bank12_sound_by_event(1);
            w->unk962 = 0;
            fade_screen_out(0, 0xA);
            w->countdown = 0xA;
            configure_stream_channel_level_ramp(0, 0, 8);
        } else if (input_pressed(PAD_BACK) != 0) {
            w->step2 = 4;
            request_bank12_sound_by_event(2);
            w->unk962 = 0;
            fade_screen_out(0, 0xA);
        } else {
            cursor_nav_byte(&w->unk8D0[7], (u8)(SEL_COUNT(w) - 1), 2);
        }
        break;
    case 3:
        if (--w->countdown < 0) {
            w->step2 = 5;
            clear_overlay_callback_pool();
            Movie_EndAndLoadFont();
            w->unkC = D_002F88B8[0] = SEL_LIST(w)[(s8)w->unk8D0[7]];
            w->unk8 = D_002F88BC[0] = read_session_selection_count(w->unkC);
            w->unk9 = 0;
            choose_session_variant_avoiding_previous_choices_candidate(resolve_session_profile_blob_workspace());
            w->unk6 = D_002F88B6[0];
            D_002F88B6[0] = LobbyDialog_GetGrow();
            D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
        }
        break;
    case 4:
        if (--w->countdown < 0) {
            w->step = 0;
            w->step2 = 0;
            clear_overlay_callback_pool();
            Movie_PlaySmallLoop();
        }
        break;
    case 5:
        fade_screen_in(0, 1);
        DemoWork_Setup(1);
        w->step2++;
        break;
    case 6:
        if (func_005D4A70() != 0) {
            fade_screen_out(0, 1);
            w->unk456 = 0;
            w->step2++;
        }
        break;
    case 7:
        w->step = 4;
        w->step2 = 0;
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        break;
    }
}
/* A front end screen's task: asks yes or no (message -0x61); yes goes back to the room's settings and on through
   func_005D4A70, no and cancel leave for the first screen.
   File 1 only. */
void RoomSettings_AskReturn(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        Movie_PlaySmallLoop();
        stop_music();
        w->step2++;
        w->unk43C = 0;
        create_modal_with_choice_cursor(-0x61, &w->unk43C);
        w->unk456 = 1;
        break;
    case 1:
        if (input_pressed(0xC000C) != 0) {
            request_bank12_sound_by_event(0);
            w->unk43C ^= 1;
        } else if (input_pressed(PAD_OK) != 0) {
            request_bank12_sound_by_event(1);
            if (w->unk43C == 0) {
                w->step2 = 2;
                fade_screen_out(0, 1);
            } else {
                w->step2 = 3;
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            w->step2 = 3;
            request_bank12_sound_by_event(2);
        }
        break;
    case 2:
        Movie_EndAndLoadFont();
        D_002F88B8[0] = w->unkC;
        D_002F88BC[0] = w->unk8;
        w->unk9 = 0;
        choose_session_variant_avoiding_previous_choices_candidate(resolve_session_profile_blob_workspace());
        w->unk6 = D_002F88B6[0];
        D_002F88B6[0] = LobbyDialog_GetGrow();
        D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
        stop_three_stream_channels();
        clear_overlay_callback_pool();
        select_lobby_song((u8 *)w, w->unk6);
        w->unk456 = 1;
        w->unk439 = 0;
        w->step2 = 4;
        break;
    case 3:
        w->unk439 = 0;
        w->step = 0;
        w->step2 = 0;
        w->step3 = 0;
        break;
    case 4:
        fade_screen_in(0, 1);
        DemoWork_Setup(1);
        w->step2++;
        break;
    case 5:
        if (func_005D4A70() != 0) {
            fade_screen_out(0, 1);
            w->unk456 = 0;
            w->step2++;
        }
        break;
    case 6:
        load_named_assets_pair();
        select_lobby_song((u8 *)w, w->unk6);
        w->step = 4;
        w->step2 = 0;
        break;
    }
}

/* File 1 only. */
s32 func_00541D60(u8 *w) {
    if (((s8 *)w)[0x8D0] != 0) {
        return -1;
    }
    return func_00541D90(w, w + 0x8D0);
}

extern WidgetDef D_005D60F0[];
u8 *alloc_menu_widget_obj(WidgetDef *);
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
void enable_special_black_overlay_pass(void);

extern s8 D_23B3F8[4];
extern s16 D_23B400[4];
extern u8 *D_005D60E0[];
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);

s32 resolve_current_selection_entry(s8 i);
s32 cursor_nav_byte(u8 *, s32, s32);
s32 input_pressed(s32);

/* The top menu's list at m: waits for a choice (the second entry only while one of the 8 slots resolve_current_selection_entry reads
   is used), then 1 two frames later. */
typedef struct { u8 unk_0x0; s8 step; u8 unk_0x2[4]; s8 cursor; u8 unk_0x7[0x11]; s32 wait; } NetTopList;

/* File 1 only. */
s32 func_00541D90(u8 *w, NetTopList *m) {
    switch (m->step) {
    case 0:
        w[0x962] = 1;
        if (cursor_nav_byte((u8 *)&m->cursor, 3, 2) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                s32 i;
                s32 ok = 1;

                if (m->cursor == 1) {
                    ok = 0;
                    for (i = 0; i < 8; i++) {
                        if ((s8)resolve_current_selection_entry(i) >= 0) {
                            ok = 1;
                        }
                    }
                }
                if (!ok) {
                    request_bank12_sound_by_event(5);
                } else {
                    m->step++;
                    m->wait = 2;
                    w[0x962] = 0;
                    request_bank12_sound_by_event(1);
                }
            } else {
                input_pressed(PAD_BACK);
            }
        }
        break;
    case 1:
        if (--m->wait < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

extern s16 D_0023B3F0[4];
void func_00542070(void);
void func_00542140();

/* The four-line screen's widgets: for each line its mark (type 0x11) and two blinking marks (0x10, 0x19) over
   w->unk8D0, then the frame and its task. Gives up when the widgets run out.
   File 1 only. */
void func_00541ED0(u8 *w) {
    NetWidget *o;
    s32 i;

    for (i = 0; i < JP_US(4, 3); i++) {  /* the US screen has three lines */
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 0x11;
        o->x = 0xC0;
        o->y = D_0023B3F0[i];
    }
    for (i = 0; i < JP_US(4, 3); i++) {  /* the US screen has three lines */
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 0x10;
        o->unk3 = i;
        o->x = 0xC0;
        o->y = D_0023B3F0[i];
        o->unk10 = ((NetFrontWork *)w)->unk8D0;
        o->task = (void *)func_00542140;
        o->channel = 1;
    }
    for (i = 0; i < JP_US(4, 3); i++) {  /* the US screen has three lines */
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 0x19;
        o->unk3 = i;
        o->x = 0xC0;
        o->y = D_0023B3F0[i];
        o->unk10 = ((NetFrontWork *)w)->unk8D0;
        o->task = (void *)func_00542140;
        o->channel = 0;
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 5;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 0;
    o->task = (void *)func_00542070;
}

/* File 1 only. */
void func_00542070(void) {
    s32 i;
    s8 *w = gNetFront;

    ui_draw_set_size(0x18);
    for (i = 0; i < US_F1(3, 4); i++) {
        if (i == w[NFU(0x8D6)]) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        draw_lobby_text(0x140 - D_23B3F8[i] * 0xC / 2, D_23B400[i], 0, D_005D60E0[i]);
    }
}

typedef struct { u8 unk0[6]; s8 unk6; } NetMarkOwner;
typedef struct {
    u8 unk0;
    s8 unk1;
    u8 unk2;
    s8 unk3;
    s8 unk4;
    u8 unk5[0xB];
    NetMarkOwner *unk10;
    u8 unk14[0x10];
    u16 unk24;
    u8 unk26[6];
    u32 unk2C;
    u8 unk30[0xA];
    s16 unk3A;
    u8 unk3C[4];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
} NetBlinkMark;

/* File 1 only. */
void func_00542140(NetBlinkMark *m) {
    if (m->unk2 == 0) {
        switch (m->unk4) {
        case 0:
            m->unk4++;
            m->unk24 |= 0x400;
            m->unk2C = 0xFF804000;
            m->unk3A = 1;
            break;
        case 1:
            m->unk42 = 0;
            m->unk44 = 0x40;
            m->unk46 = 0x40;
            m->unk40 = m->unk40 - m->unk3A;
            m->unk40 &= 0x3F;
            break;
        }
    }
    if (m->unk10->unk6 == m->unk3) {
        m->unk1 = 1;
    } else {
        m->unk1 = 0;
    }
}

/* File 1 only. */
void SubMenu_BuildWidgets(u8 *w) {
    WidgetDef *d;

    for (d = D_005D60F0; d->kind >= 0; d++) {
        u8 *obj = alloc_menu_widget_obj(d);

        if (obj == 0) {
            return;
        }
        *(u8 **)(obj + 0x10) = w + NFU(0x8D0);
    }
    spawn_menu_widgets_from_table(0x21, 1, w + NFU(0x8D7), *(s8 *)(w + NFU(0x51E)));
    enable_special_black_overlay_pass();
}

void clear_task_busy_flag(u8 *o);
void request_modal_close_by_id_or_all_marker(s32 id);
void func_00542540(u8 *w);
void func_005426D0(u8 *w);
void func_00542800(u8 *w);

/* The front end's overlay dialog, while one is queued at 0xB57C and the screen allows it: runs it by its state
   0xB88E; 1 while it is up. */
extern s8 D_0062E6CE[][2];
extern char D_005ED620[];
extern char D_005ED630[];
extern char D_005ED638[];
extern char **D_005DE2D8[];
char *resolve_profile_record_name(s8 n);
s8 read_first_selection_entry_signed_byte(s8 id);
u32 strlen(const char *s);

/* Draws a friend row's name (w->0x10 byte 7 picks the id): the name resolve_profile_record_name gives or a blank, then the count
   read_first_selection_entry_signed_byte gives (at most 99) and the caption D_005DE2D8.
   File 1 only. */
void func_00542270(u8 *w) {
    char buf[0x80];
    s8 id = D_0062E6CE[((s8 *)*(u8 **)(w + 0x10))[7]][0];
    s8 slot;
    s32 count;

    *(s16 *)(w + 0x22) = id + 0x2B;
    ui_draw_set_color(0);
    ui_draw_set_size(0x12);
    slot = resolve_current_selection_entry(id);
    if (slot >= 0) {
        sprintf(buf, D_005ED620, resolve_profile_record_name(slot));
    } else {
        sprintf(buf, D_005ED630);
    }
    draw_lobby_text(0xF8 - (s32)strlen(buf) * 9 / 2, 0x11F, 0, buf);
    count = (s8)read_first_selection_entry_signed_byte(id);
    if (count != 0) {
        if ((s8)count > 99) {
            count = 99;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x10);
        sprintf(buf, D_005ED638, (s8)count);
        draw_lobby_text(0x60, 0x100, 0, buf);
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x12);
    draw_lobby_text(0x95, 0x17C, 0, D_005DE2D8[0][0]);
}

/* File 1 only. */
s32 func_005423E0(u8 *w) {
    if (w[0xB57C] == 0) {
        return 0;
    }
    if ((s8)w[0x456] == 0) {
        return 0;
    }
    if ((s8)w[0] == 0) {
        return 0;
    }
    if ((s8)w[0] == 6) {
        return 0;
    }
    if ((s8)w[0] == 7) {
        return 0;
    }
    if ((s8)w[0] == 5) {
        return 0;
    }
    if ((s8)w[0x451] != 0) {
        return 0;
    }
    if ((s8)w[0x42C] == 1) {
        clear_task_busy_flag(w);
        request_modal_close_by_id_or_all_marker(0x4C);
    }
    if ((s8)w[0x43E] != 0 && w[0xB57C] != 2) {
        return 0;
    }
    switch (w[0xB88E]) {
    case 0:
        func_00542540(w);
        break;
    case 1:
        func_005426D0(w);
        break;
    case 2:
        func_00542800(w);
        break;
    }
    return 1;
}

extern char **D_005DE1F4[];
void cnLBS_AnswerAdminMessage(void);

/* The overlay dialog's confirm step: on button 0x20 (sound 1) waits six frames, then calls cnLBS_AnswerAdminMessage and
   moves the dialog on. */
extern char D_005ED640[];
void create_modal_for_tagged_text(u8 kind, void *arg);
void func_00542540(u8 *w);
void ui_draw_set_size(s32 size);
int sprintf(char *, const char *, ...);

/* The overlay dialog's countdown: opens it (create_modal_for_tagged_text on the text at 0xB58E), waits for the flag 0xB897, then
   counts 300 frames down on screen in seconds and moves the dialog on.
   File 1 only. */
void func_00542540(u8 *w) {
    char buf[0x20];

    switch (w[0xB88F]) {
    case 0:
        w[0xB88F]++;
        break;
    case 1:
        w[0xB88F]++;
        w[0xB57C] = 2;
        create_modal_for_tagged_text(1, w + 0xB58E);
        break;
    case 2:
        if (w[0xB897] != 0) {
            w[0xB88F]++;
            *(s16 *)(w + 0xB894) = 0x12C;
        }
        break;
    case 3:
        (*(s16 *)(w + 0xB894))--;
        if (*(s16 *)(w + 0xB894) == 0) {
            w[0xB88E]++;
            w[0xB88F] = 0;
            *(s16 *)(w + 0xB894) = 0;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        sprintf(buf, D_005ED640, *(s16 *)(w + 0xB894) / 30);
        draw_lobby_text(0x1F2, 0x4C, 2, buf);
        break;
    }
}

/* File 1 only. */
void func_005426D0(u8 *w) {
    switch (w[0xB88F]) {
    case 0:
        if (input_pressed(PAD_OK) != 0) {
            w[0xB88F]++;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0xB894) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        draw_lobby_text(0xD2, 0x160, 2, *D_005DE1F4[0]);
        break;
    case 1:
        (*(s16 *)(w + 0xB894))--;
        if (*(s16 *)(w + 0xB894) < 0) {
            w[0xB896] = 1;
            cnLBS_AnswerAdminMessage();
            w[0xB88E]++;
            w[0xB88F] = 0;
        }
        break;
    }
}

/* File 1 only. */
void func_00542800(u8 *w) {
    w[0xB57C] = 0;
    w[0xB88E] = 0;
    w[0xB88F] = 0;
    w[0xB896] = 0;
    w[0xB892] = 0;
}

/* Clears the background request flags in the front end work and restarts the lobby background and its burst effect.
   Both games. */
void NetFront_ResetBackground(u8 *w) {
    memset(w + BY_GAME(0x457, 0x45B), 0, 3);
    w[BY_GAME(0x451, 0x455)] = 0;
    w[BY_GAME(NFU(0x961), 0x989)] = 0;
    w[0x42B] = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
}

typedef struct { u8 unk0[BY_GAME(NFU(0x94F), 0x977)]; u8 unk94F; s32 unk950; s32 unk954; s32 unk958; } NetFrontTimer;

void start_game_start_screen();
void open_member_notice_screen();
void switch_front_subscreen(u8 *w, s32 kind);
void enter_room_leave_flow(void);
void init_auto_room_exit(void);

/* Runs whichever screen overlays the front end; 1 while one does.
   File 1 only. */
#ifdef VERSION_F2
/* File 2 has a screen more (2) and screen 14 for File 1's 13. */
void start_game_start_screen();
void open_member_notice_screen();
void PlazaMenu_Return();
void switch_front_subscreen(u8 *w, s32 kind);
void enter_room_leave_flow(void);
void RoomEntry_Restart(u8 *w, s32 kind);
/* File 2 only. */
s32 FrontEnd_HandleRequests(u8 *w) {
    if ((s8)w[0x45A] != 0) {
        if ((s8)w[0x455] != 0) {
            start_game_start_screen();
            return 1;
        }
        if ((s8)w[0x989] == 1) {
            open_member_notice_screen(w, 0);
            return 1;
        }
        if ((s8)w[0x989] == 2) {
            open_member_notice_screen(w, 1);
            return 1;
        }
        switch ((s8)w[0]) {
        case 2:
            if ((s8)w[0x45B] == 1 || (s8)w[0x45C] == 1) {
                PlazaMenu_Return(w, 1);
                return 1;
            }
            break;
        case 3:
            if ((s8)w[0x45C] == 1) {
                switch_front_subscreen(w, 1);
                return 1;
            }
            if ((s8)w[0x45D] == 1) {
                switch_front_subscreen(w, 2);
                return 1;
            }
            break;
        case 4:
            if ((s8)w[0x45D] == 1) {
                enter_room_leave_flow();
                return 1;
            }
            break;
        case 0xE:
            if ((s8)w[0x45D] == 1) {
                RoomEntry_Restart(w, 0);
                return 1;
            }
            break;
        }
    }
    return 0;
}
#else
s32 FrontEnd_HandleRequests(u8 *w) {
    if ((s8)w[0x456] != 0) {
        if ((s8)w[0x451] != 0) {
            start_game_start_screen();
            return 1;
        }
        if ((s8)w[NFU(0x961)] == 1) {
            open_member_notice_screen(w, 0);
            return 1;
        }
        if ((s8)w[NFU(0x961)] == 2) {
            open_member_notice_screen(w, 1);
            return 1;
        }
        switch ((s8)w[0]) {
        case 3:
            if ((s8)w[0x458] == 1) {
                switch_front_subscreen(w, 1);
                return 1;
            }
            if ((s8)w[0x459] == 1) {
                switch_front_subscreen(w, 2);
                return 1;
            }
            break;
        case 4:
            if ((s8)w[0x459] == 1) {
                enter_room_leave_flow();
                return 1;
            }
            break;
        case 0xD:
            if ((s8)w[0x459] == 1) {
                init_auto_room_exit();
                return 1;
            }
            break;
        }
    }
    return 0;
}
#endif

s32 CpInetGetStatus(void);
void Lobby_GetTimeLimit(s32 *);

/* Counts down the screen's two timers while it waits on the network: leaves for another screen mode (returning 1)
   once one runs out, the connection drops or gBrowserLeaving asks; before the request is sent (unk456), only flags
   gBrowserLeaving.
   Both games. */
s32 FrontEnd_WaitTimers(NetFrontWork *w) {
    w->unk53C--;
    if (w->unk0 != 6) {
        if ((s8)w->unk456 != 0) {
            if (gNetPad[0] != 0 || D_0062DCE8[0] != 0) {
                Lobby_GetTimeLimit(&w->unk540);
            }
#ifdef VERSION_F2
            if (w->unk544 != 0 && --w->unk540 < 0) {
#else
            if (--w->unk540 < 0) {
#endif
                enter_screen_mode(3);
                return 1;
            }
            if (CpInetGetStatus() != 0 || *(u8 *)&gBrowserLeaving != 0) {
                enter_screen_mode(6);
                return 1;
            }
            if (w->unk53C < 0) {
                enter_screen_mode(6);
                return 1;
            }
            if (w->unk546 == 1) {
                enter_screen_mode(5);
                return 1;
            }
            if (w->unk546 == 2) {
                enter_screen_mode(7);
                return 1;
            }
        } else if (w->unk449 == 1) {
            if (*(u8 *)&gBrowserLeaving == 0) {
                if (gNetPad[0] != 0 || D_0062DCE8[0] != 0) {
                    Lobby_GetTimeLimit(&w->unk540);
                }
                if (w->unk53C < 0) {
                    gBrowserLeaving = 1;
#ifndef VERSION_F2
                } else if (--w->unk540 < 0) {
                    gBrowserLeaving = 1;
#endif
                } else if (w->unk546 == 1 || w->unk546 == 2) {
                    gBrowserLeaving = 1;
                } else if (CpInetGetStatus() != 0) {
                    gBrowserLeaving = 1;
#ifdef VERSION_F2
                } else if (w->unk544 != 0 && --w->unk540 < 0) {
                    gBrowserLeaving = 1;
#endif
                }
            }
        }
    }
    return 0;
}

/* Both games. */
void func_00542B70(NetFrontTimer *w) {
    w->unk954--;
    if (w->unk954 < 0) {
        w->unk954 = 0x1E;
        if (w->unk950 != 0) {
            w->unk950--;
            if (w->unk950 <= 0) {
                w->unk950 = 0;
                w->unk958 = 4;
            }
        }
        w->unk958--;
        if (w->unk958 < 0) {
            w->unk958 = 0x14;
            w->unk94F = 1;
        }
    }
}

void set_active_font_draw_order_second_entry(s32);
void set_active_font_cursor_xy_second_entry(s32, s32);
void draw_text_no_shadow(char *);

#ifdef VERSION_F2
/* File 2 has a fourth alignment. */
void draw_text_no_shadow(char *s);
/* Draws the string s at (x, y) in one of three text layers chosen by align (0, 1 or 2).
   File 2 only. */
void draw_lobby_text(s32 x, s32 y, s8 align, void *s) {
    switch ((u8)align) {
    case 0:
        set_active_font_draw_order_second_entry(-0x22);
        set_active_font_render_flag(1);
        break;
    case 1:
        set_active_font_draw_order_second_entry(-0x12);
        set_active_font_render_flag(1);
        break;
    case 2:
        set_active_font_draw_order_second_entry(-2);
        set_active_font_render_flag(1);
        break;
    case 3:
        set_active_font_draw_order_second_entry(-0x1E);
        set_active_font_render_flag(1);
        break;
    }
    set_active_font_cursor_xy_second_entry(x, y);
    draw_text_no_shadow((char *)s);
}
#else
/* Draws the string s at (x, y) in one of three text layers chosen by align (0, 1 or 2).
   File 1 only. */
void draw_lobby_text(s32 x, s32 y, s8 align, void *s) {
    switch ((u8)align) {
    case 0:
        set_active_font_draw_order_second_entry(-0x22);
        set_active_font_render_flag(1);
        break;
    case 1:
        set_active_font_draw_order_second_entry(-0x12);
        set_active_font_render_flag(1);
        break;
    case 2:
        set_active_font_draw_order_second_entry(-2);
        set_active_font_render_flag(1);
        break;
    }
    set_active_font_cursor_xy_second_entry(x, y);
    draw_text_no_shadow((char *)s);
}
#endif

/* File 1 only. */
void Lobby_DrawTextAlignedPlain(s32 x, s32 y, u8 align, char *s) {
    switch (align) {
    case 0:
        set_active_font_draw_order_second_entry(-0x22);
        break;
    case 1:
        set_active_font_draw_order_second_entry(-0x12);
        break;
    case 2:
        set_active_font_draw_order_second_entry(-2);
        break;
    }
    set_active_font_cursor_xy_second_entry(x, y);
    draw_text_no_shadow(s);
}

/* Both games. */
void ui_draw_set_color(s16 i) {
    set_second_font_color(D_005D6080[i]);
}

/* Sets the width and height of the lobby text to a.
   Both games. */
void ui_draw_set_size(s32 a) {
    set_font_glyph_sizes(a, a);
}

/* Starts the screen fade id lasting a1 frames in mode 0.
   Both games. */
void fade_screen_in(s32 id, s32 a1) {
    Net_fade_execute(id, a1, 0);
}

/* Starts the screen fade id lasting a1 frames in mode 1.
   Both games. */
void fade_screen_out(s32 id, s32 a1) {
    Net_fade_execute(id, a1, 1);
}

/* Returns 1 when no screen fade is running.
   Both games. */
s32 is_fade_idle(void) {
    return !Net_fade_check();
}

/* Both games. */
void FrontEnd_ClearFade(void) {
    clear_fade_work();
}

/* Both games. */
void copy_temp_friends_to_cnfile(void) {
    memcpy(CNFile, tmp_friend_data, NET_FRIENDS_SIZE);
}

/* Both games. */
void restore_friends_from_temp(void) {
    memcpy(Friend_data, tmp_friend_data, NET_FRIENDS_SIZE);
}

/* Copies the friend list into the temporary friend buffer.
   Both games. */
void FriendData_CopyToTemp(void) {
    memcpy(tmp_friend_data, Friend_data, NET_FRIENDS_SIZE);
}

/* Both games. */
void func_00542E90(void) {
    memset(D_008B5440, 0, 0x5A0);
}

/* Both games. */
s32 add_name_to_first_free_slot(char (*tbl)[0x30], const char *name) {
    s32 i;

    for (i = 0; i < 30; i++) {
        if (tbl[i][0] == 0) {
            strcpy(tbl[i], name);
            return 0;
        }
    }
    return 1;
}

/* Both games. */
void func_00542F10(u8 *o) {
    if ((*(s8 **)(o + 0x10))[BY_GAME(6, 7)] == 0) {
        *(s16 *)(o + 0x22) = 0x1E;
    } else {
        *(s16 *)(o + 0x22) = 0x1F;
    }
}

typedef struct { s8 state; u8 unk1[BY_GAME(5, 6)]; u8 cursor; u8 unk7[BY_GAME(0x11, 0x10)]; s32 unk18; } NetSubMenu;
s32 cursor_nav_byte(u8 *, s32, s32);
s32 input_pressed(s32);

extern char D_005ED648[], D_005ED658[], D_005ED660[], D_005ED670[], D_005ED678[], D_005ED688[], D_005ED690[],
    D_005ED6B0[], D_005ED6D0[];
extern s8 D_008B90A3[];
s32 func_005431D0();
void func_00542F10();
void clear_overlay_callback_pool(void);
u8 *allocate_first_free_overlay_callback(void);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void draw_lobby_text(s32, s32, s8, void *);

/* Screen 15: two arrows, a list over w->unk8D0 and a frame, with the screen's text; func_005431D0 finishes it and
   keeps the choice in D_008B90A3.
   Both games. */
void func_00542F40(NetFrontWork *w) {
    NetWidget *o;
    s32 i;

    switch (w->step) {
    case 0:
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->step++;
        for (i = 0; i < 2; i++) {
            o = (NetWidget *)allocate_first_free_overlay_callback();
            if (o == NULL) {
                return;
            }
            o->inUse = 1;
            o->drawn = 1;
            o->pic = 0x23;
            o->x = i * 0x160 + 0x80;
            o->y = 0xA0;
            o->flags |= (u16)(i == 0 ? 0 : 0x4000);
        }
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 0x1E;
        o->unk10 = w->unk8D0;
        o->task = (void *)func_00542F10;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 0x1D;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->inUse = 1;
        o->drawn = 1;
        o->pic = 5;
        break;
    case 1:
        if (func_005431D0(w) == 1) {
            w->unk0 = 1;
            w->step = 0;
            w->step2 = 0;
#ifdef VERSION_F2
            ClassInfo_by39[0] = 0;
            gLobbyArea[0] = 0;
            gLobbyFloor[0] = 0;
            D_008B90A3[0] = ((s8 *)w->unk8D0)[7];
#else
            D_008B90A3[0] = ((s8 *)w->unk8D0)[6];
#endif
        }
        break;
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    draw_lobby_text(JP_US(0x10E, 0x127), 0x6AD, 2, D_005ED648);
    ui_draw_set_size(0x10);
    draw_lobby_text(0xE8, 0x88, 2, D_005ED658);
    draw_lobby_text(0x168, 0xC0, 2, D_005ED660);
    draw_lobby_text(0x198, 0xD0, 2, D_005ED670);
    draw_lobby_text(0x158, 0xE8, 2, D_005ED678);
    draw_lobby_text(0x198, 0xF8, 2, D_005ED670);
    draw_lobby_text(JP_US(0x122, 0x131), 0x118, 2, D_005ED688);
    ui_draw_set_size(0x14);
    draw_lobby_text(0x78, 0x138, 2, D_005ED690);
    draw_lobby_text(0x78, 0x14E, 2, D_005ED6B0);
    draw_lobby_text(0x78, 0x164, 2, D_005ED6D0);
}

/* Both games. */
s32 func_005431D0(u8 *w) {
    NetSubMenu *m = (NetSubMenu *)(w + BY_GAME(NFU(0x8D0), 0x8F8));

    switch (m->state) {
    case 0:
        if (cursor_nav_byte(&m->cursor, 1, 3) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                m->state = 1;
                m->unk18 = 2;
            } else {
                input_pressed(PAD_BACK);
            }
        }
        break;
    case 1:
        return 1;
    }
    return 0;
}

/* Makes the texture of resource 0x4100 the current render texture.
   File 1 only. */
#ifndef VERSION_F2
void SoftkeyTextureSet(void) {
    s32 tex = rescache_lookup_current(0x4100);

    flReloadTexture(1, &tex);
    flSetRenderState(4, tex);
}
#endif

/* A lobby hook that does nothing.
   File 1 only. */
void SetBlendingMode(void) {
}

/* Lb_eat_to_eat: lobby code from Monster Hunter, eat to eat.
   Keeps the lobby's system menu shut for 4 frames, so the button press that closed the keyboard does not open it too
   (it "eats" the press; Capcom's name, from Monster Hunter's lobby). SoftKeyboard_exit calls it.
   Both games. */
void Lb_eat_to_eat(void) {
    ((NetFrontWork *)gNetFront)->eatFrames = 4;
}

/* Both games. */
s8 read_profile_signed_mode_byte(void) {
    return read_profile_blob_signed_mode_byte();
}

extern u8 gNetUsbKey[];

/* Moves the cursor of a list of entries 0 to max with the pad (axis 0 and 2: up and down, else left and right; the
   key codes of gNetUsbKey too): axis 0 and 1 wrap, 2 and 3 stop at the ends. 1 when it moved (sound 0).
   Both games. */
s32 cursor_nav_byte(u8 *cursor, s32 max, s32 which) {
    u8 axis = which;
    s32 back;
    s32 forward;
    s32 backKey;
    s32 forwardKey;

    if ((axis == 0) | (axis == 2)) {
        back = 0x10001;
        forward = 0x20002;
        backKey = 0x52;
        forwardKey = 0x51;
    } else {
        back = 0x40004;
        forward = 0x80008;
        backKey = 0x50;
        forwardKey = 0x4F;
    }
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey) {
        if (axis < 2) {
            if (*(s8 *)cursor == 0) {
                *cursor = max;
            } else {
                (*(s8 *)cursor)--;
            }
        } else {
            if (*(s8 *)cursor == 0) {
                return 0;
            }
            (*(s8 *)cursor)--;
        }
        request_bank12_sound_by_event(0);
        return 1;
    }
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey) {
        if (axis < 2) {
            if (*(s8 *)cursor == (u8)max) {
                *cursor = 0;
            } else {
                (*(s8 *)cursor)++;
            }
        } else {
            if (*(s8 *)cursor == (u8)max) {
                return 0;
            }
            (*(s8 *)cursor)++;
        }
        request_bank12_sound_by_event(0);
        return 1;
    }
    return 0;
}

/* cursor_nav_byte for a halfword cursor.
   Both games. */
s32 cursor_nav_short(s16 *cursor, s32 max, s32 which) {
    u8 axis = which;
    s32 forward;
    s32 backKey;
    s32 forwardKey;
    s32 back;

    if ((axis == 0) | (axis == 2)) {
        back = 0x10001;
        forward = 0x20002;
        backKey = 0x52;
        forwardKey = 0x51;
    } else {
        back = 0x40004;
        forward = 0x80008;
        backKey = 0x50;
        forwardKey = 0x4F;
    }
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey) {
        if (axis < 2) {
            if (*cursor == 0) {
                *cursor = max;
            } else {
                (*cursor)--;
            }
        } else {
            if (*cursor == 0) {
                return 0;
            }
            (*cursor)--;
        }
        request_bank12_sound_by_event(0);
        return 1;
    }
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey) {
        if (axis < 2) {
            if (*cursor == (u16)max) {
                *cursor = 0;
            } else {
                (*cursor)++;
            }
        } else {
            if (*cursor == (u16)max) {
                return 0;
            }
            (*cursor)++;
        }
        request_bank12_sound_by_event(0);
        return 1;
    }
    return 0;
}

extern u16 D_0023C038;
extern u16 D_0023C03A;
extern u16 D_0023C03C;
extern u16 D_0023C03E;
extern u8 D_0062DCE8[];
extern u8 gNetUsbMods[];
s32 test_requested_held_menu_input_mask();
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);

/* match: the locals are declared in the order the registers want (found by search), the repeat counter is read into a u16 local
   (the original masks it), and the two step blocks follow the key tests in the order forward, back. */
/* cursor_nav_byte with auto repeat: a fresh press waits 0x14 frames, a held one steps every 10 (D_0023C038 counts
   the up and down axis, D_0023C03A the other).
   Both games. */
s32 Cursor_NavRepeat(s8 *cursor, s8 max, s32 which) {
    u8 axis = which;
    u16 *rep;
    u16 t;
    s32 back;
    s32 forward;
    s32 backKey;
    s32 forwardKey;

    if ((axis == 0) | (axis == 2)) {
        back = 0x10001;
        forward = 0x20002;
        backKey = 0x52;
        forwardKey = 0x51;
        rep = &D_0023C038;
    } else {
        back = 0x40004;
        forward = 0x80008;
        backKey = 0x50;
        forwardKey = 0x4F;
        rep = &D_0023C03A;
    }
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey) {
        *rep = 0x14;
        goto stepBack;
    }
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey) {
        *rep = 0x14;
        goto stepForward;
    }
    if ((t = *rep) != 0) {
        *rep = t - 1;
        return 0;
    }
    if (test_requested_held_menu_input_mask(back) != 0 || D_0062DCE8[0] == backKey) {
        *rep = 10;
        goto stepBack;
    }
    if (test_requested_held_menu_input_mask(forward) != 0 || D_0062DCE8[0] == forwardKey) {
        *rep = 10;
        goto stepForward;
    }
    return 0;
stepForward:
    if (axis < 2) {
        if (*cursor == (u8)max) {
            *cursor = 0;
        } else {
            (*cursor)++;
        }
    } else {
        if (*cursor == (u8)max) {
            return 0;
        }
        (*cursor)++;
    }
    request_bank12_sound_by_event(0);
    return 1;
stepBack:
    if (axis < 2) {
        if (*cursor == 0) {
            *cursor = max;
        } else {
            (*cursor)--;
        }
    } else {
        if (*cursor == 0) {
            return 0;
        }
        (*cursor)--;
    }
    request_bank12_sound_by_event(0);
    return 1;
}

/* Both games. */
s32 Cursor_NavRepeatKeyboard(s8 *cursor, s8 max, s32 which) {
    u8 axis = which;
    u16 *rep;
    u16 t;
    s32 back;
    s32 forward;
    s32 backKey;
    s32 forwardKey;

    if ((axis == 0) | (axis == 2)) {
        back = 0x10001;
        forward = 0x20002;
        backKey = 0x52;
        forwardKey = 0x51;
        rep = &D_0023C03C;
    } else {
        back = 0x40004;
        forward = 0x80008;
        backKey = 0x50;
        forwardKey = 0x4F;
        rep = &D_0023C03E;
    }
    if (input_pressed(back) != 0 || gNetUsbKey[0] == backKey || (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
        *rep = 0x14;
        goto stepBack;
    }
    if (input_pressed(forward) != 0 || gNetUsbKey[0] == forwardKey || gNetUsbKey[0] == 0x2B) {
        *rep = 0x14;
        goto stepForward;
    }
    if ((t = *rep) != 0) {
        *rep = t - 1;
        return 0;
    }
    if (test_requested_held_menu_input_mask(back) != 0 || D_0062DCE8[0] == backKey
        || (D_0062DCE8[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
        *rep = 10;
        goto stepBack;
    }
    if (test_requested_held_menu_input_mask(forward) != 0 || D_0062DCE8[0] == forwardKey || D_0062DCE8[0] == 0x2B) {
        *rep = 10;
        goto stepForward;
    }
    return 0;
stepForward:
    if (axis < 2) {
        if (*cursor == (u8)max) {
            *cursor = 0;
        } else {
            (*cursor)++;
        }
    } else {
        if (*cursor == (u8)max) {
            return 0;
        }
        (*cursor)++;
    }
    request_bank12_sound_by_event(0);
    return 1;
stepBack:
    if (axis < 2) {
        if (*cursor == 0) {
            *cursor = max;
        } else {
            (*cursor)--;
        }
    } else {
        if (*cursor == 0) {
            return 0;
        }
        (*cursor)--;
    }
    request_bank12_sound_by_event(0);
    return 1;
}

extern u16 gListCursorDelay;
s32 test_requested_held_menu_input_mask();
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);

/* Moves a cursor through a list of count entries that shows lines at a time (top is the first shown, row the cursor
   among them), with the up and down pad bits and auto repeat. 1 when it moved. File 2's version takes a fifth
   argument: below 2 the cursor wraps round from one end of the list to the other, from 2 on it stops at the ends.
   Both games. */
#ifdef VERSION_F2
s32 Menu_MoveListCursor(s8 *top, u8 *row, u8 count, s32 lines, s32 mode) {
    s32 last;
    s32 n;

    if (input_pressed(0x10001) != 0) {
        gListCursorDelay = 0x14;
        goto up;
    }
    if (input_pressed(0x20002) != 0) {
        gListCursorDelay = 0x14;
        goto down;
    }
    if (gListCursorDelay != 0) {
        gListCursorDelay--;
        return 0;
    }
    if (test_requested_held_menu_input_mask(0x10001) != 0) {
        gListCursorDelay = 5;
        goto up;
    }
    if (test_requested_held_menu_input_mask(0x20002) != 0) {
        gListCursorDelay = 5;
        goto down;
    }
    return 0;
up:
    (*row)--;
    if ((s8)*row < 0) {
        if (*top == 0) {
            if ((u8)mode < 2) {
                n = (u8)count;
                if (n >= (u8)lines) {
                    *top = n - (u8)lines;
                    *row = (u8)lines - 1;
                } else {
                    *top = 0;
                    *row = n - 1;
                    if (n < 2) {
                        return 1;
                    }
                }
                request_bank12_sound_by_event(0);
            } else {
                *row = 0;
            }
        } else {
            (*top)--;
            *row = 0;
            request_bank12_sound_by_event(0);
        }
    } else {
        request_bank12_sound_by_event(0);
    }
    return 1;
down:
    (*row)++;
    last = (u8)lines - 1;
    if (last < *row) {
        if (*row + *top >= (u8)count) {
            if ((u8)mode < 2) {
                *top = 0;
                *row = 0;
            } else {
                *row = last;
                return 1;
            }
        } else {
            (*top)++;
            *row = last;
        }
    } else if (*row + *top >= (u8)count) {
        if ((u8)mode < 2) {
            *top = 0;
            *row = 0;
            if ((u8)count < 2) {
                return 1;
            }
        } else {
            (*row)--;
            return 1;
        }
    }
    request_bank12_sound_by_event(0);
    return 1;
}
#else
s32 Menu_MoveListCursor(s8 *top, u8 *row, s32 count, s32 lines) {
    s32 last;

    if (input_pressed(0x10001) != 0) {
        gListCursorDelay = 0x14;
        goto up;
    }
    if (input_pressed(0x20002) != 0) {
        gListCursorDelay = 0x14;
        goto down;
    }
    if (gListCursorDelay != 0) {
        gListCursorDelay--;
        return 0;
    }
    if (test_requested_held_menu_input_mask(0x10001) != 0) {
        gListCursorDelay = 5;
        goto up;
    }
    if (test_requested_held_menu_input_mask(0x20002) != 0) {
        gListCursorDelay = 5;
        goto down;
    }
    return 0;
up:
    (*row)--;
    if ((s8)*row < 0) {
        if (*top == 0) {
            *row = 0;
        } else {
            (*top)--;
            *row = 0;
            request_bank12_sound_by_event(0);
        }
    } else {
        request_bank12_sound_by_event(0);
    }
    return 1;
down:
    (*row)++;
    last = (u8)lines - 1;
    if (last < *row) {
        if (*row + *top >= (u8)count) {
            *row = last;
            return 1;
        }
        (*top)++;
        *row = last;
    } else if (*row + *top >= (u8)count) {
        (*row)--;
        return 1;
    }
    request_bank12_sound_by_event(0);
    return 1;
}
#endif

/* 1 when the confirm button (pad 0x20) or the Enter key is pressed.
   Both games. */
s32 input_confirm_pressed(void) {
    if ((gNetPadRepeat[0] | gNetPadPressed[0]) & US_F1(0x10, 0x20) || gNetUsbKey[0] == 0x28) {
        return 1;
    }
    return 0;
}

/* 1 when the cancel button (pad 0x10) or the Escape key is pressed.
   Both games. */
s32 input_cancel_pressed(void) {
    if (((gNetPadRepeat[0] & 0xF000F) | gNetPadPressed[0]) & PAD_BACK || gNetUsbKey[0] == 0x29) {
        return 1;
    }
    return 0;
}

extern s32 gNetPadPressed[], gNetPadRepeat[];
extern u8 gNetUsbKey[];

/* 1 when one of the pad bits in mask was pressed, or the keyboard key that stands for the first of them.
   @bug: the keyboard is tried only for the first button group of mask in the else-if chain below, but callers pass two
   groups (0x30 at sixteen places in the C alone, also 0x210, 0x8010 and 0xC000C), so for 0x30 the Escape key never
   counts, only Return.
   Both games. */
s32 input_pressed(s32 mask) {
    if (((gNetPadRepeat[0] & 0xF000F) | gNetPadPressed[0]) & mask) {
        return 1;
    }
    if (mask & PAD_OK) {
        if (gNetUsbKey[0] == 0x28) {
            return 1;
        }
    } else if (mask & PAD_BACK) {
        if (gNetUsbKey[0] == 0x29) {
            return 1;
        }
    } else if (mask & 0x40004) {
        if (gNetUsbKey[0] == 0x50) {
            return 1;
        }
    } else if (mask & 0x80008) {
        if (gNetUsbKey[0] == 0x4F) {
            return 1;
        }
    } else if (mask & 0x10001) {
        if (gNetUsbKey[0] == 0x52) {
            return 1;
        }
    } else if (mask & 0x20002) {
        if (gNetUsbKey[0] == 0x51) {
            return 1;
        }
    } else if (mask & 0x800) {
        if (gNetUsbKey[0] == 0x4E) {
            return 1;
        }
    } else if (mask & 0x400) {
        if (gNetUsbKey[0] == 0x4B) {
            return 1;
        }
    } else if (mask & 0x80) {
        if (gNetUsbKey[0] == 0x4D) {
            return 1;
        }
    } else if (mask & 0x40) {
        if (gNetUsbKey[0] == 0x4A) {
            return 1;
        }
    } else if (mask & 0x8000) {
        if (gNetUsbKey[0] == 0x3A) {
            return 1;
        }
    } else if (mask & 0x100) {
        if (gNetUsbKey[0] == 0x3B) {
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in online/lobby/menus/menu_input_f2.c.
   File 1 only. */
s32 test_requested_held_menu_input_mask(s32 arg0) {
    return (gNetPad[0] & arg0) != 0;
}

extern s32 gNetPadPressed[];
extern u8 gNetUsbKey[];

/* 1 when a typed key is a character: not a control key (below 4), not a function or editing key, or on the pad's
   0x200.
   Both games. */
s32 is_typing_key_pressed(void) {
    u8 key;

    if (gNetPadPressed[0] & 0x200) {
        return 1;
    }
    key = gNetUsbKey[0];
    if (key < 4 || (key >= 0x3A && key <= 0x48) || (key >= 0x53 && key <= 0x86) || key >= 0x8C) {
        return 0;
    }
    switch (key) {
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x35:
    case 0x39:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x88:
    case 0x8A:
    case 0x8B:
        return 0;
    }
    return 1;
}

/* File 1 only. */
void clear_lobby_avatar_slots(void) {
    s32 i;
    u8 *p = (u8 *)gScreenWorkMem[0];

    for (i = 0; i < 8; i++) {
        memset(p, 0, 0x10E0);
        p[3] = i;
        p[0xB98] = i;
        p += 0x10E0;
    }
}

u8 *Avatar_Get(s32);
void init_lobby_avatar(u8 *, u8, s32);

/* Starts the lobby avatar id in the given state: in slot, or when slot is negative in the first free slot from 1
   to 7 (it stops early when an avatar with that id is already there).
   File 1 only. */
void activate_lobby_avatar_slot(s32 slot, s32 id, u8 state) {
    u8 *p;
    s32 i;

    if (slot < 0) {
        p = Avatar_Get(1);
        for (i = 1; i < 8; i++, p += 0x10E0) {
            if (*(s8 *)p == 0) {
                init_lobby_avatar(p, p[3], id);
                p[4] = state;
                return;
            }
            if (p[0xB98] == id) {
                return;
            }
        }
    } else {
        p = Avatar_Get(slot);
        init_lobby_avatar(p, p[3], id);
        p[4] = state;
    }
}

void set_object_pad(u8 *, s8);
extern s16 D_0062E23C[];

/* File 1 only. */
void init_lobby_avatar(u8 *o, u8 slot, s32 kind) {
    f32 *p;

    memset(o, 0, 0x10E0);
    o[0] = 1;
    o[3] = slot;
    o[0xB98] = kind;
    *(f32 *)(o + 0xBC) = 1.0f;
    *(f32 *)(o + 0xB8) = 1.0f;
    *(f32 *)(o + 0xB4) = 1.0f;
    *(f32 *)(o + 0xF0) = 1.0f;
    p = D_0062EAF8[0]->unk8;
    *(f32 *)(o + 0x38) = p[0];
    *(f32 *)(o + 0x3C) = p[1];
    *(f32 *)(o + 0x40) = p[2];
    flmatInit((f32 *)(o + 0x50));
    *(s32 *)(o + 0x34) = gScreenWorkMem[0] + 0x8700 + kind * 0x1468;
    o[0x30] = kind;
    if (o[0xB98] == D_0062E23C[0]) {
        set_object_pad(o, slot);
    }
}

/* Clears the lobby avatar whose id is kind and keeps its slot number. */
//! @bug when which is 0 or more and no avatar has that id, clear_lobby_avatar goes on to clear the 0x10E0 bytes just
//! past the eighth avatar. The one call in the disc code (File 1's netwk, 0x0054E43C) passes -1, so the shipped game
//! never takes that path.
// File 1 only.
void clear_lobby_avatar(s32 which, s32 kind) {
    if (which < 0) {
        u8 *o = Avatar_Get(0);
        s32 i;

        for (i = 0; i < 8; i++, o += 0x10E0) {
            if ((s8)o[0] != 0 && o[0xB98] == kind) {
                u8 slot = o[3];

                memset(o, 0, 0x10E0);
                o[3] = slot;
                return;
            }
        }
    } else {
        u8 *o = Avatar_Get(0);
        s32 i;
        u8 slot;

        for (i = 0; i < 8; i++, o += 0x10E0) {
            if ((s8)o[0] != 0 && o[0xB98] == kind) {
                slot = o[3];
                memset(o, 0, 0x10E0);
                o[3] = slot;
                return;
            }
        }
        slot = o[3];
        memset(o, 0, 0x10E0);
        o[3] = slot;
    }
}

typedef struct { f32 x, y, z; } NetPos;
extern char D_005ED6F0[];
void copy_mapped_input_to_actor();
void Avatar_StickToButtons();
void dispatch_avatar_init_or_action(u8 *w);
void AvatarGrid_SlideStep(f32 *a, f32 *b, f32 *out, void *g);
s32 disabled_feature_query_zero(s32);
void disabled_positioned_debug_text_sink(s32 a, s32 line, const char *fmt, ...);
void publish_avatar_scale_and_root();
void func_005471F0();

/* Runs the lobby's up to 8 characters: moves each, lets the walls push it back (not while step 7 of act 1), and
   prints its position while the debug flag 0x76 is on.
   File 1 only. */
void update_lobby_avatars(void) {
    s32 i;
    DrawObjFull *o;
    f32 pos[4];

    for (i = 0, o = (DrawObjFull *)gScreenWorkMem[0]; i < 8; i++, o = (DrawObjFull *)((u8 *)o + 0x10E0)) {
        if (o->active != 0) {
            copy_mapped_input_to_actor(o);
            Avatar_StickToButtons(o);
            dispatch_avatar_init_or_action((u8 *)o);
            if (o->act[0] != 1 || o->motionKind != 7) {
                AvatarGrid_SlideStep(o->pos, o->prevPos, pos, (void *)(gScreenWorkMem[0] + 0x14A40));
                *(NetPos *)o->pos = *(NetPos *)pos;
            }
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x76) != 0) {
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x14, D_005ED6F0, o->pos[0]);
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x15, D_005ED6F0, o->pos[1]);
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x16, D_005ED6F0, o->pos[2]);
            }
            publish_avatar_scale_and_root(o);
            func_005471F0(o);
        }
    }
}

/* File 1 only. */
void publish_avatar_scale_and_root(LbPlayerView *o) {
    if (o->unk0 != 0) {
        flmatMakeScale(F(u8 *, o->unk34, 0x820) + 0x40, o->unkB4[0], o->unkB4[1], o->unkB4[2]);
        flCalcTransSI(F(u8 *, o->unk34, 0x820), o->unk50);
    }
}

typedef struct { f32 x, y, z; } NetVec3;
void init_avatar_idle(u8 *);
void dispatch_avatar_action(u8 *);
void update_avatar_anim_and_motion(u8 *);

/* File 1 only. */
void dispatch_avatar_init_or_action(u8 *w) {
    switch (w[8]) {
    case 0:
        init_avatar_idle(w);
        break;
    case 1:
        *(NetVec3 *)(w + 0x44) = *(NetVec3 *)(w + 0x38);
        dispatch_avatar_action(w);
        break;
    case 2:
    case 3:
        break;
    }
    update_avatar_anim_and_motion(w);
}

void change_avatar_anim_default(u8 *, s32);
typedef struct { f32 x, y, z; } NetScale;
extern NetScale D_005D6120[];
extern f32 D_005D6180[];

/* File 1 only. */
void init_avatar_idle(u8 *w) {
    s32 i;

    switch (w[9]) {
    case 0:
        for (i = 0; i < *(u16 *)(*(u8 **)(w + 0x34) + 0x812); i++) {
            w[0xF4 + i] = 1;
        }
        w[0xF5] = 0;
        w[1] = 1;
        w[0x524] = 5;
        *(f32 *)(w + 0xBA8) = 1.0f;
        *(NetScale *)(w + 0xB4) = D_005D6120[w[0xB98]];
        *(f32 *)(w + 0xAA8) = D_005D6180[w[0xB98]];
        w[9] = 1;
        change_avatar_anim_default(w, 0x64);
        break;
    case 1:
        w[8] = 1;
        w[9] = 0;
        set_avatar_action((s8 *)w, 7);
        break;
    }
}

/* Runs the avatar's control step for its action mode (only mode 0 exists).
   File 1 only. */
void dispatch_avatar_action(u8 *o) {
    switch (o[9]) {
    case 0:
        dispatch_eight_lobby_avatar_action_modes(o);
        break;
    }
}

void run_avatar_idle_action();
void run_avatar_walk_action();
void run_avatar_turn_action();
void run_avatar_half_turn();
void run_avatar_direction_action();
void Avatar_ShowTextLines();
void Avatar_WalkToPlace();
/* Runs the step byte 0x54f of o selects.
   File 1 only. */
void dispatch_eight_lobby_avatar_action_modes(u8 *o) {
    switch (*(u8 *)(o + 0x54f)) {
    case 0:
        run_avatar_idle_action(o);
        break;
    case 1:
    case 2:
        run_avatar_walk_action(o);
        break;
    case 3:
        run_avatar_turn_action(o);
        break;
    case 4:
        run_avatar_half_turn(o);
        break;
    case 5:
        run_avatar_direction_action(o);
        break;
    case 6:
        Avatar_ShowTextLines(o);
        break;
    case 7:
        Avatar_WalkToPlace(o);
        break;
    }
}

/* While the avatar stands: starts an interaction, half turn, walk or turn from the pad, else steers its heading.
   File 1 only. */
void run_avatar_idle_action(u8 *o) {
    if (select_avatar_interaction(o) == 0 && select_avatar_half_turn(o) == 0 && select_avatar_walk_action(o, 0) == 0 && select_avatar_turn_action(o) == 0) {
        rotate_avatar_heading(o);
    }
}

/* File 1 only. */
void run_avatar_walk_action(u8 *w) {
    if (select_avatar_interaction(w) == 0 && select_avatar_half_turn(w) == 0 && select_avatar_walk_action(w, 1) == 0) {
        if (!(*(s32 *)(w + 0xF80) & 0x30003)) {
            if (select_avatar_turn_action(w) != 0) {
                return;
            }
            set_avatar_action((s8 *)w, 0);
        }
        rotate_avatar_heading(w);
    }
}

/* While the avatar turns: starts an interaction, half turn or walk from the pad, else stops the turn once left and
   right are released and steers its heading.
   File 1 only. */
void run_avatar_turn_action(u8 *o) {
    if (select_avatar_interaction(o) == 0 && select_avatar_half_turn(o) == 0 && select_avatar_walk_action(o, 0) == 0) {
        if (!(F(s32, o, 0xF80) & 0xC)) {
            set_avatar_action((s8 *)o, 0);
        }
        rotate_avatar_heading(o);
    }
}

void change_avatar_anim(u8 *, s32, f32, f32);

/* File 1 only. */
void run_avatar_half_turn(u8 *w) {
    switch (w[0xA]) {
    case 0:
        if (*(s8 *)(w + 0x1F1) & 0x40) {
            w[0xA]++;
            *(s16 *)(w + 0x92) += -0x8000;
            change_avatar_anim(w, 0x86, 0.0f, 0.0f);
        }
        break;
    case 1:
        if (*(s8 *)(w + 0x1F1) & 0x40) {
            set_avatar_action((s8 *)w, 0);
        }
        break;
    }
}

/* While the avatar walks: chooses walk action 1 or 2 from the pad, stops it when no direction bit is left and
   steers its heading.
   File 1 only. */
void run_avatar_direction_action(u8 *o) {
    if (select_avatar_walk_action(o, 0) == 0) {
        if (!(F(s32, o, 0xF80) & 0xF000F)) {
            set_avatar_action((s8 *)o, 0);
        }
        rotate_avatar_heading(o);
    }
}

u16 func_005469A0(const f32 *a, const f32 *b);
void request_avatar_hold(s32 a);

/* A lobby avatar as its entry reads it. */
typedef struct {
    u8 unk0[3];
    u8 slot;                        /* 0x3: its place in the area */
    u8 walksIn;                     /* 0x4 */
    u8 unk5[5];
    u8 step;                        /* 0xA */
    u8 unkB;
    s16 timer;                      /* 0xC */
    u8 unkE[0x38 - 0xE];
    f32 pos[3];                     /* 0x38 */
    u8 unk44[0x92 - 0x44];
    s16 heading;                    /* 0x92 */
    u8 unk94[6];
    s16 turn;                       /* 0x9A: the heading's step each frame */
    u8 unk9C[0x1F1 - 0x9C];
    s8 animFlags;                   /* 0x1F1 */
    u8 unk1F2[0xC34 - 0x1F2];
    f32 target[3];                  /* 0xC34: where it walks to */
} LobbyWalker;

/* An avatar's entry (step): one that comes in walking (walksIn) starts at the area's first place, holds for 8 frames,
   walks to its own place (slot) and then turns to the camera over 16 frames; any other is put at its place facing
   the camera.
   File 1 only. */
void Avatar_WalkToPlace(LobbyWalker *o) {
    f32 *p;

    switch (o->step) {
    case 0:
        p = D_0062EAF8[0]->unk8;
        if (o->walksIn == 0) {
            p += (o->slot + 1) * 3;
            o->pos[0] = p[0];
            o->pos[1] = p[1];
            o->pos[2] = p[2];
            o->heading = func_005469A0(o->pos, (f32 *)gCameraPos);
            set_avatar_action((s8 *)o, 0);
        } else {
            o->pos[0] = p[0];
            o->pos[1] = p[1];
            o->pos[2] = p[2];
            p += (o->slot + 1) * 3;
            o->target[0] = p[0];
            o->target[1] = p[1];
            o->target[2] = p[2];
            o->step++;
            o->timer = 8;
            request_avatar_hold((s32)o);
        }
        break;
    case 1:
        if (--o->timer < 0) {
            o->step++;
            o->timer = 0;
            change_avatar_anim_default((u8 *)o, 0x65);
            o->heading = func_005469A0(o->pos, o->target);
        }
        break;
    case 2:
        if (distance_between_points_ignoring_y(o->pos, o->target) < 10.0f) {
            o->timer = 0x10;
            o->turn = func_005469A0(o->pos, (f32 *)gCameraPos);
            o->turn = (f32)(o->heading - o->turn) / (f32)o->timer;
            o->step++;
            o->animFlags |= 1;
            change_avatar_anim((u8 *)o, 0x65, 60.0f, 15.0f);
        }
        break;
    case 3:
        if (--o->timer < 0) {
            set_avatar_action((s8 *)o, 0);
        } else {
            o->heading -= o->turn;
        }
        break;
    }
}
/* Starts walk action 1 or 2 when pad bit 1 or 2 is set (in the held bits when held is set, else in the new bits);
   returns 1 if it did.
   File 1 only. */
s32 select_avatar_walk_action(u8 *o, s32 held) {
    s32 b;

    if (held) {
        b = F(s32, o, 0xF78);
    } else {
        b = F(s32, o, 0xF80);
    }
    if (b & 1) {
        set_avatar_action((s8 *)o, 1);
        return 1;
    }
    if (b & 2) {
        set_avatar_action((s8 *)o, 2);
        return 1;
    }
    return 0;
}

/* File 1 only. */
s32 select_avatar_turn_action(u8 *o) {
    if (*(s32 *)(o + 0xF80) & 0xC) {
        set_avatar_action((s8 *)o, 3);
        return 1;
    }
    return 0;
}

/* Starts the half-turn action (4) when pad bit 2 is new and bit 0x10 is held; returns 1 if it did.
   File 1 only. */
s32 select_avatar_half_turn(u8 *o) {
    if (F(s32, o, 0xF80) & 2 && F(s32, o, 0xF78) & 0x10) {
        set_avatar_action((s8 *)o, 4);
        return 1;
    }
    return 0;
}

/* Starts the interaction action (6) when the confirm button is held and an interaction trigger is near; returns 1
   if it did.
   File 1 only. */
s32 select_avatar_interaction(u8 *o) {
    if ((F(s32, o, 0xF78) & 0x20) && find_nearby_interaction_trigger(o) != 0) {
        set_avatar_action((s8 *)o, 6);
        return 1;
    }
    return 0;
}

/* the distance between a and b in the horizontal plane (y ignored) */

/* File 1 only. */
s32 find_nearby_interaction_trigger(u8 *w) {
    NetArea *a;

    a = D_0062EAF8[0]->unkC;
    while (1) {
        if (a->unk0 < 0) {
            break;
        }
        if (distance_between_points_ignoring_y((f32 *)(w + 0x38), a->unk4) < a->unk10) {
            *(s16 *)(w + 0xBB4) = a->unk0;
            return 1;
        }
        a++;
    }
    return 0;
}

/* the distance between a and b in the horizontal plane (y ignored)
   File 1 only. */
f32 distance_between_points_ignoring_y(f32 *a, f32 *b) {
    VEC3 v;

    v.x = b[0] - a[0];
    v.y = b[1] - a[1];
    v.z = b[2] - a[2];
    /* match: y is cleared through the array view; as v.y the compiler would keep &v.y in a register for both stores. */
    ((s32 *)&v)[1] = 0;
    return flvecCalcLength(&v.x);
}

/* Turns the avatar's heading one step: pad bit 8 turns it one way, bit 4 the other.
   File 1 only. */
void rotate_avatar_heading(u8 *o) {
    s32 b = F(s32, o, 0xF80);

    if (b & 8) {
        F(s16, o, 0x92) -= 0x222;
    } else if (b & 4) {
        F(s16, o, 0x92) += 0x222;
    }
}

/* Switches the avatar to motion mot (from frame 0, blended over 15 frames) unless it plays it already, and
   restarts its animation layers.
   File 1 only. */
void change_avatar_anim_default(u8 *o, s32 mot) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        Avatar_SetMotion(o, mot, 0.0f, 15.0f);
        set_animation_layer_flags(o);
    }
}

/* Switches the avatar to motion mot from frame a, blended over b frames, unless it plays it already, and restarts
   its animation layers.
   File 1 only. */
void change_avatar_anim(u8 *o, s32 mot, f32 a, f32 b) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        Avatar_SetMotion(o, mot, a, b);
        set_animation_layer_flags(o);
    }
}

void Avatar_RunMotionEvents(u8 *);
void apply_root_motion_to_position(DrawObjFull *);
s32 advance_avatar_tracks(u8 *, f32);
void commit_avatar_displacement(DrawObjFull *o);

/* File 1 only. */
void update_avatar_anim_and_motion(u8 *w) {
    if (w[0xB9B] != 0) {
        w[0xB9D] = 1;
    }
    Avatar_RunMotionEvents(w);
    if (w[0xB9D] == 0 || w[0xB9B] == 0) {
        advance_avatar_tracks(w, *(f32 *)(w + 0xBA8));
    }
    if (*(s8 *)(w + 0x1F1) & 1) {
        *(s32 *)(w + 0x4E4) = 0;
        *(s32 *)(w + 0x4E8) = 0;
        *(s32 *)(w + 0x4EC) = 0;
    }
    apply_root_motion_to_position((DrawObjFull *)w);
    commit_avatar_displacement((DrawObjFull *)w);
}

void latch_anim_target_frame_cross(u8 *o, f32 a);
void play_random_sound_at_frame(s32 n, u8 *o);

/* Plays the avatar's step sounds for its walk and turn motions (by character kind at 0xB98) and latches the event
   frame 30 of motions 0xC1, 0xC4 and 0xC7.
   File 1 only. */
void Avatar_RunMotionEvents(u8 *o) {
    switch (F(u16, o, 0x1F2)) {
    case 0x64:
        break;
    case 0x65:
        switch (o[0xB98]) {
        case 0:
            play_random_sound_at_frame(0x12, o);
            play_random_sound_at_frame(0x36, o);
            break;
        case 1:
            play_random_sound_at_frame(0x16, o);
            play_random_sound_at_frame(0x42, o);
            break;
        case 2:
            play_random_sound_at_frame(0x12, o);
            play_random_sound_at_frame(0x34, o);
            break;
        case 3:
            play_random_sound_at_frame(0xE, o);
            play_random_sound_at_frame(0x32, o);
            break;
        case 4:
            play_random_sound_at_frame(0x12, o);
            play_random_sound_at_frame(0x3A, o);
            break;
        case 5:
            play_random_sound_at_frame(0x12, o);
            play_random_sound_at_frame(0x38, o);
            break;
        case 6:
            play_random_sound_at_frame(0x14, o);
            play_random_sound_at_frame(0x3A, o);
            break;
        case 7:
            play_random_sound_at_frame(0x10, o);
            play_random_sound_at_frame(0x2E, o);
            break;
        }
        break;
    case 0x66:
        switch (o[0xB98]) {
        case 0: case 1: case 2: case 3: case 4:
            play_random_sound_at_frame(8, o);
            play_random_sound_at_frame(0x2E, o);
            break;
        case 5: case 6: case 7:
            play_random_sound_at_frame(0x10, o);
            play_random_sound_at_frame(0x30, o);
            break;
        }
        break;
    case 0x85:
        switch (o[0xB98]) {
        case 0: case 1: case 2: case 3: case 4:
            play_random_sound_at_frame(8, o);
            break;
        case 5: case 6: case 7:
            play_random_sound_at_frame(0xE, o);
            break;
        }
        break;
    case 0x86:
        switch (o[0xB98]) {
        case 0: case 1: case 2: case 3: case 4:
            play_random_sound_at_frame(2, o);
            break;
        case 5: case 6: case 7:
            play_random_sound_at_frame(6, o);
            break;
        }
        break;
    case 0x67:
    case 0x68:
        break;
    case 0xC1:
        latch_anim_target_frame_cross(o, 30.0f);
        break;
    case 0xC4:
        latch_anim_target_frame_cross(o, 30.0f);
        break;
    case 0xC7:
        latch_anim_target_frame_cross(o, 30.0f);
        break;
    }
}
/* Sets the avatar's event latch once its animation passes frame a.
   File 1 only. */
void latch_anim_target_frame_cross(u8 *o, f32 a) {
    if (animation_event_crosses_frame(o, 0, a, F(f32, o, 0xBA8)) != 0) {
        o[0xB9B] = 1;
    }
}

#define R(o) ((f32 *)(o)->unk4E4)
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;
} AnimRoot;
typedef struct {
    void *anim;
    AnimRoot *root;
} ObjAnim;

void func_00340310(s16 x, s16 y, s16 z, Mat44 *m);

/* The same code as GAME.BIN's Char_RotatedDisplacement: turns the character's root travel
   into the world and adds it to the character's position.
   File 1 only. */
void apply_root_motion_to_position(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)m);
    if (!(o->moveFlags & 8)) {
        flmatMakeScale(s, o->scale[0], 1.0f, o->scale[2]);
        flmatMul2(m, s);
    }
    o->moveFlags &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->moveScale;
    v[1] *= o->moveScale;
    v[2] *= o->moveScale;
    o->pos[0] += v[0];
    o->pos[1] += v[1];
    o->pos[2] += v[2];
}

void Mtx_RotAngles();

/* Moves the lobby character by its pending moves: unkD8 turned by its rotation and unkE4 as it is; then rebuilds
   its matrix and its forward vector (unkA8).
   File 1 only. */
void commit_avatar_displacement(DrawObjFull *o) {
    f32 d[4];
    f32 v[4];
    f32 m[16];
    f32 *w = (f32 *)o->unk50;

    flmatInit(w);
    flmatInit(m);
    func_00340310(0, o->unk92, 0, (Mat44 *)m);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    flvecApplyMat33((f32 *)&o->unkA8, v, m);
    Mtx_RotAngles(o->unk90, o->unk92, o->unk94, w);
    flvecApplyMat33(d, o->pushLocal, w);
    o->pos[0] += d[0] + o->pushWorld[0];
    o->pos[1] += d[1] + o->pushWorld[1];
    o->pos[2] += d[2] + o->pushWorld[2];
    o->pushLocal[0] = o->pushLocal[1] = o->pushLocal[2] = 0.0f;
    o->pushWorld[0] = o->pushWorld[1] = o->pushWorld[2] = 0.0f;
    w[12] = o->pos[0];
    w[13] = o->pos[1];
    w[14] = o->pos[2];
}

/* The same code as consume_model_root_translation_delta, other symbols.
   File 1 only. */
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a) {
    R(o)[0] = a->root->delta.x - R(o)[9];
    R(o)[1] = a->root->delta.y - R(o)[10];
    R(o)[2] = a->root->delta.z - R(o)[11];
    *(Vec3f *)&R(o)[9] = a->root->delta;
    a->root->delta.x = 0.0f;
    a->root->delta.y = 0.0f;
    a->root->delta.z = 0.0f;
}

typedef struct {
    f32 start;
    f32 unk4;
    f32 unk8;
    s8 unkC;
    s8 flags;
    s16 motion;
    f32 blendStep;
    f32 blendPos;
    u16 blendFrames;
    u8 unk1A[6];
} ObjLayer;

/* The four motion layers inside a character. */
typedef struct {
    u8 unk0[0x1E4];
    ObjLayer l[4];
} ObjLayers;

f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
void flBlendMotionEx(void *anim, void *other, u16 layer, f32 w, f32 inv);

/* The same code as GAME.BIN's blend_actor_animation_track: advances layer's blend, mixing the motion in (and, on layer
   0, the root position). Returns the blend frames left (0 when not blending).
   File 1 only. */
u8 blend_actor_motion_track(DrawObjFull *o, u16 layer) {
    void **m;
    ObjLayer *l;
    f32 w;
    f32 inv;

    if (!(((ObjLayer *)&o->unk1E4)[layer].flags & 8)) {
        return 0;
    }
    m = (void **)o->model;
    l = &((ObjLayers *)o)->l[layer];
    if (((ObjLayers *)o)->l[layer].blendFrames == 0) {
        return 0;
    }
    l->blendPos += l->blendStep;
    w = plFCVFcurveInterpolateHermite(l->blendPos, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    inv = 1.0 - w;
    if (*(void **)m[1] != NULL) {
        flBlendMotionEx(((ObjAnim *)m[0])->anim, *(void **)m[1], layer, w, inv);
    }
    if (!(l->flags & 2) && layer == 0) {
        if (l->flags & 0x10) {
            R(o)[0] = R(o)[3] * l->blendPos + R(o)[6] * (1.0f - l->blendPos);
            R(o)[1] = R(o)[4] * l->blendPos + R(o)[7] * (1.0f - l->blendPos);
            R(o)[2] = R(o)[5] * l->blendPos + R(o)[8] * (1.0f - l->blendPos);
        } else {
            f32 *cur = R(o);
            f32 *saved = cur + 6;

            cur[0] = cur[0] * l->blendPos + saved[0] * (1.0f - l->blendPos);
            cur[1] = cur[1] * l->blendPos + saved[1] * (1.0f - l->blendPos);
            cur[2] = cur[2] * l->blendPos + saved[2] * (1.0f - l->blendPos);
        }
    }
    l->blendFrames--;
    if (l->blendFrames == 0) {
        l->flags &= ~8;
        l->flags &= ~0x10;
        l->flags &= ~2;
    }
    return l->blendFrames;
}
/* The same code as GAME.BIN's Char_CopyMotionTrackBones (charmot.c, built -O4,p).
   File 1 only. */
#pragma push
#pragma optimization_level 4
void copy_track_node_transforms(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->blocks;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            flmatCopy(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}
#pragma pop

/* The same code as advance_animation_track_frame_and_boundary_flags, other symbols.
   File 1 only. */
s8 advance_anim_track_frame(ObjLayer *l, f32 speed) {
    f32 over;

    l->flags &= ~0x60;
    if (l->flags & 0x10) {
        return 0;
    }
    if (l->unk4 == 0.0f) {
        l->flags |= 0x40;
        if (l->unkC) {
            l->flags |= 0x20;
        }
        return 3;
    }
    if (!(speed < 0.0f)) {
        l->start += speed;
        over = l->start - l->unk4;
        if (!(over <= 0.0f)) {
            if (l->unkC) {
                l->start = l->unk8 + over;
                if (!(l->start <= l->unk4)) {
                    l->start = l->unk4;
                }
                l->flags |= 0x20;
                return 2;
            }
            l->start = l->unk4;
            l->flags |= 0x40;
            return 1;
        }
        if (over == 0.0f) {
            l->flags |= 0x40;
            return 1;
        }
        if (l->start + speed > l->unk4) {
            l->flags |= 0x40;
            return 1;
        }
    } else {
        l->start += speed;
        if (l->start == 0.0f) {
            l->start = l->unk4;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 1;
        }
        if (l->start < 0.0f) {
            over = l->start;
            l->start = l->unk4 + over;
            l->flags |= 0x40;
            if (l->unkC) {
                l->flags |= 0x20;
            }
            return 2;
        }
    }
    return 0;
}

s32 Anim_PoseLayer(FlBone *root, u16 id, f32 frame);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
u8 blend_actor_motion_track(DrawObjFull *o, u16 layer);

/* Returns x unchanged.
   File 1 only. */
static inline f32 Value(f32 x) {
    return x;
}

/* The same code as GAME.BIN's advance_actor_animation_track_and_extract_motion_candidate: steps layer's motion by speed and, on layer 0, adds the root's travel.
   File 1 only. */
s32 advance_avatar_anim_track(DrawObjFull *o, u16 layer, f32 speed) {
    ObjAnim **m;
    ObjLayer *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((struct { u8 pad[0x1E4]; ObjLayer l[4]; } *)o)->l[layer];
    m = (ObjAnim **)o->model;

    if (gOptions.halfRate) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = advance_anim_track_frame(l, speed);
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            Anim_PoseLayer((*m)->anim, layer, l->start);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            blend_actor_motion_track(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    Anim_PoseLayer((*m)->anim, layer, l->start);
    if (layer == 0) {
        consume_model_root_translation_delta(o, *m);
    }
    blend_actor_motion_track(o, layer);
    return r;
}

/* Moves the avatar's animation layers on by speed frames (layer 0 last) and returns layer 0's result.
   File 1 only. */
s32 advance_avatar_tracks(u8 *w, f32 speed) {
    s8 i;

    for (i = 1; i < w[0x524]; i++) {
        advance_avatar_anim_track((DrawObjFull *)w, i, speed);
    }
    return (s8)advance_avatar_anim_track((DrawObjFull *)w, 0, speed);
}

/* Sets two flags (bytes 0x1F0 and 0x370 of each 0x20-byte block) on each of the avatar's animation layers.
   File 1 only. */
void set_animation_layer_flags(u8 *o) {
    u32 i;

    for (i = 0; i < o[0x524]; i++) {
        F(u8, o + i * 32, 0x1F0) = 1;
        F(u8, o + i * 32, 0x370) = 1;
    }
}

typedef struct {
    f32 frame;
    f32 end;
    f32 loopStart;
    s8 loop;
    s8 flags;
    u8 unkE[0x20 - 0xE];
} NetMotLayer;

/* The same code as GAME.BIN's animation_event_crosses_frame_candidate_00543460: whether layer's motion passes frame in this step.
   File 1 only. */
s32 animation_event_crosses_frame(u8 *o, s32 layer, f32 frame, f32 speed) {
    NetMotLayer *l = (NetMotLayer *)(o + (u8)layer * 0x20 + 0x1E4);

    if (l->flags & 0x10) {
        return 0;
    }
    if (gOptions.halfRate == 1) {
        speed *= 2.0f;
    }
    if (l->loop != 0) {
        if (l->end < l->frame + speed) {
            if (!(frame < l->frame) && frame <= l->end) {
                return 1;
            }
            if (!(frame < l->loopStart) && frame < l->loopStart + (l->frame + speed - l->end)) {
                return 1;
            }
        } else if (!(frame < l->frame) && frame < l->frame + speed) {
            return 1;
        }
    } else if (!(frame < l->frame) && frame < l->frame + speed) {
        return 1;
    }
    return 0;
}

/* Plays a random actor sound for the avatar when its motion on layer 1 passes frame n.
   File 1 only. */
void play_random_sound_at_frame(s32 n, u8 *o) {
    if (animation_event_crosses_frame(o, 1, n, F(f32, o, 0xBA8)) != 0) {
        request_bank12_random_actor_sound(o);
    }
}

/* Plays sound a0 at the avatar unless gLobbyDialogGrow is 1 or 3.
   File 1 only. */
void play_actor_sound_unless_dialog(s32 a0, u8 *a1) {
    if (gLobbyDialogGrow[0] != 1 && gLobbyDialogGrow[0] != 3) {
        request_bank12_actor_sound(a0, a1 + 8);
    }
}

f32 flArcTan2(f32 y, f32 x);
extern f32 kTinyX;

/* The same code as get_yaw_between_points, other symbols.
   File 1 only. */
u16 func_005469A0(const f32 *a, const f32 *b) {
    f32 x = b[0] - a[0];
    f32 z = b[2] - a[2];

    if (z == 0.0f) {
        z = kTinyX;
    }
    return flConvertRtoS(flArcTan2(x, z));
}

/* Sets the request flag and the value a in the task made by create_avatar_hold_task, if there is one.
   File 1 only. */
void request_avatar_hold(s32 a) {
    u8 *p = D_0062EAFC[0];
    if (p != NULL) {
        p[5] = 1;
        *(s32 *)(p + 0x10) = a;
    }
}

/* File 1 only. */
void create_avatar_hold_task(void) {
    u8 *t;

    if (D_0062EAFC[0] == NULL) {
        t = allocate_first_free_overlay_callback();
        t[0] = 1;
        t[1] = 0;
        *(void (**)(void))(t + 0xC) = Avatar_HoldAction;
        *(s32 *)(t + 0x10) = 0;
        D_0062EAFC[0] = t;
    }
}

/* Runs the popup menu's chosen item once the cursor widget has set byte 0x438.
   Both games. */
void run_popup_item_if_chosen(u8 *o) {
    if (((s8 *)o)[0x438]) {
        run_chosen_popup_item((s8 *)o);
    }
}

u8 *select_popup_menu_items(void);
void draw_popup_menu_and_help(u8);
s32 cursor_nav_byte(u8 *, s32, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void release_overlay_callback_record(void *);
extern s16 D_005D6300[];

/* The popup menu's cursor widget (w->unk10 the front work): lets the cursor move over the menu's items
   (select_popup_menu_items: their count, then each item's value), circle confirms, cross or 0x8000 leaves; the
   second widget (w->channel set) follows the cursor until an item is chosen.
   Both games. */
void run_popup_menu_cursor(NetWidget *w) {
    NetFrontWork *f = (NetFrontWork *)w->unk10;

    if (f->unk42C == 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->step) {
    case 0:
        w->step++;
        break;
    case 1:
        w->step++;
        if (w->channel != 0) {
            w->step = 0xA;
            w->drawn = 1;
            w->x = 0x60;
            w->y = D_005D6300[(s8)f->unk42F];
        } else {
            w->drawn = 1;
        }
        break;
    case 2:
        draw_popup_menu_and_help(f->unk42F);
        if (cursor_nav_byte(&f->unk42F, (u8)(select_popup_menu_items()[0] - 1), 2) == 0) {
            if (input_pressed(PAD_OK) != 0) {
                w->step++;
                request_bank12_sound_by_event(1);
            } else if (input_pressed(PAD_BACK) != 0 || input_pressed(0x8000) != 0) {
                f->unk438 = 1;
                w->step = 4;
                f->unk42D = 7;
                request_bank12_sound_by_event(2);
            }
        }
        break;
    case 3:
        draw_popup_menu_and_help(f->unk42F);
        f->unk438 = 1;
        {
            u8 *list = select_popup_menu_items();

            f->unk42D = list[(s8)f->unk42F + 1];
        }
        w->step++;
        break;
    case 4:
        release_overlay_callback_record(w);
        break;
    case 10:
        w->y = D_005D6300[(s8)f->unk42F];
        if ((s8)f->unk438 != 0) {
            w->step = 0xB;
        }
        break;
    case 11:
        w->step = 4;
        break;
    }
}

/* Clears flag 0x42C of the front end work, which is set while the popup menu or one of its message boxes is open.
   Both games. */
void clear_task_busy_flag(u8 *o) {
    o[0x42C] = 0;
}

#ifdef VERSION_F2
extern u8 gAccountCount;
extern u8 D_005D4220[][16], D_005D4310[][15];
/* File 2 only. */
u8 *select_popup_menu_items(void) {
    if (gAccountCount > 1) {
        return D_005D4220[gNetFront[0]];
    }
    return D_005D4310[gNetFront[0]];
}
#else
/* File 1 only. */
u8 *select_popup_menu_items(void) {
    u8 *r;

    if (gNetFront[0] == 2) {
        if (gNetFrontStep[0] == 5) {
            r = D_005D62E8;
        } else {
            r = D_005D6200[gNetFront[0]];
        }
    } else {
        r = D_005D6200[gNetFront[0]];
    }
    return r;
}
#endif

extern char **D_005DE244[];

/* A message box widget: shows its message (at 0xA57C or 0x4BF4 of the work, else create_predefined_modal_text_callback), waits 16 frames,
   then for button 0x8010 (sound 2), and closes 8 frames later. */
typedef struct { u8 unk_0x0[0x430]; s8 step; s8 timer; } NetMsgBox;

/* File 1 only. */
void func_00547D10(u8 *w) {
    NetMsgBox *m = (NetMsgBox *)w;

    switch (m->step) {
    case 0:
        m->step++;
        m->timer = 0x10;
        if ((s8)w[0xA57C] != 0) {
            create_modal_for_tagged_text(0x14, w + 0xA57C);
        } else if ((s8)w[0x4BF4] != 0) {
            create_modal_for_tagged_text(0x14, w + 0x4BF4);
        } else {
            create_predefined_modal_text_callback(-0x70);
        }
        break;
    case 1:
        m->timer--;
        if (m->timer < 0) {
            m->step++;
        }
        break;
    case 2:
        if (input_pressed(0x8000 | PAD_BACK) != 0) {
            m->step++;
            m->timer = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        draw_lobby_text(0xDC, 0x160, 2, *D_005DE244[0]);
        break;
    case 3:
        m->timer--;
        if (m->timer < 0) {
            clear_task_busy_flag(w);
        }
        break;
    }
}

void create_modal_with_choice_cursor(s32, void *);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
void clear_task_busy_flag(u8 *);
s32 cursor_nav_byte(u8 *, s32, s32);
void enter_screen_mode(s32);

/* A yes/no box over the screen (message 0x21, cursor unk435, 1 first): waits 4 frames, then circle answers (unk43F)
   and cross cancels; with 0 (yes) chosen it leaves to screen mode 1.
   Both games. */
void msgbox_task_yesno(NetFrontWork *w) {
    switch (w->unk430) {
    case 0:
        w->unk430++;
        w->unk436 = 4;
        w->unk435 = 1;
        create_modal_with_choice_cursor(0x21, &w->unk435);
        break;
    case 1:
        if (--w->unk436 < 0) {
            w->unk430++;
        }
        break;
    case 2:
        if (input_pressed(PAD_OK) != 0) {
            request_bank12_sound_by_event(1);
            w->unk430++;
            w->unk43F = 1;
            w->unk436 = 4;
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x21);
            clear_task_busy_flag((u8 *)w);
        } else {
            cursor_nav_byte(&w->unk435, 1, 3);
        }
        break;
    case 3:
        if (--w->unk436 < 0) {
            w->unk430++;
            w->unk436 = 4;
            request_modal_close_by_id_or_all_marker(0x21);
        }
        break;
    case 4:
        if (--w->unk436 < 0) {
            if ((s8)w->unk435 == 0) {
                enter_screen_mode(1);
            }
            clear_task_busy_flag((u8 *)w);
        }
        break;
    }
}

/* Both games. */
void clear_overlay_callback_pool(void) {
    gNetBlackOverlay[0] = 0;
    D_0062E66E[0] = 0;
#ifdef VERSION_F2
    D_0062E237[0] = 1;
#endif
    gModalCloseId[0] = -1;
    memset(D_00639AF0, 0, BY_GAME(0x1300, 0x1500));
}

/* Both games. */
u8 *allocate_first_free_overlay_callback(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (D_00639AF0[i].active == 0) {
            D_00639AF0[i].active = 1;
            D_00639AF0[i].unk34 = -0x3A;
            D_00639AF0[i].unk2C = -1;
            return (u8 *)&D_00639AF0[i];
        }
    }
    return 0;
}

/* Clears one overlay callback record so the pool can use it again.
   Both games. */
void release_overlay_callback_record(void *p) {
    memset(p, 0, BY_GAME(0x4C, 0x54));
}

/* Both games. */
void invoke_overlay_callbacks(void) {
    s32 i;
    MenuTask *t = D_00639AF0;

    for (i = 0; i < 64; i++, t++) {
        if (t->active && t->fn != NULL) {
            t->fn(t);
        }
    }
}

void func_00549CE0();
void prepare_avatar_bone_matrices_and_submit_visible_submeshes(void *obj, u8 *shown);
extern s8 D_0062E67A[];

typedef struct {
    u8 more;                /* 0x00 0 in the last entry */
    u8 unk_0x1;
    u16 flags;              /* 0x02 0x2000: blend 0x12, else 0x32 */
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 unk_0xC[8];
} NetBoxEntry;
typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 color;
} NetBoxQuad;
extern NetBoxEntry *D_005DA054[];
void flSetRenderState();
void Browser_EmitSolidRect(NetBoxQuad *q, s32 z);

#pragma push
#pragma optimize_for_size off
extern s8 gNetBlackOverlay[];
extern s16 D_0062EB94[];
void begin_render_pass_once(void);
void flSetRenderState();
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void draw_overlay_rectangles(MenuTask *t);
void submit_visible_lobby_avatars(void);
void draw_black_overlay_chain(void);
s32 SoftKeyboard_alive_check(void);
void DispSoftkeyboard(s32 mode);

/* Draws the menu tasks: first those with an own layer (0x30), then the others, then the boxes and the software
   keyboard.
   File 1 only. */
#ifdef VERSION_F2
/* File 2 draws a third layer of widgets (unk30 2) over the message, and two of its own steps. */
extern s8 D_0062E237[], f2_D_0062E23E[];
extern s16 D_0062E77C[];
void draw_two_overlay_chains(void);
void Loading_DrawPicture(void);
/* File 2 only. */
void draw_overlay_pool_and_avatars(void) {
    s32 i;
    MenuTask *t;
    MenuTask *u;
    MenuTask *v;
    s32 k;
    s32 m;

    begin_render_pass_once();
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x63, 0x10000);
    if (*(u8 *)D_0062E237 != 0) {
        draw_two_overlay_chains();
    }
    for (t = D_00639AF0, i = 0; i < 64; i++, t++) {
        if ((t->active & t->unk1) && *(s32 *)((u8 *)t + 0x30) == 1) {
            draw_overlay_rectangles(t);
        }
    }
    for (u = D_00639AF0, k = 0; k < 64; k++, u++) {
        if ((u->active & u->unk1) && *(s32 *)((u8 *)u + 0x30) == 0) {
            draw_overlay_rectangles(u);
        }
    }
    if (gNetBlackOverlay[0] != 0) {
        draw_black_overlay_chain();
    }
    for (v = D_00639AF0, m = 0; m < 64; m++, v++) {
        if ((v->active & v->unk1) && *(s32 *)((u8 *)v + 0x30) == 2) {
            draw_overlay_rectangles(v);
        }
    }
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
    if (SoftKeyboard_alive_check() != 0 && D_0062E77C[0] == 0) {
        DispSoftkeyboard(0);
    }
    if (f2_D_0062E23E[0] != 0) {
        Loading_DrawPicture();
    }
}
#else
void draw_overlay_pool_and_avatars(void) {
    s32 i;
    MenuTask *t;
    MenuTask *u;
    s32 k;

    begin_render_pass_once();
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x63, 0x10000);
    for (t = D_00639AF0, i = 0; i < 64; i++, t++) {
        if ((t->active & t->unk1) && *(s32 *)((u8 *)t + 0x30) != 0) {
            draw_overlay_rectangles(t);
        }
    }
    submit_visible_lobby_avatars();
    flSetRenderState(0x6C, 1);
    Sprite2D_FillScreenRect(0, 0);
    flSetRenderState(0x63, 0x10000);
    for (u = D_00639AF0, k = 0; k < 64; k++, u++) {
        if ((u->active & u->unk1) && *(s32 *)((u8 *)u + 0x30) == 0) {
            draw_overlay_rectangles(u);
        }
    }
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
    if (gNetBlackOverlay[0] != 0) {
        draw_black_overlay_chain();
    }
    if (SoftKeyboard_alive_check() != 0 && D_0062EB94[0] == 0) {
        DispSoftkeyboard(0);
    }
}
#endif

typedef struct {
    u8 more;                /* 0x00 0 in the last entry */
    u8 tex;
    u16 flags;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 u;
    s16 v;
    s16 uw;
    s16 vh;
} NetOverlayEntry;
typedef struct {
    u8 pad0[0x22];
    u16 list;
    u16 flags;
    s16 ox;
    s16 oy;
    u8 pad2A[2];
    s32 color;
    u8 pad30[4];
    s32 z;
    u8 pad38[4];
    s16 w;
    s16 h;
    s16 xo;
    s16 yo;
    s16 wo;
    s16 ho;
} NetOverlayTask;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s32 color;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
} NetSpriteDesc;
extern NetOverlayEntry *D_005D9FC0[];
s32 Sprite2D_DrawTexRectGame();
void emit_scaled_sprite_with_depth(NetSpriteDesc *d, s32 z);

/* Draws the entries of an overlay's list as textured sprites or solid rectangles.
   Both games. */
void draw_overlay_rectangles(MenuTask *task) {
    NetOverlayTask *t = (NetOverlayTask *)task;
    NetOverlayEntry *e = D_005D9FC0[t->list];
    s16 w, h, x, y;
    s16 tw, th;
    u16 entryFlags;

    for (;;) {
        if (!(e->flags & 0x2000)) {
            flSetRenderState(0x5E, 0x32);
        } else {
            flSetRenderState(0x5E, 0x12);
        }
        entryFlags = e->flags;
        if (!((entryFlags ^ t->flags) & 0x400)) {
            w = e->uw;
            h = e->vh;
            y = e->v;
            x = e->u;
        } else {
            w = t->wo;
            h = t->ho;
            y = t->yo;
            x = t->xo;
        }
        if (!((entryFlags ^ t->flags) & 0x200)) {
            tw = e->w;
            th = e->h;
        } else {
            tw = t->w;
            th = t->h;
        }
        if (!(entryFlags & 0x800)) {
            NetSpriteDesc d;
            s32 tex;
            u16 f;

            tex = rescache_lookup_current(e->tex + 0x4000);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            d.x = t->ox + e->x;
            d.y = t->oy + e->y;
            d.w = tw;
            d.h = th;
            if (t->flags & 0x80) {
                d.color = t->color;
            } else {
                d.color = (t->color & 0xFFFFFF) | 0xFF000000;
            }
            f = (t->flags ^ e->flags) & 0xC000;
            if (f & 0x4000) {
                d.u1 = x;
                d.u0 = d.u1 + w - 1;
            } else {
                d.u0 = x;
                d.u1 = d.u0 + w - 1;
            }
            if (f & 0x8000) {
                d.v1 = y;
                d.v0 = d.v1 + h - 1;
            } else {
                d.v0 = y;
                d.v1 = d.v0 + h - 1;
            }
            if (e->flags & 0x1000) {
                flSetRenderState(0x6C, 0);
                Sprite2D_DrawTexRectGame(&d);
            } else {
                flSetRenderState(0x6C, 1);
                emit_scaled_sprite_with_depth(&d, t->z);
            }
        } else {
            NetBoxQuad q;

            flSetRenderState(0x6C, 1);
            q.x0 = t->ox + e->x;
            q.y0 = t->oy + e->y;
            q.x1 = q.x0 + tw;
            q.y1 = q.y0 + th;
            if (!(e->flags & 0x100)) {
                q.color = t->color;
            } else {
                q.color = e->uw | ((e->v << 8) | ((e->vh << 24) | (e->u << 16)));
            }
            Browser_EmitSolidRect(&q, t->z);
        }
        if (e->more == 0) {
            break;
        }
        e++;
    }
}

/* Draws the black boxes of the list D_005DA054.
   Both games. */
void draw_black_overlay_chain(void) {
    NetBoxEntry *e = D_005DA054[0];

    for (;;) {
        NetBoxQuad q;

        if (!(e->flags & 0x2000)) {
            flSetRenderState(0x5E, 0x32);
        } else {
            flSetRenderState(0x5E, 0x12);
        }
        q.x0 = e->x;
        q.y0 = e->y;
        q.x1 = q.x0 + e->w;
        q.y1 = q.y0 + e->h;
        q.color = 0xFF000000;
        Browser_EmitSolidRect(&q, -0x1E);
        if (e->more == 0) {
            break;
        }
        e++;
    }
}
#pragma pop

/* File 1 only. */
void submit_visible_lobby_avatars(void) {
    s32 i;

    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x67, -1);
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
    for (i = 0; i < 8; i++) {
        s8 *o = (s8 *)Avatar_Get(i);

        if (o[0] != 0 && o[1] != 0 && D_0062E67A[0] == 0) {
            func_00549CE0((u8 *)o + 0x38, gScreenWorkMem[0] + 0x15370);
            prepare_avatar_bone_matrices_and_submit_visible_submeshes(o, (u8 *)o + 0xF4);
        }
    }
}

extern u8 gMaterials[][0x4C];
void flSetSkinTransMatrixList(s32 h, u32 a);
void flSetSkinTrans(u32 b);
void flSetMatrixList(u8 *list, s32 h);
s32 flExecuteClay(u32 n, s32 unused);

/* Draws a lobby avatar's model with its skin matrices (kept in the lobby work area at +0x12A40): each part that has a
   packet group and is shown, with its materials. The same steps as the game's model drawing (func_003435F0 in
   ingame.c) without its sorted and glowing parts.
   File 1 only. */
void prepare_avatar_bone_matrices_and_submit_visible_submeshes(void *obj, u8 *shown) {
    DrawObjFull *o = obj;
    Mat44 m;
    s32 i;
    Slot1468 *model;
    s32 j;
    ModelPart *part;

    model = (Slot1468 *)o->model;
    flmatMakeTrans(&m, 0.0f, 0.0f, 0.0f);
    flmatSetXYZ33(&m, 0.0f, 0.0f, 0.0f);
    flSetRenderState(0x19, (u32)&m);
    flSetRenderState(0x5E, 0x32);
    if (model->unk818 != NULL) {
        flSetSkinTransMatrixList(gScreenWorkMem[0] + 0x12A40, *model->blocks);
    } else {
        flSetSkinTrans(*model->blocks);
    }
    for (i = 0; i < model->nparts; i++) {
        part = &((ModelPart *)model->buf)[i];
        if (part->group == -1 || part->group == 0 || shown[i] == 0) {
            continue;
        }
        for (j = 0; j < ((ModelPart *)model->buf)[i].nmats; j++) {
            flSetRenderState((u8)(j + 0x3A), (u32)gMaterials[model->ids[((ModelPart *)model->buf)[i].mats[j]]]);
        }
        if (model->unk818 != NULL) {
            flSetMatrixList(model->unk818 + i * 0x42, gScreenWorkMem[0] + 0x12A40);
        }
        flExecuteClay(((ModelPart *)model->buf)[i].group, 0);
    }
}

/* Reads the lobby dictionary's image file into the workspace (File 1: +0x47640, File 2: +0x32100).
   Both games. */
s32 load_lobby_dictionary_into_workspace(void) {
    char path[0x80];
    char *dead;
    char *file;
    s32 dst;

    sprintf(path, D_005ED800);
#ifdef VERSION_F2
    dst = gScreenWorkMem[0] + 0x32100;
#else
    dst = gScreenWorkMem[0] + 0x47640;
#endif
    /* match: the chained assignment through a local nothing reads makes the compiler form the buffer's address after the offset constants */
    dead = file = path;
    return gfx_decode_image_dispatch(file, dst, 0x10001, 0);
}

/* Selects lobby song i: keeps its table entry (D_005DB040) in the work at +0x8C8 and loads sound bank i.
   File 1 only. */
void select_lobby_song(u8 *o, s32 i) {
    *(s32 *)(o + 0x8C8) = 0;
    *(u8 **)(o + 0x8C8) = D_005DB040[i];
    load_lobby_sound_bank(i);
}

extern char D_005ED820[], D_005ED828[], D_005ED830[];
void replace_lobby_room_texture_key(s32, s32, s32);
void load_scene_grid_header_and_fixed_bitmap(u8 *, char *);
void AvatarScene_LoadLights();
void AvatarScene_LoadFog();

/* File 1 only. */
void load_lobby_scene_files(void) {
    char text[0x80];
    s32 n;

    replace_lobby_room_texture_key(0, 0, gLobbyDialogGrow[0]);
    n = *(s32 *)((u8 *)D_0062EAF8[0] + 0x14);
    sprintf(text, D_005ED820, n);
    load_scene_grid_header_and_fixed_bitmap((u8 *)(gScreenWorkMem[0] + 0x14A40), text);
    sprintf(text, D_005ED828, n);
    AvatarScene_LoadLights((u8 *)(gScreenWorkMem[0] + 0x15370), text);
    sprintf(text, D_005ED830, n);
    AvatarScene_LoadFog(text);
}

void initialize_model_part_record_arena(s32);
void reset_packet_groups_in_use(void);
void reset_memory_handles_in_use(void);
void zero_motion_stores_reset_id_map(void);
void func_001B0230(void);
void func_001B02B0(void);
void Camera_SetDefaults(void);

/* Both games. */
void init_lobby_avatar_workspace(void) {
    s32 i;
    u8 *p;

    initialize_model_part_record_arena(0x12C0);
    reset_packet_groups_in_use();
    reset_memory_handles_in_use();
    zero_motion_stores_reset_id_map();
    func_001B0230();
    func_001B02B0();
    Camera_SetDefaults();
#ifndef VERSION_F2
    p = (u8 *)gScreenWorkMem[0];
    for (i = 0; i < 8; i++, p += 0x10E0) {
        memset(p, 0, 0x10E0);
        p[3] = i;
        p[0xB98] = i;
    }
    memset((void *)((u32)gScreenWorkMem[0] + 0x14A40), 0, 0x930);
#endif
}

/* File 1 only. */
void func_00548CD0(void) {
    s8 i;

    for (i = 0; i < 8; i++) {
        release_char_motion_record(gAvatarMotions[i]);
    }
    flCompact();
}

typedef struct NetCamSpot {
    NetCamVec unk0;             /* 0x00 */
    NetCamVec unkC;             /* 0x0C */
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    f32 unk20;
} NetCamSpot;
extern f32 D_00306380[];
extern s32 D_00306384[], D_00306388[], D_0030638C[];

int sprintf(char *, const char *, ...);
int gfx_decode_image_dispatch(char *, int, int, int);
void decode_motion_groups_20(s32 *, u8 *, s32 *, s32, s32);
extern char D_005ED8C0[];
extern int gOptionsWorkMemory[];

void load_texture_list_file(u32 arg, s32 id);
void set_current_asset_registry_key(s32 base);
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);
u8 *record_pool_reserve(s32 count, s32 owner);
void Loading_Request(void);
void Avatar_LoadModelFile();

/* Sets up the model slot of a lobby character (w[3] the slot, w[0xB98] the kind) and starts loading it.
   File 1 only. */
void load_avatar_model_resources(u8 *w) {
    Slot1468 *m;

    Loading_Request();
    w[0x54D] = 0;
    if (gOptions.useArchives == 0) {
        load_texture_list_file(w[0xB98], w[3] * 8 + 0x1000);
    }
    set_current_asset_registry_key(w[3] * 8 + 0x1000);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(0x62, 1);
    flSetRenderState(0, 0);
    flSetRenderState(2, 0);
    m = (Slot1468 *)((u32)gScreenWorkMem[0] + 0x8700);
    m += w[3];
    m->buf = record_pool_reserve(0x20, 0);
    m->blocks = (u32 *)m->blockTable;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(w[0xB98], -1, m, 2);
    } else {
        Avatar_LoadModelFile(w[3], w, m);
    }
}

/* File 1 only. */
void load_mp80_motion_table(u8 *w) {
    char name[0x80];
    s32 *s;
    s32 r;

    s = (s32 *)gOptionsWorkMemory[0];
    sprintf(name, D_005ED8C0, w[0xB98]);
    r = gfx_decode_image_dispatch(name, (s32)s, 1, 0);
    if (r != 0) {
        release_char_motion_record(gAvatarMotions[w[3]]);
        flCompact();
        gAvatarMotions[w[3]][0] = s[0];
        gAvatarMotions[w[3]][1] = s[1];
        decode_motion_groups_20(s, gAvatarMotions[w[3]], s + 2, r, 2);
    }
}

/* File 1 only. */
void LobbyCamera_LoadSpot(void) {
    NetCamSpot *s = D_0062EAF8[0]->unk4;

    gCameraPos[0] = s->unk0;
    gCameraTarget[0] = s->unkC;
    D_00306384[0] = s->unk18;
    D_00306388[0] = s->unk1A;
    D_0030638C[0] = s->unk1C;
    D_00306380[0] = s->unk20;
}

extern char D_005ED8F0[];
extern char D_005ED910[];
extern char D_005ED930[];
extern char D_005ED950[];
s32 disabled_feature_query_zero(s32);
void AvatarScene_MoveDebugCamera(void);
void Camera_MoveAndAim(void);
void Camera_SendToRenderer(void);
void disabled_positioned_debug_text_sink(s32 a, s32 line, const char *fmt, ...);

/* Each frame: with debug display 0x2B on, lets the debug camera move and prints the camera's values on lines 0x30 to
   0x33; otherwise sends the camera to the renderer.
   File 1 only. */
void update_camera(void) {
    if (disabled_feature_query_zero(0x2B) != 0) {
        AvatarScene_MoveDebugCamera();
        Camera_MoveAndAim();
        disabled_positioned_debug_text_sink(2, 0x30, D_005ED8F0, gCameraPos[0].x, gCameraPos[0].y, gCameraPos[0].z);
        disabled_positioned_debug_text_sink(2, 0x31, D_005ED910, gCameraTarget[0].x, gCameraTarget[0].y,
                gCameraTarget[0].z);
        disabled_positioned_debug_text_sink(2, 0x32, D_005ED930, D_00306384[0], D_00306388[0], D_0030638C[0]);
        disabled_positioned_debug_text_sink(2, 0x33, D_005ED950, D_00306380[0]);
    } else {
        Camera_SendToRenderer();
    }
}

/* File 1 only. */
void populate_lobby_keyboard_snapshot_adapter(void) {
    hk_get_key_state(D_0062DCE8);
}

/* Starts archive member a0 on stream channel 0 when that channel's status is 0 or 5.
   Both games. */
void start_music_if_idle(s32 a0) {
    s32 r = query_stream_channel(0, 0);

    if (r == 0 || r == 5) {
        start_ADXT_archive_member(0, a0, 0);
    }
}

/* Stops stream channel 0.
   Both games. */
void stop_music(void) {
    stop_stream_channel(0);
}

/* Adds an overlay callback record of kind 38 and switches it on.
   File 1 only. */
void create_overlay_draw_item_26(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 1;
        F(s16, t, 0x22) = 0x26;
        F(s32, t, 0x30) = 1;
    }
}

f32 flCos(f32 x);
extern f32 D_00239CDC;

typedef struct { u8 used; u8 unk1[0x37]; } ObNode38;
extern s8 gNodePoolCount;

/* File 1 only. */
ObNode38 *func_00549B30(ObNode38 *pool) {
    ObNode38 *n = NULL;
    s32 i;

    if (gNodePoolCount >= 8) {
        return n;
    }
    for (i = 0; i < 8; i++) {
        if (pool[i].used == 0) {
            n = &pool[i];
            pool[i].used = 1;
            gNodePoolCount++;
            break;
        }
    }
    return n;
}

ObNode38 *func_00549B30(ObNode38 *);
void *memcpy(void *, const void *, unsigned int);

/* File 1 only. */
ObNode38 *NodePool_AddRecord(void *src, u8 a, u8 b, ObNode38 *pool) {
    ObNode38 *n;

    if ((n = func_00549B30(pool)) != 0) {
        memcpy((u8 *)n + 4, src, 0x34);
        ((u8 *)n)[1] = a;
        ((u8 *)n)[2] = b;
    }
    return n;
}

/* The same code as evaluate_cosine_radial_light_weight, other symbols.
   File 1 only. */
f32 func_00549C10(f32 *l, f32 *p) {
    f32 r = 0.0f;
    f32 d;
    f32 m;

    if (l == NULL || p == NULL) {
        return -1.0f;
    }
    if (l[12] == 0.0f) {
        return r;
    }
    d = flvecCalcDistance(l + 8, p);
    if (d <= l[12]) {
        r = flCos(D_00239CDC * (d / l[12]));
        m = l[0];
        if (m < l[1]) {
            m = l[1];
        }
        if (m < l[2]) {
            m = l[2];
        }
        r *= m;
    }
    return r;
}

/* One of the eight scene lights (0x38 bytes, filled by NodePool_AddRecord): its colour, a second colour, its position and
   its range. */
typedef struct {
    u8 used;
    u8 unk1[3];
    f32 col[4];             /* 0x04 */
    f32 col2[4];            /* 0x14 */
    f32 pos[3];             /* 0x24 */
    f32 range;              /* 0x30 */
    f32 unk34;
} NetSceneLight;

/* A light as the render state takes it (flSetRenderState 0x5B and 0x5C; 0x68 bytes). */
typedef struct {
    s32 unk0;
    f32 col[3];             /* 0x04 */
    f32 unk10[5];
    f32 col2[3];            /* 0x24 */
    f32 unk30[4];
    Vec3 pos;               /* 0x40 */
    f32 unk4C;
    f32 range;              /* 0x50 */
    f32 unk54[5];
} NetRenderLight;

static inline void Light_ClearBytes(void *dst, s32 n) {
    u8 *p = dst;
    s32 left = n;

    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--left != 0);
    }
}

typedef struct { s8 k[2]; } LightPick;
extern LightPick D_0023B588;
typedef struct { f32 v[2]; } LightWeights;      /* {-1, -1}: no light picked */

void LobbyLogin_RunStep();
void show_three_line_notice(u8 *w);
void LoginWarning_RunStep();
void LobbyPatch_RunStep();
void AccountChoice_RunStep();
void show_timed_message();
void choose_connection_mode(u8 *obj);
void TopInfo_StepNotice();
void LoginFinish_RunStep();
void save_personal_data_and_load_dictionary();
typedef struct { f32 x, y, z; } NetShopVec;
extern char D_005F2818[], D_005F2820[];

typedef struct { f32 x; f32 y; f32 z; s16 w; s16 h; } NetGrid;

/* Turns a world position (x and z) into a cell of the 50-unit scene grid g; stores the cell and returns 1 when it
   lies inside the grid.
   File 1 only. */
s32 xz_to_grid_coords(s32 *cell, f32 *pos, NetGrid *g) {
    f32 x;
    f32 z;

    if (pos == 0) {
        return 0;
    }
    x = (pos[0] - g->x) / 50.0f;
    z = (pos[2] - g->z) / 50.0f;
    if (x < 0.0f) {
        x -= 1.0f;
    }
    if (z < 0.0f) {
        z -= 1.0f;
    }
    if (cell != 0) {
        cell[0] = x;
        cell[1] = z;
    }
    if (x < 0.0f || !(x < g->w) || z < 0.0f || !(z < g->h)) {
        return 0;
    }
    return 1;
}

/* File 1 only. */
void load_scene_grid_header_and_fixed_bitmap(u8 *dst, char *name) {
    char path[0x40];
    u8 *buf = (u8 *)gOptionsWorkMemory[0];

    sprintf(path, D_005F2818, D_005F2820, name);
    if (gfx_decode_image_dispatch(path, (s32)buf, 0x10001, 0) != 0) {
        *(NetShopVec *)dst = *(NetShopVec *)buf;
        *(s16 *)(dst + 0xC) = *(s32 *)(buf + 0xC);
        *(s16 *)(dst + 0xE) = *(s32 *)(buf + 0x10);
        memcpy(dst + 0x10, buf + 0x14, 0x480);
    }
}

/* Runs the start-up step that byte 0xE of o selects (identity request, notice, configuration choice, timed message,
   connection mode and the later steps up to 9).
   Both games. */
void run_startup_step(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        LobbyLogin_RunStep(o);
        break;
    case 1:
        show_three_line_notice(o);
        break;
    case 2:
        LoginWarning_RunStep(o);
        break;
    case 3:
        AccountChoice_RunStep(o);
        break;
    case 4:
        show_timed_message(o);
        break;
    case 5:
        choose_connection_mode(o);
        break;
    case 6:
        TopInfo_StepNotice(o);
        break;
    case 7:
        LoginFinish_RunStep(o);
        break;
    case 9:
        save_personal_data_and_load_dictionary(o);
        break;
    case 8:
        LobbyPatch_RunStep(o);
        break;
    }
}

s32 init_config_chooser(u8 *, s8 *);
s32 run_named_configuration_confirmation_and_name_edit_candidate(u8 *, s8 *);
s32 run_default_configuration_name_and_confirmation_candidate(u8 *, s8 *);

extern u8 gLobbyEntryKind[];

char D_005F2860[] = "\215\305\220V\227\230\227p\213K\226\361\202\314\202\302\202\340\202\350";
char D_005F2880[] = "\202\305\202\340DOD\202\252\202\310\202\242\202\314\202\305\202\310\202\265";
char gPressCircleText[] = "\201\233\203{\203^\203\223\202\360\211\237\202\265\202\304\211\272\202\263\202\242";

/* Steps of a three-line notice: waits for the confirm button (0x20) while drawing the three lines at 0x104, 0x11B and
   0x132, then moves the start-up flow on to its step 2. */
typedef struct { u8 unk_0x0[0xE]; s8 unk_0xE; s8 step; } NoticeWidget;

/* Both games. */
void show_three_line_notice(u8 *obj) {
    NoticeWidget *w = (NoticeWidget *)obj;

    switch (w->step) {
    case 0:
        w->step++;
        break;
    case 1:
        if (input_pressed(PAD_OK)) {
            w->step++;
        }
        ui_draw_set_color(0);
        draw_lobby_text(US_F1(0x10E, 0xDC), 0x104, 2, D_005F2860);
        draw_lobby_text(US_F1(0x109, 0xD2), 0x11B, 2, D_005F2880);
        draw_lobby_text(US_F1(0x109, 0xD2), 0x132, 2, gPressCircleText);
        break;
    case 2:
        w->step++;
        break;
    case 3:
        w->unk_0xE = 2;
        w->step = 0;
        break;
    }
}

/* Whether a notice of the given level (0 to 4) may be shown for the account state in gLobbyEntryKind (0 to 3): level 0
   always, level 4 for every state, the levels between for the states listed in each case. What the states mean is not
   known.
   Both games. */
s32 test_notice_priority(u8 level) {
    switch (level) {
    case 0:
        return 1;
    case 1:
        if (gLobbyEntryKind[0] == 0) {
            return 1;
        }
        break;
    case 2:
        if (gLobbyEntryKind[0] == 0) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        break;
    case 3:
        if (gLobbyEntryKind[0] == 0) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 2) {
            return 1;
        }
        break;
    case 4:
        if (gLobbyEntryKind[0] == 0) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 3) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 2) {
            return 1;
        }
        if (gLobbyEntryKind[0] == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

void create_modal_for_tagged_text(u8, void *);
void request_bank12_sound_by_event(s32);

/* Both games. */
void show_timed_message(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0x12C;
        create_modal_for_tagged_text(0, w + BY_GAME(JP_US(0x5C8, 0x5D0), 0x5E4));
        enable_special_black_overlay_pass();
        fade_screen_in(0, 0xA);
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) > 0) {
            if (*(s16 *)(w + 0x16) < 0xF0 && input_pressed(PAD_OK) != 0) {
                w[0xF]++;
                request_bank12_sound_by_event(1);
                fade_screen_out(0, 0xA);
            }
        } else {
            w[0xF]++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 2:
        if (is_fade_idle() != 0) {
            clear_overlay_callback_pool();
            w[0xE] = 3;
            w[0xF] = 1;
        }
        break;
    }
}

void enable_special_black_overlay_pass(void);
void cnLbc_Init_NgServerId(void);
s32 func_0054EFD0(void);

/* Leaves the lobby's connect screen: step 1 records from func_0054EFD0 which way it was reached (D_008B90A3,
   gLobbyEntryKind), then enters screen mode 0 the first time, else sends the widget on to state 6.
   File 1 only. */
#ifdef VERSION_F2
extern u8 gAccountCount;
/* File 2 only. */
void choose_connection_mode(u8 *obj) {
    switch (((s8 *)obj)[0xF]) {
    case 0:
        break;
    case 1:
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        cnLbc_Init_NgServerId();
        if (gLobbyEntryKind[0] == 0) {
            gLobbyEntryKind[0] = 1;
            if (gAccountCount != 1) {
                enter_screen_mode(0);
            }
        } else {
            obj[0xE] = 6;
            obj[0xF] = 0;
        }
        break;
    }
}
#else
void choose_connection_mode(u8 *obj) {
    switch (((s8 *)obj)[0xF]) {
    case 0:
        break;
    case 1:
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        cnLbc_Init_NgServerId();
        if (func_0054EFD0() != 3) {
            if (func_0054EFD0() == 1) {
                D_008B90A3[0] = 0;
            }
            if (func_0054EFD0() == 2) {
                D_008B90A3[0] = 1;
            }
        }
        if (gLobbyEntryKind[0] == 0 && func_0054EFD0() != 3) {
            gLobbyEntryKind[0] = 1;
        }
        if (gLobbyEntryKind[0] == 0) {
            gLobbyEntryKind[0] = 1;
            enter_screen_mode(0);
        } else {
            obj[0xE] = 6;
            obj[0xF] = 0;
        }
        break;
    }
}
#endif

/* Runs the step of the configuration chooser: 0 sets it up, 1 chooses, 2 confirms a named configuration, 3 a
   default one; -1 for any other step.
   Both games. */
s32 dispatch_config_selection_modes(u8 *w) {
    s8 *step = (s8 *)(w + BY_GAME(NFU(0x8D0), 0x8F8));

    switch (*step) {
    case 0:
        return init_config_chooser(w, step);
    case 1:
        return choose_config_and_route(w, step);
    case 2:
        return run_named_configuration_confirmation_and_name_edit_candidate(w, step);
    case 3:
        return run_default_configuration_name_and_confirmation_candidate(w, step);
    }
    return -1;
}

void create_overlay_layout_lists(s8);
void spawn_room_header_widget(s32);
void Caption_Spawn(s32, s32, void *);

/* Both games. */
s32 init_config_chooser(u8 *w, s8 *step) {
    if (step[4] != 0) {
        step[0] = 3;
        step[1] = 0;
        step[BY_GAME(6, 7)] = 0;
    } else if (((u8 *)&gLoginUsers)[0] == 0) {
        step[0] = 3;
        step[1] = 0;
        step[BY_GAME(6, 7)] = 0;
    } else {
        clear_overlay_callback_pool();
        create_overlay_layout_lists(9);
        spawn_room_header_widget(0x20);
        spawn_menu_widgets_from_table(0xB, 0, (u8 *)step + BY_GAME(6, 7), 3);
        enable_special_black_overlay_pass();
        w[BY_GAME(0x450, 0x454)] = 1;
        Caption_Spawn(2, 1, 0);
        step[0] = 1;
        step[1] = 0;
        step[BY_GAME(6, 7)] = 0;
    }
    return 0;
}

typedef struct { u8 unk0[3]; s8 step; u8 unk4[0x14]; s32 timer; } NetNotice;
void request_modal_close_by_id_or_all_marker(s32);

extern s8 D_0062DCF4[];
extern char D_0062E124[];

/* Both games. */
s32 choose_config_and_route(void *w, s8 *s) {
    switch (s[1]) {
    case 0:
        if (cursor_nav_byte((u8 *)s + BY_GAME(6, 7), 2, 2) == 0 && input_pressed(PAD_OK) != 0) {
            s[1]++;
            *(s32 *)(s + 0x18) = 2;
            request_bank12_sound_by_event(1);
            strcpy(D_0062E124, (char *)((u8 *)&gLoginUsers + s[BY_GAME(6, 7)] * 0x14 + JP_US(0x24, 0x44)));
        }
        break;
    case 1:
        if (--*(s32 *)(s + 0x18) < 0) {
            s[1]++;
        }
        break;
    case 2: {
        s8 *host = (s8 *)&gLoginUsers;

        if (D_0062DCF4[s[BY_GAME(6, 7)] * JP_US(8, 16)] == 0) {
            if (host[s[BY_GAME(6, 7)] * 0x14 + JP_US(0x24, 0x44)] == 0) {
                s[0] = 3;
                s[1] = 0;
                s[2] = 0;
            } else {
                s[0] = 3;
                s[1] = 4;
                s[2] = 0;
            }
        } else {
            s[0] = 2;
            s[1] = 0;
            s[2] = 0;
        }
        break;
    }
    }
    return 0;
}

/* Shows an error notice for 60 frames, closes the modal with id 0x4C, waits 60 more frames, then returns 1.
   Both games. */
s32 show_notice_then_finish(NetNotice *n) {
    switch (n->step) {
    case 0:
        n->timer = 0x3C;
        n->step++;
        create_overlay_layout_lists(6);
        spawn_room_header_widget(0x20);
        break;
    case 1:
        if (--n->timer < 0) {
            n->step++;
            n->timer = 0x3C;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        if (--n->timer < 0) {
            return 1;
        }
        break;
    }
    return 0;
}

extern WidgetDef *D_005DE3F0[], *D_005DE4C0[];
extern NetMenuPos D_005DE4F0[];
extern s8 gModalCloseId[];

/* the confirm box's own state: its step and wait */
typedef struct { u8 unk0[3]; s8 step; u8 unk4[0x14]; s32 wait; } NetConfirm;
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
s32 cursor_nav_byte(u8 *, s32, s32);

/* A box of count buttons over the front end (cursor unk43C): circle confirms (unk43F), cross by kind: 0 closes the
   box at once, 1 moves the cursor to the last button, 2 nothing. Returns 1 once closed.
   Both games. */
s32 run_confirm_choice_box(NetFrontWork *w, NetConfirm *c, u8 count, u8 kind) {
    switch (c->step) {
    case 0:
        c->step++;
        c->wait = 0x10;
        break;
    case 1:
        if (--c->wait < 0) {
            c->step++;
        }
        break;
    case 2:
        if (input_pressed(PAD_OK) != 0) {
            c->step++;
            request_bank12_sound_by_event(1);
            w->unk43F = 1;
            c->wait = 8;
        } else if (input_pressed(PAD_BACK) != 0) {
            if (kind == 2) {
            } else if (kind == 0) {
                c->step = 5;
                request_bank12_sound_by_event(2);
                w->unk443 = 1;
                c->wait = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
            } else if (kind == 1) {
                if (w->unk43C != count - 1) {
                    request_bank12_sound_by_event(2);
                    w->unk43C = count - 1;
                }
            }
        } else {
            cursor_nav_byte((u8 *)&w->unk43C, (u8)(count - 1), 3);
        }
        break;
    case 3:
        if (--c->wait < 0) {
            c->step++;
            w->unk443 = 1;
            c->wait = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        if (--c->wait < 0) {
            return 1;
        }
        break;
    case 5:
        if (--c->wait < 0) {
            w->unk43C = -1;
            return 1;
        }
        break;
    }
    return 0;
}

/* Both games. */
void create_overlay_layout_lists(s8 id) {
    WidgetDef *d;
    NetWidget *o;

    gModalCloseId[0] = -1;
    for (d = D_005DE3F0[id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == 0) {
            return;
        }
        o->x = D_005DE4F0[d->pos].x;
        o->y = D_005DE4F0[d->pos].y;
        o->channel = id;
        o->unk30 = 0;
#ifndef VERSION_F2
        o->unk34 = -0x1A;
#endif
    }
    for (d = D_005DE4C0[id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == 0) {
            return;
        }
        o->x = D_005DE4F0[d->pos].x;
        o->y = D_005DE4F0[d->pos].y;
        o->channel = id;
        o->unk30 = 0;
#ifndef VERSION_F2
        o->unk34 = -0x1A;
#endif
    }
}

/* Both games. */
void FrontEnd_OnAnswerSubStepOn(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* File 1 only. */
void ServerMessage_BlockOnScreens(void) {
    if (((s8 *)gLobbyRecord)[3] == 0) {
        if (gNetFront[0] == 0xB || gNetFront[0] == 0xD) {
            gServerMessageBlocked[0] = 1;
        }
    } else if (gNetFront[0] == 4) {
        gServerMessageBlocked[0] = 1;
    }
}

/* The answer to a request: sets gServerNoticeFlag to 1 and reads the server's message.
   Both games. */
void flag_server_notice_1(CNET_RES res) {
    if (gNetFront[0] != 6) {
        gServerNoticeFlag[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* File 1 only. */
void Chat_FetchMessage(CNET_RES res) {
    ChatMsg m;

    cnLBS_Get_ChatMessage(&m);
    ChatLog_AddMessage(m.from, m.x, m.msg, m.a, m.b, m.c, m.d);
}

/* Both games. */
void capture_session_text_notice(CNET_RES res) {
    u8 buf[0x20];

    memset(D_006397AC, 0, 0x31C);
    cnLBS_Get_RecvMessage(buf, D_006397AD, D_006397BE);
    D_006397AC[0] = 1;
}

/* Both games. */
void mark_mode5_notice_state2(CNET_RES res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 5) {
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        D_0062EB91[0] = 2;
    }
}

/* The answer to a request: sets gServerNoticeFlag to 2 and reads the server's message.
   Both games. */
void flag_server_notice_2(CNET_RES res) {
    if (gNetFront[0] != 6) {
        gServerNoticeFlag[0] = 2;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* Stores the joined-users record of the room just received (cnet's last receive number) in the plaza list.
   File 1 only. */
void store_plaza_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadPlazaJoinedUsers(n, gPlazaList + (n - 1) * 0x15C + 2);
}

/* Stores the joined-users record of the room just received in the lobby list.
   File 1 only. */
void store_lobby_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadLobbyJoinedUsers(n, gLobbyList + (n - 1) * 0x15C + 2);
}

/* Stores the name of the room just received in its PlazaInfo entry.
   File 1 only. */
void store_room_name(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadRoomName(n, PlazaInfo + (n - 1) * 0x15C + 0x18);
}

/* Stores the joined users of the room just received in its PlazaInfo entry.
   File 1 only. */
void store_room_joined_users(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    Lobby_ReadRoomJoinedUsers(n, PlazaInfo + (n - 1) * 0x15C + 2);
}

/* Stores the lobby status of the room just received in its PlazaInfo entry.
   File 1 only. */
void store_lobby_status(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    cnLBS_Get_RoomPasswordInfo(n, PlazaInfo + (n - 1) * 0x15C + 0xF);
}

/* A session callback that does nothing.
   File 1 only. */
void empty_registered_session_callback(void) {
}

/* Both games. */
void latch_mode3_event(CNET_RES res) {
    if (gNetFront[0] != 6 && gNetFront[0] == 3 && D_0062E688[0] == 0) {
        D_0062E688[0] = 1;
        cnLBS_Get_ServerMessage(gNetFrontServerMessage);
    }
}

/* Both games. */
void latch_mode_3_4_13_event(CNET_RES res) {
    if (gNetFront[0] != 6) {
        if ((u32)(gNetFront[0] - 3) <= 1 || gNetFront[0] == BY_GAME(0xD, 0xE)) {
            if (gServerMessageBlocked[0] == 0 && D_0062E689[0] == 0) {
                D_0062E689[0] = 1;
                cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            }
        }
    }
}

/* File 1 only. */
void MatchEntry_ReadJoin(CNET_RES res) {
    u16 n;

    if (gNetFront[0] == 4) {
        cnetGet_Room_LastRecvNumber(&n);
        cnLBS_Get_MatchEntryJoinUser(n, D_0062E682, D_0062E684);
    }
}

/* Both games. */
void ChatBinary_OnReceive(CNET_RES res) {
    ChatBin b;
    ChatBinHead *h;

    if (gNetFront[0] != 6) {
        cnLBS_Get_ChatBinary(&b);
        h = &b.h;
        if (h->kind == 0) {
            D_0062EBA9[0] = h->val;
        } else if (h->kind == 1 && gNetFront[0] == BY_GAME(0xE, 0xC)) {
            Chat_AppendChunk(&b);
        }
    }
}

#ifdef VERSION_F2
extern u8 D_0063449C[], D_0062FC0C[], D_0062FA1C[], D_0062FA30[], D_008B9120[], D_008B9128[];
extern s8 D_0062E762[];
extern s32 D_0062E344[], D_0062E348[], D_0062E34C[];
void ServerNotice_GetFirst(s32 *out);
void func_00557760(s32 *out);
#define LOGIN_WARNING D_0063449C
#define LOGIN_HANDLE D_0062FA1C
#define LOGIN_MINI D_0062FA30
#define LOGIN_ID_COPY D_008B9120
#define LOGIN_HANDLE_COPY D_008B9128
#define LOGIN_NOTICE D_0062E762
#else
extern u8 D_006387A8[], D_0062FC0C[], D_0062FC14[], D_0062FC28[], D_008B9120[], D_008B9128[];
extern s8 D_0062EB7A[];
#define LOGIN_WARNING D_006387A8
#define LOGIN_HANDLE D_0062FC14
#define LOGIN_MINI D_0062FC28
#define LOGIN_ID_COPY D_008B9120
#define LOGIN_HANDLE_COPY D_008B9128
#define LOGIN_NOTICE D_0062EB7A
#endif
void enter_screen_mode(s32 mode);

/* The lobby server's answers while logging in (res.val -1 for a refusal, res.id which answer). Answer 4 asks for the
   login warning, 1 moves on to step 3 (straight on, or by step 7 when the account state gLobbyEntryKind is set), 2 keeps
   the decided user ID, handle and mini data and copies the ID and handle aside, 5, 3 and 0 move to steps 1, 8 and 5.
   File 2 also takes answer 12: the two values of the server's notice, as counts of half seconds (x 30 frames, not
   below 0), around Lobby_GetTimeLimit. A refusal with id 7 or 8 shows the server's message (the notice kind 1 or 2) and
   id 9 goes to screen mode 4.
   Both games: File 2 adds answer 12, which makes its switch a chain of tests instead of a jump table. */
void CallBack_Event_Login(CNET_RES res) {
#ifdef VERSION_F2
    s32 t;
#endif

    if (res.val != -1) {
        switch (res.id) {
        case 4:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 2;
            cnLBS_Get_LoginWarningMessage(LOGIN_WARNING);
            break;
        case 1:
            if (gLobbyEntryKind[0] == 0) {
                gNetFrontStep2[0] = 0;
                gNetFrontStep[0] = 3;
                gNetFrontStep3[0] = 0;
            } else {
                gNetFrontStep3[0] = 0;
                gNetFrontStep[0] = 3;
                gNetFrontStep2[0] = 7;
            }
            break;
        case 2:
            cnetGet_Login_DecideUserID(D_0062FC0C);
            cnetGet_Login_DecideUserHandle(LOGIN_HANDLE);
            cnetGet_Login_DecideUserMiniData(LOGIN_MINI);
            memcpy(LOGIN_ID_COPY, D_0062FC0C, 8);
            memcpy(LOGIN_HANDLE_COPY, LOGIN_HANDLE, 0x11);
            break;
        case 5:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 1;
            break;
        case 3:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 8;
            break;
        case 0:
            gNetFrontStep[0] = 5;
            gNetFrontStep2[0] = 1;
            break;
#ifdef VERSION_F2
        case 12:
            ServerNotice_GetFirst(&t);
            D_0062E348[0] = t * 30;
            if (D_0062E348[0] < 0) {
                D_0062E348[0] = 0;
            }
            Lobby_GetTimeLimit(D_0062E344);
            func_00557760(&t);
            D_0062E34C[0] = t * 30;
            if (D_0062E34C[0] < 0) {
                D_0062E34C[0] = 0;
            }
            break;
#endif
        }
    } else {
        switch (res.id) {
        case 7:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 4;
            LOGIN_NOTICE[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            break;
        case 8:
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 4;
            LOGIN_NOTICE[0] = 2;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            break;
        case 9:
            enter_screen_mode(4);
            break;
        }
    }
}

/* Both games. */
void FrontEnd_OnAnswerSubStepOr7(CNET_RES res) {
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep2[0]++;
        } else {
            gNetFrontStep2[0] = 7;
        }
    }
}

/* File 1 only. */
void Annex_ReadPlayerCount(void) {
    Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
}

extern s8 gNetFrontStep3[], gNetFrontStep2[];
extern u8 gNetFrontServerMessage[], D_00633E24[];
void LobbyRecord_CopyPersonal(void *);

typedef struct { char id[8]; char handle[0x14]; u8 prop[0xF0]; } NetLeaver;
void cnLBS_Get_RoomLeaveUser(NetLeaver *);

/* A lobby callback: someone else left the room. It does not read the result.
   Both games. */
void Room_OtherLeftCallback(NET_RES(r)) {
    NET_RES_TAKE(r)
    NetLeaver u;
    s32 i;
    u8 *e;

    if (gNetFront[0] != BY_GAME(0xE, 0xC)) {
        return;
    }
    cnLBS_Get_RoomLeaveUser(&u);
    for (i = 0; i < 4; i++) {
        e = (u8 *)gNetFront + i * 0x3A8;
        if (*(s8 *)(e + BY_GAME(0x2C24, 0x2E6C)) == 0) {
            strcpy((char *)e + BY_GAME(0x2C24, 0x2E6C), u.id);
            strcpy((char *)e + BY_GAME(0x2C2C, 0x2E74), u.handle);
            memcpy(e + BY_GAME(0x2C40, 0x2E88), u.prop, 0xF0);
            break;
        }
    }
    for (i = 0, e = (u8 *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048)); i < 4; i++, e += 0x820) {
        if (*(s8 *)(e + 4) == 0) {
            strcpy((char *)e + 4, u.id);
            e[0] = 1;
            e[1] = 1;
            break;
        }
    }
}

/* Both games. */
void PersonalRecord_OnAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
            LobbyRecord_CopyPersonal(D_00633E24);
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* Both games. */
void FrontEnd_OnAnswerSubStep8(CNET_RES res) {
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            gNetFrontStep2[0] = 8;
        } else {
            gNetFrontStep2[0]++;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Starts a wait of 0xE10 frames and clears its time-out flag.
   Both games. */
void start_request_timeout(void) {
    D_0062EB74[0] = 0;
    D_0062EB70[0] = 0xE10;
}

/* Counts the wait down by one frame; when it runs out sets the flag, enters screen mode 4 and returns 1.
   Both games. */
s32 wait_request_or_leave(void) {
    D_0062EB70[0]--;
    if (D_0062EB70[0] < 0) {
        D_0062EB74[0] = 1;
        enter_screen_mode(4);
        return 1;
    }
    return 0;
}

#ifndef VERSION_F2
/* The record of a finished match that the lobby server asks for: played when there is a stored time, the stage
   numbers, the session's name, the memory card error and, for the other players in the four shop slots (not this
   player's ID), each one's character slot (+8 for a second costume, with the costume's base slot looked up in
   gNpcIdRecords, which ends at 999), whether that slot is in use, ID and handle. */
typedef struct BattleResult {
    u8 played;
    s8 unk1;
    s8 unk2;
    u8 unk3;
    s32 time0;
    u32 time1;
    u8 kind[3];
    u8 slot[3];
    char id[3][8];
    char handle[3][17];
    char name[16];
    u8 unk6D;
    u8 pad6E[4];
    s16 error;
    u8 pad74[0x10];
} BattleResult;
typedef struct SlotMap { u16 from; u8 to; u8 pad[9]; } SlotMap;
typedef struct ResultScreen { u8 pad0[8]; u8 unk8; s8 unk9; u8 padA[2]; s16 unkC; u8 padE[0x42B]; u8 unk439; } ResultScreen;
extern SlotMap gNpcIdRecords[];
extern s32 D_008B910C[];
extern u8 D_008B9110[], D_008B9120[];
extern s8 D_008B90AA[], D_008B90AB[];
extern u8 D_008B90A7[];
extern s16 D_008B90A8[];
/* GAME.BIN's get_stored_times, get_shop_slot_state_by_id and get_network_auxiliary_flag_byte, which NETWK.BIN's link
   knows only by address. */
#define get_stored_times func_822DA0
#define get_shop_slot_state_by_id func_8242F0
#define get_network_auxiliary_flag_byte func_824370
void get_stored_times(s32 *a, u32 *b);
s32 MatchPlayer_Get(s8 id, s8 *a, s8 *b, void *name, void *second);
s8 get_shop_slot_state_by_id(s8 id);
s32 get_network_auxiliary_flag_byte(void);
s16 mcsls_get_error_code(void);
void cnLBS_Set_BattleResult(void *src);

/* Fills in the record of the match just played (BattleResult) and hands it to the lobby client to send; also copies
   the stage numbers to the screen (w) and sets unk439 when, in account state 3, a time is stored and
   get_network_auxiliary_flag_byte is 0.
   File 1 only: File 2's twin (f2_func_0054DE90) also checks the boot information and fills more fields. */
void record_battle_result(ResultScreen *w) {
    BattleResult r;
    char handle[17];
    char id[9];
    s8 a;
    s8 b;
    s32 i;
    s32 n;
    s32 k;

    memset(&r, 0, sizeof(r));
    r.unk6D = D_008B910C[0];
    memcpy(r.name, D_008B9110, 16);
    get_stored_times(&r.time0, &r.time1);
    r.played = r.time0 != 0;
    r.unk1 = D_008B90A3[0];
    w->unkC = r.unk3 = D_008B90A8[0];
    w->unk9 = D_008B90AA[0];
    if (D_008B90AA[0] != 0) {
        r.unk3 += 8;
    }
    w->unk8 = D_008B90A7[0];
    r.unk2 = D_008B90AB[0];
    r.error = mcsls_get_error_code();
    for (i = 0, n = 0; i < 4; i++) {
        memset(id, 0, 9);
        memset(handle, 0, 17);
        MatchPlayer_Get(i, &a, &b, id, handle);
        if (id[0] != 0 && strcmp(id, (char *)D_008B9120) != 0) {
            r.slot[n] = a;
            if (b != 0) {
                r.slot[n] += 8;
                k = 0;
                while (1) {
                    if (gNpcIdRecords[k].from == 999) {
                        break;
                    }
                    if (a - 1 == gNpcIdRecords[k].from) {
                        a = gNpcIdRecords[k].to;
                        break;
                    }
                    k++;
                }
            }
            if (get_shop_slot_state_by_id(a) != 0) {
                r.kind[n] = 1;
            } else {
                r.kind[n] = 2;
            }
            strcpy(r.id[n], id);
            strcpy(r.handle[n], handle);
            n++;
        }
    }
    cnLBS_Set_BattleResult(&r);
    w->unk439 = 0;
    if (gLobbyEntryKind[0] == 3) {
        if (r.time0 == 0) {
            w->unk439 = 0;
        } else if (get_network_auxiliary_flag_byte() == 0) {
            w->unk439 = 1;
        }
    }
}
#endif
#undef get_stored_times
#undef get_shop_slot_state_by_id
#undef get_network_auxiliary_flag_byte

extern u8 gAccountCount;
extern u8 gAccountList[];

/* Which kinds the accounts (gAccountList, 0x104 bytes each, gAccountCount of them) have: 1 for state 1 or 3, 2 for
   state 2 or 3.
   File 1 only. */
s32 func_0054EFD0(void) {
    u8 n = gAccountCount;
    s32 r = 0;
    s32 i;
    s32 state;

    for (i = 0; i < gAccountCount; i++) {
        state = *(s32 *)(gAccountList + i * 0x104 + 0x100);
        if (state == 1 || state == 3) {
            r |= 1;
        }
    }
    for (i = 0; i < n; i++) {
        state = *(s32 *)(gAccountList + i * 0x104 + 0x100);
        if (state == 2 || state == 3) {
            r |= 2;
        }
    }
    return r;
}

/* Both games. */
void Caption_Spawn(s32 a, s32 b, void *c) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[1] = 0;
        *(void (**)(u8 *))(t + 0xC) = func_0054F0E0;
        t[3] = a;
        t[0x38] = b;
        F(s32, t, 0x10) = (s32)c;
    }
}

extern u8 D_0062E680[];
extern s32 *D_005DE180[];
extern f32 D_005DE510[][2];
extern f32 D_005DE514[][2];
void draw_tagged_text_sized(f32 x, f32 y, f32 unk8, f32 a, f32 b, u8 *text);

void draw_caption_text(u8, u8, u8);

/* Both games. */
void func_0054F0E0(u8 *w) {
    u8 *row = *(u8 **)(w + 0x10);
    u8 table = w[3];
    u8 idx;

    if (row == 0) {
        idx = 0;
    } else {
        idx = *row;
    }
    draw_caption_text(table, w[0x38], idx);
}

/* Draws caption text number index of table at the place of D_005DE510 (x) and D_005DE514 (y), while D_0062E680 is
   set.
   Both games. */
void draw_caption_text(u8 table, u8 place, u8 index) {
    if ((s8)D_0062E680[0] != 0) {
        draw_tagged_text_sized(D_005DE510[place][0], D_005DE514[place][0], 0.0f, 0.0f, 22.0f,
                (u8 *)D_005DE180[table][index]);
    }
}

extern WidgetDef *D_005DE9C0[], *D_005DF000[];
extern s8 D_0062E673[];
#ifdef VERSION_F2
NetMenuPos D_005DF090[76] = {
    { 0, 0 }, { 440, 176 }, { 440, 216 }, { 40, 152 }, { 560, 152 }, { 424, 328 },
    { 208, 72 }, { 208, 112 }, { 208, 152 }, { 208, 192 }, { 208, 232 }, { 208, 272 },
    { 208, 312 }, { 40, 332 }, { 184, 360 }, { 272, 335 }, { 408, 335 }, { 40, 80 },
    { 40, 108 }, { 40, 136 }, { 40, 164 }, { 40, 192 }, { 40, 220 }, { 40, 248 },
    { 40, 276 }, { 40, 304 }, { 40, 332 }, { 184, 360 }, { 166, 274 }, { 346, 274 },
    { 40, 360 }, { 216, 360 }, { 344, 360 }, { 472, 360 }, { 584, 96 }, { 584, 336 },
    { 308, 56 }, { 308, 328 }, { 584, 312 }, { 424, 0 }, { 552, 0 }, { 40, 360 },
    { 184, 360 }, { 328, 360 }, { 472, 360 }, { 144, 192 }, { 360, 192 }, { 192, 120 },
    { 192, 168 }, { 192, 280 }, { 192, 328 }, { 40, 328 }, { 232, 328 }, { 424, 328 },
    { 104, 88 }, { 104, 144 }, { 104, 200 }, { 216, 336 }, { 344, 336 }, { 472, 336 },
    { 120, 160 }, { 480, 160 }, { 72, 360 }, { 344, 360 }, { 456, 124 }, { 544, 124 },
    { 556, 312 }, { 556, 224 }, { 584, 120 }, { 584, 312 }, { 80, 360 }, { 256, 360 },
    { 432, 360 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};
#else
NetMenuPos D_005DF090[63] = {
    { 0, 0 }, { 440, 176 }, { 440, 216 }, { 40, 152 }, { 560, 152 }, { 424, 328 },
    { 208, 72 }, { 208, 112 }, { 208, 152 }, { 208, 192 }, { 208, 232 }, { 208, 272 },
    { 208, 312 }, { 40, 332 }, { 184, 360 }, { 272, 335 }, { 408, 335 }, { 40, 80 },
    { 40, 108 }, { 40, 136 }, { 40, 164 }, { 40, 192 }, { 40, 220 }, { 40, 248 },
    { 40, 276 }, { 40, 304 }, { 40, 332 }, { 184, 360 }, { 166, 274 }, { 346, 274 },
    { 40, 328 }, { 216, 328 }, { 344, 328 }, { 472, 328 }, { 584, 96 }, { 584, 336 },
    { 308, 56 }, { 308, 328 }, { 584, 312 }, { 424, 0 }, { 552, 0 }, { 40, 360 },
    { 184, 360 }, { 328, 360 }, { 472, 360 }, { 144, 192 }, { 360, 192 }, { 192, 120 },
    { 192, 168 }, { 192, 280 }, { 192, 328 }, { 40, 328 }, { 232, 328 }, { 424, 328 },
    { 104, 88 }, { 104, 144 }, { 104, 200 }, { 216, 336 }, { 344, 336 }, { 472, 336 },
    { 120, 160 }, { 480, 160 }, { 11000, 95 },
};
#endif

/* the text drawer's work */
typedef struct {
    f32 x;                          /* 0x00 */
    f32 y;                          /* 0x04 */
    f32 unk8;                       /* 0x08 */
    f32 curX;                       /* 0x0C */
    f32 curY;                       /* 0x10 */
    s32 unk14;                      /* 0x14 */
    s32 unk18;                      /* 0x18 */
    u8 *text;                       /* 0x1C */
    u8 unk20;                       /* 0x20 */
    u8 end;                         /* 0x21: set by the drawer at the end of the text */
    u8 unk22[2];
    u16 count;                      /* 0x24 */
    u8 unk26;                       /* 0x26 */
} NetTextDraw;
extern NetTextDraw gNetTextDraw;
s32 split_text_into_segments(void);
void draw_text_segments(s32, f32, f32);

/* IsSjisLead: is Shift-JIS text lead.
   a Shift-JIS lead byte
   Both games. */
static inline int IsSjisLead(u8 c) {
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
}
/* Draws up to 26 pieces of text from (x, y), if it starts with a single-byte character (not a Shift-JIS lead).
   Both games. */
void draw_tagged_text_default_font(u8 *text, f32 x, f32 y, f32 unk8) {
    s32 i;

    if (!IsSjisLead(*text)) {
        gNetTextDraw.unk8 = unk8;
        gNetTextDraw.unk18 = 5;
        gNetTextDraw.unk26 = 6;
        gNetTextDraw.x = x;
        gNetTextDraw.curX = x;
        gNetTextDraw.y = y;
        gNetTextDraw.curY = y;
        gNetTextDraw.unk14 = 0;
        gNetTextDraw.text = text;
        gNetTextDraw.unk20 = 0;
        gNetTextDraw.end = 0;
        ui_draw_set_color(0);
        for (i = 0; i < 26; i++) {
            draw_text_segments(split_text_into_segments(), 0.0f, 0.0f);
            if (gNetTextDraw.end != 0) {
                break;
            }
        }
        ui_draw_set_color(0);
    }
}

/* draw_tagged_text_default_font with the glyph size (a) and the line height (b) given.
   Both games. */
void draw_tagged_text_sized(f32 x, f32 y, f32 unk8, f32 a, f32 b, u8 *text) {
    s32 i;

    if (!IsSjisLead(*text)) {
        gNetTextDraw.unk8 = unk8;
        gNetTextDraw.unk18 = 5;
        gNetTextDraw.unk26 = 6;
        gNetTextDraw.x = x;
        gNetTextDraw.curX = x;
        gNetTextDraw.y = y;
        gNetTextDraw.curY = y;
        gNetTextDraw.unk14 = 0;
        gNetTextDraw.text = text;
        gNetTextDraw.unk20 = 0;
        gNetTextDraw.end = 0;
        ui_draw_set_color(0);
        for (i = 0; i < 26; i++) {
            draw_text_segments(split_text_into_segments(), a, b);
            if (gNetTextDraw.end != 0) {
                break;
            }
        }
        ui_draw_set_color(0);
    }
}

/* Opens list page id's widgets from its two tables, each watching obj, until the widget pool runs out.
   Both games. */
void spawn_menu_widgets_from_table(s32 id, s32 unk38, void *obj, s32 unkB) {
    WidgetDef *d;
    NetWidget *o;

    D_0062E673[0] = 0;
    for (d = D_005DE9C0[(u8)id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->channel = id;
        o->unk38 = unk38;
        o->x = D_005DF090[d->pos].x;
        o->y = D_005DF090[d->pos].y;
        o->unk10 = obj;
        o->unkB = unkB;
        o->unk30 = 1;
    }
    for (d = D_005DF000[(u8)id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->channel = id;
        o->unk38 = unk38;
        o->x = D_005DF090[d->pos].x;
        o->y = D_005DF090[d->pos].y;
        o->unk10 = obj;
        o->unkB = unkB;
        o->unk30 = 1;
    }
}

/* Takes a free overlay pool entry and fills it from the widget definition d (kind, update function, channel); NULL
   when the pool is full.
   Both games. */
u8 *alloc_menu_widget_obj(WidgetDef *d) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t == NULL) {
        return NULL;
    }
    t[0] = 1;
    t[1] = 1;
    F(s16, t, 0x22) = d->kind;
    F(void *, t, 0xC) = d->fn;
    t[3] = d->chan;
    return t;
}

extern s8 D_0062E674[];
extern u16 D_0062DCC2[];
extern s8 gLobbyCount[];
extern s8 D_0062E676[];
extern s8 D_0062EB05[], D_0062EB07[], D_0062EB08[];
extern f32 kTwoPi;
f32 flSin(f32);

/* A list page's pulsing arrow: shown unless the list it watches is at its start (arrow 0, unk3 0) or its end (arrow
   1); its brightness follows a sine wave. Channel 8 watches the lobby list (D_0062DCC2 lobbies, five a page), 6 the
   room list (gLobbyCount, seven a page), 0xA and 0x11 the friend list (D_0062EB05, seven a page), 0x22 and 0x23 (File
   2 only) a page record (+8 the count, +0xE the first shown), 2 a choice whose last is unkB - 1, and the rest the
   same through the byte unk10 points at. It closes itself once a dialog is up (D_0062E673).
   Both games. */
void animate_choice_arrow_visibility_and_alpha_phase(NetWidget *w) {
    s8 *cur = w->unk10;
    f32 s;
    s32 n;
    s32 c;
    s8 last;
    s16 *pg;

    switch (w->step) {
    case 0:
        w->step++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->fadeSpeed = 0;
        w->flags |= 0x80;
    case 1:
        w->drawn = 1;
        if (D_0062E673[0] != 0) {
            release_overlay_callback_record(w);
            break;
        }
        switch (w->channel) {
        case 8:
            if (w->unk3 == 0) {
                if (D_0062E674[0] == 0) {
                    w->drawn = 0;
                }
            } else {
                n = D_0062DCC2[0];
                if (n >= 5) {
                    if (D_0062E674[0] == n - 5) {
                        w->drawn = 0;
                    }
                } else {
                    w->drawn = 0;
                }
            }
            break;
        case 6:
            if (w->unk3 == 0) {
                if (D_0062E676[0] == 0) {
                    w->drawn = 0;
                }
            } else {
                n = *(u16 *)gLobbyCount;
                if (n >= 7) {
                    if (D_0062E676[0] == n - 7) {
                        w->drawn = 0;
                    }
                } else {
                    w->drawn = 0;
                }
            }
            break;
        case 0x11:
        case 0xA:
            if (w->unk3 == 0) {
                if (D_0062EB07[0] == 0) {
                    w->drawn = 0;
                }
            } else {
                n = D_0062EB05[0];
                if (n >= 7) {
                    if (D_0062EB07[0] == n - 7) {
                        w->drawn = 0;
                    }
                } else {
                    w->drawn = 0;
                }
            }
            break;
#ifdef VERSION_F2
        case 0x23:
            if (((s16 *)w->unk10)[4] < 7) {
                w->drawn = 0;
            }
            break;
        case 0x22:
            pg = w->unk10;
            if (w->unk3 == 0) {
                if (pg[7] == 0) {
                    w->drawn = 0;
                }
            } else {
                n = pg[4];
                if (n >= 7) {
                    if (pg[7] == n - 7) {
                        w->drawn = 0;
                    }
                } else {
                    w->drawn = 0;
                }
            }
            break;
#endif
        case 2:
            c = *cur;
            last = w->unkB - 1;
            if (w->unk3 == 0) {
                if (c == 0) {
                    w->drawn = 0;
                }
            } else if ((s8)c == last) {
                w->drawn = 0;
            }
            if (D_0062EB08[0] == 0) {
                w->drawn = 1;
            } else {
                w->drawn = 0;
            }
            break;
        case 0x20:
            break;
        case 0x21:
            w->unk30 = 0;
        default:
            c = *cur;
            last = w->unkB - 1;
            if (w->unk3 == 0) {
                if (c == 0) {
                    w->drawn = 0;
                }
            } else if ((s8)c == last) {
                w->drawn = 0;
            }
            break;
        }
        *(u16 *)&w->fadeSpeed += 0x400;
        *(u16 *)&w->fadeSpeed &= 0x7FFF;
        if (w->unk9 != 0) {
            w->fadeSpeed = 0x4000;
            w->unk9 = 0;
        }
        s = flSin(kTwoPi * (s32)*(u16 *)&w->fadeSpeed / 65536.0f);
        w->colour &= 0xFFFFFF;
        w->colour |= (u32)(255.0f * s) << 24;
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

extern u8 D_0062E66F[];
void func_005511B0(void);
extern NetListLine *D_005DDBD0[];
extern s8 gLobbyCount[];
extern s8 D_0062E673[];
extern s8 D_0062E677[], D_0062E676[];
extern char D_005F2AF0[];

/* A line of a list page (w->channel the page, w->unk3 the line), lit while the page has chosen it; page 8 only has
   gLobbyCount lines.
   Both games. */
void draw_choice_row(NetWidget *w) {
    s8 *page = w->unk10;
    NetListLine *line;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 0;
        switch (w->channel) {
        case 0x19:
            w->unk30 = 0;
        case 0:
        case 0xB:
        case 0x17:
        case 0x16:
            w->unk34 = -0x1A;
            break;
        }
    case 1:
        if (D_0062E673[0] == 2) {
            w->step = 2;
            w->unk5[0] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (w->channel == 8 && w->unk3 >= *(u16 *)gLobbyCount) {
                return;
            }
            line = D_005DDBD0[w->channel];
            if (line != NULL) {
                line += w->unk3;
                ui_draw_set_size(line->size);
                if (page[0] == w->unk3) {
                    ui_draw_set_color(0xF);
                    w->drawn = 1;
                } else {
                    ui_draw_set_color(0);
                    w->drawn = 0;
                }
                draw_lobby_text(line->x, line->y, line->align, line->text);
            } else {
                if (page[0] == w->unk3) {
                    w->drawn = 1;
                } else {
                    w->drawn = 0;
                }
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* A line of a list page's text: w[2] the page, w[3] the line; lit (w[1]) while it is the chosen one (D_0062E677).
   Page 6 numbers its lines from D_0062E676.
   Both games. */
void draw_scrolled_choice_row(s8 *w) {
    char buf[0x50];
    s8 chosen;
    NetListLine *line;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 0;
    case 1:
        if (D_0062E673[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else if (w[3] < *(u16 *)gLobbyCount) {
            line = D_005DDBD0[(u8)w[2]];
            line += w[3];
            chosen = D_0062E677[0];
            ui_draw_set_size(line->size);
            if (chosen == w[3]) {
                ui_draw_set_color(0xF);
                w[1] = 1;
            } else {
                ui_draw_set_color(0);
                w[1] = 0;
            }
            if ((u8)w[2] == 6) {
                sprintf(buf, D_005F2AF0, line->text, D_0062E676[0] + w[3] + 1);
                draw_lobby_text(line->x, line->y, line->align, buf);
            } else {
                draw_lobby_text(line->x, line->y, line->align, line->text);
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* the found players' rows at gNetAreaList */
typedef struct {
    u8 unk0[0x56];
    char name[0x14A8 - 0x56];       /* 0x56 */
} NetFoundRow;                      /* 0x14A8 bytes */
extern NetFoundRow gNetAreaList[];
extern u8 D_005FFF94[];
extern s8 D_0062E673[];

/* widget_cb_icon_anim: widget callback icon motion.
   The animated icon beside a list page's lines: lit while the page has chosen its line, its frame moving back by
   unk3A each frame.
   Both games. */
void widget_cb_icon_anim(NetWidget *w) {
    s8 *page = w->unk10;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 0;
        w->flags |= 0x400;
        switch (w->channel) {
        case 0x19:
            w->unk30 = 0;
        case 0:
        case 0xB:
        case 0x17:
        case 0x16:
            w->unk34 = -0x1A;
            break;
        }
        w->colour = 0xFF804000;
        w->fadeSpeed = 1;
    case 1:
        if (D_0062E673[0] == 2) {
            w->step = 2;
            w->unk5[0] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (page[0] == w->unk3) {
                w->drawn = 1;
            } else {
                w->drawn = 0;
                w->fade = 0;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* A label of a list page (w[2] the page, w[3] the label); labels 2 to 8 are the names of the found players' rows.
   Both games. */
void draw_choice_labels(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);
    NetListLine *line;
    s32 n;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 0;
    case 1:
        if (D_0062E673[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            line = D_005DDBD0[(u8)w[2]];
            line += w[3];
            ui_draw_set_size(line->size);
            switch (w[3]) {
            case 0:
            case 1:
            case 9:
            case 0xA:
                ui_draw_set_color((s8)line->unk2);
                draw_lobby_text(line->x, line->y, line->align, line->text);
                break;
            default:
                n = w[3] - 2;
                if (n < D_005FFF94[0]) {
                    ui_draw_set_color((s8)line->unk2);
                    draw_lobby_text(line->x, line->y, line->align, gNetAreaList[n].name);
                }
                break;
            }
            if (page[0] == w[3]) {
                w[1] = 1;
            } else {
                w[1] = 0;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Opens a modal message with a choice cursor for message a (b goes to the choice callbacks); File 2 picks another
   choice variant for messages 0x86, 0x88 and 0xAF.
   Both games. */
void create_modal_with_choice_cursor(s32 a, void *b) {
    create_predefined_modal_text_callback();
#ifdef VERSION_F2
    if ((u8)(s8)a == 0x86 || (u8)(s8)a == 0x88) {
        create_two_modal_choice_cursor_callbacks(1, a, (s32)b);
    } else if ((u8)(s8)a == 0xAF) {
        create_two_modal_choice_cursor_callbacks(2, a, (s32)b);
    } else {
        create_two_modal_choice_cursor_callbacks(0, a, (s32)b);
    }
#else
    create_two_modal_choice_cursor_callbacks(0, a, (s32)b);
#endif
}

void draw_tagged_text_modal(NetWidget *w);

/* File 1 only. */
void create_modal_with_payload(s32 kind, s32 arg, s32 obj) {
    u8 *t;

    D_0062E66F[0] = 0;
    gModalCloseId[0] = -1;
    D_0062E66E[0] = 1;
    t = allocate_first_free_overlay_callback();
    if (t != 0) {
        t[0] = 1;
        *(s32 *)(t + 0x30) = 0;
        *(s32 *)(t + 0x34) = -0x1A;
        t[2] = kind;
        *(void (**)(void))(t + 0xC) = func_005511B0;
        *(s16 *)(t + 0x22) = 0x84;
        *(s32 *)(t + 0x10) = obj;
        create_two_modal_choice_cursor_callbacks(0, kind, arg);
    }
}

void update_modal_choice_cursor(s8 *);

/* NOT USED BY FILE 2: its own is in online/lobby/menus/screen_widgets_f2.c.
   File 1 only. */
void create_two_modal_choice_cursor_callbacks(s32 owner, s32 kind, s32 obj) {
    u8 *t;
    u8 k;

    D_0062E66F[0] = 0;
    t = allocate_first_free_overlay_callback();
    if (t != 0) {
        t[0] = 1;
        *(s32 *)(t + 0x30) = 0;
        *(s32 *)(t + 0x34) = -0x1A;
        *(s16 *)(t + 0x22) = 0x77;
        k = kind;
        t[2] = kind;
        t[3] = owner;
        *(s32 *)(t + 0x10) = obj;
        *(void (**)(void))(t + 0xC) = (void (*)(void))update_modal_choice_cursor;
        t = allocate_first_free_overlay_callback();
        if (t != 0) {
            t[0] = 1;
            *(s32 *)(t + 0x30) = 0;
            *(s32 *)(t + 0x34) = -0x1A;
            *(s16 *)(t + 0x22) = 0x78;
            t[2] = k;
            t[3] = owner;
            t[0x38] = 1;
            *(s32 *)(t + 0x10) = obj;
            *(void (**)(void))(t + 0xC) = (void (*)(void))update_modal_choice_cursor;
        }
    }
}

/* Both games. */
void create_modal_for_tagged_text(u8 kind, void *arg) {
    u8 *t;

    D_0062E66F[0] = 0;
    gModalCloseId[0] = -1;
    D_0062E66E[0] = 1;
    t = allocate_first_free_overlay_callback();
    if (t != 0) {
        t[0] = 1;
        t[2] = kind;
        *(s32 *)(t + 0x34) = -0x1A;
        *(void **)(t + 0x10) = arg;
        *(void (**)(NetWidget *))(t + 0xC) = draw_tagged_text_modal;
        *(s16 *)(t + 0x22) = BY_GAME(0x84, 0x8D);
    }
}

/* Both games. */
s32 Widget_ChannelMatches(u8 *o) {
    s8 v = gModalCloseId[0];
    if (v == o[2]) {
        return 1;
    }
    return v == 0x4C;
}

void draw_tagged_text_default_font(u8 *, f32, f32, f32);
s32 Widget_ChannelMatches(u8 *o);
extern u8 D_00639AC7[];

/* A widget showing the page at w->unk10 (w->channel == 1: with the received handle above it) until the page's channel
   changes.
   Both games. */
void draw_tagged_text_modal(NetWidget *w) {
    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        if (w->channel == 1) {
            D_00639AC7[0] = 1;
        }
        if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
        }
        break;
    case 1:
        if (w->unk10 == NULL) {
            w->step = 2;
        } else if (Widget_ChannelMatches((u8 *)w) != 0) {
            if (gModalCloseId[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->step = 2;
        } else if (w->channel == 1) {
            ui_draw_set_size(0x14);
            ui_draw_set_color(2);
            draw_lobby_text(0x140 - (s32)strlen((char *)D_006397AD) * 0x14 / 2 / 2, 0x4C, 2, D_006397AD);
            draw_tagged_text_default_font(w->unk10, 122.0f, 99.0f, 2.0f);
        } else {
            draw_tagged_text_default_font(w->unk10, 122.0f, 68.0f, 2.0f);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Draws the text items starting at e one after another up to the item marked as last.
   Both games. */
typedef struct { s8 end; s8 size; s8 color; s8 c; s16 x; s16 y; void *ptr; } DrawItem;
void draw_text_items(DrawItem *e) {
    for (;;) {
        ui_draw_set_color(e->color);
        ui_draw_set_size(e->size);
        draw_lobby_text(e->x, e->y, e->c, e->ptr);
        if (e->end != 0) {
            break;
        }
        e++;
    }
}

/* Draws the text item e with the string p in place of its own.
   Both games. */
void draw_text_item(DrawItem *e, void *p) {
    ui_draw_set_color(e->color);
    ui_draw_set_size(e->size);
    draw_lobby_text(e->x, e->y, e->c, p);
}

/* Adds an overlay entry on channel chan that draws the room header label.
   Both games. */
void spawn_room_header_widget(s32 chan) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        *(void (**)(u8 *))(t + 0xC) = draw_header_label;
        t[3] = chan;
    }
}

void release_overlay_callback_record(void *);
extern u16 D_005DF1B0[];
extern u8 D_008B90AC[];

/* NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/room_header_f2.c.
   File 1 only. */
void draw_header_label(u8 *obj) {
    NetWidget *w = (NetWidget *)obj;
    u16 id;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        id = D_005DF1B0[w->unk3];
        w->pic = id;
        if (id == 0) {
            release_overlay_callback_record(w);
            break;
        }
        if ((u16)w->pic & 0x8000) {
            w->drawn = 0;
        }
        w->unk34 = -0x1A;
    case 1:
        if ((u16)w->pic & 0x8000) {
            ui_draw_set_size(0x1E);
            ui_draw_set_color(0);
            draw_lobby_text(0x30, 0x38, 0, D_008B90AC);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Both games. */
void enable_special_black_overlay_pass(void) {
    gNetBlackOverlay[0] = 1;
}

extern s16 D_0023B58C[2];
extern f32 D_0062EB98[];
void ProgressBar_Draw(NetWidget *w);

/* Both games. */
void create_progress_overlay(s32 total) {
    s32 i;

    for (i = 0; i < 2; i++) {
        u8 *t = allocate_first_free_overlay_callback();

        if (t == 0) {
            return;
        }
        t[0] = 1;
        *(void (**)(NetWidget *))(t + 0xC) = ProgressBar_Draw;
        t[2] = i;
        *(s16 *)(t + 0x22) = D_0023B58C[i];
        *(f32 **)(t + 0x10) = (f32 *)D_0062EB9C;
        *(s32 *)(t + 0x34) = -0x18;
    }
    D_0062EB9C[0] = 0.0f;
    D_0062EB98[0] = 100.0f / (f32)total;
}

/* Both games. */
void progress_gauge_dismiss(void) {
    D_0062EB9C[0] = 255.0f;
}

extern NetMenuPos D_0023B590[2], D_0023B598[2];
extern f32 D_00239EB4;
extern char D_005F2B30[], D_005F2B38[];
void Han2zen(char *, char *);

/* The bar and percentage shown while D_0062EB9C counts up to 200: widget 0 the frame, widget 1 the bar, its width
   D_00239EB4 per unit, and the number in full width digits below.
   Both games. */
void ProgressBar_Draw(NetWidget *w) {
    char text[0x20];
    char zen[0x20];
    s32 len;

    if (!(D_0062EB9C[0] < 200.0f)) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->step) {
    case 0:
        w->drawn = 1;
        w->flags = 0x200;
        w->x = D_0023B590[w->channel].x;
        w->y = D_0023B590[w->channel].y;
        w->unk3C = D_0023B598[w->channel].x;
        w->unk3E = D_0023B598[w->channel].y;
    case 1:
        if (w->channel == 1) {
            if (D_0062EB9C[0] <= 0.0f) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
                w->unk3C = (f32)D_00239EB4 * D_0062EB9C[0];
            }
            sprintf(text, D_005F2B30, (s32)D_0062EB9C[0]);
            Han2zen(text, zen);
            sprintf(text, D_005F2B38, zen);
            len = strlen(text);
            ui_draw_set_color(0);
            ui_draw_set_size(0x14);
            draw_lobby_text(0x140 - len * 0x14 / 2 / 2, 0x136, 2, text);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* Returns the work area at gScreenWorkMem[0] + 0x15540, which the functions below read as 0x48-byte records with names and
   labels. "Profile" is a guess: the same area also holds a file the lobby downloads (see unknowns.tsv).
   File 1 only. */
s32 resolve_session_profile_blob_workspace(void) {
    return gScreenWorkMem[0] + 0x15540;
}

typedef struct { u8 unk0[3]; char unk3[0x41]; s32 unk44; } ObRec48;

#ifdef VERSION_F2
extern char D_00636F70[];
extern char f2_D_005F1390[];
s32 func_001C1EC0(s32);
s32 func_001C1EF0(s32);
/* File 2 only. */
char *resolve_profile_record_name(s8 i) {
    s32 name;

    if (i > 0xB) {
        return 0;
    }
    name = func_001C1EC0(i);
    sprintf(D_00636F70, f2_D_005F1390, name, func_001C1EF0(i));
    return D_00636F70;
}
#else
/* File 1 only. */
char *resolve_profile_record_name(s8 i) {
    ObRec48 *r = (ObRec48 *)resolve_session_profile_blob_workspace();

    if (r[i].unk44 >= 0) {
        return r[i].unk3;
    }
    return 0;
}
#endif

typedef struct { u8 unk0[0x44]; s32 unk44; } ObRec48b;

/* File 1 only. */
char *resolve_profile_record_resource(s8 i) {
    ObRec48b *t = (ObRec48b *)resolve_session_profile_blob_workspace();
    char *text = (char *)t + 0xE08;

    return t[i].unk44 >= 0 ? text + t[i].unk44 : 0;
}

/* File 1 only. */
s8 read_profile_record_byte_two_when_valid(s8 i) {
    LbEntry *e = (LbEntry *)(i * (s32)sizeof(LbEntry) + resolve_session_profile_blob_workspace());

    if (e->key >= 0) {
        return e->unk2;
    }
    return 0;
}

#ifdef VERSION_F2
/* Returns byte 1 of profile record i when the record is in use, else 0 (File 2 has no such byte and always returns
   0).
   File 2 only. */
s8 read_profile_record_byte_one_when_valid(s8 i) {
    return 0;
}
#else
/* Returns byte 1 of profile record i when the record is in use, else 0 (File 2 has no such byte and always returns
   0).
   File 1 only. */
s8 read_profile_record_byte_one_when_valid(s8 i) {
    LbEntry *e = (LbEntry *)(i * (s32)sizeof(LbEntry) + resolve_session_profile_blob_workspace());

    if (e->key >= 0) {
        return e->unk1;
    }
    return 0;
}
#endif

/* Returns the address of label record i inside the session profile blob.
   File 1 only. */
u8 *resolve_profile_label_record(s8 i) {
    return (u8 *)resolve_session_profile_blob_workspace() + i * 32 + 0xDA8;
}

/* Returns the profile blob's signed mode byte (File 2 has none and returns 0).
   Both games. */
s32 read_profile_blob_signed_mode_byte(void) {
#ifdef VERSION_F2
    return 0;
#else
    return ((s8 *)resolve_session_profile_blob_workspace())[0xD83];
#endif
}

/* Returns the count byte of selection entry i in the system save.
   File 1 only. */
u8 read_session_selection_count(s32 i) {
    u8 *p = gSystemSave + i * 12;
    return p[0x4154];
}

/* One of the top menu's slot lists in the online work (gSystemSave + 0x4154), 12 bytes each. */
typedef struct {
    u8 unk0[2];
    u8 sel;       /* 0x2 index of the chosen entry; 0 while nothing is chosen */
    u8 list[9];   /* 0x3 */
} SlotList;
typedef struct {
    u8 unk0[0x4154];
    SlotList slots[8];
} SlotWork;
/* The chosen entry of slot i's list; with none chosen, 4 if the list is not empty and -1 if it is.
   File 1 only. */
s32 resolve_current_selection_entry(s8 i) {
    SlotList *e = &((SlotWork *)gSystemSave)->slots[i];
    u8 sel = ((SlotWork *)gSystemSave)->slots[i].sel;

    if (sel == 0) {
        if (e->list[0] != 0) {
            goto present;   /* written so: a plain if/else compiles to a conditional move here */
        }
        return -1;
    present:
        return 4;
    }
    return (s8)e->list[sel];
}

/* A session record in the profile blob (0x48 bytes): the ids that may follow, and the ids for the last step. */
typedef struct {
    u8 unk0[0x23];
    s8 n;           /* 0x23 */
    s8 ids[16];     /* 0x24 1-based */
    s8 nlast;       /* 0x34 */
    s8 last[19];    /* 0x35 1-based */
} VariantRec;
extern u8 D_00306645[];
extern u8 D_002F88B6[];
s32 get_selected_room_field(s32 field);
u16 random_number(s32 n);

/* Picks the next session variant into D_002F88B6 for the selected slot list: with nothing chosen, D_00306645 * 16;
   at the list's last step, a random one of the chosen record's last ids; else a random id of the record not chosen
   before (any of its ids when all were).
   File 1 only. */
#ifdef NON_MATCHING   /* right length, 21 of 104 words differ: the chosen index sits in v1 and the slot list in a0, the original has a2/v1. Declaration orders, types and access forms searched */
void choose_session_variant_avoiding_previous_choices_candidate(s32 blob) {
    s32 k;
    SlotList *e;
    s32 sel;
    VariantRec *rec;
    s32 n;
    s8 *ids;
    s32 i;
    s32 j;
    s8 r;
    s8 left[16];

    k = get_selected_room_field(0);
    sel = ((SlotWork *)gSystemSave)->slots[k].sel;
    e = &((SlotWork *)gSystemSave)->slots[k];
    if (sel == 0) {
        r = D_00306645[0] << 4;
    } else {
        rec = &((VariantRec *)blob)[e->list[sel]];
        if (e->unk0[1] - 1 <= sel) {
            r = rec->last[random_number(1) % rec->nlast] - 1;
        } else {
            ids = rec->ids;
            n = 0;
            for (i = 0; i < rec->n; i++) {
                for (j = 0; j < sel; j++) {
                    if (e->list[1 + j] == ids[i] - 1) {
                        break;
                    }
                }
                if (j == sel) {
                    left[n++] = ids[i] - 1;
                }
            }
            if (n != 0) {
                r = left[random_number(1) % n];
            } else {
                r = ids[random_number(1) % rec->n];
            }
        }
    }
    D_002F88B6[0] = r;
}
#endif

/* Returns a signed byte of selection entry i in the system save.
   File 1 only. */
s8 read_first_selection_entry_signed_byte(s8 i) {
    return ((s8 *)(gSystemSave + i * 12))[0x4157];
}

void ui_draw_set_color(s16);

/* Sets the lobby text colour to kind (the switch passes every kind on unchanged).
   File 1 only. */
void set_lobby_text_colour(s32 kind) {
    s32 colour;

    switch (kind) {
    case 0:
        colour = 0;
        break;
    case 4:
        colour = 4;
        break;
    default:
        colour = kind;
        break;
    }
    ui_draw_set_color(colour);
}

/* Sets the lobby text size to 20 by 20.
   File 1 only. */
void set_text_cell_20(void) {
    set_font_glyph_sizes(0x14, 0x14);
}

#ifdef VERSION_F1_US
extern void func_us_0059AD20(char *name);

/* When the room holds a match, passes each listed room that has a second name field to func_us_0059AD20
   (SLUS_207.65 0x580420). The Japanese File 1 has no such step.
   US File 1 only. */
void func_us_00580420(NetFrontWork *w) {
    s32 i;

    if (w->unk94E != 0) {
        for (i = 0; i < 4; i++) {
            if (((NetListedView *)w)->rec[i].unk288[0] != 0) {
                func_us_0059AD20(((NetListedView *)w)->rec[i].name);
            }
        }
    }
}
#endif

/* Does nothing and returns 0.
   Both games. */
s32 Softkey_free_0(void) {
    return 0;
}

#ifndef VERSION_F2   /* File 2's Softkey_free_1 is its own copy, in soft_keyboard_steps_f2.c */
/* Does nothing and returns 0.
   File 1 only. */
s32 Softkey_free_1(void) {
    return 0;
}
#endif

#ifdef VERSION_F2
int sceUsbKbSetRepeat();
int sceUsbKbClearRbuf();
#endif
/* Both games. */
void Lobby_InitKeyboard(void) {
    lpSKey = softkeyboard;
    lpSKey[0x3B] = 0;
#ifdef VERSION_F2
    sceUsbKbSetRepeat(0, 0x14, 4);
    sceUsbKbClearRbuf(0);
#endif
}

void sk_yn_kigou_func();
void hk_kbd_input_sub(u8 *);
extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
static void sk_moji_input(u8 *);

/* The keyboard's key-repeat members (SoftKeyboard.repeatKeys and repeatWait in keyboard.h, which this file cannot
   include: its own Vec3f clashes with capcom/common_9.h's). */
typedef struct { u8 unk0[0x1C]; u32 repeatKeys; s8 repeatWait; } NetPadRepeat;

/* sk_key_repeat: soft keyboard, key repeat.
   Key repeat for the on-screen keyboard: the buttons newly pressed (trig), or, after 10 frames and then every 3
   (File 2: 2), those of them still held. sk_key_repeat(0, 0) stops the repeat.
   Both games. */
u32 sk_key_repeat(u32 held, u32 trig) {
    u32 r = trig & 0xF0CFF;

    if (r != 0) {
        ((NetPadRepeat *)lpSKey)->repeatKeys = r;
        ((NetPadRepeat *)lpSKey)->repeatWait = 0xA;
    } else if ((trig = held & 0xF0CFF) == 0) {
        r = 0;
        ((NetPadRepeat *)lpSKey)->repeatKeys = 0;
    } else {
        ((NetPadRepeat *)lpSKey)->repeatWait--;
        r = 0;
        if (((NetPadRepeat *)lpSKey)->repeatWait <= 0) {
            ((NetPadRepeat *)lpSKey)->repeatWait = BY_GAME(3, 2);
            r = ((NetPadRepeat *)lpSKey)->repeatKeys &= trig;
        }
    }
    return r;
}

/* Types a key: while the pad has the keyboard (skbActive 1), the on-screen key goes to the symbol list's own input
   (symbolMode), or to sk_moji_input while converting or while the cursor is on the grid; while the USB keyboard has
   it, hk_kbd_input_sub types the USB key instead. Offsets: skbActive, symbolMode, converting, offGrid (keyboard.h).
   Both games. */
// src: MH1 0x00209B80 (the code of sk_cmd_input; calls sk_key_repeat, sk_moji_input, hk_kbd_input_sub, sk_yn_kigou_func)
void sk_cmd_input(u8 *key) {
    s8 m = SKS8(BY_GAME(0x30, 0x34));

    if (m == 1) {
        if (SKS8(BY_GAME(0x36, 0x3A)) != 0) {
            sk_yn_kigou_func(key);
            sk_key_repeat(0, 0);
            return;
        }
        if (SKB(BY_GAME(0x2F, 0x33)) != 0) {
            sk_moji_input(key);
            return;
        }
        if (SKB(BY_GAME(0x26, 0x2A)) == 0) {
            sk_moji_input(key);
        }
    } else {
        hk_kbd_input_sub(key);
    }
}

void cmd_kakutei_all(void);
s32 kbd_insert(void *, char *, u16, u16);
typedef struct { u8 unk0[0xC]; char *unkC; } NetReibunText;
typedef struct { u8 unk0[0xC]; NetReibunText *unkC; } NetReibunRef;

#ifdef VERSION_F2
/* sk_reibun_input: soft keyboard, input fixed phrase.
   Types the example phrase of the keyboard's phrase palette into the text; File 2 sounds 5 when the phrase is empty.
   File 2 only. */
void sk_reibun_input(void) {
    char text[0x100];
    char *src;
    s32 n;

    if (((NetReibunRef *)lpSKey)->unkC != 0) {
        cmd_kakutei_all();
        src = (char *)((NetReibunRef *)lpSKey)->unkC->unkC;
        if (src == 0) {
            request_bank12_sound_by_event(5);
        } else {
            strcpy(text, src);
            n = kbd_insert(lpSKey + 0x4C, text, *(u16 *)(lpSKey + 0x2E), *(u16 *)(lpSKey + 0x3E));
            *(u16 *)(lpSKey + 0x2E) = *(u16 *)(lpSKey + 0x2E) + n;
            lpSKey[0x2D] = (*(u8 **)lpSKey)[0x10] & 0x7F;
            request_bank12_sound_by_event(1);
        }
    }
}
#else
/* Types the example phrase of the keyboard's phrase palette into the text. */
// sk_reibun_input: soft keyboard, input fixed phrase.
//! @bug sk_reibun_input hands the phrase pointer to strcpy without testing it for zero; File 2 tests it and sounds 5,
//! which shows the later code knew the pointer could be empty.
// File 1 only.
void sk_reibun_input(void) {
    char text[0x100];
    s32 n;

    if (((NetReibunRef *)lpSKey)->unkC != 0) {
        cmd_kakutei_all();
        strcpy(text, ((NetReibunRef *)lpSKey)->unkC->unkC);
        n = kbd_insert(lpSKey + 0x48, text, *(u16 *)(lpSKey + 0x2E), *(u16 *)(lpSKey + 0x3E));
        *(u16 *)(lpSKey + 0x2E) = *(u16 *)(lpSKey + 0x2E) + n;
        lpSKey[0x2D] = (*(u8 **)lpSKey)[0x10] & 0x7F;
        request_bank12_sound_by_event(1);
    }
}
#endif

extern s8 D_0062E673[];
extern s8 gLobbyCount[];
/* A marker beside a list line: set up, then each frame shown (drawn flag 1) while the watched page's chosen line
   (page[0]) is not this widget's line (w[3]), and hidden when it is; on page 6 also hidden for lines past the list's
   end.
   Both games. */
void show_unchosen_entry_marker(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);

    switch (w[4]) {
    case 0:
        w[4]++;
        switch ((u8)w[2]) {
        case 0:
        case 0xB:
        case 0x17:
        case 0x16:
        case 0x19:
            *(s32 *)(w + 0x34) = -0x1A;
            break;
        }
    case 1:
        if (D_0062E673[0] == 2) {
            w[4] = 2;
            w[5] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (page[0] == w[3]) {
                w[1] = 0;
            } else {
                w[1] = 1;
            }
            switch ((u8)w[2]) {
            case 6:
                if (w[3] >= *(u16 *)gLobbyCount) {
                    w[1] = 0;
                }
                break;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

s32 SoftKeyboard_alive_check(void);
void run_popup_menu_cursor();
extern f32 D_005D61A0[];
/* Opens the popup menu when the pad's 0x8000 button is pressed (and none is open, no keyboard, the page has items):
   allocates its two widgets, which run run_popup_menu_cursor, and sets flag 0x42C.
   Both games. */
void open_popup_menu_on_button(s8 *w) {
    u8 *list = select_popup_menu_items();
    u8 *arrow;

    if (w[BY_GAME(0x456, 0x45A)] != 0 && w[BY_GAME(NFU(0x962), 0x98A)] != 0 && SoftKeyboard_alive_check() == 0
        && ((NetFrontWork *)w)->eatFrames == 0
        && input_pressed(0x8000) != 0 && w[0x42C] == 0 && list[0] != 0) {
        arrow = allocate_first_free_overlay_callback();
        if (arrow != 0) {
            arrow[0] = 1;
            arrow[1] = 1;
            *(s16 *)(arrow + 0x22) = 3;
            *(void **)(arrow + 0xC) = run_popup_menu_cursor;
            *(s8 **)(arrow + 0x10) = w;
            arrow[2] = 0;
            *(s32 *)(arrow + 0x34) = -0x1A;
            arrow = allocate_first_free_overlay_callback();
            if (arrow != 0) {
                arrow[0] = 1;
                arrow[1] = 0;
                *(s16 *)(arrow + 0x22) = 4;
                *(void **)(arrow + 0xC) = run_popup_menu_cursor;
                *(s8 **)(arrow + 0x10) = w;
                arrow[2] = 1;
                *(s32 *)(arrow + 0x34) = -0x1A;
                w[0x42C] = 1;
                w[0x438] = 0;
                w[0x430] = 0;
                w[0x42F] = 0;
            }
        }
    }
}

/* Sets the avatar's action number to kind and starts that action's motion.
   File 1 only. */
void set_avatar_action(s8 *w, s32 kind) {
    w[0x54F] = kind;
    w[9] = 0;
    w[0xB] = 0;
    w[0xA] = 0;
    w[0x1F1] &= ~1;
    switch (kind) {
    case 0:
        change_avatar_anim_default((u8 *)w, 0x64);
        break;
    case 1:
        change_avatar_anim((u8 *)w, 0x65, 10.0f, 15.0f);
        break;
    case 2:
        change_avatar_anim((u8 *)w, 0x66, 10.0f, 15.0f);
        break;
    case 3:
        w[0x1F1] |= 1;
        change_avatar_anim((u8 *)w, 0x65, D_005D61A0[(u8)w[0xB98]], 15.0f);
        break;
    case 4:
        change_avatar_anim((u8 *)w, 0x85, 0.0f, 15.0f);
        break;
    case 5:
        change_avatar_anim((u8 *)w, 0x67, 10.0f, 15.0f);
        break;
    case 6:
    case 7:
        break;
    }
}

void set_screen_page_1();
void reset_frontend_phases_and_set_mode_two();
void FrontEnd_SetMode3();
void msgbox_task_notice();
void msgbox_task_yesno();
void set_screen_page_6();
void set_screen_page_7();
void func_00547D10();
#ifdef VERSION_F2
void MemberPage_Open();
void clear_overlay_callback_pool(void);
void UserSearch_OpenFromMenu();
void Mailbox_Open();
void ServerMessageBox_Run(s8 *w);
/* Carries out the popup menu's chosen item (byte 0x42D): the member page, user search, mailbox, a message box, a
   transaction or a screen change; a message box also sets flag 0x42C until it ends.
   File 2 only. */
void run_chosen_popup_item(s8 *w) {
    w[0x42C] = 0;
    switch (w[0x42D]) {
    case 2:
        MemberPage_Open();
        clear_overlay_callback_pool();
        break;
    case 1:
        reset_to_frontend_mode_11(w);
        break;
    case 3:
        UserSearch_OpenFromMenu(w);
        break;
    case 4:
        Mailbox_Open(w);
        break;
    case 5:
    case 10:
        w[0x42C] = 1;
        msgbox_task_notice(w);
        break;
    case 6:
        w[0x42C] = 1;
        msgbox_task_yesno(w);
        break;
    case 8:
        set_screen_page_6(w);
        break;
    case 9:
        set_screen_page_7(w);
        break;
    case 11:
        enter_screen_mode(2);
        break;
    case 12:
        w[0x42C] = 1;
        ServerMessageBox_Run(w);
        break;
    case 0:
    case 7:
        break;
    }
}
#else
/* Carries out the popup menu's chosen item (byte 0x42D): the member page, user search, mailbox, a message box, a
   transaction or a screen change; a message box also sets flag 0x42C until it ends.
   File 1 only. */
void run_chosen_popup_item(s8 *w) {
    w[0x42C] = 0;
    switch (w[0x42D]) {
    case 2:
        set_screen_page_1(w);
        break;
    case 1:
        reset_to_frontend_mode_11(w);
        break;
    case 3:
        reset_frontend_phases_and_set_mode_two(w);
        break;
    case 4:
        FrontEnd_SetMode3(w);
        break;
    case 5:
    case 10:
        w[0x42C] = 1;
        msgbox_task_notice(w);
        break;
    case 6:
        w[0x42C] = 1;
        msgbox_task_yesno(w);
        break;
    case 8:
        set_screen_page_6(w);
        break;
    case 9:
        set_screen_page_7(w);
        break;
    case 11:
        enter_screen_mode(2);
        break;
    case 12:
        w[0x42C] = 1;
        func_00547D10(w);
        break;
    case 0:
    case 7:
        break;
    }
}
#endif

/* A message that waits, takes a button and closes.
   Both games. */
void msgbox_task_notice(s8 *w) {
    switch (w[0x430]) {
    case 0:
        w[0x430]++;
        w[0x431] = 8;
        if (w[0x42D] == 5) {
            create_predefined_modal_text_callback(0x1F);
        } else {
            create_predefined_modal_text_callback(-0x76);
        }
        break;
    case 1:
        w[0x431]--;
        if (w[0x431] < 0) {
            w[0x430]++;
        }
        break;
    case 2:
        if (input_pressed(0x8000 | PAD_BACK) != 0) {
            w[0x430]++;
            w[0x431] = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        break;
    case 3:
        w[0x431]--;
        if (w[0x431] < 0) {
            clear_task_busy_flag((u8 *)w);
        }
        break;
    }
}

extern s32 D_005DF1A0[][2];
extern s8 D_0062E670[];
/* A marker beside a list widget: lights up and scrolls its shine until the page closes.
   File 1 only. */
void update_modal_choice_cursor(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);

    if (Widget_ChannelMatches((u8 *)w) != 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w[4]) {
    case 0:
        w[4]++;
        if ((u8)w[0x38] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF00FF00;
            *(s16 *)(w + 0x3A) = 1;
        }
    case 1:
        w[4]++;
        w[1] = 1;
    case 2:
        *(s16 *)(w + 0x26) = D_005DF1A0[w[3]][page[0]];
        *(s16 *)(w + 0x28) = 0x112;
        if ((u8)w[0x38] != 0) {
            *(s16 *)(w + 0x42) = 0;
            *(s16 *)(w + 0x44) = 0x40;
            *(s16 *)(w + 0x46) = 0x40;
            *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
            *(s16 *)(w + 0x40) &= 0x3F;
        }
        if (D_0062E670[0] != 0) {
            release_overlay_callback_record(w);
        }
        break;
    }
}

/* The fewest of the n players' three flags set against the entry that mode picks, at most 3.
   Both games. */
s8 classify_member_field(u8 *w, u8 *limits, s8 n, s8 mode) {
    u8 slot[0xD0];
    s8 least = 3;
    s32 i = 0;
    u16 *limit;
    s8 count;
    s32 j;

    limit = (u16 *)(slot + 0x3C) + mode % 16;
    for (; i < n; w += 0x3A8, i++) {
        memset(slot, 0, 0xD0);
        memcpy(slot, w + 0x29C, 0xD0);
        count = 0;
        for (j = 0; j < 3; j++) {
            if (((s8 *)limits)[j + BY_GAME(0xD80, 0x258)] <= *limit) {
                count = j + 1;
            }
        }
        if (least > count) {
            least = count;
        }
    }
    return least;
}

extern s8 D_0062E65F[];
extern s16 D_005D6320[];
extern void *D_005DDFF0[];
extern void *D_005DE030[][2];

/* Draws the popup menu's list of items, the chosen one highlighted, and item n's two lines of help.
   Both games. */
void draw_popup_menu_and_help(u8 n) {
    s32 i;
    u8 *list;
    s32 item;

    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    list = select_popup_menu_items();
    for (i = 0; i < list[0]; i++) {
        item = list[1 + i];
        if (D_0062E65F[0] == i) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        draw_lobby_text(0x68, D_005D6320[i], 2, D_005DDFF0[item]);
    }
    ui_draw_set_color(0x15);
    item = list[1 + n];
    draw_lobby_text(0x68, 0x150, 2, D_005DE030[item][0]);
    draw_lobby_text(0x68, 0x166, 2, D_005DE030[item][1]);
}

typedef struct {
    s8 *start;      /* 0x0 */
    u32 flags;      /* 0x4 */
    u8 color;       /* 0x8 */
    u8 size;        /* 0x9 */
    u8 lines;       /* 0xA */
    u8 len;         /* 0xB */
} NetTextSeg;
extern NetTextSeg D_0064AD00[];
void read_markup_tags(NetTextSeg *);

/* Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free segment.
   Both games. */

extern u8 D_005DE560[];
extern f32 D_005DE570[];
extern u8 D_0064AA00[];

/* Draws the parsed segments (up to 30): applies each one's layout flags (alignment, size, colour, line breaks), then the text.
   Both games. */
void draw_text_segments(s32 n, f32 sizeArg, f32 lineArg) {
    NetTextSeg *seg;
    s32 i;
    s32 bit;
    u32 flags;
    s32 size;

    if (gNetTextDraw.end != 2) {
        size = sizeArg;
        seg = D_0064AD00;
        for (i = 0; i < 30; seg++, i++) {
            if (seg->len == 0 && seg->flags == 0) {
                break;
            }
            flags = seg->flags;
            for (bit = 0; bit < 16; bit++) {
                if (seg->flags & 2) {
                    gNetTextDraw.unk18 = seg->size;
                }
                if (flags & 1) {
                    flags >>= 1;
                    switch (bit) {
                    case -1:
                        break;
                    case 0:
                        switch (gNetTextDraw.unk26) {
                        case 5:
                            gNetTextDraw.x = gNetTextDraw.curX + (198.0f - (f32)((s32)((u32)gNetTextDraw.count >> 1) * 10) * D_005DE570[gNetTextDraw.unk18]);
                            break;
                        case 6:
                            gNetTextDraw.x = gNetTextDraw.curX;
                            break;
                        case 7:
                            gNetTextDraw.x = gNetTextDraw.curX + (396.0f - gNetTextDraw.count * (20.0f * D_005DE570[gNetTextDraw.unk18] / 2.0f));
                            break;
                        }
                        break;
                    case 3:
                        gNetTextDraw.x = gNetTextDraw.curX;
                        if (!lineArg) {
                            gNetTextDraw.y += 24.0f * D_005DE570[gNetTextDraw.unk18];
                        } else {
                            gNetTextDraw.y += lineArg;
                        }
                        break;
                    case 4:
                        gNetTextDraw.unk26 = 5;
                        gNetTextDraw.x = gNetTextDraw.curX + (198.0f - 10.0f * (s32)((u32)gNetTextDraw.count >> 1) * D_005DE570[gNetTextDraw.unk18]);
                        break;
                    case 5:
                        gNetTextDraw.unk26 = 6;
                        gNetTextDraw.x = gNetTextDraw.curX;
                        break;
                    case 6:
                        gNetTextDraw.unk26 = 7;
                        gNetTextDraw.x = gNetTextDraw.curX + (396.0f - gNetTextDraw.count * (20.0f * D_005DE570[gNetTextDraw.unk18] / 2.0f));
                        break;
                    case 7:
                        return;
                    case 1:
                        gNetTextDraw.unk18 = seg->size;
                        break;
                    case 2:
                    case 9:
                        ui_draw_set_color(D_005DE560[seg->color]);
                        break;
                    case 8:
                        gNetTextDraw.x = gNetTextDraw.curX;
                        gNetTextDraw.y += seg->lines * (24.0f * D_005DE570[gNetTextDraw.unk18]);
                        break;
                    }
                } else {
                    flags >>= 1;
                    if (flags == 0) {
                        break;
                    }
                }
            }
            if (seg->len != 0 && seg->start != 0) {
                memset(D_0064AA00, 0, 0x300);
                memcpy(D_0064AA00, seg->start, seg->len);
                D_0064AA00[seg->len] = 0;
                if (!sizeArg) {
                    ui_draw_set_size(20.0f * D_005DE570[gNetTextDraw.unk18]);
                } else {
                    ui_draw_set_size(size);
                }
                draw_lobby_text(gNetTextDraw.x, gNetTextDraw.y, gNetTextDraw.unk8, D_0064AA00);
                gNetTextDraw.x += seg->len * (20.0f * D_005DE570[gNetTextDraw.unk18] / 2.0f);
            }
        }
    }
}

#ifdef VERSION_F2
u8 D_005D4220[15][16] = {
    { 3, 11, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 4, 12, 11, 6, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 7, 2, 5, 10, 12, 11, 6, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 3, 11, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 7, 8, 9, 5, 10, 11, 6, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 7, 2, 5, 10, 12, 11, 6, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
    { 3, 11, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0 },
};
#else
extern u8 D_005D4220[15][16];
#endif

#ifdef VERSION_F2
u8 D_005D4310[16][15] = {
    { 2, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 3, 12, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 6, 2, 5, 10, 12, 6, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 2, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 6, 8, 9, 5, 10, 6, 7, 7, 7, 7, 7, 7, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 6, 2, 5, 10, 12, 6, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 2, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
#else
extern u8 D_005D4310[16][15];
#endif

#ifdef VERSION_F2
extern void *D_005DBD90[];             /* the ID and handle windows' text items, by window kind */
extern char **D_005DCDE8[], **D_005DCD80[], **D_005DCDEC[];
extern char f2_D_005F1268[];
extern char D_005FFF42[];
#endif
#ifdef VERSION_F2
/* Draws the windows for choosing and confirming the player's ID and handle name (File 1's
   draw_id_and_handle_windows, with the chosen row at the selection's byte 7 and the windows of kinds 3, 5 and 8
   moved by -0x1A): their rows of text ("ID:", "HN:", and the text for an empty one), then the status line.
   File 2 only. */
void draw_id_and_handle_windowsF2(NetWidget *w) {
    char buf[80];
    s8 *sel;
    ConfigList *rec;
    s32 i;
    DrawItem *e;
    s32 c;
    s32 x;

    switch (w->step) {
    case 0:
        w->step++;
        if ((u16)w->pic == 0x25) {
            w->colour = 0xFF000000;
        }
        switch (w->channel) {
        case 5:
        case 8:
        case 3:
            w->unk34 = -0x1A;
            w->unk30 = 0;
            break;
        default:
            w->unk30 = 1;
            break;
        }
    case 1:
        if ((*(volatile s8 *)gModalCloseId) == 0x4C) {
            w->step++;
            w->unk5[0] = 0;
            /* match: the answer is read again here because it is volatile (declared as File 1's file does) */
            if ((*(volatile s8 *)gModalCloseId) != -1) {
                (*(volatile s8 *)D_0062E66E) = 0;
            }
            return;
        } else if (w->unk3 != 0) {
            for (e = (DrawItem *)D_005DBD90[w->channel];; e++) {
                ui_draw_set_size(e->size);
                ui_draw_set_color(e->color);
                draw_lobby_text(e->x, e->y, 2, e->ptr);
                if (e->end != 0) {
                    break;
                }
            }
            sel = (s8 *)&gLobbySelection;
            rec = &gLoginUsers;
            switch (w->channel) {
            case 9:
                w->drawn = 0;
                ui_draw_set_size(0x14);
                for (i = 0; i < 3; i++) {
                    c = sel[7] == i ? 0xF : 0xE;
                    ui_draw_set_color((s16)c);
                    draw_lobby_text(0xA0, i * 0x38 + 0x5E, 2, *D_005DCDE8[0]);
                    ui_draw_set_color(0x10);
                    if (rec->ids[i][0] == 0) {
                        draw_lobby_text(0xC8, i * 0x38 + 0x5E, 2, *D_005DCD80[0]);
                    } else {
                        draw_lobby_text(0xC8, i * 0x38 + 0x5E, 2, rec->ids[i]);
                    }
                    ui_draw_set_color((s16)c);
                    draw_lobby_text(0x118, i * 0x38 + 0x5E, 2, *D_005DCDEC[0]);
                    ui_draw_set_color(0x11);
                    if (rec->names[i][0] == 0) {
                        draw_lobby_text(0x140, i * 0x38 + 0x5E, 2, *D_005DCD80[0]);
                    } else {
                        draw_lobby_text(0x140, i * 0x38 + 0x5E, 2, rec->names[i]);
                    }
                }
                break;
            case 1:
                ui_draw_set_size(0x14);
                ui_draw_set_color(0);
                Text_WidenToDoubleByte(rec->ids[sel[7]], buf);
                draw_lobby_text(0xC5, 0x5E, 2, buf);
                ui_draw_set_color(0x11);
                draw_lobby_text(0xC5, 0x86, 2, rec->names[sel[7]]);
                break;
            case 2:
                ui_draw_set_size(0x14);
                ui_draw_set_color(0);
                Text_WidenToDoubleByte(rec->ids[sel[7]], buf);
                draw_lobby_text(0xC5, 0x5E, 2, buf);
                ui_draw_set_color(0x11);
                Text_WidenToDoubleByte(rec->names[sel[7]], buf);
                draw_lobby_text(0xC5, 0x86, 2, buf);
                break;
            case 3:
                ui_draw_set_color(0);
                draw_lobby_text(0xC0, 0x90, 2, rec->names[sel[7]]);
                break;
            case 7:
                ui_draw_set_color(0);
                draw_lobby_text(0xC0, 0x90, 2, rec->names[sel[7]]);
                break;
            case 8:
                ui_draw_set_color(e[1].color);
                ui_draw_set_size(e[1].size);
                sprintf(buf, f2_D_005F1268, e[1].ptr, D_005FFF42);
                x = 0x140 - (s32)((u32)strlen(buf) >> 1) * 0x14 / 2;
                draw_lobby_text(x, 0xD3, 2, e[1].ptr);
                x += e[1].size / 2 * 0xB;
                ui_draw_set_color(0x12);
                draw_lobby_text(x, 0xD3, 2, D_005FFF42);
                break;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        return;
    }
}
#endif
