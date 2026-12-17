/* BOTH GAMES | online > lobby > menus > online_front_end_small.c */
/* NETWK.BIN: short functions of the online front end. */
#include "common.h"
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
#define lpSKey D_0023C050
typedef struct { s16 unk0; u8 unk2[2]; f32 unk4[3]; f32 unk10; } NetArea;
struct NetCamSpot;
typedef struct { u8 unk0[4]; struct NetCamSpot *unk4; f32 *unk8; NetArea *unkC; } NetAreaList;
extern NetAreaList *D_0062EAF8[];
#define NULL 0
extern s32 D_003065F4[];

extern s8 D_0062E64A[];
extern s8 D_0062E64B[];
void func_00540500();
void func_005407F0(u8 *o);
int func_00541270();
int reset_to_frontend_mode_11();
int snap_submodule_init_0x337d40();
extern s32 D_0062DCD0[];
extern s32 D_0062EB70[];
extern s32 D_0062EB74[];
extern s8 D_0062EBA8[];
/* match: volatile makes func_00552880 reload the progress after each use, as the original does. */
extern volatile f32 D_0062EB9C[];

void *memset(void *, s32, u32);
void *memcpy(void *, const void *, u32);
extern u8 D_008B90A0[];
extern s8 D_0023C290;
extern s8 D_0023C0BC;
extern u8 D_008B5440[];
extern u8 D_0035E270[], tmp_friend_data[], Friend_data[];
extern s32 D_005D6080[];
void SoftKeyboard_exit(void);
void func_00540820(NetFrontWork *w);
#ifdef VERSION_F2
void Lobby_StepEnterLevels(NetF2Work *w);
#endif
void set_second_font_color(s32);
void set_font_glyph_sizes(s32, s32);
s32 Net_fade_execute(s16, s32, s16);
s8 Net_fade_check(void);
s32 read_profile_blob_signed_mode_byte(void);
extern u8 *D_0062EAFC[];
extern s8 D_0062EBA8[], D_0062E66E[], D_0062E66D[];
#ifdef VERSION_F2
extern s8 D_0062E237[];
#endif
extern u8 D_005DB040[][24];
extern u8 D_0062DCE8[], D_006294A2[], D_0064AF90[];
extern u8 D_00301D60[];
extern u8 *D_0023C050;
void dispatch_eight_lobby_avatar_action_modes(u8 *);
void set_avatar_action(s8 *, s32);
void func_00547650(s8 *);
void load_lobby_sound_bank(s32);
void hk_get_key_state(u8 *);
void stop_stream_channel(s32);
void func_0055EC90(void *);

char *strcpy(char *, const char *);
void FlushCache(s32);
extern s8 D_0062E230[], D_0062E23E[];
extern u8 D_0062E7F8[];
extern s8 D_0023C0C8;
extern s32 D_003065DC[], D_003065F4[];
extern s32 D_0062DCD8[], D_0062DCE0[];
extern u8 D_0062DCEA[];
void cnLBS_Get_ServerMessage(void *);
void clear_overlay_callback_pool(void);
void release_audio_channel_zero_adapter(void);
void func_0034AAE0(void);
void func_005749A0(s32);
void func_00560F90(s32);
void ui_sound_play_a(s32 id, s32 a1);
s32 ui_sound_is_idle(void);
s32 load_lobby_dictionary_into_workspace(void);
void func_0059A740(s32, s32);
void cnLBS_Init_LobbyBgProcess(void);
void cnLBS_Init_LobbyBgBurstProcess(void);
s32 rescache_lookup_current(s32);
void admit_texture_palette_residency(s32, s32 *);
void flSetRenderState(s32, s32);
typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;

#define F(T, p, o) (*(T *)((u8 *)(p) + (o)))
void flCalcTransSI(void *, void *);
typedef struct { f32 x, y, z; } VEC3;
s32 find_nearby_interaction_trigger(u8 *);
void Avatar_SetMotion(u8 *, u16, f32, f32);
void activate_actor_animation_track_banks(u8 *);
s32 animation_event_crosses_frame(u8 *, s32, f32, f32);

extern s16 gLobbyDialogGrow[];
#ifndef VERSION_F2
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
void Avatar_HoldAction(void);

typedef struct { f32 x, y, z; } NetCamVec;
extern NetCamVec D_00306338[], D_00306344[];
typedef struct MenuTask { s8 active; s8 unk1; u8 pad2[0xA]; void (*fn)(struct MenuTask *); u8 pad10[0x1C]; s32 unk2C; u8 pad30[4]; s32 unk34; u8 pad38[BY_GAME(0x14, 0x1C)]; } MenuTask;
extern MenuTask D_00639AF0[];
char D_005ED800[] = "data/rom/netwk/biodic.dic";
extern u8 D_0063ADF0[][0x1F44];
extern s8 D_0062E230[], D_0062E681[], D_0062E776[];
s32 sprintf(char *, const char *, ...);
s32 gfx_decode_image_dispatch(char *, s32, s32, s32);
void release_char_motion_record(void *);
void flCompact(void);
s32 query_stream_channel(s32, s32);
void start_ADXT_archive_member(s32, s32, s32);
typedef struct { char from[8]; char x[0x14]; char msg[0x100]; u8 a, b, c, d; } ChatMsg;
void cnLBS_Get_ChatMessage(ChatMsg *);
void func_005A81D0(char *, char *, char *, s32, s32, s32, s32);

extern u8 D_006397AC[], D_006397AD[], D_006397BE[];
extern s8 D_0062E230[], D_0062EB91[], D_0062E776[], D_0062E688[];
extern u8 D_0062DA00[], D_0062BED0[], PlazaInfo[];
void cnLBS_Get_RecvMessage(void *, void *, void *);
void cnetGet_Room_LastRecvNumber(u16 *);
s32 func_005599A0(u16, void *);
s32 func_0055A090(u16, void *);
s32 func_0055A980(u16, void *);
s32 func_0055A700(u16, void *);
s32 cnLBS_Get_LobbyStatus(u16, void *);

extern s8 D_0062E230[], D_0062E681[], D_0062E689[], D_0062E23F[], D_0062EBA9[];
extern u8 D_0062E682[], D_0062E684[];
extern s32 D_0062EB70[], D_0062EB74[];
void cnLBS_Get_MatchEntryJoinUser(u16, void *, void *);
typedef struct { s32 kind; s32 val; } ChatBinHead;
typedef struct { u8 head[8]; ChatBinHead h; u8 rest[0x300]; } ChatBin;
void cnLBS_Get_ChatBinary(ChatBin *);
void func_005B30A0(ChatBin *);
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

void func_00542BF0(s32, s32, s8, void *);
typedef struct { s8 end; s8 size; s8 color; s8 c; s16 x; s16 y; void *ptr; } DrawItem;
typedef struct { u8 pad0; s8 unk1; s8 unk2; char name[0x41]; s32 key; } LbEntry;

void func_00540080(void) {
    memset(D_008B90A0, 0, BY_GAME(0x9C, 0xA4));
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

void set_top_menu_state_4(void) {
    D_0062E64B[0] = 0;
    D_0062E64A[0] = 4;
}

extern s8 D_0062E64B[], D_0062E230[];
void func_005BB800(void);
s32 lobby_resolve_step_wrapper(void);
void arm_screen_state1_mode7(void);
void invoke_overlay_callbacks(void);

void func_005400D0(void) {
    s8 *w = D_0062E230;
    s32 r;

    switch (D_0062E64B[0]) {
    case 0:
        func_005BB800();
        w[0x41B]++;
        break;
    case 1:
        r = lobby_resolve_step_wrapper();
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
extern s8 D_0062E230[];
void func_00542DD0(void);
void set_palette_entry_opaque(s32);
void init_lobby_avatar_workspace(void);
void draw_status_sprite_three_passes(void);
void func_00540240(void);
void reset_net_session_state(void);
void clr_eft_work(void);
void register_unique_render_callback_up(void (*)(void));
void draw_overlay_pool_and_avatars(void);
void func_00553450(void);
void func_0059A980(void);
void func_00542E90(void);
void cpn_GetCNData(void);
void func_005BC9E0(void);

void func_00540190(void) {
    *(u8 *)&D_00306590 = 0;
    memset(D_0062E230, 0, 0xB8B4);
    func_00542DD0();
    set_palette_entry_opaque(0);
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    draw_status_sprite_three_passes();
    func_00540240();
    reset_net_session_state();
    clr_eft_work();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    func_00553450();
    func_0059A980();
    func_00542E90();
    cpn_GetCNData();
    func_005BC9E0();
}

void func_005404A0(void) {
    func_00540500();
}

extern s32 D_0031E814[];
s32 func_00558210(s32);
s32 func_005429B0();
void func_00542B70();
s32 func_005423E0();
void invoke_overlay_callbacks(void);
void run_camera_debug_controls(void);
void lobby_menu_state_dispatch();
void func_005407D0();
void func_005AB620();
void gate_dir3_frontend_dispatch();
void dispatch_joined_room_modes();
void func_005BF710();
void run_game_start_screen();
void func_00540CC0();
void dispatch_handoff_frontend();
void func_00542F40(NetFrontWork *w);
void connect_flow_router();
void run_member_notice();
void enter_lobby_levels();
void func_005407E0();
void service_auto_room_flow();
void open_system_menu_on_function_key();
s32 func_00542890();
void clear_task_busy_flag();
void run_menu_task_if_active();

#ifdef VERSION_F2
void PlazaList_RunStep(s32 w);
void lobby_page_dispatcher(u8 *w);
s32 DownloadDialog_Run(u8 *w);
s32 NoticeDialog_Run(u8 *w);
void tick_minute_flag(u8 *w);
void FriendTimers_CountDown(void);
#endif

/* The online front end's frame: waits on the network (func_005429B0), runs the screen's task (w->unk0) or, while a
   dialog is up (unk42C), the dialog's, and counts down the message timer. */
void func_00540500(void) {
    NetFrontWork *w = (NetFrontWork *)D_0062E230;

    if (func_00558210(D_0031E814[0]) != 0) {
        w->unk53C = 0xE10;
    }
    if (func_005429B0(w) == 0) {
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
            run_camera_debug_controls();
        } else {
#endif
            w->unk962 = 0;
            if (w->unk42C == 0) {
                switch (w->unk0) {
                case 0:
                    lobby_menu_state_dispatch(w);
                    break;
                case 1:
#ifdef VERSION_F2
                    PlazaList_RunStep((s32)w);
#else
                    func_005407D0(w);
#endif
                    break;
                case 2:
                    func_005AB620(w);
                    break;
                case 3:
                    gate_dir3_frontend_dispatch(w);
                    break;
                case 4:
                    dispatch_joined_room_modes(w);
                    break;
                case 10:
                    func_005BF710(w);
                    break;
                case 5:
                    run_game_start_screen(w);
                    break;
                case 7:
                    func_00540CC0(w);
                    break;
#ifdef VERSION_F2
                case 12:
                    lobby_page_dispatcher((u8 *)w);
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
                    connect_flow_router(w);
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
                run_camera_debug_controls();
#endif
                open_system_menu_on_function_key(w);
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
                    if (func_00542890(w) != 0) {
                        clear_task_busy_flag(w);
                        invoke_overlay_callbacks();
                    } else {
                        run_menu_task_if_active(w);
                        invoke_overlay_callbacks();
                    }
                    break;
                default:
                    run_menu_task_if_active(w);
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

void func_005407B0(u8 *o) {
    o[0] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    SoftKeyboard_exit();
}

void func_005407D0(u8 *o) {
    func_005407F0(o);
}

void func_005407E0(void) {
    func_00541270();
}

void func_005407F0(u8 *o) {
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

extern s8 D_0062E23F[];
extern s8 D_0062E240[];
extern s8 D_0062E241[];
extern s8 D_0062E242[];
extern u8 D_0062E65B[];
extern s8 D_008B90A3[];
void init_auto_frontend_mode12(void);
void func_005AB490(void);
void ui_sound_play_a(s32, s32);

extern u16 D_0062DCBA[];
extern u8 D_0062E7F8[];
s32 func_005597A0(u16 *count);
s32 cnLBS_Get_PlazaStatus(u16 n, void *status);
s32 func_005599A0(u16, void *);

/* The plaza list's reply: on success reads the count and each plaza's status and name into D_0062DA00 (0x15C bytes
   each); on failure keeps the server's message. */
extern u8 ClassInfo_by39[], D_0062DCBC[], D_0062DCC0[];
extern s8 D_008B90A3[];
void clear_lobby_avatar_slots(void);
void func_0034AA60(void);
void func_005596D0();
void func_00540AD0();
void func_005409C0();
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_PlazaEntry();
void timeout_counter_reset();
s32 timeout_counter_tick();
void net_action_if_link_ready(s32);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The plaza list's task: clears the plaza info, asks for the list (func_005409C0) and then enters the plaza the
   floor order gives (func_00540AD0). */
void func_00540820(NetFrontWork *w) {
    s32 i;

    switch (w->unkF) {
    case 0:
        clear_lobby_avatar_slots();
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        ClassInfo_by39[0] = 0;
        D_0062DCBC[0] = 0;
        D_0062DCC0[0] = 0;
        memset(D_0062DA00, 0, 2 * sizeof(NetPlazaInfo));
        for (i = 1; i >= 0; i--) {
            ((NetPlazaInfo *)D_0062DA00)[i].unkE = 0;
        }
        w->unkF++;
        func_0034AA60();
        net_action_if_link_ready(0x3D);
        break;
    case 1:
        timeout_counter_reset();
        w->unk42B = 3;
        func_005596D0(0, 3, func_005409C0);
        w->unkF++;
        break;
    case 2:
        timeout_counter_tick();
        break;
    case 3:
        if (D_008B90A3[0] == 0) {
            ClassInfo_by39[0] = 1;
        } else {
            ClassInfo_by39[0] = 2;
        }
        w->unkF++;
        timeout_counter_reset();
        w->unk42B = 1;
        cnLBS_PlazaEntry((u16)cnLbc_CheckInFloorOrder(0), func_00540AD0);
        break;
    case 4:
        timeout_counter_tick();
        break;
    }
}

void func_005409C0(NetResult res) {
    s32 i;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            func_005597A0(D_0062DCBA);
            for (i = 0; i < D_0062DCBA[0]; i++) {
                u8 *e = D_0062DA00 + i * 0x15C;

                *(u16 *)e = i + 1;
                cnLBS_Get_PlazaStatus(i + 1, e + 0xE);
                func_005599A0(i + 1, e + 2);
            }
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 3;
            D_0062E240[0] = 0;
        } else {
            D_0062E23F[0] = 3;
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_00540AD0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 1) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            if (D_008B90A3[0] == 0) {
                init_auto_frontend_mode12();
            } else {
                func_005AB490();
            }
            ui_sound_play_a(0, 0xA);
        } else {
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            D_0062E242[0] = 0;
        }
    }
}

void screen_obj_init_kind7(u8 *o) {
    o[0] = 7;
    o[1] = 0;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

void func_00540CB0(void) {
    reset_to_frontend_mode_11();
}

extern char D_0068C4A0[], D_005ED4F0[];
char *strcpy(char *, const char *);
s32 memcmp(const void *, const void *, u32);
void cnLBS_RegistPersonalData();
void create_modal_for_tagged_text(u8 kind, void *arg);
void func_00540CB0(void);
#ifdef VERSION_F2
void PlazaScreen_Open(void);
#endif
void func_00540F30();
int func_00540FA0();
void ui_sound_play_b(s32, s32);
void configure_stream_channel_level_ramp(s32, s32, s32);
s32 ui_sound_is_idle(void);
void clear_overlay_callback_pool(void);
void ui_sound_play_a(s32, s32);
s32 input_pressed(s32);
void timeout_counter_reset();
s32 timeout_counter_tick();

/* The personal data screen: saves a copy of the data, runs its steps (func_00540FA0) and, if the data changed, sends
   it to the server; then shows message 0x14 for up to 300 frames. */
void func_00540CC0(NetFrontWork *w) {
    w->unk964 = 1;
    switch (w->unkE) {
    case 0:
        w->unkE++;
        ui_sound_play_b(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 8);
        break;
    case 1:
        if (ui_sound_is_idle() != 0) {
            w->unkE++;
            clear_overlay_callback_pool();
#ifdef VERSION_F2
            D_0062E237[0] = 0;
#endif
            D_0064A810 = D_008B59E0;
            memset(D_0068C4A0, 0, 0x100);
            strcpy(D_0068C4A0, D_005ED4F0);
            w->unk963 = 0;
        }
        break;
    case 2:
        switch (func_00540FA0(w)) {
        case 0:
            break;
        case 1:
        case -1:
            w->unkE++;
            ui_sound_play_b(0, 1);
            break;
        }
        break;
    case 3:
        if (memcmp(&D_0064A810, &D_008B59E0, sizeof(NetPersonalData)) != 0) {
            timeout_counter_reset();
            w->unkE++;
            cnLBS_RegistPersonalData(&D_008B59E0, func_00540F30);
        } else {
            w->unkE = 8;
        }
        break;
    case 4:
        timeout_counter_tick();
        break;
    case 5:
        w->unkE++;
        clear_overlay_callback_pool();
        w->unk16 = 0;
        create_modal_for_tagged_text(0x14, w->unk5C8);
        ui_sound_play_a(0, 0xA);
        break;
    case 6:
        if (w->unk16++ >= 0x12C || (w->unk16 >= 0x1E && input_pressed(0x30) != 0)) {
            w->unkE++;
            ui_sound_play_b(0, 0xA);
        }
        break;
    case 7:
        if (ui_sound_is_idle() != 0) {
            w->unkE++;
            clear_overlay_callback_pool();
        }
        break;
    case 8:
#ifdef VERSION_F2
        PlazaScreen_Open();
#else
        func_00540CB0();
#endif
        break;
    }
}

void func_00540F30(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            D_0062E23E[0] = 8;
        } else {
            D_0062E23E[0]++;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

int func_00541050();
int func_00541080();
int func_005410D0();
int func_00541130();
int func_00541180();
int func_005411F0();
int func_00541210();
/* Runs the step byte 0x963 of o selects. */
int func_00540FA0(u8 *o) {
    switch (*(s8 *)(o + BY_GAME(0x963, 0x98B))) {
    case 0:
        return func_00541050(o);
    case 1:
        return func_00541080(o);
    case 2:
        return func_005410D0(o);
    case 3:
        return func_00541130(o);
    case 4:
        return func_00541180(o);
    case 5:
        return func_005411F0(o);
    case 6:
        return func_00541210(o);
    }
    return 0;
}

s32 func_00541050(u8 *w) {
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    w[BY_GAME(0x456, 0x45A)] = 0;
    D_0023C0BC = 0;
    w[BY_GAME(0x449, 0x44D)] = 1;
    return 0;
}

s32 func_00541080(u8 *w) {
    clear_overlay_callback_pool();
    func_0034AAE0();
    release_audio_channel_zero_adapter();
#ifdef VERSION_F2
    ((s8 *)w)[0x447] = 0;
#endif
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    return 0;
}

s32 func_005410D0(u8 *w) {
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    D_0023C0C8 = 0;
    FlushCache(0);
    func_005749A0(D_003065DC[0] + 0x2FF000);
    func_00560F90(1);
    ui_sound_play_a(0, 0xA);
    return 0;
}

s32 func_00541130(u8 *w) {
    if (ui_sound_is_idle() == 0) {
        return 0;
    }
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    return 0;
}

s32 func_005615F0(void);
void func_00561350(void);
void set_active_font_control_word_a0(s32);

#ifdef VERSION_F2
void LobbyPage_RequestReload(void);
void screen_gfx_reset(void);   /* File 2's own routine here, not func_00561350 */
s32 func_00541180(NetFrontWork *w) {
    switch (func_005615F0()) {
    case 0:
        break;
    case 1:
    case -1:
        screen_gfx_reset();
        w->unk963++;
        break;
    case -0x64:
    default:
        LobbyPage_RequestReload();
        screen_gfx_reset();
        w->unk963++;
        break;
    }
    return 0;
}
#else
s32 func_00541180(NetFrontWork *w) {
    switch (func_005615F0()) {
    case 0:
        break;
    case 1:
    case -1:
        func_00561350();
        set_active_font_control_word_a0(1);
        w->unk963++;
        break;
    }
    return 0;
}
#endif

s32 func_005411F0(u8 *w) {
    ((s8 *)w)[BY_GAME(0x963, 0x98B)]++;
    return 0;
}

s32 func_00541210(u8 *w) {
    s32 r;

    w[BY_GAME(0x963, 0x98B)] = 0;
    w[BY_GAME(0x456, 0x45A)] = 1;
    w[BY_GAME(0x449, 0x44D)] = 0;
    r = load_lobby_dictionary_into_workspace();
    if (r != 0) {
        func_0059A740(D_003065F4[0] + BY_GAME(0x47640, 0x32100), r);
    } else {
        func_0059A740(0, 0);
    }
    return 1;
}

void func_00541340();
void func_00541380(u8 *w);
void func_005414B0();
void func_00541560();
void func_00541750();
void func_00541B30();
void load_lobby_scene_files();
void init_auto_frontend_mode13();
/* Runs the step byte 0xe of o selects. */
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
        func_00541750(o);
        break;
    case 7:
        func_00541B30(o);
        break;
    }
}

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

void ui_sound_play_b(s32, s32);
void configure_stream_channel_level_ramp(s32, s32, s32);
void stop_three_stream_channels(void);

void func_00541ED0(u8 *w);
void screen_obj_init_kind7(u8 *o);
void func_005C10D0(u8 *w);
void *memset(void *, int, unsigned int);
void func_00541380(u8 *w);
void func_00542DD0(void);
void enable_special_black_overlay_pass(void);
void func_0054F080(s32, s32, void *);
s32 func_00541D60(u8 *w);
void ui_sound_play_a(s32, s32);
void clear_overlay_callback_pool(void);

/* The front end's top menu: step 0 opens its four-entry list (at 0x8D0); step 1 waits for func_00541D60 and goes to
   screen 2 or 6, func_005C10D0 or screen_obj_init_kind7 by the entry chosen (0x8D6). */
void func_00541380(u8 *w) {
    switch ((s8)w[0xF]) {
    case 0:
        clear_overlay_callback_pool();
        memset(w + 0x8D0, 0, 0x20);
        ((s8 *)w)[0xF]++;
        func_00541ED0(w);
        func_0054F080(3, 1, w + 0x8D6);
        enable_special_black_overlay_pass();
        w[0x456] = 1;
        w[0x450] = 1;
        func_00542DD0();
        ui_sound_play_a(0, 1);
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
                func_005C10D0(w);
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

void func_005414B0(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        ui_sound_play_b(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 8);
        w->unkF++;
        w->unk16 = 0x10;
        break;
    case 1:
        if (--w->unk16 < 0) {
            w->unkE = 3;
            w->unkF = 0;
            stop_three_stream_channels();
            func_0034AAE0();
            clear_overlay_callback_pool();
        }
        break;
    }
}

extern u8 D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
void release_audio_channel_zero_adapter(void);
s32 CharSelect_Step(void);
void initialize_eight_character_selection_ui_and_sixty_sprite_records(void);
void func_005D4A10(s32);
s32 func_005D4A70(void);
void load_named_assets_pair(void);
u8 LobbyDialog_GetGrow(void);
s8 func_0034B0C0(u8);
void func_0034AA60(void);
void func_0034AAE0(void);
s32 resolve_session_profile_blob_workspace(void);
void choose_session_variant_avoiding_previous_choices_candidate(s32);
void bind_avatar_aux_record(u8 *, s32);
void net_action_if_link_ready(s32);

/* A front end screen's task: opens CharSelect_Step's dialog; when it is accepted, remembers the room's settings and
   goes on through func_005D4A70's, when refused, leaves for screen 1. */
void func_00541560(NetFrontWork *w) {
    s32 r;

    switch (w->unkF) {
    case 0:
        w->unk456 = 1;
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->unkF++;
        func_0034AAE0();
        release_audio_channel_zero_adapter();
        D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
        w->unk10 = 0;
        initialize_eight_character_selection_ui_and_sixty_sprite_records();
        ui_sound_play_a(0, 1);
        break;
    case 1:
        r = CharSelect_Step();
        if (r != 0) {
            if (r < 0) {
                w->unkF = 5;
                w->unk10 = 0;
                w->unk16 = 8;
            } else {
                w->unkF++;
                w->unk10 = 0;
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
        func_005D4A10(0);
        w->unkF++;
        break;
    case 3:
        if (func_005D4A70() != 0) {
            ui_sound_play_b(0, 1);
            w->unkF++;
            w->unk456 = 0;
        }
        break;
    case 4:
        load_named_assets_pair();
        bind_avatar_aux_record((u8 *)w, w->unk6);
        w->unkE = 4;
        w->unkF = 0;
        break;
    case 5:
        if (--w->unk16 < 0) {
            w->unkE = 1;
            w->unkF = 0;
            load_named_assets_pair();
            func_0034AA60();
            net_action_if_link_ready(0x3D);
            w->unk456 = 0;
        }
        break;
    }
}

extern u8 D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
void request_bank12_sound_by_event(s32);
void stop_three_stream_channels(void);
void create_modal_with_choice_cursor(s32, void *);
void release_audio_channel_zero_adapter(void);
void func_005D4A10(s32);
s32 func_005D4A70(void);
void load_named_assets_pair(void);
u8 LobbyDialog_GetGrow(void);
s8 func_0034B0C0(u8);
void func_0034AA60(void);
void func_0034AAE0(void);
s32 resolve_session_profile_blob_workspace(void);
void choose_session_variant_avoiding_previous_choices_candidate(s32);
void bind_avatar_aux_record(u8 *, s32);
void ui_sound_play_b(s32, s32);
void ui_sound_play_a(s32, s32);
void clear_overlay_callback_pool(void);
s32 input_pressed(s32);

/* A front end screen's task: asks yes or no (message -0x61); yes goes back to the room's settings and on through
   func_005D4A70, no and cancel leave for the first screen. */
void func_00541B30(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        func_0034AA60();
        release_audio_channel_zero_adapter();
        w->unkF++;
        w->unk43C = 0;
        create_modal_with_choice_cursor(-0x61, &w->unk43C);
        w->unk456 = 1;
        break;
    case 1:
        if (input_pressed(0xC000C) != 0) {
            request_bank12_sound_by_event(0);
            w->unk43C ^= 1;
        } else if (input_pressed(0x20) != 0) {
            request_bank12_sound_by_event(1);
            if (w->unk43C == 0) {
                w->unkF = 2;
                ui_sound_play_b(0, 1);
            } else {
                w->unkF = 3;
            }
        } else if (input_pressed(0x10) != 0) {
            w->unkF = 3;
            request_bank12_sound_by_event(2);
        }
        break;
    case 2:
        func_0034AAE0();
        D_002F88B8[0] = w->unkC;
        D_002F88BC[0] = w->unk8;
        w->unk9 = 0;
        choose_session_variant_avoiding_previous_choices_candidate(resolve_session_profile_blob_workspace());
        w->unk6 = D_002F88B6[0];
        D_002F88B6[0] = LobbyDialog_GetGrow();
        D_002F88B3[0] = func_0034B0C0(LobbyDialog_GetGrow());
        stop_three_stream_channels();
        clear_overlay_callback_pool();
        bind_avatar_aux_record((u8 *)w, w->unk6);
        w->unk456 = 1;
        w->unk439 = 0;
        w->unkF = 4;
        break;
    case 3:
        w->unk439 = 0;
        w->unkE = 0;
        w->unkF = 0;
        w->unk10 = 0;
        break;
    case 4:
        ui_sound_play_a(0, 1);
        func_005D4A10(1);
        w->unkF++;
        break;
    case 5:
        if (func_005D4A70() != 0) {
            ui_sound_play_b(0, 1);
            w->unk456 = 0;
            w->unkF++;
        }
        break;
    case 6:
        load_named_assets_pair();
        bind_avatar_aux_record((u8 *)w, w->unk6);
        w->unkE = 4;
        w->unkF = 0;
        break;
    }
}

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

s32 func_00541D90(u8 *w, NetTopList *m) {
    switch (m->step) {
    case 0:
        w[0x962] = 1;
        if (cursor_nav_byte((u8 *)&m->cursor, 3, 2) == 0) {
            if (input_pressed(0x20) != 0) {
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
                input_pressed(0x10);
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
   w->unk8D0, then the frame and its task. Gives up when the widgets run out. */
void func_00541ED0(u8 *w) {
    NetWidget *o;
    s32 i;

    for (i = 0; i < 4; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = 0x11;
        o->unk26 = 0xC0;
        o->unk28 = D_0023B3F0[i];
    }
    for (i = 0; i < 4; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = 0x10;
        o->unk3 = i;
        o->unk26 = 0xC0;
        o->unk28 = D_0023B3F0[i];
        o->unk10 = ((NetFrontWork *)w)->unk8D0;
        o->unkC = (void *)func_00542140;
        o->unk2 = 1;
    }
    for (i = 0; i < 4; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = 0x19;
        o->unk3 = i;
        o->unk26 = 0xC0;
        o->unk28 = D_0023B3F0[i];
        o->unk10 = ((NetFrontWork *)w)->unk8D0;
        o->unkC = (void *)func_00542140;
        o->unk2 = 0;
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 5;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 0;
    o->unkC = (void *)func_00542070;
}

void func_00542070(void) {
    s32 i;
    s8 *w = D_0062E230;

    ui_draw_set_size(0x18);
    for (i = 0; i < 4; i++) {
        if (i == w[0x8D6]) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        func_00542BF0(0x140 - D_23B3F8[i] * 0xC / 2, D_23B400[i], 0, D_005D60E0[i]);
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

void func_005421F0(u8 *w) {
    WidgetDef *d;

    for (d = D_005D60F0; d->kind >= 0; d++) {
        u8 *obj = alloc_menu_widget_obj(d);

        if (obj == 0) {
            return;
        }
        *(u8 **)(obj + 0x10) = w + 0x8D0;
    }
    spawn_menu_widgets_from_table(0x21, 1, w + 0x8D7, *(s8 *)(w + 0x51E));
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
   read_first_selection_entry_signed_byte gives (at most 99) and the caption D_005DE2D8. */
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
    func_00542BF0(0xF8 - (s32)strlen(buf) * 9 / 2, 0x11F, 0, buf);
    count = (s8)read_first_selection_entry_signed_byte(id);
    if (count != 0) {
        if ((s8)count > 99) {
            count = 99;
        }
        ui_draw_set_color(0);
        ui_draw_set_size(0x10);
        sprintf(buf, D_005ED638, (s8)count);
        func_00542BF0(0x60, 0x100, 0, buf);
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x12);
    func_00542BF0(0x95, 0x17C, 0, D_005DE2D8[0][0]);
}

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
   counts 300 frames down on screen in seconds and moves the dialog on. */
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
        func_00542BF0(0x1F2, 0x4C, 2, buf);
        break;
    }
}

void func_005426D0(u8 *w) {
    switch (w[0xB88F]) {
    case 0:
        if (input_pressed(0x20) != 0) {
            w[0xB88F]++;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0xB894) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        ui_draw_set_color(4);
        ui_draw_set_size(0x14);
        func_00542BF0(0xD2, 0x160, 2, *D_005DE1F4[0]);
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

void func_00542800(u8 *w) {
    w[0xB57C] = 0;
    w[0xB88E] = 0;
    w[0xB88F] = 0;
    w[0xB896] = 0;
    w[0xB892] = 0;
}

void func_00542840(u8 *w) {
    memset(w + BY_GAME(0x457, 0x45B), 0, 3);
    w[BY_GAME(0x451, 0x455)] = 0;
    w[BY_GAME(0x961, 0x989)] = 0;
    w[0x42B] = 0;
    cnLBS_Init_LobbyBgProcess();
    cnLBS_Init_LobbyBgBurstProcess();
}

typedef struct { u8 unk0[BY_GAME(0x94F, 0x977)]; u8 unk94F; s32 unk950; s32 unk954; s32 unk958; } NetFrontTimer;

void start_game_start_screen(void);
void open_member_notice_screen(u8 *w, s32 mode);
void route_directory_errors(u8 *w, s32 kind);
void enter_room_leave_flow(void);
void init_auto_room_exit(void);

/* Runs whichever screen overlays the front end; 1 while one does. */
#ifdef VERSION_F2
/* File 2 has a screen more (2) and screen 14 for File 1's 13. */
void start_game_start_screen(void);
void open_member_notice_screen(u8 *w, s32 arg);
void PlazaMenu_Return(u8 *w, s32 kind);
void route_directory_errors(u8 *w, s32 kind);
void enter_room_leave_flow(void);
void RoomEntry_Restart(u8 *w, s32 kind);
s32 func_00542890(u8 *w) {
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
                route_directory_errors(w, 1);
                return 1;
            }
            if ((s8)w[0x45D] == 1) {
                route_directory_errors(w, 2);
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
s32 func_00542890(u8 *w) {
    if ((s8)w[0x456] != 0) {
        if ((s8)w[0x451] != 0) {
            start_game_start_screen();
            return 1;
        }
        if ((s8)w[0x961] == 1) {
            open_member_notice_screen(w, 0);
            return 1;
        }
        if ((s8)w[0x961] == 2) {
            open_member_notice_screen(w, 1);
            return 1;
        }
        switch ((s8)w[0]) {
        case 3:
            if ((s8)w[0x458] == 1) {
                route_directory_errors(w, 1);
                return 1;
            }
            if ((s8)w[0x459] == 1) {
                route_directory_errors(w, 2);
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
void func_005BE050(s32 *);

/* Counts down the screen's two timers while it waits on the network: leaves for another screen mode (returning 1)
   once one runs out, the connection drops or D_0023C0BC asks; before the request is sent (unk456), only flags
   D_0023C0BC. */
s32 func_005429B0(NetFrontWork *w) {
    w->unk53C--;
    if (w->unk0 != 6) {
        if ((s8)w->unk456 != 0) {
            if (D_0062DCD0[0] != 0 || D_0062DCE8[0] != 0) {
                func_005BE050(&w->unk540);
            }
#ifdef VERSION_F2
            if (w->unk544 != 0 && --w->unk540 < 0) {
#else
            if (--w->unk540 < 0) {
#endif
                enter_screen_mode(3);
                return 1;
            }
            if (CpInetGetStatus() != 0 || *(u8 *)&D_0023C0BC != 0) {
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
            if (*(u8 *)&D_0023C0BC == 0) {
                if (D_0062DCD0[0] != 0 || D_0062DCE8[0] != 0) {
                    func_005BE050(&w->unk540);
                }
                if (w->unk53C < 0) {
                    D_0023C0BC = 1;
#ifndef VERSION_F2
                } else if (--w->unk540 < 0) {
                    D_0023C0BC = 1;
#endif
                } else if (w->unk546 == 1 || w->unk546 == 2) {
                    D_0023C0BC = 1;
                } else if (CpInetGetStatus() != 0) {
                    D_0023C0BC = 1;
#ifdef VERSION_F2
                } else if (w->unk544 != 0 && --w->unk540 < 0) {
                    D_0023C0BC = 1;
#endif
                }
            }
        }
    }
    return 0;
}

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
void draw_default_font_text(char *);

#ifdef VERSION_F2
/* File 2 has a fourth alignment. */
void func_1B7130(char *s);
void func_00542BF0(s32 x, s32 y, s8 align, void *s) {
    switch ((u8)align) {
    case 0:
        set_active_font_draw_order_second_entry(-0x22);
        set_active_font_control_word_a0(1);
        break;
    case 1:
        set_active_font_draw_order_second_entry(-0x12);
        set_active_font_control_word_a0(1);
        break;
    case 2:
        set_active_font_draw_order_second_entry(-2);
        set_active_font_control_word_a0(1);
        break;
    case 3:
        set_active_font_draw_order_second_entry(-0x1E);
        set_active_font_control_word_a0(1);
        break;
    }
    set_active_font_cursor_xy_second_entry(x, y);
    func_1B7130((char *)s);
}
#else
void func_00542BF0(s32 x, s32 y, s8 align, void *s) {
    switch ((u8)align) {
    case 0:
        set_active_font_draw_order_second_entry(-0x22);
        set_active_font_control_word_a0(1);
        break;
    case 1:
        set_active_font_draw_order_second_entry(-0x12);
        set_active_font_control_word_a0(1);
        break;
    case 2:
        set_active_font_draw_order_second_entry(-2);
        set_active_font_control_word_a0(1);
        break;
    }
    set_active_font_cursor_xy_second_entry(x, y);
    draw_default_font_text((char *)s);
}
#endif

void func_00542CB0(s32 x, s32 y, u8 align, char *s) {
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
    draw_default_font_text(s);
}

void ui_draw_set_color(s16 i) {
    set_second_font_color(D_005D6080[i]);
}

void ui_draw_set_size(s32 a) {
    set_font_glyph_sizes(a, a);
}

void ui_sound_play_a(s32 id, s32 a1) {
    Net_fade_execute(id, a1, 0);
}

void ui_sound_play_b(s32 id, s32 a1) {
    Net_fade_execute(id, a1, 1);
}

s32 ui_sound_is_idle(void) {
    return !Net_fade_check();
}

void func_00542DD0(void) {
    snap_submodule_init_0x337d40();
}

void func_00542E30(void) {
    memcpy(D_0035E270, tmp_friend_data, 0x960);
}

void func_00542E50(void) {
    memcpy(Friend_data, tmp_friend_data, 0x960);
}

void func_00542E70(void) {
    memcpy(tmp_friend_data, Friend_data, 0x960);
}

void func_00542E90(void) {
    memset(D_008B5440, 0, 0x5A0);
}

s32 func_00542EB0(char (*tbl)[0x30], const char *name) {
    s32 i;

    for (i = 0; i < 30; i++) {
        if (tbl[i][0] == 0) {
            strcpy(tbl[i], name);
            return 0;
        }
    }
    return 1;
}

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
void func_00542BF0(s32, s32, s8, void *);

/* Screen 15: two arrows, a list over w->unk8D0 and a frame, with the screen's text; func_005431D0 finishes it and
   keeps the choice in D_008B90A3. */
void func_00542F40(NetFrontWork *w) {
    NetWidget *o;
    s32 i;

    switch (w->unkE) {
    case 0:
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->unkE++;
        for (i = 0; i < 2; i++) {
            o = (NetWidget *)allocate_first_free_overlay_callback();
            if (o == NULL) {
                return;
            }
            o->unk0 = 1;
            o->unk1 = 1;
            o->unk22 = 0x23;
            o->unk26 = i * 0x160 + 0x80;
            o->unk28 = 0xA0;
            o->unk24 |= (u16)(i == 0 ? 0 : 0x4000);
        }
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = 0x1E;
        o->unk10 = w->unk8D0;
        o->unkC = (void *)func_00542F10;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = 0x1D;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = 5;
        break;
    case 1:
        if (func_005431D0(w) == 1) {
            w->unk0 = 1;
            w->unkE = 0;
            w->unkF = 0;
#ifdef VERSION_F2
            ClassInfo_by39[0] = 0;
            D_0062DCBC[0] = 0;
            D_0062DCC0[0] = 0;
            D_008B90A3[0] = ((s8 *)w->unk8D0)[7];
#else
            D_008B90A3[0] = ((s8 *)w->unk8D0)[6];
#endif
        }
        break;
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    func_00542BF0(0x10E, 0x6AD, 2, D_005ED648);
    ui_draw_set_size(0x10);
    func_00542BF0(0xE8, 0x88, 2, D_005ED658);
    func_00542BF0(0x168, 0xC0, 2, D_005ED660);
    func_00542BF0(0x198, 0xD0, 2, D_005ED670);
    func_00542BF0(0x158, 0xE8, 2, D_005ED678);
    func_00542BF0(0x198, 0xF8, 2, D_005ED670);
    func_00542BF0(0x122, 0x118, 2, D_005ED688);
    ui_draw_set_size(0x14);
    func_00542BF0(0x78, 0x138, 2, D_005ED690);
    func_00542BF0(0x78, 0x14E, 2, D_005ED6B0);
    func_00542BF0(0x78, 0x164, 2, D_005ED6D0);
}

s32 func_005431D0(u8 *w) {
    NetSubMenu *m = (NetSubMenu *)(w + BY_GAME(0x8D0, 0x8F8));

    switch (m->state) {
    case 0:
        if (cursor_nav_byte(&m->cursor, 1, 3) == 0) {
            if (input_pressed(0x20) != 0) {
                m->state = 1;
                m->unk18 = 2;
            } else {
                input_pressed(0x10);
            }
        }
        break;
    case 1:
        return 1;
    }
    return 0;
}

void func_00543260(void) {
    s32 tex = rescache_lookup_current(0x4100);

    admit_texture_palette_residency(1, &tex);
    flSetRenderState(4, tex);
}

void func_005432A0(void) {
}

/* Keeps the lobby's system menu shut for 4 frames, so the button press that closed the keyboard does not open it too
   (it "eats" the press; Capcom's name, from Monster Hunter's lobby). SoftKeyboard_exit calls it. */
void Lb_eat_to_eat(void) {
    ((NetFrontWork *)D_0062E230)->eatFrames = 4;
}

s8 func_005432C0(void) {
    return read_profile_blob_signed_mode_byte();
}

extern u8 D_0062DCEA[];

/* Moves the cursor of a list of entries 0 to max with the pad (axis 0 and 2: up and down, else left and right; the
   key codes of D_0062DCEA too): axis 0 and 1 wrap, 2 and 3 stop at the ends. 1 when it moved (sound 0). */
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
    if (input_pressed(back) != 0 || D_0062DCEA[0] == backKey) {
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
    if (input_pressed(forward) != 0 || D_0062DCEA[0] == forwardKey) {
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

/* cursor_nav_byte for a halfword cursor. */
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
    if (input_pressed(back) != 0 || D_0062DCEA[0] == backKey) {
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
    if (input_pressed(forward) != 0 || D_0062DCEA[0] == forwardKey) {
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
extern u8 D_0062DCEB[];
s32 test_requested_held_menu_input_mask();
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);

/* match: the locals are declared in the order the registers want (found by search), the repeat counter is read into a u16 local
   (the original masks it), and the two step blocks follow the key tests in the order forward, back. */
/* cursor_nav_byte with auto repeat: a fresh press waits 0x14 frames, a held one steps every 10 (D_0023C038 counts
   the up and down axis, D_0023C03A the other). */
s32 func_00543610(s8 *cursor, s8 max, s32 which) {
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
    if (input_pressed(back) != 0 || D_0062DCEA[0] == backKey) {
        *rep = 0x14;
        goto stepBack;
    }
    if (input_pressed(forward) != 0 || D_0062DCEA[0] == forwardKey) {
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

s32 func_00543840(s8 *cursor, s8 max, s32 which) {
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
    if (input_pressed(back) != 0 || D_0062DCEA[0] == backKey || (D_0062DCEA[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
        *rep = 0x14;
        goto stepBack;
    }
    if (input_pressed(forward) != 0 || D_0062DCEA[0] == forwardKey || D_0062DCEA[0] == 0x2B) {
        *rep = 0x14;
        goto stepForward;
    }
    if ((t = *rep) != 0) {
        *rep = t - 1;
        return 0;
    }
    if (test_requested_held_menu_input_mask(back) != 0 || D_0062DCE8[0] == backKey
        || (D_0062DCE8[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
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

extern u16 D_0023C040;
s32 test_requested_held_menu_input_mask();
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);

/* Moves a cursor through a list of count entries that shows lines at a time (top is the first shown, row the cursor
   among them), with the up and down pad bits and auto repeat. 1 when it moved. File 2's version takes a fifth
   argument: below 2 the cursor wraps round from one end of the list to the other, from 2 on it stops at the ends. */
#ifdef VERSION_F2
s32 func_00543AC0(s8 *top, u8 *row, u8 count, s32 lines, s32 mode) {
    s32 last;
    s32 n;

    if (input_pressed(0x10001) != 0) {
        D_0023C040 = 0x14;
        goto up;
    }
    if (input_pressed(0x20002) != 0) {
        D_0023C040 = 0x14;
        goto down;
    }
    if (D_0023C040 != 0) {
        D_0023C040--;
        return 0;
    }
    if (test_requested_held_menu_input_mask(0x10001) != 0) {
        D_0023C040 = 5;
        goto up;
    }
    if (test_requested_held_menu_input_mask(0x20002) != 0) {
        D_0023C040 = 5;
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
s32 func_00543AC0(s8 *top, u8 *row, s32 count, s32 lines) {
    s32 last;

    if (input_pressed(0x10001) != 0) {
        D_0023C040 = 0x14;
        goto up;
    }
    if (input_pressed(0x20002) != 0) {
        D_0023C040 = 0x14;
        goto down;
    }
    if (D_0023C040 != 0) {
        D_0023C040--;
        return 0;
    }
    if (test_requested_held_menu_input_mask(0x10001) != 0) {
        D_0023C040 = 5;
        goto up;
    }
    if (test_requested_held_menu_input_mask(0x20002) != 0) {
        D_0023C040 = 5;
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

s32 input_pressed_L(void) {
    if ((D_0062DCE0[0] | D_0062DCD8[0]) & 0x20 || D_0062DCEA[0] == 0x28) {
        return 1;
    }
    return 0;
}

s32 input_pressed_R(void) {
    if (((D_0062DCE0[0] & 0xF000F) | D_0062DCD8[0]) & 0x10 || D_0062DCEA[0] == 0x29) {
        return 1;
    }
    return 0;
}

extern s32 D_0062DCD8[], D_0062DCE0[];
extern u8 D_0062DCEA[];

/* 1 when one of the pad bits in mask was pressed, or the keyboard key that stands for the first of them. */
s32 input_pressed(s32 mask) {
    if (((D_0062DCE0[0] & 0xF000F) | D_0062DCD8[0]) & mask) {
        return 1;
    }
    if (mask & 0x20) {
        if (D_0062DCEA[0] == 0x28) {
            return 1;
        }
    } else if (mask & 0x10) {
        if (D_0062DCEA[0] == 0x29) {
            return 1;
        }
    } else if (mask & 0x40004) {
        if (D_0062DCEA[0] == 0x50) {
            return 1;
        }
    } else if (mask & 0x80008) {
        if (D_0062DCEA[0] == 0x4F) {
            return 1;
        }
    } else if (mask & 0x10001) {
        if (D_0062DCEA[0] == 0x52) {
            return 1;
        }
    } else if (mask & 0x20002) {
        if (D_0062DCEA[0] == 0x51) {
            return 1;
        }
    } else if (mask & 0x800) {
        if (D_0062DCEA[0] == 0x4E) {
            return 1;
        }
    } else if (mask & 0x400) {
        if (D_0062DCEA[0] == 0x4B) {
            return 1;
        }
    } else if (mask & 0x80) {
        if (D_0062DCEA[0] == 0x4D) {
            return 1;
        }
    } else if (mask & 0x40) {
        if (D_0062DCEA[0] == 0x4A) {
            return 1;
        }
    } else if (mask & 0x8000) {
        if (D_0062DCEA[0] == 0x3A) {
            return 1;
        }
    } else if (mask & 0x100) {
        if (D_0062DCEA[0] == 0x3B) {
            return 1;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in online/lobby/menus/menu_input_f2.c. */
s32 test_requested_held_menu_input_mask(s32 arg0) {
    return (D_0062DCD0[0] & arg0) != 0;
}

extern s32 D_0062DCD8[];
extern u8 D_0062DCEA[];

/* 1 when a typed key is a character: not a control key (below 4), not a function or editing key, or on the pad's
   0x200. */
s32 test_text_entry_key_edge(void) {
    u8 key;

    if (D_0062DCD8[0] & 0x200) {
        return 1;
    }
    key = D_0062DCEA[0];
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

void clear_lobby_avatar_slots(void) {
    s32 i;
    u8 *p = (u8 *)D_003065F4[0];

    for (i = 0; i < 8; i++) {
        memset(p, 0, 0x10E0);
        p[3] = i;
        p[0xB98] = i;
        p += 0x10E0;
    }
}

u8 *Avatar_Get(s32);
void init_lobby_avatar(u8 *, u8, s32);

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
    *(s32 *)(o + 0x34) = D_003065F4[0] + 0x8700 + kind * 0x1468;
    o[0x30] = kind;
    if (o[0xB98] == D_0062E23C[0]) {
        set_object_pad(o, slot);
    }
}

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
void func_00549F50(f32 *, f32 *, f32 *, s32);
s32 disabled_feature_query_zero(s32);
void disabled_positioned_debug_text_sink(s32 a, s32 line, const char *fmt, ...);
void publish_avatar_scale_and_root();
void func_005471F0();

/* Runs the lobby's up to 8 characters: moves each, lets the walls push it back (not while step 7 of act 1), and
   prints its position while the debug flag 0x76 is on. */
void update_lobby_avatars(void) {
    s32 i;
    DrawObjFull *o;
    f32 pos[4];

    for (i = 0, o = (DrawObjFull *)D_003065F4[0]; i < 8; i++, o = (DrawObjFull *)((u8 *)o + 0x10E0)) {
        if (o->active != 0) {
            copy_mapped_input_to_actor(o);
            Avatar_StickToButtons(o);
            dispatch_avatar_init_or_action((u8 *)o);
            if (o->act[0] != 1 || o->unk54F != 7) {
                func_00549F50(o->unk38, o->unk44, pos, D_003065F4[0] + 0x14A40);
                *(NetPos *)o->unk38 = *(NetPos *)pos;
            }
            if (disabled_feature_query_zero(0) != 0 && disabled_feature_query_zero(0x76) != 0) {
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x14, D_005ED6F0, o->unk38[0]);
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x15, D_005ED6F0, o->unk38[1]);
                disabled_positioned_debug_text_sink(0x2F, i * 4 + 0x16, D_005ED6F0, o->unk38[2]);
            }
            publish_avatar_scale_and_root(o);
            func_005471F0(o);
        }
    }
}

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
void place_or_walk_avatar_to_entry_position_and_face_camera();
/* Runs the step byte 0x54f of o selects. */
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
        place_or_walk_avatar_to_entry_position_and_face_camera(o);
        break;
    }
}

void run_avatar_idle_action(u8 *o) {
    if (select_avatar_interaction(o) == 0 && select_avatar_half_turn(o) == 0 && select_avatar_walk_action(o, 0) == 0 && select_avatar_turn_action(o) == 0) {
        rotate_avatar_heading(o);
    }
}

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

void run_avatar_turn_action(u8 *o) {
    if (select_avatar_interaction(o) == 0 && select_avatar_half_turn(o) == 0 && select_avatar_walk_action(o, 0) == 0) {
        if (!(F(s32, o, 0xF80) & 0xC)) {
            set_avatar_action((s8 *)o, 0);
        }
        rotate_avatar_heading(o);
    }
}

void change_avatar_anim(u8 *, s32, f32, f32);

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

void run_avatar_direction_action(u8 *o) {
    if (select_avatar_walk_action(o, 0) == 0) {
        if (!(F(s32, o, 0xF80) & 0xF000F)) {
            set_avatar_action((s8 *)o, 0);
        }
        rotate_avatar_heading(o);
    }
}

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

s32 select_avatar_turn_action(u8 *o) {
    if (*(s32 *)(o + 0xF80) & 0xC) {
        set_avatar_action((s8 *)o, 3);
        return 1;
    }
    return 0;
}

s32 select_avatar_half_turn(u8 *o) {
    if (F(s32, o, 0xF80) & 2 && F(s32, o, 0xF78) & 0x10) {
        set_avatar_action((s8 *)o, 4);
        return 1;
    }
    return 0;
}

s32 select_avatar_interaction(u8 *o) {
    if ((F(s32, o, 0xF78) & 0x20) && find_nearby_interaction_trigger(o) != 0) {
        set_avatar_action((s8 *)o, 6);
        return 1;
    }
    return 0;
}

/* the distance between a and b in the horizontal plane (y ignored) */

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

/* the distance between a and b in the horizontal plane (y ignored) */
f32 distance_between_points_ignoring_y(f32 *a, f32 *b) {
    VEC3 v;

    v.x = b[0] - a[0];
    v.y = b[1] - a[1];
    v.z = b[2] - a[2];
    /* match: y is cleared through the array view; as v.y the compiler would keep &v.y in a register for both stores. */
    ((s32 *)&v)[1] = 0;
    return flvecCalcLength(&v.x);
}

void rotate_avatar_heading(u8 *o) {
    s32 b = F(s32, o, 0xF80);

    if (b & 8) {
        F(s16, o, 0x92) -= 0x222;
    } else if (b & 4) {
        F(s16, o, 0x92) += 0x222;
    }
}

void change_avatar_anim_default(u8 *o, s32 mot) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        Avatar_SetMotion(o, mot, 0.0f, 15.0f);
        activate_actor_animation_track_banks(o);
    }
}

void change_avatar_anim(u8 *o, s32 mot, f32 a, f32 b) {
    if (F(u16, o, 0x1F2) != mot) {
        o[0xB9B] = 0;
        o[0xB9D] = 0;
        Avatar_SetMotion(o, mot, a, b);
        activate_actor_animation_track_banks(o);
    }
}

void dispatch_avatar_animation_frame_events_and_thresholds(u8 *);
void build_rotated_actor_displacement(DrawObjFull *);
s32 advance_avatar_tracks(u8 *, f32);
void commit_avatar_displacement(DrawObjFull *o);

void update_avatar_anim_and_motion(u8 *w) {
    if (w[0xB9B] != 0) {
        w[0xB9D] = 1;
    }
    dispatch_avatar_animation_frame_events_and_thresholds(w);
    if (w[0xB9D] == 0 || w[0xB9B] == 0) {
        advance_avatar_tracks(w, *(f32 *)(w + 0xBA8));
    }
    if (*(s8 *)(w + 0x1F1) & 1) {
        *(s32 *)(w + 0x4E4) = 0;
        *(s32 *)(w + 0x4E8) = 0;
        *(s32 *)(w + 0x4EC) = 0;
    }
    build_rotated_actor_displacement((DrawObjFull *)w);
    commit_avatar_displacement((DrawObjFull *)w);
}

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

/* The same code as GAME.BIN's build_rotated_actor_displacement_candidate_0062CA30: moves the lobby character by its root travel turned into the world. */
void build_rotated_actor_displacement(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)m);
    if (!(o->unk54A & 8)) {
        flmatMakeScale(s, o->unkB4[0], 1.0f, o->unkB4[2]);
        flmatMul2(m, s);
    }
    o->unk54A &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->unkF0;
    v[1] *= o->unkF0;
    v[2] *= o->unkF0;
    o->unk38[0] += v[0];
    o->unk38[1] += v[1];
    o->unk38[2] += v[2];
}

void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);

/* Moves the lobby character by its pending moves: unkD8 turned by its rotation and unkE4 as it is; then rebuilds
   its matrix and its forward vector (unkA8). */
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
    func_00340210(o->unk90, o->unk92, o->unk94, w);
    flvecApplyMat33(d, o->unkD8, w);
    o->unk38[0] += d[0] + o->unkE4[0];
    o->unk38[1] += d[1] + o->unkE4[1];
    o->unk38[2] += d[2] + o->unkE4[2];
    o->unkD8[0] = o->unkD8[1] = o->unkD8[2] = 0.0f;
    o->unkE4[0] = o->unkE4[1] = o->unkE4[2] = 0.0f;
    w[12] = o->unk38[0];
    w[13] = o->unk38[1];
    w[14] = o->unk38[2];
}

/* The same code as consume_model_root_translation_delta, other symbols. */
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

/* The same code as GAME.BIN's copy_track_specific_model_node_transforms_to_secondary_bank_candidate (charmot.c, built -O4,p). */
#pragma push
#pragma optimization_level 4
void copy_track_node_transforms(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->unk0;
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

/* The same code as advance_animation_track_frame_and_boundary_flags, other symbols. */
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

void func_00192BD0(void *anim, u16 layer, f32 frame);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, AnimRoot *root);
u8 blend_actor_animation_track_and_root_motion_candidate_00545810(DrawObjFull *o, u16 layer);

static inline f32 Value(f32 x) {
    return x;
}

/* The same code as GAME.BIN's advance_actor_animation_track_and_extract_motion_candidate: steps layer's motion by speed and, on layer 0, adds the root's travel. */
s32 advance_avatar_anim_track(DrawObjFull *o, u16 layer, f32 speed) {
    ObjAnim **m;
    ObjLayer *l;
    f32 prev;
    Vec3f tmp;
    s32 r;

    l = &((struct { u8 pad[0x1E4]; ObjLayer l[4]; } *)o)->l[layer];
    m = (ObjAnim **)o->model;

    if (D_00306590.unkC) {
        speed *= 2.0f;
    }
    prev = l->start;
    r = advance_anim_track_frame(l, speed);
    if (r >= 2 && layer == 0) {
        if (l->start != 0.0f) {
            func_00192BD0((*m)->anim, layer, l->start);
            flCalcTransVelocity(prev, l->unk4, &tmp.x, (*m)->root);
            flCalcTransVelocity(l->unk8, l->start, R(o), (*m)->root);
            R(o)[0] += tmp.x;
            R(o)[1] += Value(tmp.y);
            R(o)[2] += Value(tmp.z);
            *(Vec3f *)&R(o)[9] = (*m)->root->delta;
            (*m)->root->delta.x = 0.0f;
            (*m)->root->delta.y = 0.0f;
            (*m)->root->delta.z = 0.0f;
            blend_actor_animation_track_and_root_motion_candidate_00545810(o, layer);
            return r;
        }
        R(o)[9] = 0.0f;
        R(o)[10] = 0.0f;
        R(o)[11] = 0.0f;
    }
    func_00192BD0((*m)->anim, layer, l->start);
    if (layer == 0) {
        consume_model_root_translation_delta(o, *m);
    }
    blend_actor_animation_track_and_root_motion_candidate_00545810(o, layer);
    return r;
}

s32 advance_avatar_tracks(u8 *w, f32 speed) {
    s8 i;

    for (i = 1; i < w[0x524]; i++) {
        advance_avatar_anim_track((DrawObjFull *)w, i, speed);
    }
    return (s8)advance_avatar_anim_track((DrawObjFull *)w, 0, speed);
}

void activate_actor_animation_track_banks(u8 *o) {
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

/* The same code as GAME.BIN's animation_event_crosses_frame_candidate_00543460: whether layer's motion passes frame in this step. */
s32 animation_event_crosses_frame(u8 *o, s32 layer, f32 frame, f32 speed) {
    NetMotLayer *l = (NetMotLayer *)(o + (u8)layer * 0x20 + 0x1E4);

    if (l->flags & 0x10) {
        return 0;
    }
    if (D_00306590.unkC == 1) {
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

void emit_avatar_step_event(s32 n, u8 *o) {
    if (animation_event_crosses_frame(o, 1, n, F(f32, o, 0xBA8)) != 0) {
        request_bank12_random_actor_sound(o);
    }
}

void forward_avatar_event(s32 a0, u8 *a1) {
    if (gLobbyDialogGrow[0] != 1 && gLobbyDialogGrow[0] != 3) {
        request_bank12_actor_sound(a0, a1 + 8);
    }
}

f32 flArcTan2(f32 y, f32 x);
extern f32 D_00239CE4;

/* The same code as func_00340140, other symbols. */
u16 func_005469A0(const f32 *a, const f32 *b) {
    f32 x = b[0] - a[0];
    f32 z = b[2] - a[2];

    if (z == 0.0f) {
        z = D_00239CE4;
    }
    return flConvertRtoS(flArcTan2(x, z));
}

void request_avatar_event_debounce(s32 a) {
    u8 *p = D_0062EAFC[0];
    if (p != NULL) {
        p[5] = 1;
        *(s32 *)(p + 0x10) = a;
    }
}

void create_avatar_event_debounce_cb(void) {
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

void run_menu_task_if_active(u8 *o) {
    if (((s8 *)o)[0x438]) {
        func_00547650((s8 *)o);
    }
}

u8 *select_system_menu_definition(void);
void draw_system_menu_and_help(u8);
s32 cursor_nav_byte(u8 *, s32, s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void release_overlay_callback_record(void *);
extern s16 D_005D6300[];

/* The name list's cursor widget (w->unk10 the front work): steps 1 and 2 let it move over the page's names
   (select_system_menu_definition: their count, then each name's value), circle confirms, cross or 0x8000 leaves; arrows
   (w->unk2 set) follow the cursor until the list is chosen. */
void namelist_widget_update(NetWidget *w) {
    NetFrontWork *f = (NetFrontWork *)w->unk10;

    if (f->unk42C == 0) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->unk4) {
    case 0:
        w->unk4++;
        break;
    case 1:
        w->unk4++;
        if (w->unk2 != 0) {
            w->unk4 = 0xA;
            w->unk1 = 1;
            w->unk26 = 0x60;
            w->unk28 = D_005D6300[(s8)f->unk42F];
        } else {
            w->unk1 = 1;
        }
        break;
    case 2:
        draw_system_menu_and_help(f->unk42F);
        if (cursor_nav_byte(&f->unk42F, (u8)(select_system_menu_definition()[0] - 1), 2) == 0) {
            if (input_pressed(0x20) != 0) {
                w->unk4++;
                request_bank12_sound_by_event(1);
            } else if (input_pressed(0x10) != 0 || input_pressed(0x8000) != 0) {
                f->unk438 = 1;
                w->unk4 = 4;
                f->unk42D = 7;
                request_bank12_sound_by_event(2);
            }
        }
        break;
    case 3:
        draw_system_menu_and_help(f->unk42F);
        f->unk438 = 1;
        {
            u8 *list = select_system_menu_definition();

            f->unk42D = list[(s8)f->unk42F + 1];
        }
        w->unk4++;
        break;
    case 4:
        release_overlay_callback_record(w);
        break;
    case 10:
        w->unk28 = D_005D6300[(s8)f->unk42F];
        if ((s8)f->unk438 != 0) {
            w->unk4 = 0xB;
        }
        break;
    case 11:
        w->unk4 = 4;
        break;
    }
}

void clear_task_busy_flag(u8 *o) {
    o[0x42C] = 0;
}

#ifdef VERSION_F2
extern u8 D_0023C0C0;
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
u8 *select_system_menu_definition(void) {
    if (D_0023C0C0 > 1) {
        return D_005D4220[D_0062E230[0]];
    }
    return D_005D4310[D_0062E230[0]];
}
#else
u8 *select_system_menu_definition(void) {
    u8 *r;

    if (D_0062E230[0] == 2) {
        if (D_0062E23E[0] == 5) {
            r = D_005D62E8;
        } else {
            r = D_005D6200[D_0062E230[0]];
        }
    } else {
        r = D_005D6200[D_0062E230[0]];
    }
    return r;
}
#endif

extern char **D_005DE244[];

/* A message box widget: shows its message (at 0xA57C or 0x4BF4 of the work, else create_predefined_modal_text_callback), waits 16 frames,
   then for button 0x8010 (sound 2), and closes 8 frames later. */
typedef struct { u8 unk_0x0[0x430]; s8 step; s8 timer; } NetMsgBox;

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
        if (input_pressed(0x8010) != 0) {
            m->step++;
            m->timer = 8;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(2);
        }
        ui_draw_set_size(0x14);
        ui_draw_set_color(0x15);
        func_00542BF0(0xDC, 0x160, 2, *D_005DE244[0]);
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
   and cross cancels; with 0 (yes) chosen it leaves to screen mode 1. */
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
        if (input_pressed(0x20) != 0) {
            request_bank12_sound_by_event(1);
            w->unk430++;
            w->unk43F = 1;
            w->unk436 = 4;
        } else if (input_pressed(0x10) != 0) {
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

void clear_overlay_callback_pool(void) {
    D_0062EBA8[0] = 0;
    D_0062E66E[0] = 0;
#ifdef VERSION_F2
    D_0062E237[0] = 1;
#endif
    D_0062E66D[0] = -1;
    memset(D_00639AF0, 0, BY_GAME(0x1300, 0x1500));
}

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

void release_overlay_callback_record(void *p) {
    memset(p, 0, BY_GAME(0x4C, 0x54));
}

void invoke_overlay_callbacks(void) {
    s32 i;
    MenuTask *t = D_00639AF0;

    for (i = 0; i < 64; i++, t++) {
        if (t->active && t->fn != NULL) {
            t->fn(t);
        }
    }
}

void func_00549CE0(u8 *, u32);
void prepare_avatar_bone_matrices_and_submit_visible_submeshes(s8 *, s8 *);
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
void flSetRenderState(s32 state, s32 value);
void emit_scaled_browser_solid_rectangle_packet_with_caller_depth(NetBoxQuad *q, s32 z);

#pragma push
#pragma optimize_for_size off
extern s8 D_0062EBA8[];
extern s16 D_0062EB94[];
void initialize_render_state_if_flag_clear(void);
void flSetRenderState(s32 state, s32 value);
void emit_full_viewport_color_packet(s32 a, s32 b);
void draw_overlay_definition_chain_as_textured_or_solid_rectangles(MenuTask *t);
void submit_visible_lobby_avatars(void);
void draw_black_overlay_chain(void);
s32 SoftKeyboard_alive_check(void);
void func_00554E60(s32 mode);

/* Draws the menu tasks: first those with an own layer (0x30), then the others, then the boxes and the software
   keyboard. */
#ifdef VERSION_F2
/* File 2 draws a third layer of widgets (unk30 2) over the message, and two of its own steps. */
extern s8 D_0062E237[], f2_D_0062E23E[];
extern s16 D_0062E77C[];
void draw_two_overlay_chains(void);
void draw_status_sprite(void);
void draw_overlay_pool_and_avatars(void) {
    s32 i;
    MenuTask *t;
    MenuTask *u;
    MenuTask *v;
    s32 k;
    s32 m;

    initialize_render_state_if_flag_clear();
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x63, 0x10000);
    if (*(u8 *)D_0062E237 != 0) {
        draw_two_overlay_chains();
    }
    for (t = D_00639AF0, i = 0; i < 64; i++, t++) {
        if ((t->active & t->unk1) && *(s32 *)((u8 *)t + 0x30) == 1) {
            draw_overlay_definition_chain_as_textured_or_solid_rectangles(t);
        }
    }
    for (u = D_00639AF0, k = 0; k < 64; k++, u++) {
        if ((u->active & u->unk1) && *(s32 *)((u8 *)u + 0x30) == 0) {
            draw_overlay_definition_chain_as_textured_or_solid_rectangles(u);
        }
    }
    if (D_0062EBA8[0] != 0) {
        draw_black_overlay_chain();
    }
    for (v = D_00639AF0, m = 0; m < 64; m++, v++) {
        if ((v->active & v->unk1) && *(s32 *)((u8 *)v + 0x30) == 2) {
            draw_overlay_definition_chain_as_textured_or_solid_rectangles(v);
        }
    }
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
    if (SoftKeyboard_alive_check() != 0 && D_0062E77C[0] == 0) {
        func_00554E60(0);
    }
    if (f2_D_0062E23E[0] != 0) {
        draw_status_sprite();
    }
}
#else
void draw_overlay_pool_and_avatars(void) {
    s32 i;
    MenuTask *t;
    MenuTask *u;
    s32 k;

    initialize_render_state_if_flag_clear();
    flSetRenderState(0x6C, 1);
    flSetRenderState(0x63, 0x10000);
    for (t = D_00639AF0, i = 0; i < 64; i++, t++) {
        if ((t->active & t->unk1) && *(s32 *)((u8 *)t + 0x30) != 0) {
            draw_overlay_definition_chain_as_textured_or_solid_rectangles(t);
        }
    }
    submit_visible_lobby_avatars();
    flSetRenderState(0x6C, 1);
    emit_full_viewport_color_packet(0, 0);
    flSetRenderState(0x63, 0x10000);
    for (u = D_00639AF0, k = 0; k < 64; k++, u++) {
        if ((u->active & u->unk1) && *(s32 *)((u8 *)u + 0x30) == 0) {
            draw_overlay_definition_chain_as_textured_or_solid_rectangles(u);
        }
    }
    flSetRenderState(0x63, 0);
    flSetRenderState(0x6C, 1);
    if (D_0062EBA8[0] != 0) {
        draw_black_overlay_chain();
    }
    if (SoftKeyboard_alive_check() != 0 && D_0062EB94[0] == 0) {
        func_00554E60(0);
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
void emit_textured_rect_from_desc(NetSpriteDesc *d);
void emit_scaled_browser_textured_sprite_packet_with_caller_depth(NetSpriteDesc *d, s32 z);

/* Draws the entries of an overlay's list as textured sprites or solid rectangles. */
void draw_overlay_definition_chain_as_textured_or_solid_rectangles(MenuTask *task) {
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
            admit_texture_palette_residency(1, &tex);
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
                emit_textured_rect_from_desc(&d);
            } else {
                flSetRenderState(0x6C, 1);
                emit_scaled_browser_textured_sprite_packet_with_caller_depth(&d, t->z);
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
            emit_scaled_browser_solid_rectangle_packet_with_caller_depth(&q, t->z);
        }
        if (e->more == 0) {
            break;
        }
        e++;
    }
}

/* Draws the black boxes of the list D_005DA054. */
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
        emit_scaled_browser_solid_rectangle_packet_with_caller_depth(&q, -0x1E);
        if (e->more == 0) {
            break;
        }
        e++;
    }
}
#pragma pop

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
            func_00549CE0((u8 *)o + 0x38, D_003065F4[0] + 0x15370);
            prepare_avatar_bone_matrices_and_submit_visible_submeshes(o, o + 0xF4);
        }
    }
}

/* Reads the lobby dictionary's image file into the workspace (File 1: +0x47640, File 2: +0x32100). */
s32 load_lobby_dictionary_into_workspace(void) {
    char path[0x80];
    char *dead;
    char *file;
    s32 dst;

    sprintf(path, D_005ED800);
#ifdef VERSION_F2
    dst = D_003065F4[0] + 0x32100;
#else
    dst = D_003065F4[0] + 0x47640;
#endif
    /* match: the chained assignment through a local nothing reads makes the compiler form the buffer's address after the offset constants */
    dead = file = path;
    return gfx_decode_image_dispatch(file, dst, 0x10001, 0);
}

void bind_avatar_aux_record(u8 *o, s32 i) {
    *(s32 *)(o + 0x8C8) = 0;
    *(u8 **)(o + 0x8C8) = D_005DB040[i];
    load_lobby_sound_bank(i);
}

extern char D_005ED820[], D_005ED828[], D_005ED830[];
void replace_lobby_room_texture_key(s32, s32, s32);
void load_scene_grid_header_and_fixed_bitmap(u8 *, char *);
void AvatarScene_LoadLights(u8 *, char *);
void AvatarScene_LoadFog(char *);

void load_lobby_scene_files(void) {
    char text[0x80];
    s32 n;

    replace_lobby_room_texture_key(0, 0, gLobbyDialogGrow[0]);
    n = *(s32 *)((u8 *)D_0062EAF8[0] + 0x14);
    sprintf(text, D_005ED820, n);
    load_scene_grid_header_and_fixed_bitmap((u8 *)(D_003065F4[0] + 0x14A40), text);
    sprintf(text, D_005ED828, n);
    AvatarScene_LoadLights((u8 *)(D_003065F4[0] + 0x15370), text);
    sprintf(text, D_005ED830, n);
    AvatarScene_LoadFog(text);
}

void initialize_model_part_record_arena(s32);
void init_model_pointer_cache_700(void);
void init_motion_token_cache_64(void);
void zero_motion_stores_reset_id_map(void);
void func_001B0230(void);
void func_001B02B0(void);
void func_00345480(void);

void init_lobby_avatar_workspace(void) {
    s32 i;
    u8 *p;

    initialize_model_part_record_arena(0x12C0);
    init_model_pointer_cache_700();
    init_motion_token_cache_64();
    zero_motion_stores_reset_id_map();
    func_001B0230();
    func_001B02B0();
    func_00345480();
#ifndef VERSION_F2
    p = (u8 *)D_003065F4[0];
    for (i = 0; i < 8; i++, p += 0x10E0) {
        memset(p, 0, 0x10E0);
        p[3] = i;
        p[0xB98] = i;
    }
    memset((void *)((u32)D_003065F4[0] + 0x14A40), 0, 0x930);
#endif
}

void func_00548CD0(void) {
    s8 i;

    for (i = 0; i < 8; i++) {
        release_char_motion_record(D_0063ADF0[i]);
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
void construct_sparse_motion_rows(s32 *, u8 *, s32 *, s32, s32);
extern char D_005ED8C0[];
extern int D_003065DC[];

void load_texture_list_file(u32 arg, s32 id);
void set_current_asset_registry_key(s32 base);
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);
u8 *record_pool_reserve(s32 count, s32 owner);
void Loading_Request(void);
void Avatar_LoadModelFile(u8, u8 *, Slot1468 *);

/* Sets up the model slot of a lobby character (w[3] the slot, w[0xB98] the kind) and starts loading it. */
void load_avatar_model_resources(u8 *w) {
    Slot1468 *m;

    Loading_Request();
    w[0x54D] = 0;
    if (D_00306590.unk17 == 0) {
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
    m = (Slot1468 *)((u32)D_003065F4[0] + 0x8700);
    m += w[3];
    m->buf = record_pool_reserve(0x20, 0);
    m->unk0 = (u32 *)m->unk820;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (D_00306590.unk17 == 0) {
        load_model_by_file_name(w[0xB98], -1, m, 2);
    } else {
        Avatar_LoadModelFile(w[3], w, m);
    }
}

void load_mp80_motion_table(u8 *w) {
    char name[0x80];
    s32 *s;
    s32 r;

    s = (s32 *)D_003065DC[0];
    sprintf(name, D_005ED8C0, w[0xB98]);
    r = gfx_decode_image_dispatch(name, (s32)s, 1, 0);
    if (r != 0) {
        release_char_motion_record(D_0063ADF0[w[3]]);
        flCompact();
        D_0063ADF0[w[3]][0] = s[0];
        D_0063ADF0[w[3]][1] = s[1];
        construct_sparse_motion_rows(s, D_0063ADF0[w[3]], s + 2, r, 2);
    }
}

void func_00549200(void) {
    NetCamSpot *s = D_0062EAF8[0]->unk4;

    D_00306338[0] = s->unk0;
    D_00306344[0] = s->unkC;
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
void func_00345620(void);
void func_00345740(void);
void disabled_positioned_debug_text_sink(s32 a, s32 line, const char *fmt, ...);

/* Debug display 0x2B: the camera's values on lines 0x30 to 0x33. */
void run_camera_debug_controls(void) {
    if (disabled_feature_query_zero(0x2B) != 0) {
        AvatarScene_MoveDebugCamera();
        func_00345620();
        disabled_positioned_debug_text_sink(2, 0x30, D_005ED8F0, D_00306338[0].x, D_00306338[0].y, D_00306338[0].z);
        disabled_positioned_debug_text_sink(2, 0x31, D_005ED910, D_00306344[0].x, D_00306344[0].y, D_00306344[0].z);
        disabled_positioned_debug_text_sink(2, 0x32, D_005ED930, D_00306384[0], D_00306388[0], D_0030638C[0]);
        disabled_positioned_debug_text_sink(2, 0x33, D_005ED950, D_00306380[0]);
    } else {
        func_00345740();
    }
}

void populate_lobby_keyboard_snapshot_adapter(void) {
    hk_get_key_state(D_0062DCE8);
}

void net_action_if_link_ready(s32 a0) {
    s32 r = query_stream_channel(0, 0);

    if (r == 0 || r == 5) {
        start_ADXT_archive_member(0, a0, 0);
    }
}

void release_audio_channel_zero_adapter(void) {
    stop_stream_channel(0);
}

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
extern s8 D_0023C044;

ObNode38 *func_00549B30(ObNode38 *pool) {
    ObNode38 *n = NULL;
    s32 i;

    if (D_0023C044 >= 8) {
        return n;
    }
    for (i = 0; i < 8; i++) {
        if (pool[i].used == 0) {
            n = &pool[i];
            pool[i].used = 1;
            D_0023C044++;
            break;
        }
    }
    return n;
}

ObNode38 *func_00549B30(ObNode38 *);
void *memcpy(void *, const void *, unsigned int);

ObNode38 *func_00549BA0(void *src, u8 a, u8 b, ObNode38 *pool) {
    ObNode38 *n;

    if ((n = func_00549B30(pool)) != 0) {
        memcpy((u8 *)n + 4, src, 0x34);
        ((u8 *)n)[1] = a;
        ((u8 *)n)[2] = b;
    }
    return n;
}

/* The same code as evaluate_cosine_radial_light_weight, other symbols. */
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

void bootstrap_callback_registry_and_local_identity_request();
void show_placeholder_terms(u8 *w);
void func_0054AFE0();
void run_auxiliary_resource_transition_and_restore_render_callback();
void enumerate_select_and_submit_configuration_identity_records_candidate();
void show_timed_message();
void choose_connection_mode(u8 *obj);
void TopInfo_StepNotice();
void coordinate_profile_dictionary_and_avatar_scene_entry();
void update_prefs_and_rebind_dictionary();
typedef struct { f32 x, y, z; } NetShopVec;
extern char D_005F2818[], D_005F2820[];

typedef struct { f32 x; f32 y; f32 z; s16 w; s16 h; } NetGrid;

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

void load_scene_grid_header_and_fixed_bitmap(u8 *dst, char *name) {
    char path[0x40];
    u8 *buf = (u8 *)D_003065DC[0];

    sprintf(path, D_005F2818, D_005F2820, name);
    if (gfx_decode_image_dispatch(path, (s32)buf, 0x10001, 0) != 0) {
        *(NetShopVec *)dst = *(NetShopVec *)buf;
        *(s16 *)(dst + 0xC) = *(s32 *)(buf + 0xC);
        *(s16 *)(dst + 0xE) = *(s32 *)(buf + 0x10);
        memcpy(dst + 0x10, buf + 0x14, 0x480);
    }
}

/* Runs the step byte 0xe of o selects. */
void lobby_menu_state_dispatch(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        bootstrap_callback_registry_and_local_identity_request(o);
        break;
    case 1:
        show_placeholder_terms(o);
        break;
    case 2:
        func_0054AFE0(o);
        break;
    case 3:
        enumerate_select_and_submit_configuration_identity_records_candidate(o);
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
        coordinate_profile_dictionary_and_avatar_scene_entry(o);
        break;
    case 9:
        update_prefs_and_rebind_dictionary(o);
        break;
    case 8:
        run_auxiliary_resource_transition_and_restore_render_callback(o);
        break;
    }
}

s32 init_config_chooser(u8 *, s8 *);
s32 run_named_configuration_confirmation_and_name_edit_candidate(u8 *, s8 *);
s32 run_default_configuration_name_and_confirmation_candidate(u8 *, s8 *);

extern u8 D_008B90A5[];

char D_005F2860[] = "\215\305\220V\227\230\227p\213K\226\361\202\314\202\302\202\340\202\350";
char D_005F2880[] = "\202\305\202\340DOD\202\252\202\310\202\242\202\314\202\305\202\310\202\265";
char D_005F28A0[] = "\201\233\203{\203^\203\223\202\360\211\237\202\265\202\304\211\272\202\263\202\242";

/* Steps a three-line notice widget: waits for button 0x20, drawing the lines at 0x104, 0x11B and 0x132. */
typedef struct { u8 unk_0x0[0xE]; s8 unk_0xE; s8 step; } NoticeWidget;

void show_placeholder_terms(u8 *obj) {
    NoticeWidget *w = (NoticeWidget *)obj;

    switch (w->step) {
    case 0:
        w->step++;
        break;
    case 1:
        if (input_pressed(0x20)) {
            w->step++;
        }
        ui_draw_set_color(0);
        func_00542BF0(0xDC, 0x104, 2, D_005F2860);
        func_00542BF0(0xD2, 0x11B, 2, D_005F2880);
        func_00542BF0(0xD2, 0x132, 2, D_005F28A0);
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

s32 test_notice_priority(u8 level) {
    switch (level) {
    case 0:
        return 1;
    case 1:
        if (D_008B90A5[0] == 0) {
            return 1;
        }
        break;
    case 2:
        if (D_008B90A5[0] == 0) {
            return 1;
        }
        if (D_008B90A5[0] == 3) {
            return 1;
        }
        break;
    case 3:
        if (D_008B90A5[0] == 0) {
            return 1;
        }
        if (D_008B90A5[0] == 3) {
            return 1;
        }
        if (D_008B90A5[0] == 2) {
            return 1;
        }
        break;
    case 4:
        if (D_008B90A5[0] == 0) {
            return 1;
        }
        if (D_008B90A5[0] == 3) {
            return 1;
        }
        if (D_008B90A5[0] == 2) {
            return 1;
        }
        if (D_008B90A5[0] == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

void create_modal_for_tagged_text(u8, void *);
void request_bank12_sound_by_event(s32);

void show_timed_message(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0x12C;
        create_modal_for_tagged_text(0, w + BY_GAME(0x5C8, 0x5E4));
        enable_special_black_overlay_pass();
        ui_sound_play_a(0, 0xA);
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) > 0) {
            if (*(s16 *)(w + 0x16) < 0xF0 && input_pressed(0x20) != 0) {
                w[0xF]++;
                request_bank12_sound_by_event(1);
                ui_sound_play_b(0, 0xA);
            }
        } else {
            w[0xF]++;
            ui_sound_play_b(0, 0xA);
        }
        break;
    case 2:
        if (ui_sound_is_idle() != 0) {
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
   D_008B90A5), then enters screen mode 0 the first time, else sends the widget on to state 6. */
#ifdef VERSION_F2
extern u8 D_0023C0C0;
void choose_connection_mode(u8 *obj) {
    switch (((s8 *)obj)[0xF]) {
    case 0:
        break;
    case 1:
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        cnLbc_Init_NgServerId();
        if (D_008B90A5[0] == 0) {
            D_008B90A5[0] = 1;
            if (D_0023C0C0 != 1) {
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
        if (D_008B90A5[0] == 0 && func_0054EFD0() != 3) {
            D_008B90A5[0] = 1;
        }
        if (D_008B90A5[0] == 0) {
            D_008B90A5[0] = 1;
            enter_screen_mode(0);
        } else {
            obj[0xE] = 6;
            obj[0xF] = 0;
        }
        break;
    }
}
#endif

s32 dispatch_config_selection_modes(u8 *w) {
    s8 *step = (s8 *)(w + BY_GAME(0x8D0, 0x8F8));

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

extern u8 D_0062DCF0[];
void create_overlay_layout_lists(s8);
void spawn_room_header_widget(s32);
void func_0054F080(s32, s32, void *);

s32 init_config_chooser(u8 *w, s8 *step) {
    if (step[4] != 0) {
        step[0] = 3;
        step[1] = 0;
        step[BY_GAME(6, 7)] = 0;
    } else if (D_0062DCF0[0] == 0) {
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
        func_0054F080(2, 1, 0);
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

s32 choose_config_and_route(void *w, s8 *s) {
    switch (s[1]) {
    case 0:
        if (cursor_nav_byte((u8 *)s + BY_GAME(6, 7), 2, 2) == 0 && input_pressed(0x20) != 0) {
            s[1]++;
            *(s32 *)(s + 0x18) = 2;
            request_bank12_sound_by_event(1);
            strcpy(D_0062E124, (char *)(D_0062DCF0 + s[BY_GAME(6, 7)] * 0x14 + 0x24));
        }
        break;
    case 1:
        if (--*(s32 *)(s + 0x18) < 0) {
            s[1]++;
        }
        break;
    case 2: {
        s8 *host = (s8 *)D_0062DCF0;

        if (D_0062DCF4[s[BY_GAME(6, 7)] * 8] == 0) {
            if (host[s[BY_GAME(6, 7)] * 0x14 + 0x24] == 0) {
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

s32 error_notice_timeout_widget(NetNotice *n) {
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
extern s8 D_0062E66D[];

/* the confirm box's own state: its step and wait */
typedef struct { u8 unk0[3]; s8 step; u8 unk4[0x14]; s32 wait; } NetConfirm;
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void request_modal_close_by_id_or_all_marker(s32);
s32 cursor_nav_byte(u8 *, s32, s32);

/* A box of count buttons over the front end (cursor unk43C): circle confirms (unk43F), cross by kind: 0 closes the
   box at once, 1 moves the cursor to the last button, 2 nothing. Returns 1 once closed. */
s32 create_select_confirm_widget(NetFrontWork *w, NetConfirm *c, u8 count, u8 kind) {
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
        if (input_pressed(0x20) != 0) {
            c->step++;
            request_bank12_sound_by_event(1);
            w->unk43F = 1;
            c->wait = 8;
        } else if (input_pressed(0x10) != 0) {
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

void create_overlay_layout_lists(s8 id) {
    WidgetDef *d;
    NetWidget *o;

    D_0062E66D[0] = -1;
    for (d = D_005DE3F0[id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == 0) {
            return;
        }
        o->unk26 = D_005DE4F0[d->pos].x;
        o->unk28 = D_005DE4F0[d->pos].y;
        o->unk2 = id;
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
        o->unk26 = D_005DE4F0[d->pos].x;
        o->unk28 = D_005DE4F0[d->pos].y;
        o->unk2 = id;
        o->unk30 = 0;
#ifndef VERSION_F2
        o->unk34 = -0x1A;
#endif
    }
}

void func_0054D8D0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}

void func_0054D940(void) {
    if (((s8 *)D_008B90A0)[3] == 0) {
        if (D_0062E230[0] == 0xB || D_0062E230[0] == 0xD) {
            D_0062E681[0] = 1;
        }
    } else if (D_0062E230[0] == 4) {
        D_0062E681[0] = 1;
    }
}

void func_0054D9A0(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        D_0062E776[0] = 1;
        cnLBS_Get_ServerMessage(D_0062E7F8);
    }
}

void func_0054D9E0(CNET_RES res) {
    ChatMsg m;

    cnLBS_Get_ChatMessage(&m);
    func_005A81D0(m.from, m.x, m.msg, m.a, m.b, m.c, m.d);
}

void capture_session_text_notice(CNET_RES res) {
    u8 buf[0x20];

    memset(D_006397AC, 0, 0x31C);
    cnLBS_Get_RecvMessage(buf, D_006397AD, D_006397BE);
    D_006397AC[0] = 1;
}

void mark_mode5_notice_state2(CNET_RES res) {
    if (D_0062E230[0] != 6 && D_0062E230[0] == 5) {
        cnLBS_Get_ServerMessage(D_0062E7F8);
        D_0062EB91[0] = 2;
    }
}

void request_session_event2(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        D_0062E776[0] = 2;
        cnLBS_Get_ServerMessage(D_0062E7F8);
    }
}

void room_entry_field_commit(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    func_005599A0(n, D_0062DA00 + (n - 1) * 0x15C + 2);
}

void copy_member_field_to_6cfd72(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    func_0055A090(n, D_0062BED0 + (n - 1) * 0x15C + 2);
}

void copy_member_field_to_6cd4b8(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    func_0055A980(n, PlazaInfo + (n - 1) * 0x15C + 0x18);
}

void copy_member_field_to_6cd4a2(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    func_0055A700(n, PlazaInfo + (n - 1) * 0x15C + 2);
}

void copy_member_field_to_6cd4af(void) {
    u16 n;

    cnetGet_Room_LastRecvNumber(&n);
    cnLBS_Get_LobbyStatus(n, PlazaInfo + (n - 1) * 0x15C + 0xF);
}

void empty_registered_session_callback(void) {
}

void latch_mode3_event(CNET_RES res) {
    if (D_0062E230[0] != 6 && D_0062E230[0] == 3 && D_0062E688[0] == 0) {
        D_0062E688[0] = 1;
        cnLBS_Get_ServerMessage(D_0062E7F8);
    }
}

void latch_mode_3_4_13_event(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        if ((u32)(D_0062E230[0] - 3) <= 1 || D_0062E230[0] == BY_GAME(0xD, 0xE)) {
            if (D_0062E681[0] == 0 && D_0062E689[0] == 0) {
                D_0062E689[0] = 1;
                cnLBS_Get_ServerMessage(D_0062E7F8);
            }
        }
    }
}

void func_0054E470(CNET_RES res) {
    u16 n;

    if (D_0062E230[0] == 4) {
        cnetGet_Room_LastRecvNumber(&n);
        cnLBS_Get_MatchEntryJoinUser(n, D_0062E682, D_0062E684);
    }
}

void func_0054E4C0(CNET_RES res) {
    ChatBin b;
    ChatBinHead *h;

    if (D_0062E230[0] != 6) {
        cnLBS_Get_ChatBinary(&b);
        h = &b.h;
        if (h->kind == 0) {
            D_0062EBA9[0] = h->val;
        } else if (h->kind == 1 && D_0062E230[0] == BY_GAME(0xE, 0xC)) {
            func_005B30A0(&b);
        }
    }
}

void func_0054E750(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            D_0062E23F[0]++;
        } else {
            D_0062E23F[0] = 7;
        }
    }
}

void func_0054E8D0(void) {
    func_0055EC90(D_006294A2);
}

extern s8 D_0062E240[], D_0062E23F[];
extern u8 D_0062E7F8[], D_00633E24[];
void func_00557500(void *);

typedef struct { char id[8]; char handle[0x14]; u8 prop[0xF0]; } NetLeaver;
void cnLBS_Get_RoomLeaveUser(NetLeaver *);

/* A lobby callback: someone else left the room. It does not read the result. */
void func_0054E8E0(NetResult r) {
    NetLeaver u;
    s32 i;
    u8 *e;

    if (D_0062E230[0] != BY_GAME(0xE, 0xC)) {
        return;
    }
    cnLBS_Get_RoomLeaveUser(&u);
    for (i = 0; i < 4; i++) {
        e = (u8 *)D_0062E230 + i * 0x3A8;
        if (*(s8 *)(e + BY_GAME(0x2C24, 0x2E6C)) == 0) {
            strcpy((char *)e + BY_GAME(0x2C24, 0x2E6C), u.id);
            strcpy((char *)e + BY_GAME(0x2C2C, 0x2E74), u.handle);
            memcpy(e + BY_GAME(0x2C40, 0x2E88), u.prop, 0xF0);
            break;
        }
    }
    for (i = 0, e = (u8 *)(D_003065F4[0] + BY_GAME(0xD8588, 0xC3048)); i < 4; i++, e += 0x820) {
        if (*(s8 *)(e + 4) == 0) {
            strcpy((char *)e + 4, u.id);
            e[0] = 1;
            e[1] = 1;
            break;
        }
    }
}

void func_0054EBE0(NetResult res) {
    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
            func_00557500(D_00633E24);
        } else {
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}

void func_0054EC70(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            D_0062E23F[0] = 8;
        } else {
            D_0062E23F[0]++;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void timeout_counter_reset(void) {
    D_0062EB74[0] = 0;
    D_0062EB70[0] = 0xE10;
}

s32 timeout_counter_tick(void) {
    D_0062EB70[0]--;
    if (D_0062EB70[0] < 0) {
        D_0062EB74[0] = 1;
        enter_screen_mode(4);
        return 1;
    }
    return 0;
}

extern u8 D_0023C0C0;
extern u8 D_0068BA70[];

/* Which kinds the accounts (D_0068BA70, 0x104 bytes each, D_0023C0C0 of them) have: 1 for state 1 or 3, 2 for
   state 2 or 3. */
s32 func_0054EFD0(void) {
    u8 n = D_0023C0C0;
    s32 r = 0;
    s32 i;
    s32 state;

    for (i = 0; i < D_0023C0C0; i++) {
        state = *(s32 *)(D_0068BA70 + i * 0x104 + 0x100);
        if (state == 1 || state == 3) {
            r |= 1;
        }
    }
    for (i = 0; i < n; i++) {
        state = *(s32 *)(D_0068BA70 + i * 0x104 + 0x100);
        if (state == 2 || state == 3) {
            r |= 2;
        }
    }
    return r;
}

void func_0054F080(s32 a, s32 b, void *c) {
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
void draw_tagged_text_custom_font(f32 x, f32 y, f32 unk8, f32 a, f32 b, u8 *text);

void func_0054F110(u8, u8, u8);

void func_0054F0E0(u8 *w) {
    u8 *row = *(u8 **)(w + 0x10);
    u8 table = w[3];
    u8 idx;

    if (row == 0) {
        idx = 0;
    } else {
        idx = *row;
    }
    func_0054F110(table, w[0x38], idx);
}

/* Draws the picture a2 of table a0 at the place a1 of D_005DE510, while D_0062E680 is set. */
void func_0054F110(u8 table, u8 place, u8 index) {
    if ((s8)D_0062E680[0] != 0) {
        draw_tagged_text_custom_font(D_005DE510[place][0], D_005DE514[place][0], 0.0f, 0.0f, 22.0f, (u8 *)D_005DE180[table][index]);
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
extern NetTextDraw D_0064AF60;
s32 parse_rich_text_chunk_into_bounded_twelve_byte_segments(void);
void apply_rich_text_layout_flags_and_draw_at_most_thirty_segments(s32, f32, f32);

/* a Shift-JIS lead byte */
static inline int IsSjisLead(u8 c) {
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
}
/* Draws up to 26 pieces of text from (x, y), if it starts with a single-byte character (not a Shift-JIS lead). */
void draw_tagged_text_default_font(u8 *text, f32 x, f32 y, f32 unk8) {
    s32 i;

    if (!IsSjisLead(*text)) {
        D_0064AF60.unk8 = unk8;
        D_0064AF60.unk18 = 5;
        D_0064AF60.unk26 = 6;
        D_0064AF60.x = x;
        D_0064AF60.curX = x;
        D_0064AF60.y = y;
        D_0064AF60.curY = y;
        D_0064AF60.unk14 = 0;
        D_0064AF60.text = text;
        D_0064AF60.unk20 = 0;
        D_0064AF60.end = 0;
        ui_draw_set_color(0);
        for (i = 0; i < 26; i++) {
            apply_rich_text_layout_flags_and_draw_at_most_thirty_segments(parse_rich_text_chunk_into_bounded_twelve_byte_segments(), 0.0f, 0.0f);
            if (D_0064AF60.end != 0) {
                break;
            }
        }
        ui_draw_set_color(0);
    }
}

/* draw_tagged_text_default_font with the drawer's two offsets given. */
void draw_tagged_text_custom_font(f32 x, f32 y, f32 unk8, f32 a, f32 b, u8 *text) {
    s32 i;

    if (!IsSjisLead(*text)) {
        D_0064AF60.unk8 = unk8;
        D_0064AF60.unk18 = 5;
        D_0064AF60.unk26 = 6;
        D_0064AF60.x = x;
        D_0064AF60.curX = x;
        D_0064AF60.y = y;
        D_0064AF60.curY = y;
        D_0064AF60.unk14 = 0;
        D_0064AF60.text = text;
        D_0064AF60.unk20 = 0;
        D_0064AF60.end = 0;
        ui_draw_set_color(0);
        for (i = 0; i < 26; i++) {
            apply_rich_text_layout_flags_and_draw_at_most_thirty_segments(parse_rich_text_chunk_into_bounded_twelve_byte_segments(), a, b);
            if (D_0064AF60.end != 0) {
                break;
            }
        }
        ui_draw_set_color(0);
    }
}

/* Opens list page id's widgets from its two tables, each watching obj, until the widget pool runs out. */
void spawn_menu_widgets_from_table(s32 id, s32 unk38, void *obj, s32 unkB) {
    WidgetDef *d;
    NetWidget *o;

    D_0062E673[0] = 0;
    for (d = D_005DE9C0[(u8)id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->unk2 = id;
        o->unk38 = unk38;
        o->unk26 = D_005DF090[d->pos].x;
        o->unk28 = D_005DF090[d->pos].y;
        o->unk10 = obj;
        o->unkB = unkB;
        o->unk30 = 1;
    }
    for (d = D_005DF000[(u8)id]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->unk2 = id;
        o->unk38 = unk38;
        o->unk26 = D_005DF090[d->pos].x;
        o->unk28 = D_005DF090[d->pos].y;
        o->unk10 = obj;
        o->unkB = unkB;
        o->unk30 = 1;
    }
}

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

extern u8 D_0062E66F[];
void func_005511B0(void);
extern NetListLine *D_005DDBD0[];
extern s8 D_0062DCBE[];
extern s8 D_0062E673[];
extern s8 D_0062E677[], D_0062E676[];
extern char D_005F2AF0[];

/* A line of a list page's text: w[2] the page, w[3] the line; lit (w[1]) while it is the chosen one (D_0062E677).
   Page 6 numbers its lines from D_0062E676. */
/* A line of a list page (w->unk2 the page, w->unk3 the line), lit while the page has chosen it; page 8 only has
   D_0062DCBE lines. */
void draw_choice_row(NetWidget *w) {
    s8 *page = w->unk10;
    NetListLine *line;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 0;
        switch (w->unk2) {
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
            w->unk4 = 2;
            w->unk5[0] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (w->unk2 == 8 && w->unk3 >= *(u16 *)D_0062DCBE) {
                return;
            }
            line = D_005DDBD0[w->unk2];
            if (line != NULL) {
                line += w->unk3;
                ui_draw_set_size(line->size);
                if (page[0] == w->unk3) {
                    ui_draw_set_color(0xF);
                    w->unk1 = 1;
                } else {
                    ui_draw_set_color(0);
                    w->unk1 = 0;
                }
                func_00542BF0(line->x, line->y, line->align, line->text);
            } else {
                if (page[0] == w->unk3) {
                    w->unk1 = 1;
                } else {
                    w->unk1 = 0;
                }
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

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
        } else if (w[3] < *(u16 *)D_0062DCBE) {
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
                func_00542BF0(line->x, line->y, line->align, buf);
            } else {
                func_00542BF0(line->x, line->y, line->align, line->text);
            }
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

/* the found players' rows at D_005FFF40 */
typedef struct {
    u8 unk0[0x56];
    char name[0x14A8 - 0x56];       /* 0x56 */
} NetFoundRow;                      /* 0x14A8 bytes */
extern NetFoundRow D_005FFF40[];
extern u8 D_005FFF94[];
extern s8 D_0062E673[];

/* A line of a list page (w[2] the page, w[3] the line), lit while the page (w[0x10]) has chosen it; lines 2 to 8 are
   the found rows' names. */
/* The animated icon beside a list page's lines: lit while the page has chosen its line, its frame moving back by
   unk3A each frame. */
void widget_cb_icon_anim(NetWidget *w) {
    s8 *page = w->unk10;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 0;
        w->unk24 |= 0x400;
        switch (w->unk2) {
        case 0x19:
            w->unk30 = 0;
        case 0:
        case 0xB:
        case 0x17:
        case 0x16:
            w->unk34 = -0x1A;
            break;
        }
        w->unk2C = 0xFF804000;
        w->unk3A = 1;
    case 1:
        if (D_0062E673[0] == 2) {
            w->unk4 = 2;
            w->unk5[0] = 0;
        } else if (D_0062E673[0] == 1) {
            release_overlay_callback_record(w);
        } else {
            if (page[0] == w->unk3) {
                w->unk1 = 1;
            } else {
                w->unk1 = 0;
                w->unk40 = 0;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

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
                func_00542BF0(line->x, line->y, line->align, line->text);
                break;
            default:
                n = w[3] - 2;
                if (n < D_005FFF94[0]) {
                    ui_draw_set_color((s8)line->unk2);
                    func_00542BF0(line->x, line->y, line->align, D_005FFF40[n].name);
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

void create_modal_with_payload(s32 kind, s32 arg, s32 obj) {
    u8 *t;

    D_0062E66F[0] = 0;
    D_0062E66D[0] = -1;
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

/* NOT USED BY FILE 2: its own is in online/lobby/menus/screen_widgets_f2.c. */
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

void create_modal_for_tagged_text(u8 kind, void *arg) {
    u8 *t;

    D_0062E66F[0] = 0;
    D_0062E66D[0] = -1;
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

s32 widget_channel_matches(u8 *o) {
    s8 v = D_0062E66D[0];
    if (v == o[2]) {
        return 1;
    }
    return v == 0x4C;
}

void draw_tagged_text_default_font(u8 *, f32, f32, f32);
s32 widget_channel_matches(u8 *o);
extern u8 D_00639AC7[];

/* A widget showing the page at w->unk10 (w->unk2 == 1: with the received handle above it) until the page's channel
   changes. */
void draw_tagged_text_modal(NetWidget *w) {
    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        if (w->unk2 == 1) {
            D_00639AC7[0] = 1;
        }
        if (widget_channel_matches((u8 *)w) != 0) {
            if (D_0062E66D[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->unk4 = 2;
        }
        break;
    case 1:
        if (w->unk10 == NULL) {
            w->unk4 = 2;
        } else if (widget_channel_matches((u8 *)w) != 0) {
            if (D_0062E66D[0] != -1) {
                D_0062E66E[0] = 0;
            }
            w->unk4 = 2;
        } else if (w->unk2 == 1) {
            ui_draw_set_size(0x14);
            ui_draw_set_color(2);
            func_00542BF0(0x140 - (s32)strlen((char *)D_006397AD) * 0x14 / 2 / 2, 0x4C, 2, D_006397AD);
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

void draw_displaylist_loop(DrawItem *e) {
    for (;;) {
        ui_draw_set_color(e->color);
        ui_draw_set_size(e->size);
        func_00542BF0(e->x, e->y, e->c, e->ptr);
        if (e->end != 0) {
            break;
        }
        e++;
    }
}

void draw_displaylist_entry(DrawItem *e, void *p) {
    ui_draw_set_color(e->color);
    ui_draw_set_size(e->size);
    func_00542BF0(e->x, e->y, e->c, p);
}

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

/* NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/room_header_f2.c. */
void draw_header_label(u8 *obj) {
    NetWidget *w = (NetWidget *)obj;
    u16 id;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        id = D_005DF1B0[w->unk3];
        w->unk22 = id;
        if (id == 0) {
            release_overlay_callback_record(w);
            break;
        }
        if ((u16)w->unk22 & 0x8000) {
            w->unk1 = 0;
        }
        w->unk34 = -0x1A;
    case 1:
        if ((u16)w->unk22 & 0x8000) {
            ui_draw_set_size(0x1E);
            ui_draw_set_color(0);
            func_00542BF0(0x30, 0x38, 0, D_008B90AC);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

void enable_special_black_overlay_pass(void) {
    D_0062EBA8[0] = 1;
}

extern s16 D_0023B58C[2];
extern f32 D_0062EB98[];
void func_00552880(NetWidget *w);

void create_progress_overlay(s32 total) {
    s32 i;

    for (i = 0; i < 2; i++) {
        u8 *t = allocate_first_free_overlay_callback();

        if (t == 0) {
            return;
        }
        t[0] = 1;
        *(void (**)(NetWidget *))(t + 0xC) = func_00552880;
        t[2] = i;
        *(s16 *)(t + 0x22) = D_0023B58C[i];
        *(f32 **)(t + 0x10) = (f32 *)D_0062EB9C;
        *(s32 *)(t + 0x34) = -0x18;
    }
    D_0062EB9C[0] = 0.0f;
    D_0062EB98[0] = 100.0f / (f32)total;
}

void progress_gauge_dismiss(void) {
    D_0062EB9C[0] = 255.0f;
}

extern NetMenuPos D_0023B590[2], D_0023B598[2];
extern f32 D_00239EB4;
extern char D_005F2B30[], D_005F2B38[];
void Han2zen(char *, char *);

/* The bar and percentage shown while D_0062EB9C counts up to 200: widget 0 the frame, widget 1 the bar, its width
   D_00239EB4 per unit, and the number in full width digits below. */
void func_00552880(NetWidget *w) {
    char text[0x20];
    char zen[0x20];
    s32 len;

    if (!(D_0062EB9C[0] < 200.0f)) {
        release_overlay_callback_record(w);
        return;
    }
    switch (w->unk4) {
    case 0:
        w->unk1 = 1;
        w->unk24 = 0x200;
        w->unk26 = D_0023B590[w->unk2].x;
        w->unk28 = D_0023B590[w->unk2].y;
        w->unk3C = D_0023B598[w->unk2].x;
        w->unk3E = D_0023B598[w->unk2].y;
    case 1:
        if (w->unk2 == 1) {
            if (D_0062EB9C[0] <= 0.0f) {
                w->unk1 = 0;
            } else {
                w->unk1 = 1;
                w->unk3C = (f32)D_00239EB4 * D_0062EB9C[0];
            }
            sprintf(text, D_005F2B30, (s32)D_0062EB9C[0]);
            Han2zen(text, zen);
            sprintf(text, D_005F2B38, zen);
            len = strlen(text);
            ui_draw_set_color(0);
            ui_draw_set_size(0x14);
            func_00542BF0(0x140 - len * 0x14 / 2 / 2, 0x136, 2, text);
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

s32 resolve_session_profile_blob_workspace(void) {
    return D_003065F4[0] + 0x15540;
}

typedef struct { u8 unk0[3]; char unk3[0x41]; s32 unk44; } ObRec48;

#ifdef VERSION_F2
extern char D_00636F70[];
extern char f2_D_005F1390[];
s32 func_001C1EC0(s32);
s32 func_001C1EF0(s32);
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
char *resolve_profile_record_name(s8 i) {
    ObRec48 *r = (ObRec48 *)resolve_session_profile_blob_workspace();

    if (r[i].unk44 >= 0) {
        return r[i].unk3;
    }
    return 0;
}
#endif

typedef struct { u8 unk0[0x44]; s32 unk44; } ObRec48b;

char *resolve_profile_record_resource(s8 i) {
    ObRec48b *t = (ObRec48b *)resolve_session_profile_blob_workspace();
    char *text = (char *)t + 0xE08;

    return t[i].unk44 >= 0 ? text + t[i].unk44 : 0;
}

s8 read_profile_record_byte_two_when_valid(s8 i) {
    LbEntry *e = (LbEntry *)(i * (s32)sizeof(LbEntry) + resolve_session_profile_blob_workspace());

    if (e->key >= 0) {
        return e->unk2;
    }
    return 0;
}

#ifdef VERSION_F2
s8 read_profile_record_byte_one_when_valid(s8 i) {
    return 0;
}
#else
s8 read_profile_record_byte_one_when_valid(s8 i) {
    LbEntry *e = (LbEntry *)(i * (s32)sizeof(LbEntry) + resolve_session_profile_blob_workspace());

    if (e->key >= 0) {
        return e->unk1;
    }
    return 0;
}
#endif

u8 *resolve_profile_label_record(s8 i) {
    return (u8 *)resolve_session_profile_blob_workspace() + i * 32 + 0xDA8;
}

s32 read_profile_blob_signed_mode_byte(void) {
#ifdef VERSION_F2
    return 0;
#else
    return ((s8 *)resolve_session_profile_blob_workspace())[0xD83];
#endif
}

u8 read_session_selection_count(s32 i) {
    u8 *p = D_00301D60 + i * 12;
    return p[0x4154];
}

/* One of the top menu's slot lists in the online work (D_00301D60 + 0x4154), 12 bytes each. */
typedef struct {
    u8 unk0[2];
    u8 sel;       /* 0x2 index of the chosen entry; 0 while nothing is chosen */
    u8 list[9];   /* 0x3 */
} SlotList;
typedef struct {
    u8 unk0[0x4154];
    SlotList slots[8];
} SlotWork;
/* The chosen entry of slot i's list; with none chosen, 4 if the list is not empty and -1 if it is. */
s32 resolve_current_selection_entry(s8 i) {
    SlotList *e = &((SlotWork *)D_00301D60)->slots[i];
    u8 sel = ((SlotWork *)D_00301D60)->slots[i].sel;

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

s8 read_first_selection_entry_signed_byte(s8 i) {
    return ((s8 *)(D_00301D60 + i * 12))[0x4157];
}

void ui_draw_set_color(s16);

void forward_low_halfword_text_style(s32 kind) {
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

void set_text_cell_20(void) {
    set_font_glyph_sizes(0x14, 0x14);
}

s32 Softkey_free_0(void) {
    return 0;
}

#ifndef VERSION_F2   /* File 2's Softkey_free_1 is its own copy, in soft_keyboard_steps_f2.c */
s32 Softkey_free_1(void) {
    return 0;
}
#endif

#ifdef VERSION_F2
int sceUsbKbSetRepeat();
int sceUsbKbClearRbuf();
#endif
void func_00553450(void) {
    D_0023C050 = D_0064AF90;
    D_0023C050[0x3B] = 0;
#ifdef VERSION_F2
    sceUsbKbSetRepeat(0, 0x14, 4);
    sceUsbKbClearRbuf(0);
#endif
}

void sk_yn_kigou_func();
void func_005A5610(u8 *);
extern u8 *lpSKey;
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
static void sk_moji_input(u8 *);

/* The keyboard's key-repeat members (SoftKeyboard.repeatKeys and repeatWait in keyboard.h, which this file cannot
   include: its own Vec3f clashes with capcom/common_9.h's). */
typedef struct { u8 unk0[0x1C]; u32 repeatKeys; s8 repeatWait; } NetPadRepeat;

/* Key repeat for the on-screen keyboard: the buttons newly pressed (trig), or, after 10 frames and then every 3
   (File 2: 2), those of them still held. sk_key_repeat(0, 0) stops the repeat. */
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
   it, func_005A5610 types the USB key instead. Offsets: skbActive, symbolMode, converting, offGrid (keyboard.h). */
// src: MH1 0x00209B80 (the code of sk_cmd_input; calls sk_key_repeat, sk_moji_input, func_005A5610, sk_yn_kigou_func)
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
        func_005A5610(key);
    }
}

void cmd_kakutei_all(void);
s32 kbd_insert(void *, char *, u16, u16);
typedef struct { u8 unk0[0xC]; char *unkC; } NetReibunText;
typedef struct { u8 unk0[0xC]; NetReibunText *unkC; } NetReibunRef;

#ifdef VERSION_F2
/* File 2 sounds 5 for an empty example. */
void sk_reibun_input(void) {
    char text[0x100];
    char *src;
    s32 n;

    if (((NetReibunRef *)D_0023C050)->unkC != 0) {
        cmd_kakutei_all();
        src = (char *)((NetReibunRef *)D_0023C050)->unkC->unkC;
        if (src == 0) {
            request_bank12_sound_by_event(5);
        } else {
            strcpy(text, src);
            n = kbd_insert(D_0023C050 + 0x4C, text, *(u16 *)(D_0023C050 + 0x2E), *(u16 *)(D_0023C050 + 0x3E));
            *(u16 *)(D_0023C050 + 0x2E) = *(u16 *)(D_0023C050 + 0x2E) + n;
            D_0023C050[0x2D] = (*(u8 **)D_0023C050)[0x10] & 0x7F;
            request_bank12_sound_by_event(1);
        }
    }
}
#else
void sk_reibun_input(void) {
    char text[0x100];
    s32 n;

    if (((NetReibunRef *)D_0023C050)->unkC != 0) {
        cmd_kakutei_all();
        strcpy(text, ((NetReibunRef *)D_0023C050)->unkC->unkC);
        n = kbd_insert(D_0023C050 + 0x48, text, *(u16 *)(D_0023C050 + 0x2E), *(u16 *)(D_0023C050 + 0x3E));
        *(u16 *)(D_0023C050 + 0x2E) = *(u16 *)(D_0023C050 + 0x2E) + n;
        D_0023C050[0x2D] = (*(u8 **)D_0023C050)[0x10] & 0x7F;
        request_bank12_sound_by_event(1);
    }
}
#endif

extern s8 D_0062E673[];
extern s8 D_0062DCBE[];
/* The cursor of a list widget: sets up, then lights it while the page it watches is the current one. */
void widget_tick_cursor_enable(s8 *w) {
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
                if (w[3] >= *(u16 *)D_0062DCBE) {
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
void namelist_widget_update();
extern f32 D_005D61A0[];
/* Puts up the two scroll arrows beside a list when the pad is on it. */
void open_system_menu_on_function_key(s8 *w) {
    u8 *list = select_system_menu_definition();
    u8 *arrow;

    if (w[BY_GAME(0x456, 0x45A)] != 0 && w[BY_GAME(0x962, 0x98A)] != 0 && SoftKeyboard_alive_check() == 0
        && ((NetFrontWork *)w)->eatFrames == 0
        && input_pressed(0x8000) != 0 && w[0x42C] == 0 && list[0] != 0) {
        arrow = allocate_first_free_overlay_callback();
        if (arrow != 0) {
            arrow[0] = 1;
            arrow[1] = 1;
            *(s16 *)(arrow + 0x22) = 3;
            *(void **)(arrow + 0xC) = namelist_widget_update;
            *(s8 **)(arrow + 0x10) = w;
            arrow[2] = 0;
            *(s32 *)(arrow + 0x34) = -0x1A;
            arrow = allocate_first_free_overlay_callback();
            if (arrow != 0) {
                arrow[0] = 1;
                arrow[1] = 0;
                *(s16 *)(arrow + 0x22) = 4;
                *(void **)(arrow + 0xC) = namelist_widget_update;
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

/* Chooses the message box's shape for its kind. */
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

void txn_set_action_1();
void reset_frontend_phases_and_set_mode_two();
void func_005A9900();
void msgbox_task_notice();
void msgbox_task_yesno();
void txn_set_action_6();
void txn_set_action_7();
void func_00547D10();
/* Runs the menu entry chosen in w[0x42D]. */
#ifdef VERSION_F2
void MemberPage_Open(void);
void clear_overlay_callback_pool(void);
void UserSearch_OpenFromMenu(s8 *w);
void Mailbox_Open(s8 *w);
void ServerMessageBox_Run(s8 *w);
void func_00547650(s8 *w) {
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
        txn_set_action_6(w);
        break;
    case 9:
        txn_set_action_7(w);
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
void func_00547650(s8 *w) {
    w[0x42C] = 0;
    switch (w[0x42D]) {
    case 2:
        txn_set_action_1(w);
        break;
    case 1:
        reset_to_frontend_mode_11(w);
        break;
    case 3:
        reset_frontend_phases_and_set_mode_two(w);
        break;
    case 4:
        func_005A9900(w);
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
        txn_set_action_6(w);
        break;
    case 9:
        txn_set_action_7(w);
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

/* A message that waits, takes a button and closes. */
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
        if (input_pressed(0x8010) != 0) {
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
/* A marker beside a list widget: lights up and scrolls its shine until the page closes. */
void update_modal_choice_cursor(s8 *w) {
    s8 *page = *(s8 **)(w + 0x10);

    if (widget_channel_matches((u8 *)w) != 0) {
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

/* The fewest of the n players' three flags set against the entry that mode picks, at most 3. */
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

/* Draws the list of the page's items, the chosen one highlighted, and item n's two lines of help. */
void draw_system_menu_and_help(u8 n) {
    s32 i;
    u8 *list;
    s32 item;

    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    list = select_system_menu_definition();
    for (i = 0; i < list[0]; i++) {
        item = list[1 + i];
        if (D_0062E65F[0] == i) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        func_00542BF0(0x68, D_005D6320[i], 2, D_005DDFF0[item]);
    }
    ui_draw_set_color(0x15);
    item = list[1 + n];
    func_00542BF0(0x68, 0x150, 2, D_005DE030[item][0]);
    func_00542BF0(0x68, 0x166, 2, D_005DE030[item][1]);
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
void consume_adjacent_markup_tags_until_layout_or_end_flag(NetTextSeg *);

/* Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free segment. */
#ifdef NON_MATCHING   /* 7 words: the lead byte and its unsigned copy sit in v1/a0, the original has a0/v1; the last branch loads the cursor after bumping the count */
s32 parse_rich_text_chunk_into_bounded_twelve_byte_segments(void) {
    NetTextSeg *seg;
    NetTextSeg *last;
    u8 n;
    u8 st;
    s8 ch;

    memset(D_0064AD00, 0, 0x258);
    D_0064AF60.count = 0;
    seg = D_0064AD00;
    last = D_0064AD00;
    D_0064AF60.unk22[0] = 0;
    n = 0;
    while (D_0064AF60.unk22[0] != 4 && D_0064AF60.unk22[0] != 8 && D_0064AF60.unk22[0] != 9) {
        for (;;) {
        if (n > 30) {
            D_0064AF60.end = 1;
            return (s32)seg;
        }
        ch = *D_0064AF60.text;
        if (!IsSjisLead(ch)) {
            if ((s8)*D_0064AF60.text == 0) {
                D_0064AF60.end = 1;
                return (s32)seg;
            }
            D_0064AF60.unk22[0] = 0;
            consume_adjacent_markup_tags_until_layout_or_end_flag(seg);
            st = D_0064AF60.unk22[0];
            if (st == 0) {
                D_0064AF60.count += 1;
                if ((s8)*D_0064AF60.text == 0x5C) {
                    D_0064AF60.text += 1;
                    seg->flags = 1;
                    n++;
                    last = seg;
                    seg->start = (s8 *)D_0064AF60.text;
                    seg->len = 1;
                    seg++;
                } else {
                    D_0064AF60.text += 1;
                    last->len += 1;
                }
            } else if (st == 8 || st == 4 || st == 9) {
                if (D_0064AF60.end != 2 && st == 8) {
                    D_0064AF60.end = 1;
                }
                return (s32)seg;
            } else {
                if ((s8)*D_0064AF60.text == 0x5C) {
                    D_0064AF60.text += 1;
                    seg->len = 1;
                    D_0064AF60.count += 1;
                } else {
                    seg->len = 0;
                }
                seg->start = (s8 *)D_0064AF60.text;
                n++;
                last = seg;
                seg++;
            }
            continue;
        } else {
            if (D_0064AF60.unk20 == 2) {
                D_0064AF60.unk20 = 1;
                last = seg;
                seg->flags = 1;
                seg->start = (s8 *)D_0064AF60.text;
                seg->len = 0;
                seg++;
            }
            D_0064AF60.text += 2;
            last->len += 2;
            D_0064AF60.count += 2;
        }
        }
    }
    return (s32)seg;
}
#endif

extern u8 D_005DE560[];
extern f32 D_005DE570[];
extern u8 D_0064AA00[];

/* Draws the parsed segments (up to 30): applies each one's layout flags (alignment, size, colour, line breaks), then the text. */
void apply_rich_text_layout_flags_and_draw_at_most_thirty_segments(s32 n, f32 sizeArg, f32 lineArg) {
    NetTextSeg *seg;
    s32 i;
    s32 bit;
    u32 flags;
    s32 size;

    if (D_0064AF60.end != 2) {
        size = sizeArg;
        seg = D_0064AD00;
        for (i = 0; i < 30; seg++, i++) {
            if (seg->len == 0 && seg->flags == 0) {
                break;
            }
            flags = seg->flags;
            for (bit = 0; bit < 16; bit++) {
                if (seg->flags & 2) {
                    D_0064AF60.unk18 = seg->size;
                }
                if (flags & 1) {
                    flags >>= 1;
                    switch (bit) {
                    case -1:
                        break;
                    case 0:
                        switch (D_0064AF60.unk26) {
                        case 5:
                            D_0064AF60.x = D_0064AF60.curX + (198.0f - (f32)((s32)((u32)D_0064AF60.count >> 1) * 10) * D_005DE570[D_0064AF60.unk18]);
                            break;
                        case 6:
                            D_0064AF60.x = D_0064AF60.curX;
                            break;
                        case 7:
                            D_0064AF60.x = D_0064AF60.curX + (396.0f - D_0064AF60.count * (20.0f * D_005DE570[D_0064AF60.unk18] / 2.0f));
                            break;
                        }
                        break;
                    case 3:
                        D_0064AF60.x = D_0064AF60.curX;
                        if (!lineArg) {
                            D_0064AF60.y += 24.0f * D_005DE570[D_0064AF60.unk18];
                        } else {
                            D_0064AF60.y += lineArg;
                        }
                        break;
                    case 4:
                        D_0064AF60.unk26 = 5;
                        D_0064AF60.x = D_0064AF60.curX + (198.0f - 10.0f * (s32)((u32)D_0064AF60.count >> 1) * D_005DE570[D_0064AF60.unk18]);
                        break;
                    case 5:
                        D_0064AF60.unk26 = 6;
                        D_0064AF60.x = D_0064AF60.curX;
                        break;
                    case 6:
                        D_0064AF60.unk26 = 7;
                        D_0064AF60.x = D_0064AF60.curX + (396.0f - D_0064AF60.count * (20.0f * D_005DE570[D_0064AF60.unk18] / 2.0f));
                        break;
                    case 7:
                        return;
                    case 1:
                        D_0064AF60.unk18 = seg->size;
                        break;
                    case 2:
                    case 9:
                        ui_draw_set_color(D_005DE560[seg->color]);
                        break;
                    case 8:
                        D_0064AF60.x = D_0064AF60.curX;
                        D_0064AF60.y += seg->lines * (24.0f * D_005DE570[D_0064AF60.unk18]);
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
                    ui_draw_set_size(20.0f * D_005DE570[D_0064AF60.unk18]);
                } else {
                    ui_draw_set_size(size);
                }
                func_00542BF0(D_0064AF60.x, D_0064AF60.y, D_0064AF60.unk8, D_0064AA00);
                D_0064AF60.x += seg->len * (20.0f * D_005DE570[D_0064AF60.unk18] / 2.0f);
            }
        }
    }
}
