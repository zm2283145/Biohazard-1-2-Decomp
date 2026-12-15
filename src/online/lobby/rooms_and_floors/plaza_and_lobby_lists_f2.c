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
extern NetPlazaInfo D_0062B670[];
void Lb_mix_init_member(void);
void ui_sound_play_a(s32, s32);
void func_0034AA60();
void net_action_if_link_ready(s32);
void func_005596D0(s32, s32, void *);
void PlazaList_TakeAnswer(NetResult res);
extern u16 D_0062D87A[];
extern NetPlazaInfo D_0062CAE0[];
void func_005592E0(u16 *);
void func_005599A0(u16, u16 *);
void Cnet_GetPlazaName(u16, u8 *);
void Cnet_GetPlazaExplanation(u16, u8 *);
void init_dir3_room_frontend(void);
extern u16 D_0062DCBE[];
void Lbs_GetLobbyCount(u16 *);
void Cnet_GetLobbyStatus(u16, u8 *);
void func_0055A090(u16, u16 *);
void Cnet_GetLobbyExplanation(u16, u8 *);
extern s8 D_0062E231[];
extern u8 D_0062EE36[];
void draw_tagged_text_default_font(f32, f32, f32, u8 *);
s32 func_00542840(s8 *);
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
void func_005D20C0(NetF2Work *w);
extern NetPlazaInfo PlazaInfo[];
void func_005D2B60();

/* Goes to the plaza list with plaza cls selected. */
void PlazaList_Open(NetF2Work *w, u8 cls) {
    w->unk0 = 1;
    w->unkE = 3;
    w->unkF = 0;
    w->unk10 = 0;
    ClassInfo_by39[0] = cls;
    SoftKeyboard_exit();
}

/* Runs one frame of the plaza list. */
void PlazaList_RunStep(s32 arg0) {
    PlazaList_Step(arg0);
}

/* Runs one frame of the plaza list: asking, the answer, choosing and entering. */
void PlazaList_Step(NetF2Work *w) {
    switch (w->unkE) {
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

/* Empties the plaza, lobby and room lists and asks the server for the plazas. */
void PlazaList_StepRequest(NetFrontWork *w) {
    s32 i;

    switch (w->unkF) {
    case 0:
        Lb_mix_init_member();
        ui_sound_play_a(0, 0xA);
        clear_overlay_callback_pool();
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        w->unk8D0[7] = ClassInfo_by39[0] - 1;
        if ((s8)w->unk8D0[7] <= 0) {
            w->unk8D0[7] = 0;
        }
        ClassInfo_by39[0] = 0;
        D_0062DCBC[0] = 0;
        D_0062DCC0[0] = 0;
        memset(f2_D_0062CAE0, 0, 10 * sizeof(NetPlazaInfo));
        memset(D_0062B670, 0, 0x1464);
        for (i = 9; i >= 0; i--) {
            ((NetPlazaInfo *)f2_D_0062CAE0)[i].unkE = 0;
        }
        w->unkF++;
        func_0034AA60();
        net_action_if_link_ready(3);
        w->unk962 = 0;
        break;
    case 1:
        timeout_counter_reset();
        w->unk42B = 3;
        func_005596D0(0, 0xF, PlazaList_TakeAnswer);
        w->unkF++;
        break;
    case 2:
        timeout_counter_tick();
        break;
    case 3:
        w->unkE = 1;
        w->unkF = 0;
        w->unk10 = 0;
        break;
    }
}

/* Takes the server's answer about the plazas: fills the ten plaza records. */
void PlazaList_TakeAnswer(NetResult res) {
    s32 i;
    NetPlazaInfo *plaza;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 3 && res.val != 2) {
        if (res.val == 0) {
            func_005592E0(D_0062D87A);
            for (i = 0; i < D_0062D87A[0]; i++) {
                plaza = &D_0062CAE0[i];
                plaza->unk0 = i + 1;
                cnLBS_Get_PlazaStatus((u16)(i + 1), &plaza->unkE);
                func_005599A0(i + 1, &plaza->unk2);
                Cnet_GetPlazaName(i + 1, plaza->unk18);
                Cnet_GetPlazaExplanation(i + 1, plaza->unk18 + 0x41);
            }
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else {
            D_0062E65B[0] = 0;
            D_0062E240[0] = 1;
            D_0062E23F[0]++;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

/* Takes the server's answer to entering a plaza: goes on, or shows the server's message. */
void PlazaList_TakeEntryAnswer(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 1) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            init_dir3_room_frontend();
        } else {
            D_0062E23F[0] = 6;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            D_0062E242[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

/* Takes the server's answer with the lobbies' names and explanations. */
void LobbyList_TakeAnswerTexts(NetResult res) {
    s32 i;
    NetPlazaInfo *lobby;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Lbs_GetLobbyCount(D_0062DCBE);
            for (i = 0; i < D_0062DCBE[0]; i++) {
                lobby = &D_0062B670[i];
                lobby->unk0 = i + 1;
                Cnet_GetLobbyStatus(i + 1, &lobby->unkE);
                func_0055A090(i + 1, &lobby->unk2);
                Cnet_GetLobbyExplanation(i + 1, lobby->unk18 + 0x41);
            }
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}

/* Goes to the personal data screen. */
void PersonalData_Open(NetF2Work *work) {
    work->unk0 = 7;
    work->unk1 = 0;
    work->unkE = 0;
    work->unkF = 0;
    work->unk10 = 0;
    work->unk11 = 0;
}

/* Goes back to the screen inside a plaza, at the remembered plaza. */
void PlazaScreen_Open(void) {
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    D_0062EB00.m.unk7 = D_0062EE36[0];
    ui_sound_play_a(0, 0xA);
    net_action_if_link_ready(3);
}

/* Widget callback: the explanation of the plaza the cursor is on. */
void PlazaExplain_Draw(NetWidget *w) {
    w->unk22 = 0x136;
    draw_tagged_text_default_font(40.0f, 350.0f, 0.0f, D_0062CAE0[D_0062EB00.m.unk7].unk18 + 0x41);
}

/* Puts the plaza list back to its first step. */
void PlazaList_Restart(void) {
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(D_0062B670, 0, 0x1464);
    memset((s32 *)&D_0062EB00, 0, 0x20);
}

/* Takes the server's area list: numbers the areas and reads each one's status, player count and name, or shows the
   server's message. */
void LobbyList_TakeAnswer(NetResult res) {
    s32 i;
    NetPlazaInfo *lobby;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Lbs_GetLobbyCount(D_0062DCBE);
            for (i = 0; i < D_0062DCBE[0]; i++) {
                lobby = &D_0062B670[i];
                lobby->unk0 = i + 1;
                Cnet_GetLobbyStatus(i + 1, &lobby->unkE);
                func_0055A090(i + 1, &lobby->unk2);
                Cnet_GetLobbyName(i + 1, lobby->unk18);
            }
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        }
    }
}

/* After a short wait, leaves for the list the user being joined needs: the plaza list, or the room list of that
   lobby. */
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

/* Enters the plaza of the user being joined. */
void Lobby_EnterChosenClass(NetF2Work *w) {
    w->unk1044 = 0;
    FIELD(w, s8, 0x9A1) = -1;
    if (w->cur.cls == 0) {
        reset_to_frontend_mode_11(w);
        return;
    }
    timeout_counter_reset();
    w->unk42B = 0x1F;
    if (w->cur.area > 1) {
        LobbyReq_EnterLevels(w->cur.cls, 0, 0, Lobby_TakeEnterAnswer);
    } else {
        LobbyReq_EnterLevels(w->cur.cls, w->cur.area, 0, Lobby_TakeEnterAnswer);
    }
}

/* Takes the server's answer to entering a lobby: the three lobby levels entered, or the server's message. */
void Lobby_TakeEnterAnswer(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x1F) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062EE34[0] = 2;
            ClassInfo_by39[0] = D_0062EE38[0];
            D_0062DCBC[0] = D_0062EE3A[0];
            D_0062DCC0[0] = D_0062EE3C[0];
        } else {
            D_0062EE34[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

/* Goes to the lobby list screen and builds the character choices. */
void LobbyListScreen_Open(NetF2Work *w) {
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 0xE;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840(D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    CharChoice_Build((u8 *)w);
}

/* Asks the server to enter the lobby picked, then waits. */
void Room_StepEnterPickedLobby(NetF2Work *w) {
    switch (w->unkF) {
    case 0:
        D_0062DCBC[0] = w->picks + 1;
        timeout_counter_reset();
        w->unk42B = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), func_005D1B80);
        w->unkF++;
        w->unk4AF = 0;
        w->unk998 = 0x708;
        w->unk1045 = 0;
        break;
    case 1:
        timeout_counter_tick();
        break;
    }
}

/* Runs the step of the room screen: list, quick pick, make and enter, and the two waits after them. */
void RoomEntry_Run(NetF2Work *w) {
    switch (w->unkF) {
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
        func_005D20C0(w);
        break;
    }
}

/* Asks the server for the thirty rooms of the lobby and waits for them. */
void RoomList_Open(NetF2Work *w) {
    s32 i;

    switch (w->unk10) {
    case 0:
        w->unk10++;
        w->unk446[3] = 0;
        w->unk446[2] = 0;
        w->unk45A = 0;
        w->unk976 = 0;
        break;
    case 1:
        w->unk10++;
        memset(PlazaInfo, 0, 0x28C8);
        memset(w->unk9A4, 0, 0x1E);
        for (i = 29; i >= 0; i--) {
            PlazaInfo[i].unk0 = i + 1;
        }
        timeout_counter_reset();
        w->unk42B = 9;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2B60);
        break;
    case 2:
        timeout_counter_tick();
        break;
    }
}
