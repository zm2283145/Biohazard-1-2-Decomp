/* BOTH GAMES | online > lobby > rooms and floors > room_join_and_create_steps.c */
/* NETWK.BIN: the steps for joining and making a room: the area choice, the room status checks and the leave
   question. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
extern u8 D_005FFF94[];
extern u8 gNetAreaList[];
static void RoomSearch_UpdateRanges(void);

#ifdef VERSION_F2
extern u8 gLobbyRowScenarios[8];
/* Goes to the front end's second screen and clears its steps, the chosen floor and the lobby selection.
   File 2 only. */
void FrontEnd_ResetToSecondScreen(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyFloor[0] = 0;
    memset(gLobbySelection, 0, 0x20);
    memset(gLobbyRowScenarios, 0xFF, 8);
}
#else
/* Goes to the front end's second screen and clears its steps, the chosen floor and the lobby selection.
   File 1 only. */
void FrontEnd_ResetToSecondScreen(void) {
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep[0] = 7;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyList, 0, F1_US(0x1B30, 0x87F0));   /* US File 1's list is longer */
    memset(gLobbySelection, 0, 0x20);
}
#endif

#ifdef VERSION_F2
extern u8 D_0062EE36[];
extern s8 D_0062EB06[];
/* Goes to the front end's second screen (File 1 uses another screen when a flag is clear) and clears its steps.
   File 2 only. */
void FrontEnd_GoToScreen2(void) {
    gNetFront[0] = 2;
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    D_0062EB06[0] = D_0062EE36[0];
}
#else
/* Goes to the front end's second screen (File 1 uses another screen when a flag is clear) and clears its steps.
   File 1 only. */
void FrontEnd_GoToScreen2(void) {
    if (((s8 *)gLobbyRecord)[3] == 0) {
        gNetFront[0] = 0xC;
    } else {
        gNetFront[0] = 2;
    }
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
}
#endif

void PlazaMenu_RunSteps();
void PlazaMenu_Run();

#ifdef VERSION_F2
/* File 2's room screens use its own steps. */
s32 FrontEnd_HandleRequests(u8 *w);
void PlayerList_Leave();
void PlazaMenu_RunSteps();
void MemberPage_Run();
s32 UserSearch_Step();
void UserSearch_Close();
s32 Mailbox_Run(u8 *w);
void Mailbox_Close();
void FriendPage_Run();
s32 PlayerList_UiDispatch(void);
/* Runs the screen the front end's second byte names: 0 the plaza menu, 1 the member page, 2 the user search and 3 the
   mailbox; File 2 adds the friend page (9) and the player list (10).
   File 2 only. */
void FrontEnd_RunSecondScreen(u8 *o) {
    s32 r;

    if (FrontEnd_HandleRequests(o) == 0) {
        switch (*(s8 *)(o + 0x1)) {
        case 0:
            BY_GAME(PlazaMenu_RunSteps, PlazaMenu_Run)(o);
            break;
        case 2:
            if (UserSearch_Step(o) != 0) {
                UserSearch_Close(o, 0);
            }
            break;
        case 3:
            r = Mailbox_Run(o);
            if (r == 1 || r == -2) {
                Mailbox_Close(o);
            }
            break;
        case 1:
            MemberPage_Run(o);
            break;
        case 9:
            FriendPage_Run(o);
            break;
        case 10:
            if (PlayerList_UiDispatch() != 0) {
                PlayerList_Leave(o);
            }
            break;
        }
    }
}
#else
/* Runs the screen the front end's second byte names: 0 the plaza menu, 1 the member page, 2 the user search and 3 the
   mailbox; File 2 adds the friend page (9) and the player list (10).
   File 1 only. */
void FrontEnd_RunSecondScreen(u8 *o) {
    switch (*(s8 *)(o + 0x1)) {
    case 0:
        BY_GAME(PlazaMenu_RunSteps, PlazaMenu_Run)(o);
        break;
    case 2:
        service_member_lookup_modal(o);
        break;
    case 3:
        func_005A9930(o);
        break;
    case 1:
        run_member_page(o);
        break;
    }
}

s32 run_chat_line(void);
s32 open_chat_line_on_key(void);
void screen_obj_init_kind7(NetFrontWork *w);
void FrontEnd_GoToScreen10(NetFrontWork *w);
void Lbs_RefreshLobbyList(s32 a, s32 b, void (*cb)());
void handle_lobby_list_answer();
void func_005ABC10(NetFrontWork *w);
void handle_lobby_enter_answer();
void Lbs_StartPlazaBurst(s32 a, s32 b, void (*cb)());
void handle_plaza_list_answer();
void func_005AB9D0(NetFrontWork *w);
extern u8 gLobbyCount[];             /* the lobbies listed */

/* The plaza menu (step): fades in and shows its three entries; the first asks for the lobby list and goes on to pick a
   lobby (5) and enter it, the second opens the member search and the third the mail; back from the lobby list asks
   for the plazas again (9).
   File 1 only. */
void PlazaMenu_RunSteps(NetFrontWork *w) {
    w->unk456 = 1;
    switch (w->step) {
    case 0:
        w->unk456 = 0;
        switch (w->step2) {
        case 0:
            fade_screen_in(0, 0xA);
            w->step2++;
            w->countdown = 0xA;
            clear_overlay_callback_pool();
            func_005AB9D0(w);
            w->unk8D0[6] = 0;
            w->unk456 = 0;
            w->unk450 = 1;
            w->unkF26[0x80] = 0;
            break;
        case 1:
            if (--w->countdown < 0) {
                w->step++;
                w->step2 = 0;
            }
            break;
        }
        break;
    case 1:
        if (run_chat_line() != 0) {
            break;
        }
        w->unk962 = 1;
        if (open_chat_line_on_key() != 0) {
            break;
        }
        if (cursor_nav_byte((s8 *)&w->unk8D0[6], F1_US(2, 1), 3) != 0) {
            break;
        }
        if (input_pressed(PAD_OK) != 0) {
            w->step = 2;
            w->step2 = 0;
            w->unk962 = 0;
            request_bank12_sound_by_event(1);
        }
        break;
    case 2:
        switch ((s8)w->unk8D0[6]) {
        case 0:
            w->step++;
            start_request_timeout();
            w->awaitedRequest = 7;
            Lbs_RefreshLobbyList(0, 0xB, handle_lobby_list_answer);
            break;
        case 1:
            screen_obj_init_kind7(w);
            break;
#ifndef VERSION_F1_US   /* US File 1's menu has two choices */
        case 2:
            FrontEnd_GoToScreen10(w);
            break;
#endif
        }
        break;
    case 3:
    case 6:
        wait_request_or_leave();
        break;
    case 4:
        w->step++;
        clear_overlay_callback_pool();
        func_005ABC10(w);
        w->unkF26[0x80] = 1;
        /* fallthrough */
    case 5:
        w->unk962 = 1;
        if (Menu_MoveListCursor(&w->unk446[0], &w->unk446[1], gLobbyCount[0], 7, 0) != 0) {
            break;
        }
        if (input_pressed(PAD_OK) != 0) {
            w->unk962 = 0;
            w->step++;
            w->step2 = 0;
            gLobbyArea[0] = (s8)w->unk446[0] + (s8)w->unk446[1] + 1;
            start_request_timeout();
            w->awaitedRequest = 5;
            cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), handle_lobby_enter_answer);
            request_bank12_sound_by_event(1);
            w->unkF26[0x80] = 0;
        } else if (input_pressed(PAD_BACK) != 0) {
            w->step = 9;
            w->step2 = 0;
            w->unk962 = 0;
            request_bank12_sound_by_event(2);
            w->unkF26[0x80] = 0;
        }
        break;
    case 7:
        w->step++;
        start_request_timeout();
        w->awaitedRequest = 7;
        Lbs_RefreshLobbyList(0, 0xB, handle_lobby_list_answer);
        break;
    case 8:
        wait_request_or_leave();
        break;
    case 9:
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 3, handle_plaza_list_answer);
#ifdef VERSION_F1_US    /* US File 1 moves on to the waiting step itself */
        w->step++;
#endif
        break;
    case 10:
        wait_request_or_leave();
        break;
    }
}
#endif

void switch_front_subscreen(s8 *, s32);
void show_lobby_message(s32);

/* Lets the player pick a plaza from the list: confirm opens it by its state (state 3 goes to the joining steps, state 1
   to the other list, any other shows a message), cancel goes back.
   Both games. */
void select_room_status_route(NetFrontWork *w) {
    s32 row;

    switch (w->step2) {
    case 0:
        w->unk962 = 1;
        if (Menu_MoveListCursor(&w->unk444, &w->unk445, D_0062DCC2[0], 5, BY_GAME(0, 2)) != 0) {
            break;
        }
        if (input_pressed(PAD_OK) != 0) {
            w->step2++;
            request_bank12_sound_by_event(1);
#ifdef VERSION_F2
            w->unk962 = 0;
#endif
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            switch_front_subscreen((s8 *)w, 0);
        }
        break;
    case 1:
        row = (s8)(w->unk444 + w->unk445);
        switch (D_0062960E[row].unk0) {
        case 3:
            gLobbyFloor[0] = ((NetPlazaInfo *)PlazaInfo)[row].unk0;
            w->step = 2;
            w->step2 = BY_GAME(5, JP_PAL_F2(6, 0));
            w->step3 = 0;
            w->step4 = 0;
            break;
        case 1:
            gLobbyFloor[0] = ((NetPlazaInfo *)PlazaInfo)[row].unk0;
            w->step = 3;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            break;
        case 0:
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            show_lobby_message(D_005E97D8[D_0062960E[row].unk0]);
            break;
        }
        break;
    }
}

s32 RoomSearch_SettleCursor(u8, u8);
void RoomSearch_StepChoice(u8);
void cycle_scenario_choices(NetFrontWork *);

/* The room entry screen, used to search for a room or make one: first fills the room name in from the plaza's when
   none is typed; then moves the cursor over its fields (name, password, the area ranges, the page controls and the
   search button). Confirm on the name, the password or the search button goes on, cancel goes back.
   Both games. */
void RoomEntryScreen_Run(NetFrontWork *w) {
    u8 old;
    s32 cur;

    switch (w->step3) {
    case 0:
        w->step3++;
        if (gNetAreaList[0] == 0) {
            strcpy((char *)D_005FFF52, (char *)((NetPlazaInfo *)PlazaInfo)[gLobbyFloor[0] - 1].unk18);
            if (D_005FFF41[0] == 0) {
                w->unk8D0[BY_GAME(7, 8)] = 2;
            } else {
                w->unk8D0[BY_GAME(7, 8)] = 1;
            }
        }
        w->unk8D0[BY_GAME(7, 8)] = RoomSearch_SettleCursor(w->unk8D0[BY_GAME(7, 8)], 0);
        break;
    case 1:
        if (input_pressed(PAD_OK) != 0) {
            switch ((s8)w->unk8D0[BY_GAME(7, 8)]) {
            case 0:
            case 1:
            case 10:
                w->step2++;
                w->step3 = 0;
                request_bank12_sound_by_event(1);
                break;
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            switch_front_subscreen((s8 *)w, 3);
        } else {
            old = w->unk8D0[BY_GAME(7, 8)];
            if (cursor_nav_byte((s8 *)&w->unk8D0[BY_GAME(7, 8)], 0xA, 2) != 0) {
                w->unk8D0[BY_GAME(7, 8)] = RoomSearch_SettleCursor(w->unk8D0[BY_GAME(7, 8)], old);
                cur = (s8)w->unk8D0[BY_GAME(7, 8)];
                if (cur >= 2 && cur != 0xA) {
                    RoomSearch_UpdateRanges();
                }
            } else if (input_pressed(PAD_THIRD) != 0) {
                w->step3++;
                w->step4 = 0;
                spawn_room_entry_widgets(3);
#ifdef VERSION_F2_PAL
                request_bank12_sound_by_event(1);
#endif
            } else {
                cur = (s8)w->unk8D0[BY_GAME(7, 8)];
                if (cur >= 2 && cur < 8) {
                    RoomSearch_StepChoice(cur - 2);
                } else if (cur == 8) {
                    cycle_scenario_choices(w);
                } else if (cur == 9) {
                    cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1);
                }
            }
        }
        break;
    case 2:
        if (input_pressed(PAD_THIRD | PAD_BACK) != 0) {
            w->step3 = 1;
            w->step4 = 0;
            clear_overlay_callback_pool();
            spawn_room_entry_widgets(2);
#ifdef VERSION_F2_PAL
            request_bank12_sound_by_event(1);
#endif
        }
        break;
    }
}

/* Opens the soft keyboard on the room name or the password, whichever the cursor is on, runs it and goes back to the
   search screen when it closes; the search button goes on to the next step.
   Both games. */
#ifdef VERSION_F1_US
/* US File 1 links a separate profanity-filter copy here from the network-settings screen. */
s32 Chat_CanSend_RoomSearch(char *);
#define Chat_CanSend Chat_CanSend_RoomSearch
#endif
void RoomSearch_EditText(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
        }
        break;
    case 1:
        switch (*(s8 *)&w->unk8D0[BY_GAME(7, 8)]) {
        case 0:
            w->step3++;
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(BY_GAME(0, 2), 0, BY_GAME(JP_US(0x14, 0xF), F2_WEST(0x14, 0xF)), (char *)D_005FFF52);
            break;
        case 1:
            w->step3 = 3;
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(1, 0, 8, (char *)D_005FFF42);
            break;
        case 10:
            w->step2 = 4;
            w->step3 = 0;
            break;
        }
        break;
    case 2:
        {
#ifdef VERSION_F2_PAL
            switch ((s8)SoftKeyboard_move(D_005FFF52, *(volatile s32 *)&gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
#else
            switch ((s8)SoftKeyboard_move(D_005FFF52, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
#endif
            case 0:
                break;
            case 1:
            case -1:
                Chat_CanSend((char *)D_005FFF52);
                w->step2 = 2;
                w->step3 = 0;
                SoftKeyboard_exit();
                break;
            }
        }
        break;
    case 3:
        {
#ifdef VERSION_F2_PAL
            switch ((s8)SoftKeyboard_move(D_005FFF42, *(volatile s32 *)&gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
#else
            switch ((s8)SoftKeyboard_move(D_005FFF42, gNetPad.unk0, gNetPad.unk8 | gNetPad.unk10)) {
#endif
            case 0:
                break;
            case 1:
            case -1:
                w->step2 = 2;
                w->step3 = 0;
                SoftKeyboard_exit();
                break;
            }
        }
        break;
    }
}
#ifdef VERSION_F1_US
#undef Chat_CanSend
#endif

/* a room to make, as create_slot_sm_arm copies it (0x6A bytes) */
void build_play_statistics();
void RoomSettings_OnResult();
void RoomAttributes_OnResult();
void handle_short_record_send_answer();
s32 create_slot_sm_arm();
int cnLBS_Set_RoomProperty(int, int);
void Room_EnterScreen(void);
int cnLBS_Send_UserMiniData();

#ifdef VERSION_F2
/* File 2 sends the attributes before it makes the room. */
void PersonalData_RequestSendF2(void *, s32, void (*)());
void Room_EnterScreen(void);
void func_005AA770();
void func_005AA7C0();
/* Makes a room: sends our short record, makes the room from the name, password and choices of the entry screen, sets
   its attributes (the disc and the mode), waits for the answers and enters the room screen.
   File 2 only. */
void Room_Make(NetFrontWork *w) {
    NetListView *v = (NetListView *)w;
    NetMiniData *d;
#ifdef VERSION_F2_PAL
    struct { char name[0x21]; char pass[9]; u8 pick[0x20]; } make;
#else
    NetRoomMake make;
#endif
    u32 attr;
    s32 i;

    switch (w->step3) {
    case 0:
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xD;
        d = (NetMiniData *)((u8 *)w + F2_WEST(0x1C40, 0x1E50));
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* match: as File 1, the entry read through the byte view */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
#if defined(NETFRONT_REGIONAL)
        d->unkD0 = F2_REG(0, 0, 1);
        d->unkD2 = 0;
#endif
        PersonalData_RequestSendF2(d, sizeof(NetMiniData), handle_short_record_send_answer);
        break;
    case 2:
#ifdef VERSION_F2_PAL
        w->step3 = 4;
        start_request_timeout();
        w->awaitedRequest = 0xE;
        cnLBS_Set_RoomProperty((D_003065A1[0] == 2 ? 0x20000 : 0x10000) | w->unk6, (int)func_005AA7C0);
#else
        start_request_timeout();
        w->awaitedRequest = 0xE;
        attr = D_003065A1[0] == 2 ? 0x20000 : 0x10000;
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr | w->unk6, (int)func_005AA7C0);
        w->step3 = 3;
#endif
        break;
    case 4:
        w->step3 = 5;
        start_request_timeout();
        w->awaitedRequest = 0xC;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < D_005FFF94[0]; i++) {
            make.pick[i] = ((NetFoundRoom *)(gNetAreaList + i * 0x14A8))->unk9A;
        }
        create_slot_sm_arm(&make, func_005AA770);
        break;
    case 6:
        Room_EnterScreen();
        break;
    case 1:
    case 3:
    case 5:
        wait_request_or_leave();
        break;
    }
}
#else
/* Makes a room: sends our short record, makes the room from the name, password and choices of the entry screen, sets
   its attributes (the disc and the mode), waits for the answers and enters the room screen.
   File 1 only. */
void Room_Make(NetFrontWork *w) {
    NetListView *v = (NetListView *)w;
    NetMiniData *d;
#ifdef VERSION_F1_US    /* US File 1's room record has a 0x10-byte name (as in QuickEntry_MakeRoom) */
    struct { char name[0x10]; char pass[9]; u8 pick[0x20]; } make;
#else
    NetRoomMake make;
#endif
    u32 attr;
    s32 i;

    switch (w->step3) {
    case 0:
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)((u8 *)w + US_F1(0x1BE8, 0x19F8));
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* match: the entry (the front work's unk4) read through the byte view, so each store through d reloads it */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
#ifdef VERSION_F1_US
        d->unkD0 = 1;
        d->unkD2 = 0;
#endif
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), handle_short_record_send_answer);
        break;
#ifdef VERSION_F1_US    /* US File 1 sets the attributes first, and makes the room in the step after */
    case 2:
        w->step3 = 4;
        start_request_timeout();
        w->awaitedRequest = 0xD;
        attr = D_003065A1[0] == 2 ? 0x20000 : 0x10000;
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr | w->unk6, (int)RoomAttributes_OnResult);
        break;
    case 4:
        w->step3 = 5;
        start_request_timeout();
        w->awaitedRequest = 0xB;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < D_005FFF94[0]; i++) {
            make.pick[i] = ((NetFoundRoom *)(gNetAreaList + i * 0x14A8))->unk9A;
        }
        create_slot_sm_arm(&make, RoomSettings_OnResult);
        break;
#else
    case 2:
        w->step3 = 3;
        start_request_timeout();
        w->awaitedRequest = 0xB;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < D_005FFF94[0]; i++) {
            make.pick[i] = ((NetFoundRoom *)(gNetAreaList + i * 0x14A8))->unk9A;
        }
        create_slot_sm_arm(&make, RoomSettings_OnResult);
        break;
    case 4:
        start_request_timeout();
        w->awaitedRequest = 0xD;
        attr = D_003065A1[0] == 2 ? 0x20000 : 0x10000;
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr | w->unk6, (int)RoomAttributes_OnResult);
        w->step3 = 5;
        break;
#endif
    case 6:
        Room_EnterScreen();
        break;
    case 1:
    case 3:
    case 5:
        wait_request_or_leave();
        break;
    }
}
#endif

void func_005AD680();
void func_005AD980();
void RoomJoin_EnterText();
void func_005AE130();
void check_room_scenario_matches();
void check_room_mode_compat();

#define gNetAreaList gNetAreaList_StructDecl
#include "netwk_arealist.h"
#undef gNetAreaList
#include "arealist_decls.h"

/* Sets each list's range from its length, then lets the chosen place of each list narrow the range and place of the
   lists it links to.
   File 1 JP/US + File 2 only.
   match: static, and above RoomSearch_StepChoice: the compiler then knows this function when it builds that one
   and keeps v0 free there before the calls (every temporary one register up); as an ordinary function, 17
   instructions of RoomSearch_StepChoice differ. RoomEntryScreen_Run, higher in this file, calls it too.
   File 1 JP/US + File 2 only.
   Both games. */
static void RoomSearch_UpdateRanges(void) {
    s32 i;
    s32 k;
    u8 last;
    u8 lo;
    u8 hi;
    NetAreaList *a;
    u8 cur;
    u8 row;
    u8 count;

    for (i = 0; i < 32; i++) {
        a = &((NetAreaList *)gNetAreaList)[i];
        a->lo = 0;
        last = a->count - 1;
        if ((s8)last < 0) {
            last = 0;
        }
        a->hi = last;
    }
    for (i = 0; i < D_005FFF94[0]; i++) {
        a = &((NetAreaList *)gNetAreaList)[i];
        cur = a->cur;
        if ((count = a->linkCount[cur]) != 0) {
            for (k = 0; k < count; k++) {
                lo = a->link[cur][k].lo;
                hi = a->link[cur][k].hi;
                row = a->link[cur][k].row;
                /* match: the linked list is reached through the table each time; through a pointer to it the
                   count, the link row and the cursor's address take each other's registers */
                ((NetAreaList *)gNetAreaList)[row].lo = lo;
                ((NetAreaList *)gNetAreaList)[row].hi = hi;
                if (((NetAreaList *)gNetAreaList)[row].cur < lo) {
                    ((NetAreaList *)gNetAreaList)[row].cur = lo;
                } else if (hi < ((NetAreaList *)gNetAreaList)[row].cur) {
                    ((NetAreaList *)gNetAreaList)[row].cur = hi;
                }
            }
        }
    }
}

/* Moves the cursor of list n one place left or right, keeping it between its range's ends.
   File 1 JP/US + File 2 only.
   Both games. */
void RoomSearch_StepChoice(u8 n) {
    s32 k;
    u8 c;
    u8 lov;
    u8 hiv;
    u8 *cur;

    k = n * 0x14A8;
    cur = &D_005FFFDA[k];
    c = *cur;
    lov = D_005FFFDB[k];
    hiv = D_005FFFDC[k];

    if (D_005FFFD8[k] != 0) {
        if (input_pressed(0x40004) != 0) {
            c--;
            if ((s8)c < (s32)lov) {
                c = hiv;
            }
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x80008) != 0) {
            c++;
            if ((s8)c > hiv) {
                c = lov;
            }
            request_bank12_sound_by_event(0);
        }
    }
    *cur = c;
    RoomSearch_UpdateRanges();
}

/* Runs the joining step the front end's third byte names: 0 the chosen room's page, 1 the scenario list, 2 the
   next page, 3 entering the room, 4 a message, 5 the scenario file check, 6 the mode check; File 2 adds two more
   messages.
   Both games. */
void dispatch_room_join_frontend_seven_phases(s8 *w) {
    switch (w[0xF]) {
    case 0:
        func_005AD680();
        break;
    case 1:
        func_005AD980();
        break;
    case 2:
        RoomJoin_EnterText();
        break;
    case 3:
        func_005AE130();
        break;
    case 4:
        w[BY_GAME(NFU(0x94C), NF2(0x974))] = 4;
        show_lobby_message(0x89);
        break;
    case 5:
        check_room_scenario_matches();
        break;
    case 6:
        check_room_mode_compat();
        break;
#ifdef VERSION_F2
    case 7:
        w[NF2(0x974)] = 4;
        show_lobby_message(0xB8);
        break;
    case 8:
        w[NF2(0x974)] = 4;
        show_lobby_message(0xB9);
        break;
#endif
    }
}

void handle_room_rules_answer();
void handle_room_members_answer();
void cnLBS_Get_RoomMemberList(u16, char *, char *, void *);
void create_predefined_modal_text_callback();

/* The chosen room's page: builds the character choices, keeps the plaza's name and rule, asks the server for the room
   rules and the rooms found, then for the four members, and goes on to the next step.
   Both games. */
void func_005AD680(NetFrontWork *w) {
    s32 j;
    NetSnapList list;
    s32 i;
    s32 k;
    OriginSnapRoom *s;
    NetFoundRoom *r;
#ifndef VERSION_F2_PAL
    u8 *n;
#endif

    switch (w->step3) {
    case 0:
        CharChoice_Build((u8 *)w);
        w->step3++;
        w->unk94E = 0;
        memset(gNetAreaList, 0, 0x29555);
        j = cnLbc_CheckInFloorOrder(2) - 1;
        strcpy((char *)D_005FFF52, (char *)((NetPlazaInfo *)PlazaInfo)[j].unk18);
        D_005FFF92[0] = D_0062960F[j].unk0;
        w->unk6 = *(u8 *)&D_00629614[j].attr;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0xE, 0xF);
            cnLBS_Read_RoomRuleAllocation(cnLbc_CheckInFloorOrder(2), handle_room_rules_answer);
        }
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        w->step3++;
        snapshot_area_data_block(cnLbc_CheckInFloorOrder(2), &list);
        gNetAreaList[0] = list.room[0].unk0[0];
        D_005FFF41[0] = list.room[0].unk0[1];
        D_005FFF94[0] = list.room[0].unk0[2];
        for (i = 0; i < D_005FFF94[0]; i++) {
            s = &list.room[i];
            r = (NetFoundRoom *)(gNetAreaList + i * 0x14A8);
            strcpy(r->name, s->name);
            r->unk98 = s->unk45;
            r->count = s->count;
            r->unk99 = r->unk9A = s->unk47;
#ifdef VERSION_F2_PAL
            for (k = 0; k < r->count; k++) {
#else
            for (n = &r->count, k = 0; k < *n; k++) {
#endif
                strcpy(r->member[k], s->member[k]);
            }
        }
        start_request_timeout();
        w->awaitedRequest = BY_GAME(0xF, 0x10);
        cnLBS_Read_RoomMemberList(cnLbc_CheckInFloorOrder(2), handle_room_members_answer);
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
        w->step2++;
        w->step3 = 0;
        memset(((NetListedView *)w)->rec, 0, sizeof(((NetListedView *)w)->rec));
        for (j = 0; j < 4; j++) {
            cnLBS_Get_RoomMemberList(j, ((NetListedView *)w)->rec[j].name, ((NetListedView *)w)->rec[j].unk288,
                    ((NetListedView *)w)->rec[j].info);
        }
        ((NetListedView *)w)->cur = 1;
        w->unk94C = 4;
        break;
    }
}

s32 guard_selected_room_status();
void CharChoice_MoveCursor(NetFrontWork *, s16);

#ifdef VERSION_F2
/* File 2 opens the chosen room's page at once (CharChoice_AllTaken) and reads both shoulder buttons apart. */
s32 guard_selected_room_status(void);
s32 CharChoice_AllTaken();
void CharChoice_MoveCursorF2(NetFrontWork *w);
/* The scenario list screen: moves its entry cursor and tabs (the shoulder buttons switch the tab, a side button opens
   the details page); cancel goes back to the room list. File 2 skips the screen when every entry is taken.
   File 2 only. */
void func_005AD980(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        w->step3++;
        w->step4 = 1;
        w->unk428 = 0;
        spawn_room_entry_widgets(w->step4);
        w->unk8D0[9] = 0;
        if (CharChoice_AllTaken(w, w->unk4) != 0) {
            w->step2 = 8;
            w->step3 = 0;
        } else {
            CharChoice_MoveCursorF2(w);
        }
        break;
    case 1:
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (cursor_nav_byte((s8 *)&w->unk8D0[9], 1, 2) == 0) {
            if (input_pressed(PAD_BACK) != 0) {
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                alloc_room_browser_rows();
            } else if (input_pressed(0x800) != 0 || input_pressed(0x400) != 0) {
                w->step4 ^= 1;
                spawn_room_entry_widgets(w->step4);
            } else if (input_pressed(PAD_THIRD) != 0) {
                w->step3++;
                w->step4 = 0;
                spawn_room_entry_widgets(3);
#ifdef VERSION_F2_PAL
                request_bank12_sound_by_event(1);
#endif
            } else if ((s8)w->unk8D0[9] == 0) {
                if (cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1) == 0) {
                    if (input_pressed(PAD_THIRD) != 0) {
                        w->step3++;
                        w->step4 = 0;
                        spawn_room_entry_widgets(3);
#ifdef VERSION_F2_PAL
                        request_bank12_sound_by_event(1);
#endif
                    }
                } else {
                    CharChoice_MoveCursorF2(w);
                }
            } else if (input_pressed(PAD_OK) != 0) {
                w->step2++;
                w->step3 = 0;
                w->step4 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (input_pressed(PAD_THIRD | PAD_BACK) != 0) {
            w->step3 = 0;
            w->step4 = 0;
#ifdef VERSION_F2_PAL
            request_bank12_sound_by_event(1);
#endif
        }
        break;
    }
}
#else
/* The scenario list screen: moves its entry cursor and tabs (the shoulder buttons switch the tab, a side button opens
   the details page); cancel goes back to the room list. File 2 skips the screen when every entry is taken.
   File 1 only. */
void func_005AD980(NetFrontWork *w) {
    s16 prev;

    switch (w->step3) {
    case 0:
        w->step3++;
        w->step4 = 1;
        w->unk428 = 0;
        spawn_room_entry_widgets(w->step4);
        w->unk8D0[BY_GAME(8, 9)] = 0;
        CharChoice_MoveCursor(w, w->unk4);
        break;
    case 1:
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (cursor_nav_byte((s8 *)&w->unk8D0[BY_GAME(8, 9)], 1, 2) == 0) {
            if (input_pressed(PAD_BACK) != 0) {
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                alloc_room_browser_rows();
            } else if (input_pressed(0xC00) != 0) {
                w->step4 ^= 1;
                spawn_room_entry_widgets(w->step4);
            } else if (input_pressed(0x200) != 0) {
                w->step3++;
                w->step4 = 0;
                spawn_room_entry_widgets(3);
            } else if ((s8)w->unk8D0[BY_GAME(8, 9)] == 0) {
                prev = w->unk4;
                if (cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1) == 0) {
                    if (input_pressed(0x200) != 0) {
                        w->step3++;
                        w->step4 = 0;
                        spawn_room_entry_widgets(3);
                    }
                } else {
                    CharChoice_MoveCursor(w, prev);
                }
            } else if (input_pressed(PAD_OK) != 0) {
                w->step2++;
                w->step3 = 0;
                w->step4 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
        } else if (input_pressed(0x200 | PAD_BACK) != 0) {
            w->step3 = 0;
            w->step4 = 0;
        }
        break;
    }
}
#endif

/* the id table gNpcIdRecords ends with id 999; ids there are stored minus 1
   Both games. */
s32 lookup_id_to_byte(s32 id) {
    s32 i = 0;

    for (;;) {
        if (gNpcIdRecords[i].id == 999) {
            return 999;
        }
        if (id - 1 == gNpcIdRecords[i].id) {
            return gNpcIdRecords[i].val;
        }
        i++;
    }
}

/* Wraps an index into the object's count: a negative index goes to the last entry.
   Both games. */
s32 wrap_index_mod(u8 *o, s32 i) {
    if (i < 0) {
        i = *(s16 *)(o + 0xA) - 1;
    } else {
        i %= *(s16 *)(o + 0xA);
    }
    return i;
}

void cnLBS_RoomEntry();
void handle_room_enter_answer();
void func_005AFCC0();

#ifdef VERSION_F2
/* File 2 sends the record with its own call and has more steps. */
s32 guard_selected_room_status(void);
void PersonalData_RequestSendF2(void *, s32, void (*)());
void Room_EnterScreen(void);
void Match_TakeEntryAnswer();
s32 cnLbc_CheckInFloorOrder(s32);
/* Enters the chosen room: sends our short record, asks to enter and waits up to 1,800 frames for the answer; a refusal
   asks to leave. File 2 sends the record with its own call and has more steps.
   File 2 only. */
void func_005AE130(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    NetMiniData *d;

    switch (w->step3) {
    case 0:
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xD;
        d = (NetMiniData *)(b + F2_WEST(0x1C40, 0x1E50));
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* match: as File 1, the entry read through the byte view */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
#if defined(NETFRONT_REGIONAL)
        d->unkD0 = 0;
        d->unkD2 = 0;
#endif
        PersonalData_RequestSendF2(d, sizeof(NetMiniData), handle_short_record_send_answer);
        /* fallthrough */
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x11;
        w->unk974 = 0x708;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, handle_room_enter_answer);
        break;
    case 3:
    case 6:
    case 9:
        wait_request_or_leave();
        break;
    case 4:
        if (guard_selected_room_status() != 0) {
            w->step2 = 3;
            w->step3 = 8;
            w->step4 = 0;
            break;
        }
        w->unk974--;
        if (w->unk979 == 0) {
            Room_EnterScreen();
        } else if (w->unk979 == 1) {
            w->step3++;
        } else if (w->unk979 == 2) {
            w->step2 = 3;
            w->step3 = 8;
            w->step4 = 1;
        } else if (w->unk974 <= 0) {
            w->step3++;
        }
        break;
    case 5:
    case 8:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x14;
        NET_ROOMS_STEP(w);
        Room_RequestLeave(Match_TakeEntryAnswer);
        break;
    case 7:
        w->step2 = 0;
        w->step3 = 0;
        w->step4 = 0;
        w->unk979 = -1;
        break;
    case 10:
        if (w->step4 == 0) {
            w->step2 = 4;
        } else {
            w->step2 = 7;
        }
        w->step3 = 0;
        w->step4 = 0;
        w->unk979 = -1;
        break;
    }
}
#else
/* Enters the chosen room: sends our short record, asks to enter and waits up to 1,800 frames for the answer; a refusal
   asks to leave. File 2 sends the record with its own call and has more steps.
   File 1 only. */
void func_005AE130(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    NetMiniData *d;

    switch (w->step3) {
    case 0:
        w->step3 = 1;
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)(b + US_F1(0x1BE8, 0x19F8));
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        /* match: the entry (the front work's unk4) read through the byte view, so each store through d reloads it */
        d->id = v->e[*(s16 *)&gNetFront[4]].id;
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
#ifdef VERSION_F1_US
        d->unkD0 = 0;
        d->unkD2 = 0;
#endif
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), handle_short_record_send_answer);
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x10;
        w->unk974 = 0x708;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, handle_room_enter_answer);
        break;
    case 3:
    case 6:
        wait_request_or_leave();
        break;
    case 4:
        w->unk974--;
        if (w->unk979 == 0) {
            Room_EnterScreen();
        } else if (w->unk979 == 1) {
            w->step3++;
        } else if (w->unk974 <= 0) {
            w->step3++;
        }
        break;
    case 5:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x13;
        NET_ROOMS_STEP(w);
        Room_RequestLeave(func_005AFCC0);
        break;
    }
}
#endif

#ifdef VERSION_F2
/* Checks that the chosen room is still open and, in File 1, that its scenario file is the one this disc uses;
   otherwise it shows a message and goes back to the list. File 2 only checks that the room is open. */
/* File 2 goes straight on: its rooms are not tied to a scenario file.
   File 2 only. */
void check_room_scenario_matches(NetFrontWork *w) {
    if (guard_selected_room_status() != 0) {
        w->step2 = 4;
        w->step3 = 0;
    } else {
        w->step2++;
        w->step3 = 0;
    }
}
#else
/* Checks that the chosen room is still open and, in File 1, that its scenario file is the one this disc uses;
   otherwise it shows a message and goes back to the list. File 2 only checks that the room is open.
   File 1 only. */
void check_room_scenario_matches(NetFrontWork *w) {
    u32 scenario;
    s32 n;

    if (guard_selected_room_status() != 0) {
        w->step2 = 4;
        w->step3 = 0;
        return;
    }
    switch (w->step3) {
    case 0:
        n = cnLbc_CheckInFloorOrder(2) - 1;
        scenario = (u32)(D_00629614[n].attr & 0xF00000) >> 20;
        if (D_00306645[0] == scenario) {
            w->step2++;
            w->step3 = 0;
        } else {
            w->step3++;
            w->unk49D = scenario;
        }
        break;
    case 1:
        create_predefined_modal_text_callback(-0x60);
        w->countdown = 0x10;
        w->step3++;
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step3++;
        }
        break;
    case 3:
        if (input_pressed(0x30) != 0) {
            w->step = 1;
            w->step2 = 0;
            w->step3 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(1);
        }
        break;
    }
}
#endif

void confirm_resident_mode_switch(NetFrontWork *, s32);

/* Checks the chosen room's mode (its attribute flags) against ours: carries on, asks to switch
   (confirm_resident_mode_switch) or refuses with a message.
   Both games. */
void check_room_mode_compat(NetFrontWork *w) {
    s32 attr;
    s32 n;

    switch (w->step3) {
    case 0:
        if (guard_selected_room_status() != 0) {
            w->step2 = 4;
            w->step3 = 0;
            w->step4 = 0;
        } else {
            n = cnLbc_CheckInFloorOrder(2) - 1;
            attr = D_00629614[n].attr;
            if (attr & 0x10000) {
                if (D_003065A1[0] == 2) {
                    w->step3 = 3;
                    w->step4 = 0;
                    w->unk966 = 1;
                } else {
                    w->step2 = 0;
                    w->step3 = 0;
                    w->step4 = 0;
                }
            } else if (attr & 0x20000) {
                if (D_003065A1[0] == 2) {
                    w->step2 = 0;
                    w->step3 = 0;
                    w->step4 = 0;
                } else if (D_003065A1[0] != 0) {
                    w->step3 = 1;
                    w->step4 = 0;
                    w->unk966 = 1;
                } else {
                    w->step3 = 2;
                    w->step4 = 0;
                }
            } else {
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
            }
        }
        break;
    case 1:
        confirm_resident_mode_switch(w, 1);
        break;
    case 2:
        switch (w->step4) {
        case 0:
            create_predefined_modal_text_callback(-0x5F);
            w->countdown = 0x10;
            w->step4++;
            break;
        case 1:
            if (--w->countdown < 0) {
                w->countdown = 0;
                w->step4++;
            }
            break;
        case 2:
            if (input_pressed((PAD_OK | PAD_BACK)) != 0) {
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
                request_bank12_sound_by_event(1);
            }
            break;
        }
        break;
    case 3:
        confirm_resident_mode_switch(w, 0);
        break;
    }
}

void start_music_if_idle();
void begin_resource_root_switch(s32);
s32 service_resource_root_switch(void);

/* Asks yes or no before entering a room of the other mode, then switches (begin_resource_root_switch) and shows the
   result; kind picks the messages.
   Both games. */
void confirm_resident_mode_switch(NetFrontWork *w, s32 kind) {
    if (guard_selected_room_status() != 0) {
        w->step2 = 4;
        w->step3 = 0;
        w->step4 = 0;
        w->unk456 = 1;
        if (w->unk966 == 0) {
            Movie_PlaySmallLoop();
            start_music_if_idle(BY_GAME(0x3D, 0x3));
        }
        return;
    }
    switch (w->step4) {
    case 0:
        w->unk43C = 1;
        w->unk43F = 0;
        w->step4++;
        if (kind != 0) {
            create_modal_with_choice_cursor(-0x55, &w->unk43C);
        } else {
            create_modal_with_choice_cursor(-0x54, &w->unk43C);
        }
        break;
    case 1:
        if (input_pressed(0x40004) != 0 || gNetUsbKey[0] == 0x50 ||
            (gNetUsbKey[0] == 0x2B && (gNetUsbMods[0] & 0x22))) {
            if (w->unk43C != 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || gNetUsbKey[0] == 0x4F || gNetUsbKey[0] == 0x2B) {
            if (w->unk43C == 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 1;
        } else if (input_confirm_pressed() != 0) {
            if (w->unk43C == 0) {
                w->step4++;
                w->unk43F = 1;
                w->countdown = 8;
                w->unk456 = 0;
            } else {
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            request_bank12_sound_by_event(1);
        } else if (input_cancel_pressed() != 0) {
            w->step = 1;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step4++;
            w->unk43F = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            begin_resource_root_switch(kind);
        }
        break;
    case 3:
        switch (service_resource_root_switch()) {
        case 1:
            w->unk966 = 0;
            break;
        case 0:
            w->unk966 = 1;
            Movie_PlaySmallLoop();
            start_music_if_idle(BY_GAME(0x3D, 0x3));
            if (kind != 0) {
                create_predefined_modal_text_callback(-0x5C);
            } else {
                create_predefined_modal_text_callback(-0x5D);
            }
            w->step4++;
            w->countdown = 0x5A;
            break;
        case -1:
            w->step4 = 5;
            Movie_PlaySmallLoop();
            start_music_if_idle(BY_GAME(0x3D, 0x3));
            create_predefined_modal_text_callback(-0x53);
            w->countdown = 0x1E;
            break;
        }
        break;
    case 4:
        if (--w->countdown < 0) {
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk456 = 1;
        }
        break;
    case 5:
        if (--w->countdown < 0) {
            w->step4++;
            w->countdown = 0x5A;
        }
        break;
    case 6:
        w->countdown--;
        if (input_pressed((PAD_OK | PAD_BACK)) != 0 || w->countdown < 0) {
            w->step = 1;
            w->step2 = 0;
            w->step3 = 0;
            w->step4 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk456 = 1;
        }
        break;
    }
}

/* Returns 1 and closes the dialogs when the chosen room is no longer open (its state is not 3 or 4), else 0.
   Both games. */
s32 guard_selected_room_status(void) {
    s32 n;

    n = cnLbc_CheckInFloorOrder(2) - 1;
    switch (D_0062960E[n].unk0) {
    case 3:
    case 4:
        return 0;
    }
#ifdef VERSION_F2
    D_0062E673[0] = 1;
#else
    gNetFrontStep2[0] = 4;
    D_0062E673[0] = 1;
    gNetFrontStep3[0] = 0;
#endif
    clear_task_busy_flag((u8 *)gNetFront);
    D_0062E66E[0] = 0;
    gModalCloseId[0] = 0x4C;
    SoftKeyboard_exit();
    request_modal_close_by_id_or_all_marker(0x4C);
    return 1;
}

void schedule_leave_after_error();
void acknowledge_room_error();
void func_005AEDA0();

/* Runs the leave step the front end's third byte names: 0 shows the error and asks to leave, 1 shows a message,
   2 asks to leave by another request; File 2 adds a step for entering other levels.
   Both games. */
void dispatch_room_leave_modal(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        schedule_leave_after_error(o);
        break;
    case 1:
        acknowledge_room_error(o);
        break;
    case 2:
        func_005AEDA0(o);
        break;
#ifdef VERSION_F2
    case 3:
        Lobby_StepEnterLevels(o);
        break;
#endif
    }
}

void handle_leave_lobby_answer();
s32 cnLBS_LobbyExit();

/* Shows the error message for 46 frames, then asks the server to leave the lobby (cnLBS_LobbyExit) and waits for the
   answer.
   Both games. */
void schedule_leave_after_error(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        create_modal_for_tagged_text(0x14, w + BY_GAME(NFU(0x5C8), NF2(0x5E4)));
        *(s16 *)(w + 0x16) = 0x2E;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x11, 0x12);
        cnLBS_LobbyExit(handle_leave_lobby_answer);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}

/* Shows the error message until the player presses confirm or cancel, then goes back to the screen the chosen entry
   came from.
   Both games. */
void acknowledge_room_error(NetFrontWork *w) {
    s8 msg;

    switch (w->step3) {
    case 0:
        w->step3++;
        msg = w->unk15;
        if (msg == 0x14) {
            create_modal_for_tagged_text(0x14, w->unk5C8);
        } else {
            create_predefined_modal_text_callback(msg);
        }
        break;
    case 1:
        if (input_pressed((PAD_OK | PAD_BACK)) != 0) {
            switch (w->unk94C) {
            case 0:
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                break;
            case 1:
                w->step = F1_US(1, 0);      /* US File 1 goes back to the first step from here */
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                break;
            case 2:
                w->step = 1;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                break;
            case 3:
                w->step = 2;
                w->step2 = 1;
                w->step3 = 0;
                w->step4 = 0;
                break;
            case 4:
                w->step = BY_GAME(F1_US(1, 0), 0);
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
#ifndef VERSION_F1_US
                alloc_room_browser_rows();
#endif
                break;
            }
            w->unk440 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

void func_005AFC50();

/* Like schedule_leave_after_error, but asks to leave with Room_RequestLeave.
   Both games. */
void func_005AEDA0(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        create_modal_for_tagged_text(0x14, w + BY_GAME(NFU(0x5C8), NF2(0x5E4)));
        *(s16 *)(w + 0x16) = 0x2E;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x12, 0x13);
        NET_ROOMS_STEP(w);
        Room_RequestLeave(func_005AFC50);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}
