/* BOTH GAMES | online > lobby > rooms and floors > game_start.c */
/* NETWK.BIN. */
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_ver.h"
#include "common.h"
#include "netwk_widget.h"
#include "netwk_message_boxes.h"
#include "capcom/lbnet_proto.h"

extern s8 D_008B90A3[];
void func_00542840(u8 *);
void clear_task_busy_flag(u8 *);
void request_modal_close_by_id_or_all_marker(s32);
void SoftKeyboard_exit(void);
s32 func_00542890(u8 *);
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
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void on_match_info_answer(NetResult);
void clear_overlay_callback_pool(void);
void ui_sound_play_b(s32, s32);
void func_0034AAE0(void);
extern s8 D_0023C234[4];
void load_lobby_player_textures(s32, s32, s32);
void ui_sound_play_a(s32, s32);
void spawn_screen_widgets(void);
extern s32 D_008B910C[];
extern s8 D_008B90A5[];
void func_005BE060(u8 *);
void func_00821B50(s32);
void set_top_menu_state_4(void);
void on_logout_answer(void);
void configure_stream_channel_level_ramp(s32, s32, s32);
void release_audio_channel_zero_adapter(void);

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
void LobbyReq_EnterLevels(u16, u16, u16, void (*)(NetResult));
void on_enter_levels_answer(NetResult);
void stop_three_stream_channels(void);
void net_action_if_link_ready(s32);
void enter_screen_mode(s32);
typedef struct { s16 unk0; u8 pad2[0xA]; } ObWidgetDef;
extern ObWidgetDef D_005ECB80[];
s32 alloc_menu_widget_obj(ObWidgetDef *);
extern s8 D_0062E230[];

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
extern u8 D_0062EB90[];
extern s32 D_005DE358[];
extern char D_005FE678[];
extern char D_005FE680[];
extern char D_005FE688[];
extern char D_005FE690[];
extern char D_005FE6A0[];
void release_overlay_callback_record(NetWidget *);
void ui_draw_set_size(s32);
void ui_draw_set_color(s32);
s32 get_default_char_name_table_2(s32);
s32 lookup_id_to_index(s32);
s32 get_alternate_character_name(s32);
s32 sprintf(char *, const char *, ...);
void copy_multibyte_font_pairs(char *, char *);
void func_005D0330(NetWidget *w);
void func_00542BF0(s32, s32, s8, void *);
extern s8 D_0062E23F[];
extern u8 D_0062E65B[];
extern u8 D_0062E7F8[];
extern u8 D_0062EB91[];
void McActInit(s32 layout);

/* Opens the screen shown before the game starts: closes the keyboard and any message box, and clears the match
   buffer. */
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
    func_00542840(w);
    w[0x443] = 2;
    clear_task_busy_flag(w);
    request_modal_close_by_id_or_all_marker(0x4C);
    SoftKeyboard_exit();
    memset(((NetListedView *)w)->match, 0, sizeof(((NetListedView *)w)->match));
}

/* Counts the timer down, then goes on to the next phase with 150 frames on it. */
void wait_then_next_phase(u8 *w) {
    (*(s16 *)(w + 0x16))--;
    if (*(s16 *)(w + 0x16) < 0) {
        (*(s8 *)(w + 0xE))++;
        w[0xF] = 0;
        *(s16 *)(w + 0x16) = 0x96;
    }
}

/* The room scene's phases, by s[0xE]. */
void run_game_start_screen(u8 *w) {
    if (func_00542890(w) == 0) {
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

/* Takes the match information read from the lobby into the screen's room list and moves to the next phase. */
static inline void TakeMatchInfo(NetFrontWork *w) {
    MatchInfo info;
    s8 *tail;
    s32 i;

    w->unkE++;
    w->unkF = 0;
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
/* Shows a message, reads the match information and takes it. */
void read_match_info(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        w->unkF++;
        w->unk16 = 0x4C;
        create_predefined_modal_text_callback(0x62);
        break;
    case 1:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unkF++;
        }
        break;
    case 2:
        w->unkF++;
        timeout_counter_reset();
        w->unk42B = BY_GAME(0x19, 0x1A);
        cnLBS_Read_MatchInfomation(on_match_info_answer);
        break;
    case 3:
        timeout_counter_tick();
        break;
    case 4:
        TakeMatchInfo(w);
#ifndef VERSION_F2
        w->unk49A = 0;
#endif
        break;
    }
}


/* Waits a moment, closes the message and waits again before the next phase. */
void close_intro_message(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0xA;
        ui_sound_play_b(0, 0xA);
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            clear_overlay_callback_pool();
            w[0xF]++;
            *(s16 *)(w + 0x16) = 2;
            func_0034AAE0();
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

/* Lists each match player's character and loads their pictures. */
void take_match_characters(NetFrontWork *w) {
    s32 i;

    switch (w->unkF) {
    case 0:
        w->unkF++;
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
        w->unkE++;
        w->unkF = 0;
        w->unk16 = 0xA;
        ui_sound_play_a(0, 0xA);
        spawn_screen_widgets();
        break;
    }
}


/* Fades the sound out, closes the windows, logs out of the lobby server and starts the game. */
void leave_lobby_for_game(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        w->unkF++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        /* fallthrough */
    case 1:
        if (--w->unk16 < 0) {
            w->unkF++;
            w->unk16 = 0xA;
            ui_sound_play_b(0, 0xA);
            release_audio_channel_zero_adapter();
        }
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unkF++;
            clear_overlay_callback_pool();
        }
        break;
    case 3:
        if (--w->unk16 < 0) {
            w->unkF++;
            timeout_counter_reset();
            w->unk42B = BY_GAME(0x1A, 0x1B);
            cnLBS_LogoutLobbyServer(on_logout_answer);
        }
        break;
    case 4:
        timeout_counter_tick();
        break;
    case 5:
        D_008B910C[0] = 1;
        D_008B90A5[0] = 3;
#ifdef VERSION_F2
        D_0086BDEC[0] = cnLbc_CheckInFloorOrder(0);
        func_005BE060((u8 *)w);
#else
        func_005BE060((u8 *)w);
        func_00821B50(0);
#endif
        set_top_menu_state_4();
        break;
    }
}

/* Reads the match information again and takes it. */
void reread_match_info(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        w->unkF++;
        timeout_counter_reset();
        w->unk42B = BY_GAME(0x19, 0x1A);
        cnLBS_Read_MatchInfomation(on_match_info_answer);
        break;
    case 1:
        timeout_counter_tick();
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


/* Does the same as leave_lobby_for_game after the match information was read again. */
void leave_lobby_after_reread(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        w->unkF++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        /* fallthrough */
    case 1:
        w->unkF++;
        w->unk16 = 0xA;
        ui_sound_play_b(0, 0xA);
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unkF++;
            clear_overlay_callback_pool();
#ifndef VERSION_F2
            clear_lobby_avatar_slots();
#endif
        }
        break;
    case 3:
        if (--w->unk16 < 0) {
            w->unkF++;
            timeout_counter_reset();
            w->unk42B = BY_GAME(0x1A, 0x1B);
            cnLBS_LogoutLobbyServer(on_logout_answer);
        }
        break;
    case 4:
        timeout_counter_tick();
        break;
    case 5:
        D_008B910C[0] = 1;
        D_008B90A5[0] = 3;
#ifdef VERSION_F2
        D_0086BDEC[0] = cnLbc_CheckInFloorOrder(0);
        func_005BE060((u8 *)w);
#else
        func_005BE060((u8 *)w);
        func_00821B50(0);
#endif
        set_top_menu_state_4();
        break;
    }
}

/* Runs the member notice screen's current step. */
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

/* First step of the member notice: stops the music and plays the opening sound. */
void start_member_notice(u8 *w) {
    (*(s8 *)(w + 0xE))++;
    release_audio_channel_zero_adapter();
    ui_sound_play_b(0, 1);
}

/* Shows the member notice: the game's own message, or the server's text. */
void open_member_notice_text(NetFrontWork *w) {
    w->unkE++;
    w->unk16 = 0;
    clear_overlay_callback_pool();
    enable_special_black_overlay_pass();
    if (w->unk11 == 0) {
        create_predefined_modal_text_callback(0x4A);
    } else {
        create_modal_for_tagged_text(0x14, (u8 *)w + BY_GAME(0x5C8, 0x5E4));
    }
    w->unk16 = 0xA;
    ui_sound_play_a(0, 0xA);
}

/* Keeps the member notice up for five seconds, or until a button is pressed after about a second. */
void wait_member_notice(NetFrontWork *w) {
    s16 n = w->unk16++;

    if (n < 0x12C) {
        if (w->unk16 < 0x4C) {
            return;
        }
        if (input_pressed(0x30) == 0) {
            return;
        }
    }
    w->unkE++;
    w->unk16 = 0xA;
    ui_sound_play_b(0, 0xA);
}

/* Waits a moment, then closes the member notice's windows. */
void end_member_notice(u8 *w) {
    if (--*(s16 *)(w + 0x16) == 0) {
        (*(s8 *)(w + 0xE))++;
        clear_overlay_callback_pool();
    }
}

/* Leaves the member notice for the screen that enters the lobby's levels. */
void leave_member_notice(void) {
    reset_to_frontend_mode_11();
}

/* Does the same as leave_member_notice, as the notice's last step. */
void leave_member_notice_late(void) {
    reset_to_frontend_mode_11();
}

/* Opens the member notice screen; arg chooses between the game's message and the server's text. */
void open_member_notice_screen(u8 *w, u8 arg) {
    w[0] = 8;
    w[0xE] = 0;
    w[0xF] = 0;
    w[0x10] = 0;
    w[0x11] = arg;
    func_00542840(w);
}

/* Closes the keyboard and goes to the screen that enters the lobby's levels. */
void reset_to_frontend_mode_11(NetFrontWork *w) {
    SoftKeyboard_exit();
    w->unk0 = 0xB;
    w->unk1 = 0;
#ifdef VERSION_F2
    w->unkF = 0;
#else
    if (D_008B90A3[0] == 0) {
        w->unkF = 2;
    } else {
        w->unkF = 0;
    }
#endif
    w->unkE = 0;
    w->unk10 = 0;
    w->unk11 = 0;
    w->unk12 = 0;
    w->unk13 = 0;
    func_00542840((u8 *)w);
}

/* Screen 11: enters the lobby's levels (the answer in unk967 from on_enter_levels_answer), fades out for 16 frames,
   then returns to the mode 1 entry (1) or leaves to screen mode 4 (2). Waits while func_00542890 holds it. */
void enter_lobby_levels(NetFrontWork *w) {
    if (func_00542890((u8 *)w) != 0) {
        return;
    }
    switch (w->unkF) {
    case 0:
        w->unkF++;
        timeout_counter_reset();
        w->unk42B = BY_GAME(0x1B, 0x1C);
        w->unk967 = 0;
        LobbyReq_EnterLevels(0, 0, 0, on_enter_levels_answer);
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        ui_sound_play_b(0, 0xA);
        configure_stream_channel_level_ramp(0, 0, 0x10);
        w->unkF++;
        w->unk16 = 0x10;
        break;
    case 3:
        if (--w->unk16 < 0) {
            stop_three_stream_channels();
            net_action_if_link_ready(BY_GAME(0x3D, 3));
            w->unkF = 0;
        }
        break;
    case 4:
        if ((s8)w->unk967 == 1) {
            w->unk0 = 1;
            w->unk1 = 0;
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            w->unk12 = 0;
        } else if ((s8)w->unk967 == 2) {
            enter_screen_mode(4);
        }
        break;
    }
}

/* Creates the screen's widgets from its widget list. */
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

/* Draws the selected player's name, id, ranks and counts at the slot's positions. */
void func_005D0330(NetWidget *w) {
    NetListedView *v = (NetListedView *)D_0062E230;
    NetMiniData *m;
    s32 centred;
    NetCardPos *p;
    char buf[0x40];

    switch (w->unk4) {
    case 0:
        w->unk4++;
        if (w->unk3 >= D_0062EB90[0]) {
            w->unk1 = 0;
            release_overlay_callback_record(w);
            return;
        }
        w->unk26 = D_005ECBE0[w->unk3 * 8 + (D_0062EB90[0] - 1) * 2];
        w->unk26 = 1.25f * w->unk26;
        w->unk28 = D_005ECBE2[w->unk3 * 8 + (D_0062EB90[0] - 1) * 2];
    case 1:
        switch (D_0062EB90[0]) {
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
            sprintf(buf, D_005FE678, get_default_char_name_table_2(m->id), D_005DE358[m->sub]);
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
        copy_multibyte_font_pairs(v->match[w->unk3].unk288, buf);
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

/* Draws s at (x, y), scaled by 1.25; centred shifts it left by half its width of width per byte. */
void draw_big_text(char *s, s32 x, s32 y, s32 centred, s32 width) {
    s16 half;

    x = (s16)(1.25f * x);
    y = (s16)(1.25f * y);
    half = (u32)(width * strlen(s)) >> 1;
    if (centred) {
        x = (s16)((s16)x - half);
    }
    func_00542BF0((s16)x, (s16)y, 0, s);
}

/* The answer to the match information request: goes on when it worked, else reads the server's message. */
void on_match_info_answer(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x19, 0x1A)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E23F[0]++;
        } else {
            D_0062EB91[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

/* The log-out request's callback: when its answer is still awaited, moves the screen to its next step. */
void on_logout_answer(void) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x1A, 0x1B)) {
        D_0062E65B[0] = 0;
        D_0062E23F[0]++;
    }
}

/* The callback of entering the lobby's levels: when its answer is still awaited, goes to step 4 with unk967 set to 1
   on success, else 2. */
void on_enter_levels_answer(NetResult res) {
    NetFrontWork *w = (NetFrontWork *)D_0062E230;

    if (D_0062E230[0] != 6 && w->unk42B == BY_GAME(0x1B, 0x1C)) {
        w->unk42B = 0;
        w->unkF = 4;
        w->unk10 = 0;
        if (res.val == 0) {
            w->unk967 = 1;
        } else {
            w->unk967 = 2;
        }
    }
}

/* Puts a memory card screen's work back to its first step and prepares the card work for save layout 0. */
void reset_card_screen(u8 *s) {
    s[0] = 0;
    s[1] = 0;
    s[4] = 0;
    McActInit(0);
}
