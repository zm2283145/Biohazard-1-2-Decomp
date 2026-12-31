/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_and_lobby_lists_f2.c */
/* NETWK.BIN, File 2: the plaza and lobby lists: asking the server for them, reading its answers, moving between the
   lobby server's levels and entering them. */
#include "capcom/lbnet_proto.h"
#include "menu_ver.h"
#include "netwk_ver.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "plaza_and_lobby_lists_f2_decls.h"

void PlazaList_Step();
void PlazaList_StepRequest();
void Lbs_StartPlazaBurst(s32, s32, void *);
void PlazaList_TakeAnswer(NetResult res);
void Lobby_ReadPlazaJoinedUsers(u16, u16 *);
void Cnet_GetPlazaName(u16, u8 *);
void Cnet_GetPlazaExplanation(u16, u8 *);
void Cnet_GetLobbyStatus(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u16 *);
void Cnet_GetLobbyExplanation(u16, u8 *);
void draw_tagged_text_default_font(f32, f32, f32, u8 *);
void Cnet_GetLobbyName(u16, u8 *);
void Lobby_TakeEnterAnswer(NetResult res);
void reset_to_frontend_mode_11(NetF2Work *);
void RoomList_Open(NetF2Work *w);
void QuickEntry_PickRoom(NetF2Work *w);
void Room_StepMakeAndEnter(NetF2Work *w);

/* Goes to the plaza list with plaza cls selected.
   File 2 only. */
void PlazaList_Open(NetF2Work *w, u8 cls) {
    w->unk0 = 1;
    w->step = 3;
    w->step2 = 0;
    w->step3 = 0;
    ClassInfo_by39[0] = cls;
    SoftKeyboard_exit();
}

/* Runs one frame of the plaza list.
   File 2 only. */
void PlazaList_RunStep(s32 arg0) {
    PlazaList_Step(arg0);
}

/* Runs one frame of the plaza list: asking, the answer, choosing and entering.
   File 2 only. */
void PlazaList_Step(NetF2Work *w) {
    switch (w->step) {
    case 0:
        PlazaList_StepRequest(w);
        break;
    case 1:
        PlazaList_StepChoose(w);
        break;
    case 2:
        Lobby_StepEnter(w);
        break;
    case 3:
        PlazaList_StepEnterChosen(w);
        break;
    }
#if defined(NETFRONT_REGIONAL)
    {
        s32 ListRefresh_Take();

        ListRefresh_Take(w, 0);      /* the US and PAL discs' list refresh timer */
    }
#endif
}

/* Empties the plaza, lobby and room lists and asks the server for the plazas.
   File 2 only. */
void PlazaList_StepRequest(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        Lb_mix_init_member();
        fade_screen_in(0, 0xA);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        ListRefresh_Start(w, 0);
#endif
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->unk8D0[7] = ClassInfo_by39[0] - 1;
        if ((s8)w->unk8D0[7] <= 0) {
            w->unk8D0[7] = 0;
        }
        ClassInfo_by39[0] = 0;
        gLobbyArea[0] = 0;
        gLobbyFloor[0] = 0;
        memset(gPlazaInfo, 0, 10 * sizeof(NetPlazaInfo));
        memset(gLobbyRecords, 0, F2_WEST(0x1464, 0x828));
#ifdef VERSION_F2_PAL
        for (i = 0; i < 10; i++) {
#else
        for (i = 9; i >= 0; i--) {
#endif
            ((NetPlazaInfo *)gPlazaInfo)[i].status = 0;
        }
        w->step2++;
        Movie_PlaySmallLoop();
        start_music_if_idle(3);
        w->unk962 = 0;
        break;
    case 1:
        start_request_timeout();
        w->awaitedRequest = 3;
        Lbs_StartPlazaBurst(0, 0xF, PlazaList_TakeAnswer);
        w->step2++;
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
        w->step = 1;
        w->step2 = 0;
        w->step3 = 0;
        break;
    }
}

/* Takes the server's answer about the plazas: fills the ten plaza records.
   File 2 only. */
void PlazaList_TakeAnswer(NetResult res) {
    s32 i;
    NetPlazaInfo *plaza;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetPlazaCountF2(D_0062D87A);
            for (i = 0; i < D_0062D87A[0]; i++) {
                plaza = &gPlazaInfo[i];
                plaza->number = i + 1;
                cnLBS_Get_PlazaStatus((u16)(i + 1), &plaza->status);
                Lobby_ReadPlazaJoinedUsers(i + 1, &plaza->joined);
                Cnet_GetPlazaName(i + 1, plaza->name);
                Cnet_GetPlazaExplanation(i + 1, plaza->explain);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 1;
            gNetFrontStep2[0]++;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Takes the server's answer to entering a plaza: goes on, or shows the server's message.
   File 2 only. */
void PlazaList_TakeEntryAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 1) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            init_dir3_room_frontend();
        } else {
            gNetFrontStep2[0] = 6;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            gNetFrontSubStep[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Takes the server's answer with the lobbies' names and explanations.
   File 2 only. */
void LobbyList_TakeAnswerTexts(NetResult res) {
    s32 i;
    NetPlazaInfo *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Lbs_GetLobbyCount(gLobbyCount);
            for (i = 0; i < gLobbyCount[0]; i++) {
                lobby = &gLobbyRecords[i];
                lobby->number = i + 1;
                Cnet_GetLobbyStatus(i + 1, &lobby->status);
                Lobby_ReadLobbyJoinedUsers(i + 1, &lobby->joined);
                Cnet_GetLobbyExplanation(i + 1, lobby->explain);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* Goes to the personal data screen.
   File 2 only. */
void PersonalData_Open(NetF2Work *work) {
    work->unk0 = 7;
    work->unk1 = 0;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Goes back to the screen inside a plaza, at the remembered plaza.
   File 2 only. */
void PlazaScreen_Open(void) {
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    gLobbySelection.m.unk7 = D_0062EE36[0];
    fade_screen_in(0, 0xA);
    start_music_if_idle(3);
}

/* Widget callback: the explanation of the plaza the cursor is on.
   File 2 only. */
void PlazaExplain_Draw(NetWidget *w) {
    w->pic = 0x136;
    draw_tagged_text_default_font(40.0f, 350.0f, 0.0f, gPlazaInfo[gLobbySelection.m.unk7].explain);
}

/* Puts the plaza list back to its first step.
   File 2 only. */
void PlazaList_Restart(void) {
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFront[0] = 2;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground(gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(gLobbyRecords, 0, F2_WEST(0x1464, 0x828));
    memset((s32 *)&gLobbySelection, 0, 0x20);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    ListRefresh_Start(gNetFront, 1);
#endif
}

/* Takes the server's area list: numbers the areas and reads each one's status, player count and name, or shows the
   server's message.
   File 2 only. */
void LobbyList_TakeAnswer(NetResult res) {
    s32 i;
    NetPlazaInfo *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Lbs_GetLobbyCount(gLobbyCount);
            for (i = 0; i < gLobbyCount[0]; i++) {
                lobby = &gLobbyRecords[i];
                lobby->number = i + 1;
                Cnet_GetLobbyStatus(i + 1, &lobby->status);
                Lobby_ReadLobbyJoinedUsers(i + 1, &lobby->joined);
                Cnet_GetLobbyName(i + 1, lobby->name);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        }
    }
}

/* The plaza menu's cursor step: with the chat line closed, moves the cursor between the lobby rows (up to six) and
   the five entries beside them; confirm picks the entry (a lobby row whose scenario is unset buzzes), cancel goes back.
   File 2 only. */
void PlazaMenu_StepChoose(NetF2Work *w) {
    s32 rows;
    s32 c;

    softkbd_try_open();
    if (run_chat_line() == 0) {
        w->unk98A = 1;
        rows = gLobbyCount[0];
        if (rows > 6) {
            rows = 6;
        }
        if (input_pressed(PAD_OK) != 0) {
            c = w->menuCursor;
            if (c > 0 && c < rows && (gLobbyRowScenarios[c] == 0xFF || gLobbyRowScenarios[c] == 0)) {
                request_bank12_sound_by_event(5);
                return;
            }
            w->step = 2;
            w->step2 = 0;
            w->unk98A = 0;
            request_bank12_sound_by_event(1);
        } else if (input_pressed(PAD_BACK) != 0) {
            request_bank12_sound_by_event(2);
            PlazaMenu_Return(w, 0);
        } else if (w->menuCursor >= 0 && w->menuCursor < rows) {
            if (input_pressed(0x40004) != 0) {
                if (w->menuCursor == 0) {
                    w->menuCursor = 0;
                } else {
                    w->menuCursor--;
                    request_bank12_sound_by_event(0);
                }
            } else if (input_pressed(0x80008) != 0) {
                w->menuCursor++;
                request_bank12_sound_by_event(0);
            }
        } else if (w->menuCursor >= rows + 1 && w->menuCursor <= rows + F2_WEST(5, 3)) {
            if (input_pressed(0x10001) != 0) {
                if (w->menuCursor == rows + F2_WEST(5, 3)) {
                    w->menuCursor = rows + F2_WEST(5, 3);
                } else {
                    w->menuCursor++;
                    request_bank12_sound_by_event(0);
                }
            } else if (input_pressed(0x20002) != 0) {
                w->menuCursor--;
                request_bank12_sound_by_event(0);
            }
        } else if (input_pressed(0x40004) != 0) {
            w->menuCursor--;
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x80008) != 0) {
            w->menuCursor = rows;
        } else if (input_pressed(0x10001) != 0) {
            w->menuCursor = rows + 1;
            request_bank12_sound_by_event(0);
        } else if (input_pressed(0x20002) != 0) {
            w->menuCursor = rows;
        }
    }
}

/* After a short wait, leaves for the list the user being joined needs: the plaza list, or the room list of that
   lobby.
   File 2 only. */
void Lobby_LeaveForChosen(NetF2Work *w, NetF2Dialog *d) {
    d->timer--;
    if (d->timer <= 0) {
        Lb_mix_init_member();
        if (w->cur.area > 1) {
            w->cur.area = 0;
            PlazaList_Restart();
        } else if (w->cur.area == 0) {
            PlazaList_Restart();
        } else {
            RoomList_Enter(w->cur.floor);
        }
    }
}

/* Enters the plaza of the user being joined.
   File 2 only. */
void Lobby_EnterChosenClass(NetF2Work *w) {
    w->unk1044 = 0;
    FIELD(w, s8, NF2(0x9A1)) = -1;
    if (w->cur.cls == 0) {
        reset_to_frontend_mode_11(w);
        return;
    }
    start_request_timeout();
    w->request = 0x1F;
    if (w->cur.area > 1) {
        LobbyReq_EnterLevels(w->cur.cls, 0, 0, Lobby_TakeEnterAnswer);
    } else {
        LobbyReq_EnterLevels(w->cur.cls, w->cur.area, 0, Lobby_TakeEnterAnswer);
    }
}

/* Takes the server's answer to entering a lobby: the three lobby levels entered, or the server's message.
   File 2 only. */
void Lobby_TakeEnterAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x1F) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            ClassInfo_by39[0] = D_0062EE38[0];
            gLobbyArea[0] = D_0062EE3A[0];
            gLobbyFloor[0] = D_0062EE3C[0];
        } else {
            D_0062EE34[0] = 1;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Goes to the lobby list screen and builds the character choices.
   File 2 only. */
void LobbyListScreen_Open(NetF2Work *w) {
    D_0062E231[0] = 0;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 0xE;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground(gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    CharChoice_Build((u8 *)w);
}

/* Asks the server to enter the lobby picked, then waits.
   File 2 only. */
void Room_StepEnterPickedLobby(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        gLobbyArea[0] = w->picks + 1;
        start_request_timeout();
        w->request = 5;
#if defined(NETFRONT_REGIONAL)
        /* the US and PAL discs set the step before the request */
        w->step2++;
        w->unk4AF = 0;
        w->unk998 = 0x708;
        w->unk1045 = 0;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), LobbyEnter_TakeAnswerF2);
#else
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), LobbyEnter_TakeAnswerF2);
        w->step2++;
        w->unk4AF = 0;
        w->unk998 = 0x708;
        w->unk1045 = 0;
#endif
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

/* Runs the step of the room screen: list, quick pick, make and enter, and the two waits after them.
   File 2 only. */
void RoomEntry_Run(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        RoomList_Open(w);
        break;
    case 1:
        QuickEntry_PickRoom(w);
        break;
    case 2:
        Room_StepMakeAndEnter(w);
        break;
    case 3:
        QuickEntry_MakeRoom((u8 *)w);
        break;
    case 4:
        show_notice_then_return_to_menu(w);
        break;
    }
}

/* Asks the server for the thirty rooms of the lobby and waits for them.
   File 2 only. */
void RoomList_Open(NetF2Work *w) {
    s32 i;

    switch (w->step3) {
    case 0:
        w->step3++;
        w->unk446[3] = 0;
        w->unk446[2] = 0;
        w->unk45A = 0;
        w->unk976 = 0;
        break;
    case 1:
        w->step3++;
        memset(PlazaInfo, 0, 0x28C8);
        memset(w->unk9A4, 0, 0x1E);
#ifdef VERSION_F2_PAL
        for (i = 0; i < 30; i++) {
#else
        for (i = 29; i >= 0; i--) {
#endif
            PlazaInfo[i].number = i + 1;
        }
        start_request_timeout();
        w->request = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, PlazaList_OnResult);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
