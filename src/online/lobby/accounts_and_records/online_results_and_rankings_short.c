/* BOTH GAMES | online > lobby > accounts and records > online_results_and_rankings_short.c */
/* NETWK.BIN: short functions of the online results and rankings screens. */
#include "common.h"
#include "netwk_ver.h"
#include "menu_ver.h"
#include "netwk_front.h"
#include "netwk_widget.h"

typedef struct {
    u32 unk0, unk4, unk8, unkC, unk10, unk14;
    u8 unk18, unk19, unk1A;
} NetPadState;
extern NetPadState gNetPad;

extern s8 D_0062E243[];
extern s8 D_0062E244[];
extern s8 D_0062E659[];
extern u8 gNetFrontAwaitedRequest[];
extern s8 gNetFrontStep[];
extern s8 gNetFrontStep2[];
extern s8 gNetFrontStep3[];
extern s8 gNetFrontStep4[];
extern s8 gLobbyMessage[];
extern s8 gNetFront[];
extern s8 gNetFrontSubStep[];
extern s8 gLobbyScreen[];
extern u8 gBrowserKeepAccount;
int clr_move_work();
int is_typing_key_pressed();
#ifdef VERSION_F2
int RoomList_Enter();
#endif
int AccountPage_Start();

#ifndef VERSION_F2
char D_005FA390[16] = "%3d%s";
#endif

/* Opens the chat line when a character key or the pad's 0x200 was pressed; returns whether it did.
   File 1 only. */
s32 open_chat_line_on_key(void) {
    if (is_typing_key_pressed() != 0) {
        D_0062E244[0] = 0;
        D_0062E243[0] += 1;
        return 1;
    }
    return 0;
}

extern u32 gScreenWorkMem[];
extern s8 gChatFocus[];
typedef struct { u8 pad[0xE74 + F2_REG(0, 0x190, 0x4E4)]; s32 unkE74; s32 unkE78; s32 unkE7C; } NetScroll;

extern s8 gChatFocus[], D_0062E243[], D_0062E244[];
extern char D_0062E778[];
extern u8 D_00306645[];
s8 SoftKeyboard_alive_check(void);
void SoftKeyboard_pos_set(f32, s16);
void SoftKeyboard_set(s32, u8, u16, char *);
s32 SoftKeyboard_move();
s32 func_005A8E20(char *);
void cnLBS_Send_ChatMessage();
void SoftKeyboard_exit(void);
void request_bank1_sound_no_owner(s32, s32);
void request_bank12_sound_by_event(s32);
s32 input_pressed(s32);
void *memset(void *, int, unsigned int);
unsigned strlen(const char *);
/* Sends what the keyboard holds as a chat line.
   File 1 only. */
static inline void SendChat(void) {
    cnLBS_Send_ChatMessage((u8)(D_00306645[0] + 1), D_0062E778, (u16)strlen(D_0062E778));
}

/* NOT USED BY FILE 2: its own is in online/lobby/chat/chat_line_f2.c. */
/* The chat line: while the keyboard is up, sends the line on OK (Enter also checks it first) and returns 1; else
   button 0x100 turns the chat window on and off and 0x10 closes it.
   File 1 only. */
s32 run_chat_line(void) {
    if (D_0062E243[0] != 0) {
        if (D_0062E244[0] == 0) {
            D_0062E244[0]++;
            memset(D_0062E778, 0, 0x80);
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(0, 0, 0x24, D_0062E778);
            request_bank1_sound_no_owner(0, 0x42);
        } else {
            if (!SoftKeyboard_alive_check()) {
                D_0062E243[0] = 0;
                D_0062E244[0] = 0;
                return 1;
            }
            switch ((s8)SoftKeyboard_move(D_0062E778, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
            case 0:
                if (strlen(D_0062E778) != 0) {
                    SendChat();
                    memset(D_0062E778, 0, 0x80);
                    D_0062E243[0] = 0;
                    D_0062E244[0] = 0;
                    SoftKeyboard_exit();
                }
                break;
            case 1:
#ifdef VERSION_F1_US
                func_005A8E20(D_0062E778);
                if (strlen(D_0062E778) != 0) {
#else
                if (func_005A8E20(D_0062E778) != 0 && strlen(D_0062E778) != 0) {
#endif
                    SendChat();
                }
                D_0062E243[0] = 0;
                D_0062E244[0] = 0;
                /* fallthrough */
            case -1:
                SoftKeyboard_exit();
                break;
            }
        }
        return 1;
    }
    if (input_pressed(0x100) != 0) {
        gChatFocus[0] ^= 1;
        if (gChatFocus[0] == 0) {
            request_bank12_sound_by_event(2);
        } else {
            request_bank12_sound_by_event(1);
        }
    } else if (gChatFocus[0] != 0 && input_pressed(PAD_BACK) != 0) {
        gChatFocus[0] = 0;
        request_bank12_sound_by_event(2);
        return 1;
    }
    return gChatFocus[0];
}

/* Goes on to the next of the chat window's 50 lines, dropping the oldest when they are used up. A window that is
   shown and at its end moves along.
   Both games. */
void advance_chat_window_line(void) {
    NetScroll *s = (NetScroll *)(gScreenWorkMem[0] + BY_GAME(0xD7640, F2_WEST(0xC2100, 0xC8000)));

    s->unkE74++;
    if (s->unkE74 >= 0x32) {
        s->unkE74 -= 0x32;
    }
    if (s->unkE74 == s->unkE7C) {
        s32 old = s->unkE7C;

        s->unkE7C = old + 1;
        if (s->unkE7C >= 0x32) {
            s->unkE7C -= 0x32;
        }
        if (gChatFocus[0] != 0 && old == s->unkE78) {
            s->unkE78 = s->unkE7C;
        }
    }
}

extern u8 D_0023C1BC;

/* The list's "next" key with key repeat: 1 for a step of one, 5 for a page, 0 for nothing.
   Both games. */
s32 List_ReadUpKey(void) {
    NetPadState *pad = &gNetPad;

    if (gNetPad.unk8 & 0x10001) {
        D_0023C1BC = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x52) {
        D_0023C1BC = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x4B) {
        D_0023C1BC = 0x14;
        return 5;
    }
    if (D_0023C1BC != 0) {
        D_0023C1BC--;
        return 0;
    }
    if (pad->unk0 & 0x10001) {
        D_0023C1BC = 4;
        return 1;
    }
    if (pad->unk18 == 0x52) {
        D_0023C1BC = 4;
        return 1;
    }
    if (pad->unk18 == 0x4B) {
        D_0023C1BC = 4;
        return 5;
    }
    return 0;
}

/* The answer to logging out or leaving (ConnectionEnded_RunLeaveSteps): goes on to its caption.
   Both games. */
void handle_logout_answer(void) {
    if (gNetFrontAwaitedRequest[0] == BY_GAME(0x1F, 0x20)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (D_0062E659[0] == 2) {
            D_0062E659[0] += 1;
        }
    }
}

void init_dir3_room_frontend(void);
void request_modal_close_by_id_or_all_marker(s32);

u8 *allocate_first_free_overlay_callback();
void func_005ABC90(NetWidget *o);
extern s8 gLobbyCount[];
extern u8 D_0062E677[];
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);

/* Puts up the lobby list: its widgets, its header and the black background.
   File 1 only. */
void func_005ABC10(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != 0) {
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = 0x3C;
        *(s32 *)(t + 0x30) = 1;
        t[2] = 0;
        *(void **)(t + 0xC) = (void *)func_005ABC90;
        spawn_menu_widgets_from_table(6, 0, D_0062E677, gLobbyCount[0]);
        spawn_room_header_widget(6);
        enable_special_black_overlay_pass();
    }
}

extern NetListLine *D_005DDFC4[];
extern s16 D_005E97C8[];
extern s8 D_0062E676[];
/* A view of a per-floor count of the plaza list at its address (one every 0x15C). */
typedef struct { u16 unk0; u8 unk2[0x15A]; } NetFloorCount;
extern NetFloorCount D_0062BED2[];
extern char D_005FA390[];
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
void draw_lobby_text(s32, s32, s8, void *);
int sprintf(char *, const char *, ...);
void release_overlay_callback_record();

/* The room list's widgets: the cursor bar and marks (by unk2), and with unk2 0 the selected floor's name and
   number under their captions.
   File 1 only. */
void func_005ABC90(NetWidget *o) {
    char buf[0x50];
    NetListLine *line;
    s32 n;

    switch (o->step) {
    case 0:
        o->step++;
        o->y = 0;
        o->x = 0;
        switch (o->channel) {
        case 2:
            o->colour = 0xFF804000;
            o->fadeSpeed = 1;
            /* fallthrough */
        case 1:
            o->y = D_005E97C8[o->unk3];
            break;
        }
        /* fallthrough */
    case 1:
        o->drawn = 0;
        if (o->unk3 < *(u16 *)gLobbyCount) {
            o->drawn = 1;
            if (o->channel == 0) {
                line = D_005DDFC4[0];
                n = D_0062E676[0] + (s8)D_0062E677[0];
                ui_draw_set_size(line[0].size);
                ui_draw_set_color((s8)line[0].unk2);
                draw_lobby_text(line[0].x, line[0].y, line[0].align, line[0].text);
                sprintf(buf, D_005FA390, D_0062BED2[n].unk0, line[1].text);
                draw_lobby_text(line[1].x, line[1].y, line[1].align, buf);
                ui_draw_set_size(line[2].size);
                ui_draw_set_color((s8)line[2].unk2);
                draw_lobby_text(line[2].x, line[2].y, line[2].align, line[2].text);
            }
        }
        break;
    case 2:
        release_overlay_callback_record(o);
        break;
    }
}

/* The answer to entering a lobby: opens the room list, or goes back to the first step.
   Both games. */
void handle_lobby_enter_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            init_dir3_room_frontend();
        } else {
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

extern NetPlazaInfo PlazaInfo[];
void Lb_mix_init_member(void);
extern s8 gNetFront[], D_0062E231[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u8 gLobbyFloor[];
void NetFront_ResetBackground(u8 *);

/* Opens the room list from its first step with the rooms cleared. File 1 also closes the keyboard and the chat
   window.
   File 1 only. */
#ifdef VERSION_F2
extern u8 gLobbyRecords[], gLobbySelection[], gLobbyArea[], gLobbyFloor[];
/* File 2 only. */
void init_dir3_room_frontend(void) {
    D_0062E231[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyRecords, 0, F2_WEST(0x1464, 0x828));
    memset(gLobbySelection, 0, 0x20);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    ListRefresh_Start(gNetFront, 1);
#endif
}
#else
void init_dir3_room_frontend(void) {
    SoftKeyboard_exit();
    Lb_mix_init_member();
    D_0062E231[0] = 0;
    gNetFront[0] = 3;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}
#endif

/* Goes to step 4 of the room list, at the place how names, and closes every dialog and the keyboard.
   Both games. */
void switch_front_subscreen(s8 *w, s32 how) {
    switch (how) {
    case 0:
        w[0xE] = 4;
        w[0xF] = 0;
        w[0x10] = 2;
        w[0x11] = 0;
        break;
    case 1:
        w[0xE] = 4;
        w[0xF] = BY_GAME(0, 3);
        w[0x10] = 0;
        w[0x11] = 0;
        break;
    case 2:
        w[0xE] = 4;
        w[0xF] = 2;
        w[0x10] = 0;
        w[0x11] = 0;
        break;
    case 3:
        w[0xE] = 4;
        w[0xF] = 2;
        w[0x10] = 2;
        w[0x11] = 0;
        break;
    }
    w[1] = 0;
    w[BY_GAME(NFU(0x962), NF2(0x98A))] = 0;
    NetFront_ResetBackground((u8 *)w);
    request_modal_close_by_id_or_all_marker(0x4C);
    w[0x443] = 1;
    w[BY_GAME(0x458, 0x45C)] = 2;
    w[BY_GAME(0x459, 0x45D)] = 2;
    SoftKeyboard_exit();
}

/* Shows a dialog (unk15) in step 4 of the room list.
   Both games. */
void show_lobby_message(s8 message) {
    gLobbyMessage[0] = message;
    gNetFrontStep3[0] = 0;
    gNetFrontStep[0] = 4;
    gNetFrontStep2[0] = 1;
    gNetFrontStep4[0] = 0;
}

void start_room_list_request();
void select_room_status_route();
void dispatch_room_join_frontend_seven_phases();
void dispatch_room_leave_modal();
void run_room_entry_steps();
s32 FrontEnd_HandleRequests(u8 *);
void run_room_list_phase(u8 *);
void run_member_page(u8 *);
void service_member_lookup_modal(u8 *);
void func_005A9930(u8 *);

#ifdef VERSION_F2
void MemberPage_Run();
s32 UserSearch_Step();
void UserSearch_Close();
s32 Mailbox_Run(u8 *w);
void Mailbox_Close();
void FriendPage_Run();
#endif
/* A frame of the room list: unless FrontEnd_HandleRequests takes it, runs the screen unk1 names.
   Both games. */
void run_lobby_subscreen(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            run_room_list_phase(w);
            break;
#ifdef VERSION_F2
        case 1:
            MemberPage_Run(w);
            break;
        case 2:
            if (UserSearch_Step(w) != 0) {
                UserSearch_Close(w, 1);
            }
            break;
        case 3: {
            s32 r = Mailbox_Run(w);

            if (r == 1 || r == -2) {
                Mailbox_Close(w);
            }
            break;
        }
        case 9:
            FriendPage_Run(w);
            break;
#else
        case 1:
            run_member_page(w);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        case 3:
            func_005A9930(w);
            break;
#endif
        }
    }
}

/* Runs the room list's step unkE.
   Both games. */
void run_room_list_phase(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        start_room_list_request(o);
        break;
    case 1:
        select_room_status_route(o);
        break;
    case 2:
        dispatch_room_join_frontend_seven_phases(o);
        break;
    case 3:
        run_room_entry_steps(o);
        break;
    case 4:
        dispatch_room_leave_modal(o);
        break;
    }
}

void select_room_as_host();
void RoomEntry_ReadRules();
void RoomEntryScreen_Run();
void RoomSearch_EditText();
void Room_Make();
/* Runs the step unkF of step 3 of the room list.
   Both games. */
void run_room_entry_steps(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        select_room_as_host(o);
        break;
    case 1:
        RoomEntry_ReadRules(o);
        break;
    case 2:
        RoomEntryScreen_Run(o);
        break;
    case 3:
        RoomSearch_EditText(o);
        break;
    case 4:
        Room_Make(o);
        break;
    }
}

extern u8 gNetFrontServerMessage[];
extern u8 D_0062EB7E[];
void cnLBS_Get_ServerMessage(void *);
void show_lobby_message(s8);

void CharChoice_Build(NetFrontWork *);
void start_request_timeout();
s32 wait_request_or_leave(void);
s32 cnLbc_CheckInFloorOrder(s32);
s32 cnLBS_RoomCreate();
void handle_room_create_answer(NET_RES_T);

/* The first step of making a room: asks the server for the one picked and waits.
   Both games. */
void select_room_as_host(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        CharChoice_Build(w);
        w->step3++;
        start_request_timeout();
        w->unk94E = 0;
        w->awaitedRequest = BY_GAME(9, 10);
        cnLBS_RoomCreate((u16)cnLbc_CheckInFloorOrder(2), handle_room_create_answer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

/* The answer to making a room: goes on as its host, or shows the server's message.
   Both games. */
void handle_room_create_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(9, 10)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            D_0062EB7E[0] = 1;
            gNetFrontStep2[0] = 1;
            gNetFrontStep3[0] = 0;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            show_lobby_message(0x14);
        }
    }
}

/* The answer to request 0xA of unk42B (File 2: 0xB): goes on to the next step, or shows message 0x48.
   Both games. */
void func_005AF970(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xA, 0xB)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            show_lobby_message(0x48);
        }
    }
}

/* The answer to sending the new room's settings: goes on to the next step.
   File 1 only. */
void RoomSettings_OnResult(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xB)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* The answer to setting the room's attributes: goes on to the next step.
   File 1 only. */
void RoomAttributes_OnResult(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xD)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* The answer to sending our short record: goes on to the next step, whether it arrived or not.
   Both games. */
void handle_short_record_send_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

/* The answer to asking for the room's rules: goes on to the next step, or shows message 0x48.
   Both games. */
void handle_room_rules_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xE, 0xF)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            show_lobby_message(0x48);
        }
    }
}

/* The answer to asking for the room's members: goes on to the next step.
   Both games. */
void handle_room_members_answer(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == BY_GAME(0xF, 0x10))) {
        gNetFrontAwaitedRequest[0] = 0;
        if (gNetFront[0] != 6) {
            gNetFrontStep3[0] += 1;
        }
    }
}

void enter_screen_mode(s32);

void FrontEnd_ResetToSecondScreen(void);

/* The answer to leaving the lobby: goes back to the lobby list, or to the first step when it failed.
   Both games. */
void handle_leave_lobby_answer(NET_RES(r)) {
    NET_RES_TAKE(r)
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == BY_GAME(0x11, 0x12)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (r.val == 0) {
            FrontEnd_ResetToSecondScreen();
        } else {
#ifdef VERSION_F1_US
            enter_screen_mode(4);
#else
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
#endif
        }
    }
}

/* The answer to leaving the room: opens the room list again, or goes to screen mode 4 when it failed.
   Both games. */
void func_005AFC50(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x12, 0x13)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
#ifdef VERSION_F2
            RoomList_Enter(gLobbyFloor[0]);
#else
            init_dir3_room_frontend();
#endif
        } else {
            enter_screen_mode(4);
        }
    }
}

extern s8 D_0062EBA9[];

/* The answer to leaving the room (request 0x13): goes back to the room list's first step, or to screen mode 4 when
   it failed.
   File 1 only. */
void func_005AFCC0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x13) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0] = 0;
            D_0062EBA9[0] = -1;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* The answer to entering a room: goes on to the next step, or shows the server's message.
   Both games. */
void handle_room_enter_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x10, 0x11)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            show_lobby_message(0x14);
        }
    }
}

/* Goes on to the next sub-step, unk12.
   File 1 only. */
void advance_screen_sub_step(void) {
    if (gNetFront[0] != 6) {
        gNetFrontSubStep[0] += 1;
    }
}

extern u16 D_0062E682[], D_0062E684[];
void cnetGet_Room_LastRecvNumber(u16 *);
void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

typedef struct { u16 unk0; u8 unk2[0x15A]; } NetPlazaMark;
extern NetPlazaMark D_006294A6[];
void Lobby_ReadRoomJoinedUsers(u16, u8 *);

extern u8 gRoomMembers[];
void cnLBS_Get_RoomMemberList(u16, u8 *, u8 *, u8 *);

typedef struct { char name[sizeof(NetRoomRec)]; } NetSlotName;
typedef struct { u8 unk0[BY_GAME(F1_US(0x2C24, 0x2E44), F2_WEST(0x2E6C, 0x30AC))]; NetSlotName slots[4]; } NetSlotsView;
extern char D_00631CF4[];
int strcmp(const char *, const char *);

/* The next room slot from i that is listed and is not D_00631CF4's, going up when dir is set and down when not; i
   itself when there is none.
   Both games. */
s32 RoomSlot_FindNextListed(s32 i, s32 dir) {
    s32 n = 0;
    s32 start = i;

    do {
        if (dir == 0) {
            i--;
        } else {
            i++;
        }
        i &= 3;
        if (((NetSlotsView *)gNetFront)->slots[i].name[0] != 0 &&
            strcmp(D_00631CF4, ((NetSlotsView *)gNetFront)->slots[i].name) != 0) {
            goto found;
        }
        n++;
    } while (n <= 4);
    i = start;
found:
    return i;
}

void reset_screen_object_and_close_keyboard(u8 *);
void create_modal_for_tagged_text();
void complete_handoff_exit();
s32 Annex_RequestExit();

/* Shows message 0x14 for 0x4C frames and then runs reset_screen_object_and_close_keyboard; its third step leaves the
   annex (request 0x6211)
   and waits.
   Both games. */
void func_005B3B30(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0x4C;
        create_modal_for_tagged_text(0x14, w + BY_GAME(NFU(0x5C8), NF2(0x5E4)));
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            reset_screen_object_and_close_keyboard((u8 *)gNetFront);
        }
        break;
    case 2:
        w[0xF]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x21, 0x22);
        Annex_RequestExit(complete_handoff_exit);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}

/* The answer to asking for a room's members: reads the four slots' ids, names and records.
   Both games. */
void handle_room_member_slots_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, 4 * sizeof(NetRoomRec));
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * sizeof(NetRoomRec);

                cnLBS_Get_RoomMemberList(i, r + BY_GAME(F1_US(0x2C24, 0x2E34), F2_WEST(0x2E6C, 0x309C)), r + BY_GAME(F1_US(0x2C2C, 0x2E44), F2_WEST(0x2E74, 0x30AC)),
                        r + BY_GAME(F1_US(0x2C40, 0x2E58), F2_WEST(0x2E88, 0x30C0)));
            }
        }
    }
}

extern u8 D_006294B8[][0x15C];
extern s16 gLobbyDialogGrow[];
void cnLBS_Get_RoomProperty(u16, u8 *);

/* The answer to asking for the property of the room picked: keeps it, and its first byte in gLobbyDialogGrow; 0 when
   it failed.
   Both games. */
void handle_room_property_answer(NET_RES(r)) {
    NET_RES_TAKE(r)
    if (gNetFront[0] != 6) {
        u32 n = gLobbyFloor[0];

        if (r.val == 0) {
            cnLBS_Get_RoomProperty(n, (u8 *)&PlazaInfo[n - 1] + 0x14);
            gLobbyDialogGrow[0] = D_006294B8[n][0];
        } else {
            *(s32 *)D_006294B8[n] = 0;
        }
    }
}

/* The answer to asking for the number of users in the room picked: keeps it, 0 when it failed.
   Both games. */
void handle_room_user_count_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 n = gLobbyFloor[0];

        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].unk2);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

/* The answer to asking who has entered a room's match: keeps the two counts, 0 when it failed.
   Both games. */
void handle_match_entry_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (res.val == 0) {
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
        u16 num; /* SLUS_207.65 keeps the room number in a local of its own */

        cnetGet_Room_LastRecvNumber(&num);
        cnLBS_Get_MatchEntryJoinUser(num, D_0062E682, D_0062E684);
#else
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
#endif
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}

typedef struct { u8 unk0; u8 unk1[0x15B]; } NetPlazaFlag;
extern NetPlazaFlag D_00629618[];
void Lobby_ReadRoomName(u16, u8 *);

/* The answer to asking for our room's name: keeps it, empty when it failed.
   Both games. */
void handle_room_name_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 i = cnLbc_CheckInFloorOrder(2) - 1;

        if (res.val == 0) {
            Lobby_ReadRoomName(i + 1, PlazaInfo[i].unk18);
        } else {
            D_00629618[i].unk0 = 0;
        }
    }
}

typedef struct { u16 unk0; u8 unk2[0x15A]; } NetPlazaCount;
extern NetPlazaCount D_00629604[], D_00629606[], D_00629608[], D_0062960A[], D_0062960C[];
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);

/* The answer to asking for our room's join information: keeps its five counts, 0 when it failed.
   Both games. */
void handle_room_join_info_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 i = cnLbc_CheckInFloorOrder(2) - 1;

        if (res.val == 0) {
            cnLBS_Get_RoomJoinInfo(i + 1, &PlazaInfo[i].unk4, &PlazaInfo[i].unk6, &PlazaInfo[i].unk8,
                                   &PlazaInfo[i].unkA, &PlazaInfo[i].unkC);
        } else {
            D_00629604[i].unk0 = 0;
            D_00629606[i].unk0 = 0;
            D_00629608[i].unk0 = 0;
            D_0062960A[i].unk0 = 0;
            D_0062960C[i].unk0 = 0;
        }
    }
}

/* The answer to asking for the room's rules: goes on to the next step, whether it came or not.
   Both games. */
void Room_TakeRulesAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x15, 0x16)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

/* The answer to setting the room's property to 1: goes on to the next step, or to step 2 of unkF 7 when it failed.
   Both games. */
void RoomPropertyOn_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x16, 0x17)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            gNetFrontStep2[0] = 7;
            gNetFrontStep3[0] = 2;
        }
    }
}

extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[];

/* The answer to setting the room's property to 0: goes on to the next step, or to unkF 6 when it failed.
   Both games. */
void RoomPropertyOff_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x17, 0x18)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            gNetFrontStep2[0] = 6;
            gNetFrontStep3[0] = 0;
        }
    }
}

/* The answer to leaving the room: opens the room list again, or goes back to the first step when it failed.
   Both games. */
void Room_TakeLeaveAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x18, 0x19)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
#ifdef VERSION_F2
            RoomList_Enter(gLobbyFloor[0]);
#else
            init_dir3_room_frontend();
#endif
        } else {
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* The answer to asking for the timing value: goes on to the next screen, or shows the server's message.
   Both games. */
void handle_timing_value_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x20, 0x21)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0]++;
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 4;
            gLobbyMessage[0] = 0x14;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        }
    }
}

/* Goes to screen 9 from its first step.
   Both games. */
void go_to_screen_9(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gLobbyScreen[0] = 9;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
}

/* Screen 9: goes on to screen 6 when gBrowserKeepAccount is set, else releases the pictures, effects, shells and items.
   Both games. */
void func_005BC370(void) {
    if (gBrowserKeepAccount != 0) {
        AccountPage_Start();
        return;
    }
    clr_move_work();
}

void alloc_room_browser_rows(void);
void create_predefined_modal_text_callback(s32);
int cnLBS_Read_RoomAllocation();
void consume_room_browse_results();
/* Opens the plaza list: clears the 30 entries, numbers them and asks the server for them.
   Both games. */
#ifdef VERSION_F2
void start_room_list_request(s8 *w) {
    s32 i;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[F2_WEST(0x974, 0x97C)] = 0;
        alloc_room_browser_rows();
        create_predefined_modal_text_callback(0x76);
        w[0x45A] = 1;
#if defined(NETFRONT_REGIONAL)
        ListRefresh_Stop(w);
#endif
        break;
    case 1:
        w[0xF]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            *(u16 *)((u8 *)PlazaInfo + i * 0x15C) = i + 1;
        }
        start_request_timeout();
        w[0x42B] = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, consume_room_browse_results);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
#else
void start_room_list_request(s8 *w) {
    s32 i;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[NFU(0x94C)] = 0;
        alloc_room_browser_rows();
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w[0xF]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            *(u16 *)((u8 *)PlazaInfo + i * 0x15C) = i + 1;
        }
        start_request_timeout();
        w[0x42B] = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, consume_room_browse_results);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
#endif

extern u16 gPlazaCount[];
extern u8 gPlazaList[];
void Cnet_GetPlazaCount(u16 *);
void cnLBS_Get_PlazaStatus(u16, u8 *);
void Lobby_ReadPlazaJoinedUsers(u16, u8 *);
void Cnet_GetAnnexMember(u16, u8 *, u8 *, u8 *);
char *strcpy(char *, const char *);
/* The answer to asking for the plazas: numbers them and takes their status and name, or the server's message.
   File 1 only. */
void handle_plaza_list_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;
    u8 *plaza;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetPlazaCount(gPlazaCount);
            for (i = 0; i < gPlazaCount[0]; i++) {
                plaza = gPlazaList + i * 0x15C;
                *(u16 *)plaza = i + 1;
                cnLBS_Get_PlazaStatus(i + 1, plaza + 0xE);
                Lobby_ReadPlazaJoinedUsers(i + 1, plaza + 2);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* The reply with the four slots' players: reads them and fills their name rows.
   File 1 only. */
void handle_room_member_names_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;
    u8 *row;
    u8 *slot;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, 4 * sizeof(NetRoomRec));
        if (res.val == 0) {
            row = (u8 *)(gScreenWorkMem[0] + 0xD8588);
            for (i = 0; i < 4; i++, row += sizeof(NetPlayerRec)) {
                slot = (u8 *)gNetFront + i * sizeof(NetRoomRec);
                Cnet_GetAnnexMember(i, slot + F1_US(0x2C24, 0x2E34), slot + F1_US(0x2C2C, 0x2E44), slot + F1_US(0x2C40, 0x2E58));
                memset(row, 0, sizeof(NetPlayerRec));
#ifdef VERSION_F1_US
                strcpy((char *)row + 0x14, (char *)slot + 0x2E34);
#endif
                strcpy((char *)row + 4, (char *)slot + F1_US(0x2C24, 0x2E44));
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
            gNetFrontStep2[0]++;
        }
    }
}

void Cnet_GetLobbyCount();
extern u8 gLobbyList[];
void Cnet_GetLobbyStatusAt(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u8 *);
void Lobby_CopyExplanation(u16, u8 *);
/* The answer to asking for the lobbies: numbers them and takes their status, name and explanation, or the server's
   message.
   File 1 only. */
void handle_lobby_list_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;
    u8 *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetLobbyCount(gLobbyCount);
#ifdef VERSION_F1_US
            if (*(u16 *)gLobbyCount == 0) {
                gNetFrontAwaitedRequest[0] = 0;
                cnLBS_Get_ServerMessage(gNetFrontServerMessage);
                gNetFrontStep2[0] = 0;
                gNetFrontStep[0] = 9;
                return;
            }
#endif
            for (i = 0; i < *(u16 *)gLobbyCount; i++) {
                lobby = gLobbyList + i * 0x15C;
                *(u16 *)lobby = i + 1;
                Cnet_GetLobbyStatusAt(i + 1, lobby + 0xE);
                Lobby_ReadLobbyJoinedUsers(i + 1, lobby + 2);
                Lobby_CopyExplanation(i + 1, lobby + 0x59);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep[0] = 4;
            gNetFrontStep2[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
#ifdef VERSION_F1_US
            gNetFrontStep2[0] = 0;
            gNetFrontStep[0] = 9;
#endif
        }
    }
}

/* The rows cycle_scenario_choices moves through. */
#define ROW_FIRST BY_GAME(0, 1)
#define ROW_LAST BY_GAME(4, 0xB)

/* Moves the row cursor left and right over the entries that exist, wrapping round.
   Both games. */
void cycle_scenario_choices(u8 *w) {
    s32 row = *(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534)));
    s32 tries;

    if (input_pressed(0x40004) != 0) {
        row--;
        tries = 0;
        if (row < ROW_FIRST) {
            row = ROW_LAST;
        }
        for (; *(s16 *)(w + BY_GAME(NFU(0x49E), NF2(0x4B2)) + row * 2) < 0;) {
            if (--row < ROW_FIRST) {
                row = ROW_LAST;
            }
            if (++tries > 0x10) {
                row = ROW_FIRST;
                break;
            }
        }
        if (*(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534))) != row) {
            request_bank12_sound_by_event(0);
        }
        *(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534))) = row;
    } else if (input_pressed(0x80008) != 0) {
        row++;
        tries = 0;
        if (row > ROW_LAST) {
            row = ROW_FIRST;
        }
        for (; *(s16 *)(w + BY_GAME(NFU(0x49E), NF2(0x4B2)) + row * 2) < 0;) {
            if (++row > ROW_LAST) {
                row = ROW_FIRST;
            }
            if (++tries > 0x10) {
                row = ROW_FIRST;
                break;
            }
        }
        if (*(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534))) != row) {
            request_bank12_sound_by_event(0);
        }
        *(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534))) = row;
    }
    *(s16 *)(w + 6) = ((s16 *)(w + BY_GAME(NFU(0x49E), NF2(0x4B2))))[*(s16 *)(w + BY_GAME(NFU(0x520), NF2(0x534)))];
}
#undef ROW_FIRST
#undef ROW_LAST

extern s32 gRoomRestTime[];
void Room_GetRestTime(u16, u16 *);

/* A room's number request (Lobby_AskRoomTimeLeft's callback): asks for the count of gLobbyFloor's room into
   gRoomRestTime, or
   clears it.
   Both games. */
void handle_room_count_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 id = gLobbyFloor[0];

        if (res.val == 0) {
            Room_GetRestTime(id, (u16 *)gRoomRestTime);
        } else {
            gRoomRestTime[0] = 0;
        }
    }
}
