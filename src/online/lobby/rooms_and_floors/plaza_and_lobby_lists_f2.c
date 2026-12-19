/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_and_lobby_lists_f2.c */
/* NETWK.BIN, File 2: the plaza and lobby lists: asking the server for them, reading its answers, moving between the
   lobby server's levels and entering them. */
#include "capcom/lbnet_proto.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2_screens.h"

void PlazaList_Step();
void PlazaList_StepRequest();
void PlazaList_StepChoose();
void Lobby_StepEnter();
void PlazaList_StepEnterChosen();
extern NetPlazaInfo gLobbyRecords[];
void Lb_mix_init_member(void);
void fade_screen_in(s32, s32);
void func_0034AA60();
void start_music_if_idle(s32);
void func_005596D0(s32, s32, void *);
void PlazaList_TakeAnswer(NetResult res);
extern u16 D_0062D87A[];
extern NetPlazaInfo D_0062CAE0[];
void func_005592E0(u16 *);
void Lobby_ReadPlazaJoinedUsers(u16, u16 *);
void Cnet_GetPlazaName(u16, u8 *);
void Cnet_GetPlazaExplanation(u16, u8 *);
void init_dir3_room_frontend(void);
extern u16 D_0062DCBE[];
void Lbs_GetLobbyCount(u16 *);
void Cnet_GetLobbyStatus(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u16 *);
void Cnet_GetLobbyExplanation(u16, u8 *);
extern s8 D_0062E231[];
extern u8 D_0062EE36[];
void draw_tagged_text_default_font(f32, f32, f32, u8 *);
void NetFront_ResetBackground();
void Cnet_GetLobbyName(u16, u8 *);
void Lobby_TakeEnterAnswer(NetResult res);
void reset_to_frontend_mode_11(NetF2Work *);
void LobbyReq_EnterLevels(u16, u16, s32, void *);
void CharChoice_Build(u8 *w);
void func_005D1B80(NetResult res);
void RoomList_Open(NetF2Work *w);
void QuickEntry_PickRoom(NetF2Work *w);
void Room_StepMakeAndEnter(NetF2Work *w);
void func_005D2140(NetF2Work *w);
void show_notice_then_return_to_menu();
extern NetPlazaInfo PlazaInfo[];
void func_005D2B60();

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
}

/* Empties the plaza, lobby and room lists and asks the server for the plazas.
   File 2 only. */
void PlazaList_StepRequest(NetFrontWork *w) {
    s32 i;

    switch (w->step2) {
    case 0:
        Lb_mix_init_member();
        fade_screen_in(0, 0xA);
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->unk8D0[7] = ClassInfo_by39[0] - 1;
        if ((s8)w->unk8D0[7] <= 0) {
            w->unk8D0[7] = 0;
        }
        ClassInfo_by39[0] = 0;
        gLobbyArea[0] = 0;
        gLobbyFloor[0] = 0;
        memset(f2_D_0062CAE0, 0, 10 * sizeof(NetPlazaInfo));
        memset(gLobbyRecords, 0, 0x1464);
        for (i = 9; i >= 0; i--) {
            ((NetPlazaInfo *)f2_D_0062CAE0)[i].unkE = 0;
        }
        w->step2++;
        func_0034AA60();
        start_music_if_idle(3);
        w->unk962 = 0;
        break;
    case 1:
        start_request_timeout();
        w->awaitedRequest = 3;
        func_005596D0(0, 0xF, PlazaList_TakeAnswer);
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
            func_005592E0(D_0062D87A);
            for (i = 0; i < D_0062D87A[0]; i++) {
                plaza = &D_0062CAE0[i];
                plaza->unk0 = i + 1;
                cnLBS_Get_PlazaStatus((u16)(i + 1), &plaza->unkE);
                Lobby_ReadPlazaJoinedUsers(i + 1, &plaza->unk2);
                Cnet_GetPlazaName(i + 1, plaza->unk18);
                Cnet_GetPlazaExplanation(i + 1, plaza->unk18 + 0x41);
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
            D_0062E242[0] = 0;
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
            Lbs_GetLobbyCount(D_0062DCBE);
            for (i = 0; i < D_0062DCBE[0]; i++) {
                lobby = &gLobbyRecords[i];
                lobby->unk0 = i + 1;
                Cnet_GetLobbyStatus(i + 1, &lobby->unkE);
                Lobby_ReadLobbyJoinedUsers(i + 1, &lobby->unk2);
                Cnet_GetLobbyExplanation(i + 1, lobby->unk18 + 0x41);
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
    draw_tagged_text_default_font(40.0f, 350.0f, 0.0f, D_0062CAE0[gLobbySelection.m.unk7].unk18 + 0x41);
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
    memset(gLobbyRecords, 0, 0x1464);
    memset((s32 *)&gLobbySelection, 0, 0x20);
}

/* Takes the server's area list: numbers the areas and reads each one's status, player count and name, or shows the
   server's message.
   File 2 only. */
void LobbyList_TakeAnswer(NetResult res) {
    s32 i;
    NetPlazaInfo *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Lbs_GetLobbyCount(D_0062DCBE);
            for (i = 0; i < D_0062DCBE[0]; i++) {
                lobby = &gLobbyRecords[i];
                lobby->unk0 = i + 1;
                Cnet_GetLobbyStatus(i + 1, &lobby->unkE);
                Lobby_ReadLobbyJoinedUsers(i + 1, &lobby->unk2);
                Cnet_GetLobbyName(i + 1, lobby->unk18);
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
    FIELD(w, s8, 0x9A1) = -1;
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
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), func_005D1B80);
        w->step2++;
        w->unk4AF = 0;
        w->unk998 = 0x708;
        w->unk1045 = 0;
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
        func_005D2140(w);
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
        for (i = 29; i >= 0; i--) {
            PlazaInfo[i].unk0 = i + 1;
        }
        start_request_timeout();
        w->request = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2B60);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
