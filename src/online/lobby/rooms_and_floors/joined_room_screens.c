/* BOTH GAMES | online > lobby > rooms and floors > joined_room_screens.c */
/* NETWK.BIN: the screens of a room the player has joined: its menu, the ready question, the member list and the leave
   flow. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_ext_decls.h"
extern u8 D_005FFF94[];
extern u8 gNetAreaList[];

void lobby_substate_dispatch(u8 *);
void prepare_ctx_state_machine(u8 *, s32);

#ifdef VERSION_F2
void **D_005DE2D0[4] = {
    (void **)0x24a750, (void **)0x24a754, (void **)0x24a758, (void **)0x24a75c,
};
#else
void **D_005DE2D0[4] = {
    (void **)0x23b530, (void **)0x23b534, (void **)0x23b538, (void **)0x23b53c,
};
#endif

s16 D_005E9C60[16] = {
    80, 108, 136, 164, 192, 220, 248, 276, 304, 332, 0, 0, 0, 0, 0, 0,
};

s16 D_005E9C80[4][2] = {
    { 472, 86 },
    { 472, 114 },
    { 472, 142 },
    { 472, 170 },
};

char D_005FA5D0[16] = "%2d  %2d  ";

char D_005FA840[32] = {
    37, 115, 37, 115, 0, 0, 0, 0, -125, 118, -125, -116, -125, 67, -125, 86, -125, 105, -125, -118, -125, 73, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0,
};


#ifdef VERSION_F2
void lobby_substate_dispatch(u8 *w);
void prepare_ctx_state_machine(u8 *w, s32 other);
/* Runs the screen the front end's second byte names: 0 the room's own steps, 1 the member page, 2 the user search, 3
   the mailbox and 6 or 7 the two prompt screens; File 2 adds the player list (10). Does nothing while FrontEnd_HandleRequests
   says so.
   File 2 only. */
void dispatch_joined_room_modes(u8 *w) {
    s32 r;

    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            lobby_substate_dispatch(w);
            break;
        case 1:
            MemberPage_Run(w);
            break;
        case 7:
            prepare_ctx_state_machine(w, 0);
            break;
        case 6:
            prepare_ctx_state_machine(w, 1);
            break;
        case 3:
            r = Mailbox_Run(w);
            if (r == 1 || r == -2) {
                Mailbox_Close(w);
                w[0xF] = 6;
            }
            break;
        case 10:
            if (PlayerList_UiDispatch() != 0) {
                PlayerList_Leave(w);
                w[0xF] = 6;
            }
            break;
        }
    }
}
#else
/* Runs the screen the front end's second byte names: 0 the room's own steps, 1 the member page, 2 the user search, 3
   the mailbox and 6 or 7 the two prompt screens; File 2 adds the player list (10). Does nothing while FrontEnd_HandleRequests
   says so.
   File 1 only. */
void dispatch_joined_room_modes(u8 *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            lobby_substate_dispatch(w);
            break;
        case 1:
            run_member_page(w);
            break;
        case 7:
            prepare_ctx_state_machine(w, 0);
            break;
        case 6:
            prepare_ctx_state_machine(w, 1);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        case 3:
            func_005A9930(w);
            break;
        }
    }
}
#endif

void reset_joined_room_selection();
void refresh_joined_room_directory(u8 *b);
void service_room_ready_menu();
void request_ready_action();
void wait_ready_callback();
void func_005B2040();
void func_005B2660();
void func_005B2730();
void screen_advance_step();

/* Runs the joined room's step the front end's third byte names: 0 resets the selection, 1 asks for the room directory,
   2 advances, 3 the ready menu, 4 asks to be ready, 5 waits for the answer, 6 the member screen, 7 cancels the match
   entry and 8 shows a message and leaves.
   Both games. */
void lobby_substate_dispatch(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        reset_joined_room_selection(o);
        break;
    case 1:
        refresh_joined_room_directory(o);
        break;
    case 2:
        screen_advance_step(o);
        break;
    case 3:
        service_room_ready_menu(o);
        break;
    case 4:
        request_ready_action(o);
        break;
    case 5:
        wait_ready_callback(o);
        break;
    case 6:
        func_005B2040(o);
        break;
    case 7:
        func_005B2660(o);
        break;
    case 8:
        func_005B2730(o);
        break;
    }
}

#ifdef VERSION_F2
extern u8 D_0062EB07[], D_0062EB08[];
extern u8 D_0062EB7E[];
/* Starts the joined room: clears the cursors and widgets and moves on to the next step, or straight to step 4 when
   either of two flags is set.
   File 2 only. */
void reset_joined_room_selection(s8 *w) {
    if (w[NF2(0x975)] != 0 || w[NF2(0x976)] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[NF2(0x563)] = 0;
    clear_overlay_callback_pool();
    if ((s8)D_0062EB7E[0] != 0) {
        D_0062EB06[0] = 1;
        D_0062EB08[0] = 1;
    } else {
        D_0062EB06[0] = 0;
        D_0062EB08[0] = 0;
    }
    D_0062EB07[0] = 0;
#ifdef VERSION_F2_PAL
    *(s32 *)(w + NF2(0x97C)) = 0x1E;
    if (gPalVideoMode == 1) {
        *(s32 *)(w + NF2(0x97C)) = 0x19;
    }
#else
    *(s32 *)(w + NF2(0x97C)) = 0x3C;
#endif
    *(s32 *)(w + NF2(0x980)) = 0x14;
    w[NF2(0x977)] = 0;
}
#else
/* Starts the joined room: clears the cursors and widgets and moves on to the next step, or straight to step 4 when
   either of two flags is set.
   File 1 only. */
void reset_joined_room_selection(s8 *w) {
    w[NFU(0x8D6)] = 0;
    w[NFU(0x8D7)] = 0;
    w[NFU(0x8D8)] = 0;
    w[0x448] = 0;
    if (w[NFU(0x94D)] != 0 || w[NFU(0x94E)] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[NFU(0x547)] = 0;
    clear_overlay_callback_pool();
    *(s32 *)(w + NFU(0x954)) = 0x3C;
    *(s32 *)(w + NFU(0x958)) = 0x14;
    w[NFU(0x94F)] = 0;
}
#endif

void handle_room_name_answer();
void handle_room_join_info_answer();
void handle_room_member_slots_answer();
void handle_room_user_count_answer();
void func_005B3DB0();
void handle_match_entry_answer();
void handle_room_property_answer();
void Room_TakeRulesAnswer();
void cnLBS_Read_RoomName(u16, void (*)());
void cnLBS_Read_RoomJoinInfo(u16, void (*)());
void LobbyReq_Level2Name(u16, void (*)());
void Lobby_AskRoomTimeLeft(u16, void (*)());
void cnLBS_Read_MatchEntryJoinUser(u16, void (*)());
void cnLBS_Read_RoomProperty(u16, void (*)());
void create_predefined_modal_text_callback();

/* Asks the server for the plaza's room names, members, join information, time left and match entry users, waits for the
   answers, copies the rooms and members found into the room list and takes over the chosen plaza's name and rule.
   Both games. */
void refresh_joined_room_directory(u8 *b) {
    s32 k;
    OriginSnapRoom *s;
    s32 i;
    NetFrontWork *w = (NetFrontWork *)b;
    NetSnapList list;
    NetFoundRoom *r;
    u16 id = cnLbc_CheckInFloorOrder(2);
    u8 *n;

    switch (w->step3) {
    case 0:
        w->step3++;
        memset(PlazaInfo, 0, 0x28C8);
        memset(gNetAreaList, 0, 0x29555);
#ifdef VERSION_F2_PAL
        for (i = 0; i < 30; i++) {
#else
        for (i = 29; i >= 0; i--) {
#endif
            ((NetPlazaInfo *)PlazaInfo)[i].unk0 = i + 1;
        }
        start_request_timeout();
        cnLBS_Read_RoomName(id, handle_room_name_answer);
        cnLBS_Read_RoomJoinInfo(id, handle_room_join_info_answer);
        cnLBS_Read_RoomMemberList(id, handle_room_member_slots_answer);
        LobbyReq_Level2Name(id, handle_room_user_count_answer);
        Lobby_AskRoomTimeLeft(id, func_005B3DB0);
        cnLBS_Read_MatchEntryJoinUser(id, handle_match_entry_answer);
        cnLBS_Read_RoomProperty(id, handle_room_property_answer);
        w->countdown = 0x10;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w->step3++;
        break;
    case 2:
        w->step3++;
        break;
    case 3:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = BY_GAME(0x15, 0x16);
            cnLBS_Read_RoomRuleAllocation(cnLbc_CheckInFloorOrder(2), Room_TakeRulesAnswer);
        }
        break;
    case 4:
        wait_request_or_leave();
        break;
    case 5:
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
        break;
    case 6:
        w->step2 = 4;
        w->step3 = 0;
        w->unk94D = 1;
        i = (u16)(cnLbc_CheckInFloorOrder(2) - 1);
        strcpy((char *)D_005FFF52, (char *)((NetPlazaInfo *)PlazaInfo)[i].unk18);
        D_005FFF92[0] = D_0062960F[i].unk0;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    }
}

/* Moves to the next step and clears its sub-step.
   Both games. */
void screen_advance_step(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
}

s32 run_chat_line(void);
s32 open_chat_line_on_key(void);

#ifdef VERSION_F2
void softkbd_try_open(void);

void ChatWindow_DrawRowsF2(s32);

/* The room's ready menu: asks for the time left when told to, then lets the player confirm (go on), cancel (pick the
   last entry) or move the cursor; File 2 also opens the soft keyboard.
   File 2 only. */
void service_room_ready_menu(u8 *obj) {
    s8 *w = (s8 *)obj;

    if (w[NF2(0x977)] != 0) {
        w[NF2(0x977)] = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    softkbd_try_open();
    if (run_chat_line() == 0) {
        w[NF2(0x98A)] = 1;
        if (input_pressed(PAD_OK) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0x16) = 8;
            w[NF2(0x98A)] = 0;
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            w[NF2(0x8FF)] = 1;
            w[NF2(0x98A)] = 0;
        } else {
            cursor_nav_byte(w + NF2(0x8FF), 1, 3);
        }
    }
    ChatWindow_DrawRowsF2(2);
}
#else
/* The room's ready menu: asks for the time left when told to, then lets the player confirm (go on), cancel (pick the
   last entry) or move the cursor; File 2 also opens the soft keyboard.
   File 1 only. */
void service_room_ready_menu(u8 *obj) {
    s8 *w = (s8 *)obj;

    if (w[NFU(0x94F)] != 0) {
        w[NFU(0x94F)] = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    if (run_chat_line() == 0) {
        w[NFU(0x962)] = 1;
        if (open_chat_line_on_key() != 0) {
            return;
        }
        if (input_pressed(PAD_OK) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0x16) = 8;
            w[NFU(0x962)] = 0;
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            w[NFU(0x8D6)] = 1;
            w[NFU(0x962)] = 0;
        } else {
            cursor_nav_byte(w + NFU(0x8D6), 1, 3);
        }
    }
    func_005A8650(0);
}
#endif

void RoomPropertyOn_OnResult(void);

/* Moves on and asks the server to enter the match (Lobby_AskMatchEntry with 1); the next step waits for the answer.
   Both games. */
void request_ready_action(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
    o[0x443] = 2;
    start_request_timeout();
    o[0x42B] = BY_GAME(0x16, 0x17);
    Lobby_AskMatchEntry(1, RoomPropertyOn_OnResult);
}

/* Waits for the match entry answer, then moves on and clears the member page's cursors.
   Both games. */
void wait_ready_callback(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        wait_request_or_leave(w);
        break;
    case 1:
        w->step2++;
        w->step3 = 0;
        w->unk97E = 0;
        w->unk97D = 0;
        w->unk97B = 0;
        w->unk97A = 0;
        break;
    }
}

void func_005B5420();
void cnLBS_MatchStart();

#ifdef VERSION_F2
void func_005AF620(NetFrontWork *);

void func_005AF780(NetFrontWork *);

void PlayRecord_FillPage(NetFrontWork *);

void RoomListMenu_RunF2(NetFrontWork *);

s32 MemberList_ShiftShown();

void softkbd_try_open(void);

/* The room's member screen: asks for the time left when told to, builds the room summary or its detail panels, lets the
   player browse the members' records (the shoulder buttons turn the page) and starts the match (cnLBS_MatchStart)
   after the countdown.
   File 2 only. */
void func_005B2040(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;

    if (w->unk94F != 0) {
        w->unk94F = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    switch (w->step3) {
    case 0:
        w->step3++;
        if (w->step4 == 0) {
            func_005AF620(w);
        } else {
            func_005AF780(w);
        }
        w->unk97E = 0;
        l->cur = w->unk448;
        w->countdown = 0xA;
        PlayRecord_FillPage(w);
        memcpy((void *)(gScreenWorkMem[0] + F2_REG(0xC9180, 0xCF280, 0xCF5C0)), l->rec[l->cur].info, F2_WEST(0xD0, 0xD4));
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk450 = 1;
        }
        PlayRecord_FillPage(w);
        memcpy((void *)(gScreenWorkMem[0] + F2_REG(0xC9180, 0xCF280, 0xCF5C0)), l->rec[l->cur].info, F2_WEST(0xD0, 0xD4));
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
#ifndef VERSION_F2_PAL
        w->unk962 = 1;
#endif
        if (w->step4 == 0) {
            softkbd_try_open();
            if (run_chat_line() == 0) {
#ifdef VERSION_F2_PAL
                w->unk962 = 1;
#endif
                RoomListMenu_RunF2(w);
            }
            break;
        }
#ifdef VERSION_F2_PAL
        w->unk962 = 1;
#endif
        if (MemberList_ShiftShown(w) != 0) {
            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            memcpy((void *)(gScreenWorkMem[0] + F2_REG(0xC9180, 0xCF280, 0xCF5C0)), l->rec[l->cur].info, F2_WEST(0xD0, 0xD4));
        } else if (input_pressed(0x80) != 0) {
            (*(s8 *)&w->unk97B)++;
            *(s8 *)&w->unk97B &= 3;
            w->unk97E = 0;
        } else if (input_pressed(0x40) != 0) {
            (*(s8 *)&w->unk97B)--;
            *(s8 *)&w->unk97B &= 3;
            w->unk97E = 0;
        } else if (gMemberLineCount[0] > 9) {
            if (cursor_nav_byte((s8 *)&w->unk97E, (u8)(gMemberLineCount[0] - 9), 2) == 0) {
                RoomListMenu_RunF2(w);
            }
        } else {
            RoomListMenu_RunF2(w);
        }
        PlayRecord_FillPage(w);
        break;
    case 3:
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->step3 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk443 = 1;
            w->countdown = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3 = 0;
        }
        break;
    }
}
#else
/* The room's member screen: asks for the time left when told to, builds the room summary or its detail panels, lets the
   player browse the members' records (the shoulder buttons turn the page) and starts the match (cnLBS_MatchStart)
   after the countdown.
   File 1 only. */
void func_005B2040(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;

    if (w->unk94F != 0) {
        w->unk94F = 0;
        Lobby_AskRoomTimeLeft(gLobbyFloor[0], func_005B3DB0);
    }
    switch (w->step3) {
    case 0:
        w->step3++;
        if (w->step4 == 0) {
            build_joined_room_summary(w);
        } else {
            build_joined_room_detail_panels_and_menu(w);
        }
        w->unk97E = 0;
        l->cur = w->unk448;
        w->unk8D0[8] = 0;
        w->countdown = 0xA;
        func_005B5420(w);
        break;
    case 1:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk450 = 1;
        }
        func_005B5420(w);
        memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), F2_WEST(0xC9180, 0xCF280))), l->rec[l->cur].info, US_F1(0xD4, 0xD0));
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
        w->unk962 = 1;
        if (w->step4 == 0) {
            if (run_chat_line() != 0 || open_chat_line_on_key() != 0) {
                break;
            }
            RoomListMenu_Run(w);
        } else {
            if (MemberView_Step(w) != 0) {
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), F2_WEST(0xC9180, 0xCF280))), l->rec[l->cur].info, US_F1(0xD4, 0xD0));
            } else if (input_pressed(0x80) != 0) {
                (*(s8 *)&w->unk97B)++;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (input_pressed(0x40) != 0) {
                (*(s8 *)&w->unk97B)--;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (gMemberLineCount[0] > 9) {
                if (cursor_nav_byte((s8 *)&w->unk97E, (u8)(gMemberLineCount[0] - 9), 2) == 0) {
                    RoomListMenu_Run(w);
                }
            } else {
                RoomListMenu_Run(w);
            }
            func_005B5420(w);
#ifdef VERSION_F1_US    /* US File 1 takes the shown room again while the picked one has no handle */
            if (l->picked.unk288[0] == 0) {
                memcpy((void *)(gScreenWorkMem[0] + 0xDD740), l->rec[l->cur].info, 0xD4);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            }
#endif
        }
        break;
    case 3:
        w->countdown--;
        if (w->countdown < 0) {
            w->step2++;
            w->step3 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3++;
            w->unk443 = 1;
            w->countdown = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        w->countdown--;
        if (w->countdown < 0) {
            w->step3 = 0;
        }
        break;
    }
}
#endif

void RoomPropertyOff_OnResult();
void enter_room_leave_flow(s8 *, s32);

/* Cancels the match entry: asks the server (Lobby_AskMatchEntry with 0), waits for the answer, then after 10 frames
   leaves through enter_room_leave_flow.
   Both games. */
void func_005B2660(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x17, 0x18);
        Lobby_AskMatchEntry(0, RoomPropertyOff_OnResult);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w[0x10]++;
        w[BY_GAME(NFU(0x8D6), NF2(0x8FF))] = 0;
        *(s16 *)(w + 0x16) = 0xA;
        break;
    case 3:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            enter_room_leave_flow(w, 0);
        }
        break;
    }
}

void Room_TakeLeaveAnswer();

/* Shows the server's message for 76 frames, then asks to leave (Room_RequestLeave) and waits for the answer.
   Both games. */
void func_005B2730(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        *(s16 *)(w + 0x16) = 0x4C;
        create_modal_for_tagged_text(0x14, w + BY_GAME(NFU(0x5C8), NF2(0x5E4)));
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        start_request_timeout();
        w[0x42B] = BY_GAME(0x18, 0x19);
        NET_ROOMS_STEP(w);
        Room_RequestLeave(Room_TakeLeaveAnswer);
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}

/* Goes to the room leaving steps: sets the step bytes, clears the background, the busy flag and the keyboard (File 2
   also resets the member list).
   Both games. */
void enter_room_leave_flow(s8 *w, s32 again) {
    if (again == 0) {
        w[1] = 0;
        w[0xE] = 0;
        w[0xF] = 8;
        w[0x10] = 2;
        w[0x11] = 0;
    } else {
        w[1] = 0;
        w[0xE] = 0;
        w[0xF] = 8;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x443] = 1;
    }
    NetFront_ResetBackground((u8 *)w);
#ifdef VERSION_F2
    Lb_mix_init_member();
#endif
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = 0x4C;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[BY_GAME(0x459, 0x45D)] = 2;
}

/* Starts front end screen 14 (12 in File 2): clears the steps and resets the member list and the cursors.
   Both games. */
void init_handoff_frontend_14(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = BY_GAME(0xE, 0xC);
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground((u8 *)gNetFront);
    D_0062E684[0] = 0;
    D_0062E680[0] = 1;
    D_0062E682[0] = 0;
    D_0062E66A[0] = 0;
}

void handle_timing_value_answer();
void cnLBS_Read_TimingValue(void (*)());

/* Asks the server for its timing value (cnLBS_Read_TimingValue) and clears the player records, then waits for the
   answer.
   Both games. */
void Room_RequestTiming(s8 *w) {
    switch (w[0xF]) {
    case 0:
#ifdef VERSION_F1_US
        w[0xF]++;
        memset((u8 *)(gScreenWorkMem[0] + 0xD8588), 0, 4 * sizeof(NetPlayerRec));
        start_request_timeout();
        w[0x42B] = 0x20;
        cnLBS_Read_TimingValue(handle_timing_value_answer);
#else
        start_request_timeout();
        w[0x42B] = BY_GAME(0x20, 0x21);
        cnLBS_Read_TimingValue(handle_timing_value_answer);
        w[0xF]++;
        memset((u8 *)(gScreenWorkMem[0] + BY_GAME(0xD8588, 0xC3048)), 0, sizeof(u8[0x2080]));
#endif
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

void func_00822DC0(void *);
void RoomDetail_Build();

/* Finds our own entry among the four members, fills our player record with our name and match data, and goes on to the
   next step.
   Both games. */
void Room_FillOwnRecord(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *p;
    s32 i;

    D_0023C1C8 = 0;
    l->cur = 0;
    for (i = 0; i < 4; i++) {
        /* US File 1 and File 2's US and PAL discs know the rooms' members by the second text */
        if (strcmp(US_F1(l->rec[i].unk288, l->rec[i].name), l->own) == 0) {
            l->cur = i;
            l->unk496 = i;
            w->unk15 = i;
            break;
        }
    }
    l->unk448 = l->cur;
    p = (NetPlayerRec *)(gScreenWorkMem[0] + BY_GAME(0xD8588, F2_REG(0xC3048, 0xC90D8, 0xC942C)));
    p += l->cur;
    memset(p, 0, sizeof(NetPlayerRec));
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))    /* these discs keep the id after the handle */
    strcpy(p->name + 0x10, l->rec[l->cur].name);
    strcpy(p->name, l->rec[l->cur].unk288);
#else
    strcpy(p->name, l->rec[l->cur].name);
#endif
    func_00822DC0(p->unk20);
    p->state = 4;
    p->unk1 = 4;
    p->unk3 = 1;
    w->step++;
    memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDA608, 0xDA648), F2_REG(0xC50C8, 0xCB198, 0xCB4EC))), p, sizeof(NetPlayerRec));
    memcpy((void *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDD6C0, 0xDD740), F2_REG(0xC9180, 0xCF280, 0xCF5C0))), l->rec[l->cur].info, US_F1(0xD4, 0xD0));
    memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
    fade_screen_in(0, 1);
    RoomDetail_Build(w);
}

void Room_GetRestTime(u16, u16 *);

/* Answer to the time left request: unless the front end has changed screen, fetches the time left for the floor on
   success or clears it on failure.
   Both games. */
void func_005B3DB0(NET_RES(res)) {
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

typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;
void Cnet_GetAnnexPlayerCount(void *);

/* Answer to a request: unless the front end is on screen 6, keeps the result on success and clears it on failure.
   Both games. */
void AnnexCount_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        if (res.val == 0) {
            Cnet_GetAnnexPlayerCount(gAnnexPlayerCount);
        } else {
            gAnnexPlayerCount[0] = 0;
        }
    }
}

void reset_screen_object_and_close_keyboard();

#ifdef VERSION_F2
extern s32 D_0086BDEC[];
void PlazaList_Open();
void Lb_mix_init_member();
/* Answer to the awaited request (number 0x21 in File 1, 0x22 in File 2): opens the next screen (File 2: the plaza
   list).
   File 2 only. */
void complete_handoff_exit(CNET_RES_IN(res)) {
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x22) {
        gNetFrontAwaitedRequest[0] = 0;
        PlazaList_Open(gNetFront, D_0086BDEC[0]);
        Lb_mix_init_member();
    }
}
#else
/* Answer to the awaited request (number 0x21 in File 1, 0x22 in File 2): opens the next screen (File 2: the plaza
   list).
   File 1 only. */
void complete_handoff_exit(CNET_RES_IN(res)) {
    if (gNetFront[0] != 6 && (u8)gNetFrontAwaitedRequest[0] == 0x21) {
        gNetFrontAwaitedRequest[0] = 0;
#ifdef VERSION_F1_US
        clear_stored_session_data();
#endif
        reset_screen_object_and_close_keyboard(gNetFront);
    }
}
#endif

void func_005B5000();
void func_005B6670();

/* The room detail page after choosing a room: its text, our menu and the two side panels. */

#ifdef VERSION_F2
/* File 2's menu has no room picture, and adds the chat lines. */
void RoomDetail_DrawText();
void RoomIcon_SetLabel();
void ChatLog_SpawnLineObjs(s32);
/* Builds the widgets of the joined room's menu page: its frame, cursors and member lines; File 2 has no room picture
   and adds the chat lines.
   File 2 only. */
void RoomDetail_Build(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x8A;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)RoomDetail_DrawText;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x8A;
    Caption_Spawn(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x37;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)Widget_PickPicture;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)func_005B6670;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->channel = 0;
    o->task = (void *)RoomIcon_SetLabel;
    ChatLog_SpawnLineObjs(1);
    enable_special_black_overlay_pass();
}
#else
/* Builds the widgets of the joined room's menu page: its frame, cursors and member lines; File 2 has no room picture
   and adds the chat lines.
   File 1 only. */
void RoomDetail_Build(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x81;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)func_005B5000;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 1;
    o->channel = 0;
    o->task = (void *)select_preview_icon;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x81;
    Caption_Spawn(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->pic = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)Widget_PickPicture;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->inUse = 1;
    o->drawn = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->task = (void *)func_005B6670;
    o->unk3 = 1;
    alloc_chat_row_marker_cbs(1);
    enable_special_black_overlay_pass();
}
#endif

/* Picks the picture of the widget from four, by its kind and by one global flag.
   Both games. */
void Widget_PickPicture(u8 *o) {
    if (gChatFocus[0] != 0) {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x36, 0x38);
        } else {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
            o[1] = 0;                   /* the US and PAL discs also set the widget's second byte */
#endif
            *(s16 *)(o + 0x22) = BY_GAME(0x38, 0x3A);
        }
    } else {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x35, 0x37);
        } else {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
            o[1] = 1;
#endif
            *(s16 *)(o + 0x22) = BY_GAME(0x37, 0x39);
        }
    }
}

/* Copies a name into a 36-character buffer padded with spaces and returns the buffer.
   Both games. */
s8 *pad_name_to_36(s8 *name) {
    s32 len;
    s32 i;

    memset(D_006A72B0, 0, 0x40);
    memset(D_006A72B0, 0x20, F2_REG(F1_US(0x24, 0x18), 0x19, 0x11));
    len = SHOWN_LENGTH((char *)name);
    for (i = 0; i < len; i++) {
        D_006A72B0[i] = name[i];
    }
    return D_006A72B0;
}

/* Writes one line (its kind and text) into the display list, counts it and returns where the next line goes.
   Both games. */
u8 *emit_display_list_line(u8 *o, s16 kind, char *s) {
    *(s16 *)o = kind;
    if ((char *)(o + 2) != s) {
        strcpy((char *)(o + 2), s);
    }
    gMemberLineCount[0]++;
    return o + 0x80;
}

/* A name of the scrolling name list, in the match work. */
typedef struct {
    s16 color;
    char name[0x7E];
} NetNameRow;

/* Draws up to nine names of the list from the first one shown, each in its colour.
   Both games. */
void draw_scrolling_name_list(void) {
    s32 count;
    NetNameRow *row;
    s32 i;

    ui_draw_set_size(0x12);
    row = (NetNameRow *)(gScreenWorkMem[0] + BY_GAME(F1_US(0xDC688, 0xDC708), F2_REG(0xC7148, 0xCD258, 0xCD5AC)));
    row += D_0062EBAE[0];
    count = gMemberLineCount[0];
    if (count > 9) {
        count = 9;
    }
    for (i = 0; i < count; i++, row++) {
        ui_draw_set_color(row->color);
        draw_lobby_text(0x34, i * 0x14 + 0x92, 0, row->name);
    }
}

/* Sets the front end's second byte to 7 and clears its four step bytes.
   Both games. */
void set_screen_page_7(u8 *o) {
    o[1] = 7;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* Sets the front end's second byte to 6 and clears its four step bytes.
   Both games. */
void set_screen_page_6(u8 *o) {
    o[1] = 6;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

#ifdef VERSION_F2
/* Returns the front end from the member screens: on screen 14 (12 in File 2) to its step 3, on screen 4 to the room
   menu, otherwise to the first menu.
   File 2 only. */
void restore_frontend_after_member_modes(s8 *w) {
    if (w[0] == 0xC) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[NF2(0x8FF)] = 0;
        w[NF2(0x900)] = w[0x44C];
        w[NF2(0x901)] = 0;
        clear_overlay_callback_pool();
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (w[NF2(0x1043)] != 0) {
            w[0xE] = 4;
        } else {
            w[0xE] = 0;
        }
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
    }
    w[1] = 0;
}
#else
/* Returns the front end from the member screens: on screen 14 (12 in File 2) to its step 3, on screen 4 to the room
   menu, otherwise to the first menu.
   File 1 only. */
void restore_frontend_after_member_modes(s8 *w) {
    if (w[0] == 0xE) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[NFU(0x8D6)] = 0;
        w[NFU(0x8D7)] = w[0x448];
        w[NFU(0x8D8)] = 0;
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (w[NFU(0xFA6)] != 0) {
            w[0xE] = 4;
        } else {
            w[0xE] = 0;
        }
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
    }
    w[1] = 0;
}
#endif

/* Takes a free widget, shows it with the given picture and returns it (NULL when none is free).
   Both games. */
u8 *alloc_draw_node(s32 id) {
    u8 *n = allocate_first_free_overlay_callback();

    if (n == NULL) {
        return NULL;
    }
    n[0] = 1;
    n[1] = 1;
    *(s16 *)(n + 0x22) = id;
    *(s32 *)(n + 0x30) = 1;
    n[2] = 0;
    return n;
}

u8 *alloc_draw_node(s32 id);
void func_005BAF50();
void func_005BB050();
void func_005BB280();
void func_005BB350();

/* The joined room page's widgets by kind: its frame and tabs, then for kind 0 a line and a character picture for
   each of the room's players (up to four, the first always), and for the other kinds the player's head lines,
   detail lines and last line.
   Both games. */
void func_005BAD00(u8 *w, s32 kind) {
    NetWidget *o;
    s32 i;

    clear_overlay_callback_pool();
    if (alloc_draw_node(D_0023B800[kind * 2]) == NULL) {
        return;
    }
    o = (NetWidget *)alloc_draw_node(BY_GAME(0x6D, 0x71));
    if (o == NULL) {
        return;
    }
    o->channel = kind;
    o->task = (void *)func_005BAF50;
    o = (NetWidget *)alloc_draw_node(BY_GAME(0x6E, 0x72));
    if (o == NULL) {
        return;
    }
    o->channel = kind;
    o->unk3 = 1;
    o->task = (void *)func_005BAF50;
    if (kind == 0) {
        for (i = 0; i < 4; i++) {
            if (i == 0 || ((NetListedView *)w)->rec[i].name[0] != 0) {
                o = (NetWidget *)alloc_draw_node(BY_GAME(0x49, 0x4D));
                if (o == NULL) {
                    return;
                }
                o->channel = i;
                o->task = (void *)func_005BB050;
                o->x = 0x28;
                o->y = D_005E9C60[i];
                o = (NetWidget *)alloc_draw_node(BY_GAME(0xB9, 0xCE));
                if (o == NULL) {
                    return;
                }
                o->channel = i;
                o->task = (void *)func_005BB280;
            }
        }
        spawn_room_header_widget(0x22);
    } else {
        for (i = 0; i < 2; i++) {
            o = (NetWidget *)alloc_draw_node(BY_GAME(0x49, 0x4D));
            if (o == NULL) {
                return;
            }
            o->channel = i;
            o->unk3 = 0;
            o->task = (void *)func_005BB350;
            o->x = 0x28;
            o->y = D_005E9C60[i];
        }
        for (i = 0; i < D_005FFF94[0]; i++) {
            o = (NetWidget *)alloc_draw_node(BY_GAME(0x49, 0x4D));
            if (o == NULL) {
                return;
            }
            o->channel = i;
            o->unk3 = 1;
            o->task = (void *)func_005BB350;
            o->x = 0x28;
            o->y = D_005E9C60[i + 2];
        }
        o = (NetWidget *)alloc_draw_node(BY_GAME(0x49, 0x4D));
        if (o == NULL) {
            return;
        }
        o->channel = i;
        o->unk3 = 9;
        o->task = (void *)func_005BB350;
        o->x = 0x28;
        o->y = D_005E9C60[9];
        spawn_room_header_widget(0x21);
    }
    enable_special_black_overlay_pass();
}

/* the listed room's match settings (a NetRoomRec's info) */
typedef struct {
    u8 unk0[0xC8];
    s16 scenario;                   /* 0xC8 */
    s16 unkCA;                      /* 0xCA: 1 a random one */
    s16 level;                      /* 0xCC */
} NetRoomInfo;

/* One line of the joined room's player list: the player's comment and name, then the character the player picked
   with its costume level, or the empty line's text.
   Both games. */
void func_005BB050(NetWidget *w) {
    char buf[0x80];
    NetRoomInfo *info;
    NetListLine *line;
    char *s;
    s32 k;

    switch (w->step) {
    case 0:
        w->step++;
    case 1:
        if (D_00630E54[w->channel * US_F1(0x3B0, 0x3A8)] != 0) {
            if (D_0062EB06[0] == w->unk3) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            ui_draw_set_color(0x11);
            sprintf(buf, D_005FA838, ((NetListedView *)gNetFront)->rec[w->channel].unk288);
            draw_lobby_text(0x48, w->y + 6, 0, buf);
#if !defined(VERSION_F1_US) && !defined(VERSION_F2_PAL)
            ui_draw_set_color(0x10);
            sprintf(buf, D_005FA838, ((NetListedView *)gNetFront)->rec[w->channel].name);
            draw_lobby_text(0x120, w->y + 6, 0, buf);
#endif
            info = (NetRoomInfo *)((NetListedView *)gNetFront)->rec[w->channel].info;
            ui_draw_set_color(0);
            if (info->unkCA == 0) {
                sprintf(buf, D_005FA840, get_scenario_name(info->scenario), D_005DE358[info->level]);
                draw_lobby_text(F2_REG(F1_US(0x1F8, 0x192), 0x192, 0x192), w->y + 6, 0, buf);
            } else {
                if ((k = lookup_id_to_index(info->scenario)) >= 0) {
                    if ((s = get_alternate_character_name(k)) != NULL) {
                        draw_lobby_text(F2_REG(F1_US(0x1F8, 0x192), 0x192, 0x192), w->y + 6, 0, s);
                    }
                }
            }
        } else {
            line = (NetListLine *)F2_REG(D_005DDFD8[0], D_005DDFD8[0], PalLobby_GetText4(6));
            ui_draw_set_size(line[F2_REG(F1_US(4, 3), 3, 3)].size);
            ui_draw_set_color((s8)line[F2_REG(F1_US(4, 3), 3, 3)].unk2);
            draw_lobby_text(line[F2_REG(F1_US(4, 3), 3, 3)].x, w->y + 6, line[F2_REG(F1_US(4, 3), 3, 3)].align,
                            line[F2_REG(F1_US(4, 3), 3, 3)].text);
        }
        break;
    }
}

/* The joined room page's text (drawn by its first widget): the headings, the plaza's name and rule, each rule of
   the list with the option chosen for it, and the chosen character's name.
   Both games. */
void func_005BB350(NetWidget *w) {
    s32 k;
    s32 n;
    s32 y;
    char buf[0x80];
    s32 i;
    char *s;
    NetFoundRoom *r;

    switch (w->step) {
    case 0:
        w->step++;
    case 1:
        if (w->unk3 == 0 && w->channel == 0) {
            ui_draw_set_size(0x10);
            ui_draw_set_color(0x15);
            draw_lobby_text(0x48, 0x3C, 0, F2_REG(D_005DE254[0][0], D_005DE254[0][0], PalLobby_GetText8(0x25)));
            draw_lobby_text(JP_PAL_F2(0x130, 0x148), 0x3C, 0, F2_REG(D_005DE250[0][0], D_005DE250[0][0], PalLobby_GetText8(0x24)));
            ui_draw_set_size(0x12);
            ui_draw_set_color(0x14);
            draw_lobby_text(0x48, 0x56, 0, F2_REG(D_005DE1E4[0][0], D_005DE1E4[0][0], PalLobby_GetText8(9)));
            draw_lobby_text(JP_PAL_F2(0x130, 0x148), 0x56, 0, D_005FFF52);
            ui_draw_set_size(0x12);
            draw_lobby_text(0x48, 0x72, 0, F2_REG(D_005DE1E8[0][0], D_005DE1E8[0][0], PalLobby_GetText8(0xA)));
            if ((s8)D_0062EB7E[0] != 0 && (s8)D_005FFF42[0] != 0) {
                draw_lobby_text(JP_PAL_F2(0x130, 0x148), 0x72, 0, D_005FFF42);
            } else {
                draw_lobby_text(JP_PAL_F2(0x130, 0x148), 0x72, 0,
                                F2_REG(D_005DE264[D_005FFF92[0]][0], D_005DE264[D_005FFF92[0]][0],
                                       PalLobby_GetText8(D_005FFF92[0] + 0x29)));
            }
            for (i = 0, n = D_005FFF94[0], k = 0; k < n; k++, i++) {
                memset(buf, 0, sizeof(buf));
                r = (NetFoundRoom *)(gNetAreaList + i * 0x14A8);
                y = (k + 2) * 0x1C + 0x56;
                draw_lobby_text(0x48, y, 0, r->name);
                draw_lobby_text(JP_PAL_F2(0x130, 0x148), y, 0, r->member[r->unk9A]);
            }
            ui_draw_set_size(0x12);
            ui_draw_set_color(0x14);
            draw_lobby_text(0x48, 0x152, 0, F2_REG(D_005FA848, D_005FA848, PalLobby_GetText8(6)));
            if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != NULL) {
                draw_lobby_text(JP_PAL_F2(0x130, 0x148), 0x152, 0, s);
            }
        }
        break;
    }
}

/* Shows the picture of the scenario this member picked (the random picture when random) at the slot's place, or hides
   it when the slot is empty.
   Both games. */
void func_005BB280(s8 *w) {
    u8 *slot;
    u8 *row;

    switch (w[4]) {
    case 0:
        w[4]++;
    case 1:
        if (D_00630E54[(u8)w[2] * US_F1(0x3B0, 0x3A8)] == 0) {
            w[1] = 0;
        } else {
            w[1] = 1;
            slot = (u8 *)gNetFront + (u8)w[2] * US_F1(0x3B0, 0x3A8);
            row = slot + BY_GAME(F1_US(0x2C40, 0x2E58), F2_WEST(0x2E88, 0x30C0));
            if (*(s16 *)(slot + BY_GAME(F1_US(0x2D0A, 0x2F22), F2_WEST(0x2F52, 0x318A))) == 0) {
                *(s16 *)(w + 0x22) = *(s16 *)(row + 0xC8) + BY_GAME(0xB9, 0xCE);
            } else {
                *(s16 *)(w + 0x22) = BY_GAME(0xC1, 0xD6);
            }
        }
        *(s16 *)(w + 0x26) = D_005E9C80[(u8)w[2]][0];
        *(s16 *)(w + 0x28) = D_005E9C80[(u8)w[2]][1];
        break;
    }
}

/* Sizes and places the scroll bar of a list: its length shrinks with the number of entries (five show at a time) and
   its place follows the first entry shown.
   Both games. */
void func_005B6670(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = 0x240;
    *(s16 *)(w + 0x28) = 0xEE;
    *(s16 *)(w + 0x22) = BY_GAME(0x66, 0x6A);
    *(u16 *)(w + 0x24) |= 0x200;
    *(s16 *)(w + 0x3C) = 0x10;
    count = D_0023C1C4;
    length = 84.0f * (count < 6 ? 1.0f : 5.0f / count);
    over = count - 5;
    if (over <= 0) {
        step = 0.0f;
    } else {
        step = (84.0f - length) / over;
    }
    *(s16 *)(w + 0x28) = (s16)(step * D_0023C1C8) + 0xEE;
    *(s16 *)(w + 0x3E) = length;
    if (*(s16 *)(w + 0x3E) < 2) {
        *(s16 *)(w + 0x3E) = 2;
    }
}

/* Appends a received chunk to the slot with this name, starting the slot's state by whether more follows.
   Both games. */
void Chat_AppendChunk(u8 *msg) {
    /* the ids are 16 bytes on the US and PAL discs of File 2, so a row is 0x10 longer and the body 8 further in */
    u8 *row = (u8 *)(gScreenWorkMem[0] + BY_GAME(0xD8588, F2_REG(0xC3048, 0xC90D8, 0xC942C)));
    s32 i = 0;
    s32 found = -1;
    u8 *body;
    s32 length;
    u8 *to;

    /* US File 1 and File 2's US and PAL discs: the row is found by a second name 0x10 bytes in, and the message's
       name is 0x10 bytes, not 8. */
    for (; i < 4; i++, row += 0x820 + US_F1(0x10, 0)) {
        if (strcmp((char *)row + 4 + US_F1(0x10, 0), (char *)msg) == 0) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        body = msg + US_F1(0x10, 8);
        if (*(s32 *)(msg + US_F1(0x14, 0xC)) != 0) {
            row[1] = 2;
        } else {
            row[1] = 4;
            row[3] = 1;
        }
#ifdef VERSION_F2_PAL
        {
            s32 *p = (s32 *)(body + 8);

            length = *p++;
            *(s32 *)(row + 0x2C) += length;
            to = row + 0x30;
            to += *(s32 *)(row + 0x28);
            *(s32 *)(row + 0x28) += length;
            memcpy(to, p, length);
        }
#else
        length = *(s32 *)(body + 8);
        *(s32 *)(row + 0x1C + US_F1(0x10, 0)) += length;
        to = row + 0x20 + US_F1(0x10, 0);
        to += *(s32 *)(row + 0x18 + US_F1(0x10, 0));
        *(s32 *)(row + 0x18 + US_F1(0x10, 0)) += length;
        memcpy(to, body + 0xC, length);
#endif
    }
}

/* Draws the time left, up to 99:59, with its label while more than ten seconds remain and another after.
   Both games. */
void draw_room_time_or_short_time_warning(s8 *w) {
    char text[0x40];
    s32 time;
    s32 minutes;

    switch (w[4]) {
    case 0:
        w[1] = 0;
        w[4]++;
    case 1:
        time = gRoomRestTime[0];
        minutes = time / 60;
        if (minutes > 99) {
            minutes = 99;
        }
        sprintf(text, D_005FA5D0, minutes, time % 60);
        ui_draw_set_color(0);
        ui_draw_set_size(0x10);
        if (gRoomRestTime[0] > 10) {
            draw_lobby_text(0x1E8, 0x20, 1, text);
            draw_lobby_text(0x1B8, 0x20, 1, *D_005DE2D4[0]);
        } else if (gRoomRestTime[0] <= 10 && gRoomRestTime[0] != 0) {
            draw_lobby_text(US_F1(0x1A0, 0x1B8), 0x20, 1, *D_005DE2D0[0]);
        }
        break;
    }
}

/* Draws the lines of the kind's caption; a lit one scrolls a shine across it.
   Both games. */
void func_005BAF50(s8 *w) {
    s8 *line;

    switch (w[4]) {
    case 0:
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    case 1:
        line = (s8 *)F2_REG(D_005DDFD8[(u8)w[2]], D_005DDFD8[(u8)w[2]], PalLobby_GetText4((u8)w[2] + 6));
        while (1) {
            ui_draw_set_size(line[1]);
            ui_draw_set_color(line[2]);
            draw_lobby_text(*(s16 *)(line + 4), *(s16 *)(line + 6), line[3], *(void **)(line + 8));
            if (line[0] != 0) {
                break;
            }
            line += 0xC;
        }
        if (w[3] != 0) {
            *(s16 *)(w + 0x42) = 0;
            *(s16 *)(w + 0x44) = 0x40;
            *(s16 *)(w + 0x46) = 0x40;
            *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
            *(s16 *)(w + 0x40) &= 0x3F;
        }
        break;
    }
}

void set_screen_page_7(u8 *o);
void set_screen_page_6(u8 *o);
void restore_frontend_after_member_modes(s8 *w);
void func_005BAD00(u8 *w, s32 kind);

/* Runs the room's two-screen prompt: step 0 builds its widgets; then confirm or cancel returns to where it came from
   and a shoulder button switches to the other prompt (6 or 7).
   Both games. */
void prepare_ctx_state_machine(u8 *w, s32 other) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        (*(s8 *)(w + 0xE))++;
        func_005BAD00(w, other);
        break;
    case 1:
        if (input_pressed(PAD_OK) != 0 || input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            restore_frontend_after_member_modes((s8 *)w);
        } else if (input_pressed(0x400) != 0 || input_pressed(0x800) != 0) {
            request_bank12_sound_by_event(1);
            if (other == 0) {
                set_screen_page_6((u8 *)w);
            } else {
                set_screen_page_7((u8 *)w);
            }
        }
        break;
    }
}

#ifdef VERSION_F2
#undef D_005DE260
u32 D_005DE260[4] = {
    0x0024A6E0U, 0x0024A6E4U, 0x0024A6E8U, 0x0024A6ECU,
};
#endif
