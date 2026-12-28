/* BOTH GAMES | online > lobby > rooms and floors > game_start.c */
/* NETWK.BIN. */
#include "capcom/types_4.h"
#include "menu_ver.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "common.h"
#include "netwk_widget.h"
#include "netwk_message_boxes.h"
#include "capcom/lbnet_proto.h"

extern s8 D_008B90A3[];
void NetFront_ResetBackground(u8 *);
void clear_task_busy_flag(u8 *);
void request_modal_close_by_id_or_all_marker(s32);
void SoftKeyboard_exit(void);
s32 FrontEnd_HandleRequests(u8 *);
void read_match_info(NetFrontWork *w);
void close_intro_message(s8 *w);
void take_match_characters(NetFrontWork *w);
void leave_lobby_for_game(NetFrontWork *w);
void reread_match_info(NetFrontWork *w);
void leave_lobby_after_reread(NetFrontWork *w);

/* What cnLBS_Get_MatchInfomation fills (a CNET_W5D4): a header, then four rooms. */
typedef struct {
    u8 count;                       /* 0x0 */
    u8 unk1;                        /* 0x1 */
    u8 name[0x10];                  /* 0x2 */
    u8 unk12;
    s8 unk13[BY_GAME(3, 0x12)];     /* 0x13 */
    u8 unk13end[0x114 - 0x13 - BY_GAME(3, 0x12)];
    u8 rooms[0x634 - 0x114];        /* 0x114: four MatchRoom */
} MatchInfo;

/* One room of MatchInfo, addressed from the answer's start plus its index times 0x148. */
typedef struct {
    u8 unk0[0x114];
    char name[8];                   /* 0x114 */
    char unk11C[0x14];              /* 0x11C */
    u8 info[0xF0];                  /* 0x130 */
    u8 unk220[0x240 - 0x220];
    u16 unk240;                     /* 0x240 */
    s32 unk244;                     /* 0x244 */
} MatchRoomRow;

#define MATCH_ROOM_SIZE 0x148

#ifdef VERSION_F2
extern s8 D_0086BDF0[], D_0086BDF1[];   /* File 2 only: two more bytes of the answer */
s32 PlazaTable_Get(s32);
#endif

extern s8 D_0023C0B4;
extern u8 D_008B9110[];
s8 classify_member_field(void *, s32, s8, s8);
void start_request_timeout(void);
s32 wait_request_or_leave(void);
void on_match_info_answer(NET_RES_T);
void clear_overlay_callback_pool(void);
void fade_screen_out(s32, s32);
void Movie_EndAndLoadFont(void);
extern s8 D_0023C234[4];
void load_lobby_player_textures(s32, s32, s32);
void fade_screen_in(s32, s32);
void spawn_screen_widgets(void);
extern s32 D_008B910C[];
extern s8 gLobbyEntryKind[];
void Match_TakeRoomMembers(u8 *);
void func_00821B50(s32);
void enter_lobby_screen_mode_4(void);
void on_logout_answer(void);
void configure_stream_channel_level_ramp(s32, s32, s32);
void stop_music(void);

#ifdef VERSION_F2
extern s32 D_0086BDEC[];            /* File 2 only: the floor's order at the match's end */
s32 cnLbc_CheckInFloorOrder(s32);
#endif

s32 resolve_session_profile_blob_workspace(void);
void clear_lobby_avatar_slots(void);
void open_member_notice_text();
void leave_member_notice();
void leave_member_notice_late();
void start_member_notice();
void wait_member_notice();
void end_member_notice();
void enable_special_black_overlay_pass(void);
void create_modal_for_tagged_text();
s32 input_pressed(s32);
void reset_to_frontend_mode_11();
void LobbyReq_EnterLevels(u16, u16, u16, void (*)(NET_RES_T));
void on_enter_levels_answer(NET_RES_T);
void stop_three_stream_channels(void);
void start_music_if_idle(s32);
void enter_screen_mode(s32);
typedef struct { s16 unk0; u8 pad2[0xA]; } ObWidgetDef;
s32 alloc_menu_widget_obj(ObWidgetDef *);
extern s8 gNetFront[];

/* One screen layout slot: the positions of a character's five texts (x, y pairs). */
typedef struct {
    s16 pos[10];
} NetCardPos;

extern s16 D_005ECBE0[];
extern s16 D_005ECBE2[];
extern NetCardPos D_005ECC20[];
extern NetCardPos D_005ECC40[];
extern NetCardPos D_005ECC70[];
extern NetCardPos D_005ECCB0[];
extern s32 D_005DE358[];
extern char D_005FE678[];
extern char D_005FE680[];
extern char D_005FE688[];
extern char D_005FE690[];
extern char D_005FE6A0[];
void release_overlay_callback_record(NetWidget *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
s32 get_scenario_name(s32);
s32 lookup_id_to_index(s32);
s32 get_alternate_character_name(s32);
s32 sprintf(char *, const char *, ...);
void Text_WidenToDoubleByte(u8 *src, u8 *dst);
void func_005D0330(NetWidget *w);
void draw_lobby_text(s32, s32, s8, void *);
extern s8 gNetFrontStep2[];
extern u8 gNetFrontAwaitedRequest[];
extern u8 gNetFrontServerMessage[];
extern u8 D_0062EB91[];
void McActInit(s32 layout);

#ifdef VERSION_F2
ObWidgetDef D_005ECB80[8] = {
    { 174, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 171, { 0, 0, 0, 3, 0, 0, 0x20, 0x7C, 0x5C, 0 } },
    { 170, { 0, 0, 0, 2, 0, 0, 0x20, 0x7C, 0x5C, 0 } },
    { 169, { 0, 0, 0, 1, 0, 0, 0x20, 0x7C, 0x5C, 0 } },
    { 168, { 0, 0, 0, 0, 0, 0, 0x20, 0x7C, 0x5C, 0 } },
    { 173, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { -1, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
};
#else
ObWidgetDef D_005ECB80[8] = {
    { 164, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 161, { 0, 0, 0, 3, 0, 0, 0x30, 3, 0x5D, 0 } },
    { 160, { 0, 0, 0, 2, 0, 0, 0x30, 3, 0x5D, 0 } },
    { 159, { 0, 0, 0, 1, 0, 0, 0x30, 3, 0x5D, 0 } },
    { 158, { 0, 0, 0, 0, 0, 0, 0x30, 3, 0x5D, 0 } },
    { 163, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { -1, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
};
#endif

/* Opens the screen shown before the game starts: closes the keyboard and any message box, and clears the match
   buffer.
   Both games. */
void start_game_start_screen(u8 *w) {
    w[0] = 5;
    w[1] = 0;
#ifdef VERSION_F2
    w[0xE] = 0;
#else
    if (D_008B90A3[0] == 0) {
        w[0xE] = 0xA;
    } else {
        w[0xE] = 0;
    }
#endif
    w[0xF] = 0;
    w[0x10] = 0;
    w[0x11] = 0;
    NetFront_ResetBackground(w);
    w[0x443] = 2;
    clear_task_busy_flag(w);
    request_modal_close_by_id_or_all_marker(0x4C);
    SoftKeyboard_exit();
    memset(((NetListedView *)w)->match, 0, sizeof(((NetListedView *)w)->match));
}

/* Counts the timer down, then goes on to the next phase with 150 frames on it.
   Both games. */
void wait_then_next_phase(u8 *w) {
    (*(s16 *)(w + 0x16))--;
    if (*(s16 *)(w + 0x16) < 0) {
        (*(s8 *)(w + 0xE))++;
        w[0xF] = 0;
        *(s16 *)(w + 0x16) = 0x96;
    }
}

/* The room scene's phases, by s[0xE].
   Both games. */
void run_game_start_screen(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch ((s8)w[0xE]) {
        case 0:
            read_match_info((NetFrontWork *)w);
            break;
        case 1:
            close_intro_message((s8 *)w);
            break;
        case 2:
            take_match_characters((NetFrontWork *)w);
            break;
        case 3:
            wait_then_next_phase(w);
            break;
        case 4:
            leave_lobby_for_game((NetFrontWork *)w);
            break;
        case 10:
            reread_match_info((NetFrontWork *)w);
            break;
        case 11:
            leave_lobby_after_reread((NetFrontWork *)w);
            break;
        }
    }
}

/* Takes the match information read from the lobby into the screen's room list and moves to the next phase.
   Both games. */
static inline void TakeMatchInfo(NetFrontWork *w) {
    MatchInfo info;
    s8 *tail;
    s32 i;

    w->step++;
    w->step2 = 0;
    cnLBS_Get_MatchInfomation(&info);
    w->unk960 = info.count;
    D_0023C0B4 = info.unk1;
    memcpy((u8 *)w + BY_GAME(0x522, 0x536), info.name, 0x10);
    memcpy(D_008B9110, info.name, 0x10);
    for (i = 0; i < w->unk960; i++) {
        MatchRoomRow *r = (MatchRoomRow *)((u8 *)&info + i * MATCH_ROOM_SIZE);

        strcpy(((NetListedView *)w)->match[i].name, r->name);
        strcpy(((NetListedView *)w)->match[i].unk288, r->unk11C);
        memcpy(((NetListedView *)w)->match[i].info, r->info, 0xF0);
        ((NetListedView *)w)->match[i].unk38C = r->unk240;
        ((NetListedView *)w)->match[i].unk3A4 = r->unk244;
    }
    tail = info.unk13;
    w->unk498 = tail[0];
    w->unk499 = tail[1];
    w->unk49B = tail[2];
#ifdef VERSION_F2
    w->unk49C = tail[3];
    w->unk49D = tail[4];
    w->unk49E[0] = tail[5];
    w->unk49E[1] = tail[6];
    w->unk49E[2] = tail[7];
    w->unk49E[3] = tail[8];
    w->unk49E[4] = tail[9];
    w->unk49E[5] = tail[10];
    w->unk49E[6] = tail[16];
    w->unk49E[7] = tail[17];
    D_0086BDF0[0] = tail[14];
    D_0086BDF1[0] = tail[15];
    w->unk49A = w->unk499;
    w->unk49A = classify_member_field(((NetListedView *)w)->match, PlazaTable_Get(0), w->unk960, w->unk6);
#endif
}

/* match: with loop-invariant motion &info is hoisted out of the room loop, which the original recomputes (both
   callers of TakeMatchInfo) */
/* Shows a message, reads the match information and takes it.
   Both games. */
void read_match_info(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        w->countdown = 0x4C;
        create_predefined_modal_text_callback(0x62);
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
        }
        break;
    case 2:
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0x19, 0x1A);
        cnLBS_Read_MatchInfomation(on_match_info_answer);
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        TakeMatchInfo(w);
#ifndef VERSION_F2
        w->unk49A = 0;
#endif
        break;
    }
}


/* Waits a moment, closes the message and waits again before the next phase.
   Both games. */
void close_intro_message(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0xA;
        fade_screen_out(0, 0xA);
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            clear_overlay_callback_pool();
            w[0xF]++;
            *(s16 *)(w + 0x16) = 2;
            Movie_EndAndLoadFont();
        }
        break;
    case 2:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0xE]++;
            w[0xF] = 0;
        }
        break;
    }
}

/* Lists each match player's character and loads their pictures.
   Both games. */
void take_match_characters(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        w->step2++;
        memset(D_0023C234, -1, 4);
        for (i = 0; i < w->unk960; i++) {
            if (((NetMiniData *)((NetListedView *)w)->match[i].info)->kind != 0) {
                D_0023C234[i] = 8;
            } else {
                D_0023C234[i] = ((NetMiniData *)((NetListedView *)w)->match[i].info)->id;
            }
        }
        load_lobby_player_textures(0, 0, (s32)D_0023C234);
        w->unkC = ((NetListedView *)w)->unk1AC0;
        w->unk9 = ((NetListedView *)w)->unk1AC2;
        w->unk8 = ((NetListedView *)w)->unk1AC4;
        break;
    case 1:
        w->step++;
        w->step2 = 0;
        w->countdown = 0xA;
        fade_screen_in(0, 0xA);
        spawn_screen_widgets();
        break;
    }
}


/* Fades the sound out, closes the windows, logs out of the lobby server and starts the game.
   Both games. */
void leave_lobby_for_game(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        /* fallthrough */
    case 1:
        if (--w->countdown < 0) {
            w->step2++;
            w->countdown = 0xA;
            fade_screen_out(0, 0xA);
            stop_music();
        }
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step2++;
            clear_overlay_callback_pool();
        }
        break;
    case 3:
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
        /* US File 1 and File 2's US and PAL discs stay logged in */
        if (--w->countdown < 0) {
            w->step2 = 5;
        }
#else
        if (--w->countdown < 0) {
            w->step2++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0x1A, 0x1B);
            cnLBS_LogoutLobbyServer(on_logout_answer);
        }
#endif
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        D_008B910C[0] = 1;
        gLobbyEntryKind[0] = 3;
#ifdef VERSION_F2
        D_0086BDEC[0] = cnLbc_CheckInFloorOrder(0);
        Match_TakeRoomMembers((u8 *)w);
#else
        Match_TakeRoomMembers((u8 *)w);
#ifndef VERSION_F1_US
        func_00821B50(0);
#endif
#endif
        enter_lobby_screen_mode_4();
        break;
    }
}

/* Reads the match information again and takes it.
   Both games. */
void reread_match_info(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0x19, 0x1A);
        cnLBS_Read_MatchInfomation(on_match_info_answer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        TakeMatchInfo(w);
#ifndef VERSION_F2
        w->unk49A = classify_member_field(((NetListedView *)w)->match, resolve_session_profile_blob_workspace(),
                                      w->unk960, w->unk6);
#endif
        break;
    }
}


/* Does the same as leave_lobby_for_game after the match information was read again.
   Both games. */
void leave_lobby_after_reread(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        /* fallthrough */
    case 1:
        w->step2++;
        w->countdown = 0xA;
        fade_screen_out(0, 0xA);
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step2++;
            clear_overlay_callback_pool();
#ifndef VERSION_F2
            clear_lobby_avatar_slots();
#endif
        }
        break;
    case 3:
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
        /* US File 1 and File 2's US and PAL discs stay logged in */
        if (--w->countdown < 0) {
            w->step2 = 5;
        }
#else
        if (--w->countdown < 0) {
            w->step2++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0x1A, 0x1B);
            cnLBS_LogoutLobbyServer(on_logout_answer);
        }
#endif
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        D_008B910C[0] = 1;
        gLobbyEntryKind[0] = 3;
#ifdef VERSION_F2
        D_0086BDEC[0] = cnLbc_CheckInFloorOrder(0);
        Match_TakeRoomMembers((u8 *)w);
#else
        Match_TakeRoomMembers((u8 *)w);
#ifndef VERSION_F1_US
        func_00821B50(0);
#endif
#endif
        enter_lobby_screen_mode_4();
        break;
    }
}

/* Runs the member notice screen's current step.
   Both games. */
void run_member_notice(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        start_member_notice(o);
        break;
    case 1:
        open_member_notice_text(o);
        break;
    case 2:
        wait_member_notice(o);
        break;
    case 3:
        end_member_notice(o);
        break;
    case 4:
        leave_member_notice(o);
        break;
    case 5:
        leave_member_notice_late(o);
        break;
    }
}

/* First step of the member notice: stops the music and plays the opening sound.
   Both games. */
void start_member_notice(u8 *w) {
    (*(s8 *)(w + 0xE))++;
    stop_music();
    fade_screen_out(0, 1);
}

/* Shows the member notice: the game's own message, or the server's text.
   Both games. */
void open_member_notice_text(NetFrontWork *w) {
    w->step++;
    w->countdown = 0;
    clear_overlay_callback_pool();
    enable_special_black_overlay_pass();
    if (w->step4 == 0) {
        create_predefined_modal_text_callback(0x4A);
    } else {
        create_modal_for_tagged_text(0x14, (u8 *)w + BY_GAME(NFU(0x5C8), NF2(0x5E4)));
    }
    w->countdown = 0xA;
    fade_screen_in(0, 0xA);
}

/* Keeps the member notice up for five seconds, or until a button is pressed after about a second.
   Both games. */
void wait_member_notice(NetFrontWork *w) {
    s16 n = w->countdown++;

    if (n < 0x12C) {
        if (w->countdown < 0x4C) {
            return;
        }
        if (input_pressed((PAD_OK | PAD_BACK)) == 0) {
            return;
        }
    }
    w->step++;
    w->countdown = 0xA;
    fade_screen_out(0, 0xA);
}

/* Waits a moment, then closes the member notice's windows.
   Both games. */
void end_member_notice(u8 *w) {
    if (--*(s16 *)(w + 0x16) == 0) {
        (*(s8 *)(w + 0xE))++;
        clear_overlay_callback_pool();
    }
}

/* Leaves the member notice for the screen that enters the lobby's levels.
   Both games. */
void leave_member_notice(void) {
    reset_to_frontend_mode_11();
}

/* Does the same as leave_member_notice, as the notice's last step.
   Both games. */
void leave_member_notice_late(void) {
    reset_to_frontend_mode_11();
}

/* Opens the member notice screen; arg chooses between the game's message and the server's text.
   Both games. */
void open_member_notice_screen(u8 *w, u8 arg) {
    w[0] = 8;
    w[0xE] = 0;
    w[0xF] = 0;
    w[0x10] = 0;
    w[0x11] = arg;
    NetFront_ResetBackground(w);
}

/* Closes the keyboard and goes to the screen that enters the lobby's levels.
   Both games. */
void reset_to_frontend_mode_11(NetFrontWork *w) {
    SoftKeyboard_exit();
    w->unk0 = 0xB;
    w->unk1 = 0;
#ifdef VERSION_F2
    w->step2 = 0;
#else
    if (D_008B90A3[0] == 0) {
        w->step2 = 2;
    } else {
        w->step2 = 0;
    }
#endif
    w->step = 0;
    w->step3 = 0;
    w->step4 = 0;
    w->unk12 = 0;
    w->unk13 = 0;
    NetFront_ResetBackground((u8 *)w);
}

/* Screen 11: enters the lobby's levels (the answer in unk967 from on_enter_levels_answer), fades out for 16 frames,
   then returns to the mode 1 entry (1) or leaves to screen mode 4 (2). Waits while FrontEnd_HandleRequests holds it.
   Both games. */
void enter_lobby_levels(NetFrontWork *w) {
    if (FrontEnd_HandleRequests((u8 *)w) != 0) {
        return;
    }
    switch (w->step2) {
    case 0:
        w->step2++;
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0x1B, 0x1C);
        w->unk967 = 0;
        NET_ROOMS_STEP(w);
        LobbyReq_EnterLevels(0, 0, 0, on_enter_levels_answer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        fade_screen_out(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 0x10);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 3:
        if (--w->countdown < 0) {
            stop_three_stream_channels();
            start_music_if_idle(BY_GAME(0x3D, 3));
            w->step2 = 0;
        }
        break;
    case 4:
        if ((s8)w->unk967 == 1) {
            w->unk0 = 1;
            w->unk1 = 0;
            w->step = 0;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            w->unk12 = 0;
        } else if ((s8)w->unk967 == 2) {
            enter_screen_mode(4);
        }
        break;
    }
}

/* Creates the screen's widgets from its widget list.
   Both games. */
void spawn_screen_widgets(void) {
    ObWidgetDef *d;

    for (d = D_005ECB80; d->unk0 >= 0; d++) {
#ifdef VERSION_F2
        u8 *o = (u8 *)alloc_menu_widget_obj(d);

        if (o == 0) {
            return;
        }
        if (*(u16 *)(o + 0x22) == 0xAD) {
            *(s32 *)(o + 0x34) = -0xA;
            *(s32 *)(o + 0x30) = 2;
        } else {
            *(s32 *)(o + 0x30) = 1;
        }
#else
        if (alloc_menu_widget_obj(d) == 0) {
            return;
        }
#endif
    }
    enable_special_black_overlay_pass();
}

/* Draft: 3 words short, and the work area's address sits in s3 where the original keeps it in s0 from the start (frame
   and flow match), so most words differ by register. */
#ifdef NON_MATCHING
void draw_big_text(char *s, s32 x, s32 y, s32 centred, s32 width);

/* Draws the selected player's name, id, ranks and counts at the slot's positions.
   Both games. */
void func_005D0330(NetWidget *w) {
    NetListedView *v = (NetListedView *)gNetFront;
    NetMiniData *m;
    s32 centred;
    NetCardPos *p;
    char buf[0x40];

    switch (w->step) {
    case 0:
        w->step++;
        if (w->unk3 >= gNetFrontVars.playerCount) {
            w->drawn = 0;
            release_overlay_callback_record(w);
            return;
        }
        w->x = D_005ECBE0[w->unk3 * 8 + (gNetFrontVars.playerCount - 1) * 2];
        w->x = 1.25f * w->x;
        w->y = D_005ECBE2[w->unk3 * 8 + (gNetFrontVars.playerCount - 1) * 2];
    case 1:
        switch (gNetFrontVars.playerCount) {
        case 1:
            centred = 0;
            p = D_005ECC20;
            break;
        case 2:
            p = D_005ECC40;
            centred = w->unk3 == 0;
            break;
        case 3:
            p = D_005ECC70;
            centred = w->unk3 == 2;
            break;
        case 4:
            p = D_005ECCB0;
            centred = (w->unk3 & 1) == 0;
            break;
        default:
            release_overlay_callback_record(w);
            break;
        }
        p += w->unk3;
        m = (NetMiniData *)v->match[w->unk3].info;
        ui_draw_set_size(0x1C);
        ui_draw_set_color(0);
        if (m->kind == 0) {
            sprintf(buf, D_005FE678, get_scenario_name(m->id), D_005DE358[m->sub]);
        } else {
            s32 i = lookup_id_to_index(m->id);

            if (i < 0) {
                sprintf(buf, D_005FE680);
            } else {
                s32 n = get_alternate_character_name(i);

                if (n != 0) {
                    sprintf(buf, D_005FE688, n);
                } else {
                    sprintf(buf, D_005FE680);
                }
            }
        }
        draw_big_text(buf, p->pos[0], p->pos[1], centred, 0x1C);
        ui_draw_set_size(0x10);
        sprintf(buf, v->match[w->unk3].name);
        draw_big_text(buf, p->pos[2], p->pos[3], centred, 0x10);
        Text_WidenToDoubleByte(v->match[w->unk3].unk288, buf);
        draw_big_text(buf, p->pos[4], p->pos[5], centred, 0x10);
        sprintf(buf, D_005FE690);
        draw_big_text(buf, p->pos[6], p->pos[7], centred, 0x10);
        sprintf(buf, D_005FE6A0, m->unk4);
        draw_big_text(buf, p->pos[8], p->pos[9], centred, 0x10);
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}
#endif

/* Draws s at (x, y), scaled by 1.25; centred shifts it left by half its width of width per byte.
   Both games. */
void draw_big_text(char *s, s32 x, s32 y, s32 centred, s32 width) {
    s16 half;

    x = (s16)(1.25f * x);
    y = (s16)(1.25f * y);
    half = (u32)(width * strlen(s)) >> 1;
    if (centred) {
        x = (s16)((s16)x - half);
    }
    draw_lobby_text((s16)x, (s16)y, 0, s);
}

/* The answer to the match information request: goes on when it worked, else reads the server's message.
   Both games. */
void on_match_info_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x19, 0x1A)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0]++;
        } else {
            D_0062EB91[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* The log-out request's callback: when its answer is still awaited, moves the screen to its next step.
   Both games. */
void on_logout_answer(void) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x1A, 0x1B)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep2[0]++;
    }
}

/* The callback of entering the lobby's levels: when its answer is still awaited, goes to step 4 with unk967 set to 1
   on success, else 2.
   Both games. */
void on_enter_levels_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    NetFrontWork *w = (NetFrontWork *)gNetFront;

    if (gNetFront[0] != 6 && w->awaitedRequest == BY_GAME(0x1B, 0x1C)) {
        w->awaitedRequest = 0;
        w->step2 = 4;
        w->step3 = 0;
        if (res.val == 0) {
            w->unk967 = 1;
        } else {
            w->unk967 = 2;
        }
    }
}

/* Puts a memory card screen's work back to its first step and prepares the card work for save layout 0.
   Both games. */
void reset_card_screen(u8 *s) {
    s[0] = 0;
    s[1] = 0;
    s[4] = 0;
    McActInit(0);
}
