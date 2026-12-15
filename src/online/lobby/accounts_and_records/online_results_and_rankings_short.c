/* BOTH GAMES | online > lobby > accounts and records > online_results_and_rankings_short.c */
/* NETWK.BIN: short functions of the online results and rankings screens. */
#include "common.h"
#include "netwk_front.h"
#include "netwk_widget.h"

typedef struct {
    u32 unk0, unk4, unk8, unkC, unk10, unk14;
    u8 unk18, unk19, unk1A;
} NetPadState;
extern NetPadState D_0062DCD0;

extern s8 D_0062E243[];
extern s8 D_0062E244[];
extern s8 D_0062E659[];
extern u8 D_0062E65B[];
extern s8 D_0062E23E[];
extern s8 D_0062E23F[];
extern s8 D_0062E240[];
extern s8 D_0062E241[];
extern s8 D_0062E245[];
extern s8 D_0062E230[];
extern s8 D_0062E242[];
extern s8 D_0062E64A[];
extern u8 D_0023BD3C;
int clr_move_work();
int test_text_entry_key_edge();
#ifdef VERSION_F2
int RoomList_Enter();
#endif
int func_005BDD00();

/* Opens the chat line when a character key or the pad's 0x200 was pressed; returns whether it did. */
s32 func_005A7C90(void) {
    if (test_text_entry_key_edge() != 0) {
        D_0062E244[0] = 0;
        D_0062E243[0] += 1;
        return 1;
    }
    return 0;
}

extern u32 D_003065F4[];
extern s8 D_0062E777[];
typedef struct { u8 pad[0xE74]; s32 unkE74; s32 unkE78; s32 unkE7C; } NetScroll;

extern s8 D_0062E777[], D_0062E243[], D_0062E244[];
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
/* Sends what the keyboard holds as a chat line. */
static inline void SendChat(void) {
    cnLBS_Send_ChatMessage((u8)(D_00306645[0] + 1), D_0062E778, (u16)strlen(D_0062E778));
}

/* NOT USED BY FILE 2: its own is in online/lobby/chat/chat_line_f2.c. */
/* The chat line: while the keyboard is up, sends the line on OK (Enter also checks it first) and returns 1; else
   button 0x100 turns the chat window on and off and 0x10 closes it. */
s32 func_005A7CE0(void) {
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
            switch ((s8)SoftKeyboard_move(D_0062E778, D_0062DCD0.unk0, D_0062DCD0.unk8 | D_0062DCD0.unk10)) {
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
                if (func_005A8E20(D_0062E778) != 0 && strlen(D_0062E778) != 0) {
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
        D_0062E777[0] ^= 1;
        if (D_0062E777[0] == 0) {
            request_bank12_sound_by_event(2);
        } else {
            request_bank12_sound_by_event(1);
        }
    } else if (D_0062E777[0] != 0 && input_pressed(0x10) != 0) {
        D_0062E777[0] = 0;
        request_bank12_sound_by_event(2);
        return 1;
    }
    return D_0062E777[0];
}

/* Goes on to the next of the chat window's 50 lines, dropping the oldest when they are used up. A window that is
   shown and at its end moves along. */
void func_005A7F60(void) {
    NetScroll *s = (NetScroll *)(D_003065F4[0] + BY_GAME(0xD7640, 0xC2100));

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
        if (D_0062E777[0] != 0 && old == s->unkE78) {
            s->unkE78 = s->unkE7C;
        }
    }
}

extern u8 D_0023C1BC;

/* The list's "next" key with key repeat: 1 for a step of one, 5 for a page, 0 for nothing. */
s32 func_005A7FF0(void) {
    NetPadState *pad = &D_0062DCD0;

    if (D_0062DCD0.unk8 & 0x10001) {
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

/* The answer to logging out or leaving (func_005A9690): goes on to its caption. */
void func_005A98C0(void) {
    if (D_0062E65B[0] == BY_GAME(0x1F, 0x20)) {
        D_0062E65B[0] = 0;
        if (D_0062E659[0] == 2) {
            D_0062E659[0] += 1;
        }
    }
}

void init_dir3_room_frontend(void);
void request_modal_close_by_id_or_all_marker(s32);

u8 *allocate_first_free_overlay_callback();
void func_005ABC90(NetWidget *o);
extern s8 D_0062DCBE[];
extern u8 D_0062E677[];
void spawn_menu_widgets_from_table(s32, s32, void *, s32);
void spawn_room_header_widget(s32);
void enable_special_black_overlay_pass(void);

/* Puts up the lobby list: its widgets, its header and the black background. */
void func_005ABC10(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != 0) {
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = 0x3C;
        *(s32 *)(t + 0x30) = 1;
        t[2] = 0;
        *(void **)(t + 0xC) = (void *)func_005ABC90;
        spawn_menu_widgets_from_table(6, 0, D_0062E677, D_0062DCBE[0]);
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
void func_00542BF0(s32, s32, s8, void *);
int sprintf(char *, const char *, ...);
void release_overlay_callback_record();

/* The room list's widgets: the cursor bar and marks (by unk2), and with unk2 0 the selected floor's name and
   number under their captions. */
void func_005ABC90(NetWidget *o) {
    char buf[0x50];
    NetListLine *line;
    s32 n;

    switch (o->unk4) {
    case 0:
        o->unk4++;
        o->unk28 = 0;
        o->unk26 = 0;
        switch (o->unk2) {
        case 2:
            o->unk2C = 0xFF804000;
            o->unk3A = 1;
            /* fallthrough */
        case 1:
            o->unk28 = D_005E97C8[o->unk3];
            break;
        }
        /* fallthrough */
    case 1:
        o->unk1 = 0;
        if (o->unk3 < *(u16 *)D_0062DCBE) {
            o->unk1 = 1;
            if (o->unk2 == 0) {
                line = D_005DDFC4[0];
                n = D_0062E676[0] + (s8)D_0062E677[0];
                ui_draw_set_size(line[0].size);
                ui_draw_set_color((s8)line[0].unk2);
                func_00542BF0(line[0].x, line[0].y, line[0].align, line[0].text);
                sprintf(buf, D_005FA390, D_0062BED2[n].unk0, line[1].text);
                func_00542BF0(line[1].x, line[1].y, line[1].align, buf);
                ui_draw_set_size(line[2].size);
                ui_draw_set_color((s8)line[2].unk2);
                func_00542BF0(line[2].x, line[2].y, line[2].align, line[2].text);
            }
        }
        break;
    case 2:
        release_overlay_callback_record(o);
        break;
    }
}

/* The answer to entering a lobby: opens the room list, or goes back to the first step. */
void func_005AC030(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 5) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            init_dir3_room_frontend();
        } else {
            D_0062E23E[0] = 0;
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

extern NetPlazaInfo PlazaInfo[];
void Lb_mix_init_member(void);
extern s8 D_0062E230[], D_0062E231[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062DCC0[];
void func_00542840(u8 *);

/* Opens the room list from its first step with the rooms cleared. File 1 also closes the keyboard and the chat
   window. */
#ifdef VERSION_F2
extern u8 D_0062B670[], D_0062EB00[], D_0062DCBC[], D_0062DCC0[];
void init_dir3_room_frontend(void) {
    D_0062E231[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(D_0062B670, 0, 0x1464);
    memset(D_0062EB00, 0, 0x20);
}
#else
void init_dir3_room_frontend(void) {
    SoftKeyboard_exit();
    Lb_mix_init_member();
    D_0062E231[0] = 0;
    D_0062E230[0] = 3;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCC0[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}
#endif

/* Goes to step 4 of the room list, at the place how names, and closes every dialog and the keyboard. */
void route_directory_errors(s8 *w, s32 how) {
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
    w[BY_GAME(0x962, 0x98A)] = 0;
    func_00542840((u8 *)w);
    request_modal_close_by_id_or_all_marker(0x4C);
    w[0x443] = 1;
    w[BY_GAME(0x458, 0x45C)] = 2;
    w[BY_GAME(0x459, 0x45D)] = 2;
    SoftKeyboard_exit();
}

/* Shows a dialog (unk15) in step 4 of the room list. */
void set_prompt_state(s8 message) {
    D_0062E245[0] = message;
    D_0062E240[0] = 0;
    D_0062E23E[0] = 4;
    D_0062E23F[0] = 1;
    D_0062E241[0] = 0;
}

void init_dir3_browse_phases();
void select_room_status_route();
void dispatch_room_join_frontend_seven_phases();
void dispatch_room_leave_modal();
void join_room_router();
s32 func_00542890(u8 *);
void roomlist_page_router(u8 *);
void service_chat_member_selection(u8 *);
void service_member_lookup_modal(u8 *);
void func_005A9930(u8 *);

#ifdef VERSION_F2
void MemberPage_Run(u8 *w);
s32 UserSearch_Step(u8 *w);
void UserSearch_Close(u8 *w, s32 on);
s32 Mailbox_Run(u8 *w);
void Mailbox_Close(u8 *w);
void FriendPage_Run(u8 *w);
#endif
/* A frame of the room list: unless func_00542890 takes it, runs the screen unk1 names. */
void gate_dir3_frontend_dispatch(u8 *w) {
    if (func_00542890(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            roomlist_page_router(w);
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
            service_chat_member_selection(w);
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

/* Runs the room list's step unkE. */
void roomlist_page_router(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        init_dir3_browse_phases(o);
        break;
    case 1:
        select_room_status_route(o);
        break;
    case 2:
        dispatch_room_join_frontend_seven_phases(o);
        break;
    case 3:
        join_room_router(o);
        break;
    case 4:
        dispatch_room_leave_modal(o);
        break;
    }
}

void select_room_as_host();
void func_005AC750();
void func_005ACA70();
void func_005ACCE0();
void func_005ACEE0();
/* Runs the step unkF of step 3 of the room list. */
void join_room_router(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        select_room_as_host(o);
        break;
    case 1:
        func_005AC750(o);
        break;
    case 2:
        func_005ACA70(o);
        break;
    case 3:
        func_005ACCE0(o);
        break;
    case 4:
        func_005ACEE0(o);
        break;
    }
}

extern u8 D_0062E7F8[];
extern u8 D_0062EB7E[];
void cnLBS_Get_ServerMessage(void *);
void set_prompt_state(s8);

void CharChoice_Build(NetFrontWork *);
void timeout_counter_reset();
void timeout_counter_tick();
s32 cnLbc_CheckInFloorOrder(s32);
s32 cnLBS_RoomCreate();
void func_005AF8D0(NetResult);

/* The first step of making a room: asks the server for the one picked and waits. */
void select_room_as_host(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        CharChoice_Build(w);
        w->unk10++;
        timeout_counter_reset();
        w->unk94E = 0;
        w->unk42B = BY_GAME(9, 10);
        cnLBS_RoomCreate((u16)cnLbc_CheckInFloorOrder(2), func_005AF8D0);
        break;
    case 1:
        timeout_counter_tick();
        break;
    }
}

/* The answer to making a room: goes on as its host, or shows the server's message. */
void func_005AF8D0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(9, 10)) {
        if (res.val == 0) {
            D_0062E65B[0] = 0;
            D_0062EB7E[0] = 1;
            D_0062E23F[0] = 1;
            D_0062E240[0] = 0;
        } else if (res.val == -1) {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
            set_prompt_state(0x14);
        }
    }
}

/* The answer to request 0xA of unk42B (File 2: 0xB): goes on to the next step, or shows message 0x48. */
void func_005AF970(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0xA, 0xB)) {
        if (res.val == 0) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        } else if (res.val == -1) {
            D_0062E65B[0] = 0;
            set_prompt_state(0x48);
        }
    }
}

/* The answer to sending the new room's settings: goes on to the next step. */
void func_005AF9F0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xB)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

/* The answer to setting the room's attributes: goes on to the next step. */
void func_005AFA40(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xD)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

/* The answer to sending our short record: goes on to the next step, whether it arrived or not. */
void func_005AFA90(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        }
    }
}

/* The answer to asking for the room's rules: goes on to the next step, or shows message 0x48. */
void func_005AFB00(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0xE, 0xF)) {
        if (res.val == 0) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        } else if (res.val == -1) {
            D_0062E65B[0] = 0;
            set_prompt_state(0x48);
        }
    }
}

/* The answer to asking for the room's members: goes on to the next step. */
void func_005AFB80(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == BY_GAME(0xF, 0x10))) {
        D_0062E65B[0] = 0;
        if (D_0062E230[0] != 6) {
            D_0062E240[0] += 1;
        }
    }
}

void enter_screen_mode(s32);

void func_005AB530(void);

/* The answer to leaving the lobby: goes back to the lobby list, or to the first step when it failed. */
void func_005AFBD0(NetResult r) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == BY_GAME(0x11, 0x12)) {
        D_0062E65B[0] = 0;
        if (r.val == 0) {
            func_005AB530();
        } else {
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* The answer to leaving the room: opens the room list again, or goes to screen mode 4 when it failed. */
void func_005AFC50(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x12, 0x13)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
#ifdef VERSION_F2
            RoomList_Enter(D_0062DCC0[0]);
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
   it failed. */
void func_005AFCC0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x13) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E23F[0] = 0;
            D_0062EBA9[0] = -1;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* The answer to entering a room: goes on to the next step, or shows the server's message. */
void func_005AFD40(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x10, 0x11)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            cnLBS_Get_ServerMessage(D_0062E7F8);
            set_prompt_state(0x14);
        }
    }
}

/* Goes on to the next sub-step, unk12. */
void func_005B3180(void) {
    if (D_0062E230[0] != 6) {
        D_0062E242[0] += 1;
    }
}

extern u16 D_0062E682[], D_0062E684[];
void cnetGet_Room_LastRecvNumber(u16 *);
void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

typedef struct { u16 unk0; u8 unk2[0x15A]; } NetPlazaMark;
extern NetPlazaMark D_006294A6[];
void func_0055A700(u16, u8 *);

extern u8 D_00630BD4[];
void func_0055BA20(u16, u8 *, u8 *, u8 *);

typedef struct { char name[0x3A8]; } NetSlotName;
typedef struct { u8 unk0[BY_GAME(0x2C24, 0x2E6C)]; NetSlotName slots[4]; } NetSlotsView;
extern char D_00631CF4[];
int strcmp(const char *, const char *);

/* The next room slot from i that is listed and is not D_00631CF4's, going up when dir is set and down when not; i
   itself when there is none. */
s32 func_005B3900(s32 i, s32 dir) {
    s32 n = 0;
    s32 start = i;

    do {
        if (dir == 0) {
            i--;
        } else {
            i++;
        }
        i &= 3;
        if (((NetSlotsView *)D_0062E230)->slots[i].name[0] != 0 &&
            strcmp(D_00631CF4, ((NetSlotsView *)D_0062E230)->slots[i].name) != 0) {
            goto found;
        }
        n++;
    } while (n <= 4);
    i = start;
found:
    return i;
}

void func_005407B0(u8 *);
void create_modal_for_tagged_text();
void complete_handoff_exit();
void cnLBS_Read_CurrentPlace(void (*)());

/* Shows message 0x14 for 0x4C frames and then runs func_005407B0; its third step leaves the annex (request 0x6211)
   and waits. */
void func_005B3B30(s8 *w) {
    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        *(s16 *)(w + 0x16) = 0x4C;
        create_modal_for_tagged_text(0x14, w + BY_GAME(0x5C8, 0x5E4));
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            func_005407B0((u8 *)D_0062E230);
        }
        break;
    case 2:
        w[0xF]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x21, 0x22);
        cnLBS_Read_CurrentPlace(complete_handoff_exit);
        break;
    case 3:
        timeout_counter_tick();
        break;
    }
}

/* The answer to asking for a room's members: reads the four slots' ids, names and records. */
void func_005B3C00(NetResult res) {
    s32 i;

    if (D_0062E230[0] != 6) {
        memset(D_00630BD4, 0, 0xEA0);
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)D_0062E230 + i * 0x3A8;

                func_0055BA20(i, r + BY_GAME(0x2C24, 0x2E6C), r + BY_GAME(0x2C2C, 0x2E74), r + BY_GAME(0x2C40, 0x2E88));
            }
        }
    }
}

extern u8 D_006294B8[][0x15C];
extern s16 gLobbyDialogGrow[];
void cnLBS_Get_RoomProperty(u16, u8 *);

/* The answer to asking for the property of the room picked: keeps it, and its first byte in gLobbyDialogGrow; 0 when
   it failed. */
void func_005B3C90(NetResult r) {
    if (D_0062E230[0] != 6) {
        u32 n = D_0062DCC0[0];

        if (r.val == 0) {
            cnLBS_Get_RoomProperty(n, (u8 *)&PlazaInfo[n - 1] + 0x14);
            gLobbyDialogGrow[0] = D_006294B8[n][0];
        } else {
            *(s32 *)D_006294B8[n] = 0;
        }
    }
}

/* The answer to asking for the number of users in the room picked: keeps it, 0 when it failed. */
void func_005B3D30(NetResult res) {
    if (D_0062E230[0] != 6) {
        s32 n = D_0062DCC0[0];

        if (res.val == 0) {
            func_0055A700(n, (u8 *)&PlazaInfo[n - 1].unk2);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

/* The answer to asking who has entered a room's match: keeps the two counts, 0 when it failed. */
void func_005B3E10(NetResult res) {
    if (res.val == 0) {
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}

typedef struct { u8 unk0; u8 unk1[0x15B]; } NetPlazaFlag;
extern NetPlazaFlag D_00629618[];
void func_0055A980(u16, u8 *);

/* The answer to asking for our room's name: keeps it, empty when it failed. */
void func_005B3E70(NetResult res) {
    if (D_0062E230[0] != 6) {
        s32 i = cnLbc_CheckInFloorOrder(2) - 1;

        if (res.val == 0) {
            func_0055A980(i + 1, PlazaInfo[i].unk18);
        } else {
            D_00629618[i].unk0 = 0;
        }
    }
}

typedef struct { u16 unk0; u8 unk2[0x15A]; } NetPlazaCount;
extern NetPlazaCount D_00629604[], D_00629606[], D_00629608[], D_0062960A[], D_0062960C[];
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);

/* The answer to asking for our room's join information: keeps its five counts, 0 when it failed. */
void func_005B3F00(NetResult res) {
    if (D_0062E230[0] != 6) {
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

/* The answer to asking for the room's rules: goes on to the next step, whether it came or not. */
void func_005B3FE0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x15, 0x16)) {
        if (res.val == 0) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        } else if (res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        }
    }
}

/* The answer to setting the room's property to 1: goes on to the next step, or to step 2 of unkF 7 when it failed. */
void func_005B4060(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x16, 0x17)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            D_0062E23F[0] = 7;
            D_0062E240[0] = 2;
        }
    }
}

extern s8 D_0062E230[], D_0062E23F[], D_0062E240[];

/* The answer to setting the room's property to 0: goes on to the next step, or to unkF 6 when it failed. */
void func_005B40E0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x17, 0x18)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            D_0062E23F[0] = 6;
            D_0062E240[0] = 0;
        }
    }
}

/* The answer to leaving the room: opens the room list again, or goes back to the first step when it failed. */
void func_005B4150(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x18, 0x19)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
#ifdef VERSION_F2
            RoomList_Enter(D_0062DCC0[0]);
#else
            init_dir3_room_frontend();
#endif
        } else {
            D_0062E23E[0] = 0;
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* The answer to asking for the timing value: goes on to the next screen, or shows the server's message. */
void func_005B41E0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x20, 0x21)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E23F[0] = 0;
            D_0062E23E[0]++;
        } else {
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E23F[0] = 0;
            D_0062E23E[0] = 4;
            D_0062E245[0] = 0x14;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
        }
    }
}

/* Goes to screen 9 from its first step. */
void reset_lobby_sm_flags(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E64A[0] = 9;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
}

/* Screen 9: goes on to screen 6 when D_0023BD3C is set, else releases the pictures, effects, shells and items. */
void func_005BC370(void) {
    if (D_0023BD3C != 0) {
        func_005BDD00();
        return;
    }
    clr_move_work();
}

void alloc_room_browser_rows(void);
void create_predefined_modal_text_callback(s32);
int cnLBS_Read_RoomAllocation();
void consume_room_browse_results();
/* Opens the plaza list: clears the 30 entries, numbers them and asks the server for them. */
#ifdef VERSION_F2
void init_dir3_browse_phases(s8 *w) {
    s32 i;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[0x974] = 0;
        alloc_room_browser_rows();
        create_predefined_modal_text_callback(0x76);
        w[0x45A] = 1;
        break;
    case 1:
        w[0xF]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            *(u16 *)((u8 *)PlazaInfo + i * 0x15C) = i + 1;
        }
        timeout_counter_reset();
        w[0x42B] = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, consume_room_browse_results);
        break;
    case 2:
        timeout_counter_tick();
        break;
    }
}
#else
void init_dir3_browse_phases(s8 *w) {
    s32 i;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[0x94C] = 0;
        alloc_room_browser_rows();
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w[0xF]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            *(u16 *)((u8 *)PlazaInfo + i * 0x15C) = i + 1;
        }
        timeout_counter_reset();
        w[0x42B] = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, consume_room_browse_results);
        break;
    case 2:
        timeout_counter_tick();
        break;
    }
}
#endif

extern u16 D_0062DCBA[];
extern u8 D_0062DA00[];
void func_005597A0(u16 *);
void cnLBS_Get_PlazaStatus(u16, u8 *);
void func_005599A0(u16, u8 *);
void func_0055EDC0(u16, u8 *, u8 *, u8 *);
char *strcpy(char *, const char *);
/* The answer to asking for the plazas: numbers them and takes their status and name, or the server's message. */
void func_005ABE10(NetResult res) {
    s32 i;
    u8 *plaza;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            func_005597A0(D_0062DCBA);
            for (i = 0; i < D_0062DCBA[0]; i++) {
                plaza = D_0062DA00 + i * 0x15C;
                *(u16 *)plaza = i + 1;
                cnLBS_Get_PlazaStatus(i + 1, plaza + 0xE);
                func_005599A0(i + 1, plaza + 2);
            }
            D_0062E65B[0] = 0;
            D_0062E23E[0] = 0;
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
        } else {
            D_0062E65B[0] = 0;
            D_0062E23E[0] = 0;
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

/* The reply with the four slots' players: reads them and fills their name rows. */
void func_005B4290(NetResult res) {
    s32 i;
    u8 *row;
    u8 *slot;

    if (D_0062E230[0] != 6) {
        memset(D_00630BD4, 0, 0xEA0);
        if (res.val == 0) {
            row = (u8 *)(D_003065F4[0] + 0xD8588);
            for (i = 0; i < 4; i++, row += 0x820) {
                slot = (u8 *)D_0062E230 + i * 0x3A8;
                func_0055EDC0(i, slot + 0x2C24, slot + 0x2C2C, slot + 0x2C40);
                memset(row, 0, 0x820);
                strcpy((char *)row + 4, (char *)slot + 0x2C24);
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
            D_0062E23F[0]++;
        }
    }
}

void func_00559E90();
extern u8 D_0062BED0[];
void func_0055A1D0(u16, u8 *);
void func_0055A090(u16, u8 *);
void func_0055A310(u16, u8 *);
/* The answer to asking for the lobbies: numbers them and takes their status, name and explanation, or the server's
   message. */
void func_005ABF20(NetResult res) {
    s32 i;
    u8 *lobby;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            func_00559E90(D_0062DCBE);
            for (i = 0; i < *(u16 *)D_0062DCBE; i++) {
                lobby = D_0062BED0 + i * 0x15C;
                *(u16 *)lobby = i + 1;
                func_0055A1D0(i + 1, lobby + 0xE);
                func_0055A090(i + 1, lobby + 2);
                func_0055A310(i + 1, lobby + 0x59);
            }
            D_0062E65B[0] = 0;
            D_0062E23E[0] = 4;
            D_0062E23F[0] = 0;
        } else {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

/* The rows cycle_scenario_choices moves through. */
#define ROW_FIRST BY_GAME(0, 1)
#define ROW_LAST BY_GAME(4, 0xB)

/* Moves the row cursor left and right over the entries that exist, wrapping round. */
void cycle_scenario_choices(u8 *w) {
    s32 row = *(s16 *)(w + BY_GAME(0x520, 0x534));
    s32 tries;

    if (input_pressed(0x40004) != 0) {
        row--;
        tries = 0;
        if (row < ROW_FIRST) {
            row = ROW_LAST;
        }
        for (; *(s16 *)(w + BY_GAME(0x49E, 0x4B2) + row * 2) < 0;) {
            if (--row < ROW_FIRST) {
                row = ROW_LAST;
            }
            if (++tries > 0x10) {
                row = ROW_FIRST;
                break;
            }
        }
        if (*(s16 *)(w + BY_GAME(0x520, 0x534)) != row) {
            request_bank12_sound_by_event(0);
        }
        *(s16 *)(w + BY_GAME(0x520, 0x534)) = row;
    } else if (input_pressed(0x80008) != 0) {
        row++;
        tries = 0;
        if (row > ROW_LAST) {
            row = ROW_FIRST;
        }
        for (; *(s16 *)(w + BY_GAME(0x49E, 0x4B2) + row * 2) < 0;) {
            if (++row > ROW_LAST) {
                row = ROW_FIRST;
            }
            if (++tries > 0x10) {
                row = ROW_FIRST;
                break;
            }
        }
        if (*(s16 *)(w + BY_GAME(0x520, 0x534)) != row) {
            request_bank12_sound_by_event(0);
        }
        *(s16 *)(w + BY_GAME(0x520, 0x534)) = row;
    }
    *(s16 *)(w + 6) = ((s16 *)(w + BY_GAME(0x49E, 0x4B2)))[*(s16 *)(w + BY_GAME(0x520, 0x534))];
}
#undef ROW_FIRST
#undef ROW_LAST

extern s32 D_0062EB80[];
void func_0055C7C0(u16, u16 *);

/* A room's number request (func_0055C6A0's callback): asks for the count of D_0062DCC0's room into D_0062EB80, or
   clears it. */
void func_005D3320(NetResult res) {
    if (D_0062E230[0] != 6) {
        s32 id = D_0062DCC0[0];

        if (res.val == 0) {
            func_0055C7C0(id, (u16 *)D_0062EB80);
        } else {
            D_0062EB80[0] = 0;
        }
    }
}
