/* FILE 2 ONLY | online > lobby > rooms and floors > room_page_f2.c */
/* NETWK.BIN, File 2: pages of the screens inside a plaza: the plaza menu's runner and its first row (entering a lobby),
   the lobby page with the four slots' players, and the member page. */
#include "common.h"
#include "netwk_f2.h"
#include "netwk_widget.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "netwk_f2_screens.h"

void NetFront_ResetBackground();
void PlazaMenu_StepEnter();
void PlazaMenu_StepEnterFirstLobby(NetFrontWork *w);
void func_005A5EC0();
void PlazaMenu_TakeChoice();
void FrontEnd_RunFirstStep();
void PlazaMenu_TakeLobbyEntryAnswer(NetResult res);
void enter_screen_mode(s32);
s32 FrontEnd_HandleRequests();
void MemberPage_Run(NetF2Work *);
void UserSearch_Close(NetF2Work *, s32);
void Room_SendMatchData(void *);
void Room_RequestTiming();
void func_005B3B30();
void Handoff_RunMemberScreen();
void Room_FillOwnRecord();
void RoomPage_StepAskMembers();
void Annex_RequestMemberList(void (*)(NetResult));
void Annex_RequestPlayerCount(void (*)(NetResult));
void AnnexCount_OnResult(NetResult);
extern u8 gRoomMembers[];
s32 Cnet_GetAnnexMember();
extern s16 D_0024AA10[2][2], D_0024AA18;
extern s8 gMemberLineCount[], D_0062EBAE[];
extern s32 gScreenWorkMem[];
extern s16 f2_D_005E88B0[];  /* 5 an id */
void MemberList_FillFromChat(NetF2Work *);
s32 MemberPage_AddFriends();
extern u8 D_0062E6D4[];
extern u8 D_0062E6D5[];
void room_subpage_dispatcher(NetF2Work *w);
void RoomSlots_TakePlayers(NetResult res);

s16 f2_D_005E88B0[48] = {
    175, 176, 177, 175, 176, 178, 179, 180, 178, 179, 181, 182,
    183, 181, 182, 184, 185, 186, 184, 185, 187, 188, 189, 187,
    188, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200,
    201, 202, 203, 204, 205, 205, 205, 205, 205, 0, 0, 0,
};

/* Goes back to the plaza menu and closes the message box.
   File 2 only. */
void PlazaMenu_Return(NetF2Work *work, s32 how) {
    work->unk1 = 0;
    work->step = 3;
    if (how == 0) {
        work->step2 = 0;
        work->step3 = 2;
    } else {
        work->step2 = 0;
        work->step3 = 0;
    }
    NetFront_ResetBackground(work);
    request_modal_close_by_id_or_all_marker(0x4C);
    work->unk45B = 2;
}

/* Runs one frame of the menu inside a plaza (choose a lobby, mail, friends, players, search): the step it is on.
   File 2 only. */
void PlazaMenu_Run(NetF2Work *w) {
    w->unk45A = 1;
    switch (w->step) {
    case 0:
        PlazaMenu_StepEnter(w);
        break;
    case 1:
        func_005A5EC0(w);
        break;
    case 2:
        PlazaMenu_TakeChoice(w);
        break;
    case 3:
        FrontEnd_RunFirstStep(w);
        break;
    case 4:
        PlazaMenu_StepEnterFirstLobby((NetFrontWork *)w);
        break;
    }
}

/* Does nothing.
   File 2 only. */
void unused_screen_check(void) {
    if (gNetFront[0] == 6) {
        return;
    }
}

/* Takes the server's answer to entering the plaza and lobby levels.
   File 2 only. */
void Levels_TakeEnterAnswer(NetResult res) {
    NetF2Work *w = (NetF2Work *)gNetFront;

    if (gNetFront[0] != 6 && w->request == 8) {
        w->request = 0;
        w->step3++;
        if (res.val == 0) {
            w->unk98F = 1;
        } else {
            w->unk98F = 2;
        }
    }
}

/* Menu row 0: asks the server to enter the first lobby and waits.
   File 2 only. */
void PlazaMenu_StepEnterFirstLobby(NetFrontWork *w) {
    switch (w->step2) {
    case 0:
        gLobbyArea[0] = 1;
        start_request_timeout();
        w->awaitedRequest = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), PlazaMenu_TakeLobbyEntryAnswer);
        break;
    case 1:
        wait_request_or_leave();
        break;
    }
}

/* Takes the server's answer to entering a lobby: opens its room list, or stays on the menu.
   File 2 only. */
void PlazaMenu_TakeLobbyEntryAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            RoomList_Enter(0);
        } else {
            gNetFrontStep[0] = 0;
            gNetFrontStep2[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* Widget callback: sets up the left or right panel (byte 3).
   File 2 only. */
void Panel_Setup(NetWidget *w) {
    switch (w->step) {
    case 0:
        w->step++;
        w->inUse = 1;
        w->drawn = 1;
    case 1:
        if (w->unk3 == 0) {
            if (gLobbyFloor[0] != 0) {
                w->drawn = 0;
            } else {
                w->drawn = 1;
            }
            w->pic = 0x10B;
        } else {
            w->pic = 0x10C;
        }
        w->x = w->unk3 * 0x68 + 0x18;
        w->y = 0x140;
        break;
    }
}

/* Takes the server's answer to entering the match: goes on, or shows the failure.
   File 2 only. */
void Match_TakeEntryAnswer(NetResult res) {
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 0x14) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* Runs the lobby page: the sub-page it is on, then the row cursor when there is a list.
   File 2 only. */
void RoomScreen_Run(NetF2Work *w) {
    if (FrontEnd_HandleRequests(w) == 0) {
        switch ((s8)w->unk1) {
        case 0:
            room_subpage_dispatcher(w);
            break;
        case 1:
            MemberPage_Run(w);
            break;
        case 2:
            if (UserSearch_Step(w) != 0) {
                UserSearch_Close(w, 1);
            }
            break;
        }
        if (FIELD(w, s16, 0x43A) != 0) {
            Room_SendMatchData(w);
        }
    }
}

/* Runs the part of the room page it is on.
   File 2 only. */
void room_subpage_dispatcher(NetF2Work *w) {
    switch (w->step) {
    case 0:
        Room_RequestTiming(w);
        break;
    case 1:
        RoomPage_StepAskMembers(w);
        break;
    case 2:
        Room_FillOwnRecord(w);
        break;
    case 3:
        Handoff_RunMemberScreen(w);
        break;
    case 4:
        func_005B3B30(w);
        break;
    }
}

/* The room page's second part: asks for the four slots' players, waits 16 frames and goes on to the next part.
   File 2 only. */
void RoomPage_StepAskMembers(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        Annex_RequestMemberList(RoomSlots_TakePlayers);
        Annex_RequestPlayerCount(AnnexCount_OnResult);
        w->step2++;
        w->countdown = 0x10;
        break;
    case 1:
        if (--w->countdown < 0) {
            w->step2++;
            w->countdown = 0;
        }
        break;
    case 2:
        w->step++;
        w->step2 = 0;
        break;
    }
}

/* Takes the server's list of the four slots' players and fills in their name rows.
   File 2 only. */
void RoomSlots_TakePlayers(NetResult res) {
    s32 i;
    u8 *row;
    NetListedView *slot;

    if (gNetFront[0] != 6) {
        memset(gRoomMembers, 0, 4 * sizeof(NetRoomRec));
        if (res.val == 0) {
            row = (u8 *)(D_00313814[0] + F2_REG(0xC3048, 0xC90D8, 0xC942C));
            for (i = 0; i < 4; i++, row += F2_WEST(0x820, 0x830)) {
                /* match: the view is moved by a record, so that each member keeps its whole offset; rec[i] adds rec's
                   offset first */
                slot = (NetListedView *)((u8 *)gNetFront + i * sizeof(NetRoomRec));
                Cnet_GetAnnexMember((u16)i, slot->rec[0].name, slot->rec[0].unk288, slot->rec[0].info);
                memset(row, 0, F2_WEST(0x820, 0x830));
#if defined(NETFRONT_REGIONAL)
                strcpy((char *)row + 0x14, slot->rec[0].name);
                strcpy((char *)row + 4, slot->rec[0].unk288);
#else
                strcpy((char *)row + 4, slot->rec[0].name);
#endif
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
        }
    }
}

/* Places the member list's cursor mark and sizes its scroll bar.
   File 2 only. */
void RoomSlots_DrawMark(NetWidget *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    w->x = D_0024AA10[w->channel][0];
    w->y = D_0024AA10[w->channel][1];
    if (w->channel != 0) {
        w->flags |= 0x200;
        w->unk3C = D_0024AA18;
        count = gMemberLineCount[0];
        length = (s32)(160.0f * (count < 10 ? 1.0f : 9.0f / count));
        over = count - 9;
        if (over <= 0) {
            step = 0.0f;
        } else {
            step = (188.0f - length) / over;
        }
        w->y = (s16)(step * D_0062EBAE[0]) + 0x90;
        w->unk3E = length;
        if (w->unk3E < 2) {
            w->unk3E = 2;
        }
    }
}

/* Widget callback: picks the label for the picked room's scenario or rule, and where it goes.
   File 2 only. */
void RoomIcon_SetLabel(NetWidget *w) {
    NetMiniData *s = (NetMiniData *)(gScreenWorkMem[0] + F2_REG(0xC9180, 0xCF280, 0xCF5C0));
    s16 msg;

    switch (w->step) {
    case 0:
        w->step++;
        w->drawn = 1;
        w->unk3 = 0;
    case 1:
        if (s->kind == 0) {
            msg = f2_D_005E88B0[s->sub + s->id * 5];
            switch (s->id) {
            case 0:
            case 1:
            case 3:
            case 4:
            case 5:
            case 6:
                w->x = 0x35;
                break;
            case 2:
                if (s->sub == 2) {
                    w->x = 0x3A;
                } else {
                    w->x = 0x35;
                }
                break;
            case 7:
                if (s->sub == 2) {
                    w->x = 0x31;
                } else {
                    w->x = 0x35;
                }
                break;
            }
        } else {
            msg = 0xCD;
            w->x = 0x3E;
        }
        w->y = 0xE5;
        w->pic = msg;
        break;
    }
}

/* Makes the member page the screen's page.
   File 2 only. */
void MemberPage_Open(NetF2Work *work) {
    work->unk1 = 1;
    work->step = 0;
    work->step2 = 0;
    work->step3 = 0;
    work->step4 = 0;
}

/* Runs the member page; when it closes, goes back to the page it was opened from.
   File 2 only. */
void MemberPage_Run(NetF2Work *w) {
    switch (w->step) {
    case 0:
        w->step = 1;
        MemberList_FillFromChat(w);
        break;
    case 1:
        if (MemberPage_AddFriends() == 0) {
            w->unk1 = 0;
            if ((s8)w->unk0 == 0xC) {
                w->step = 3;
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
                w->menuCursor = 0;
                w->unk900 = w->unk44C;
                w->unk901 = 0;
                clear_overlay_callback_pool();
            } else if ((s8)w->unk0 == 4) {
                w->step = 0;
                w->step2 = 6;
                w->step3 = 0;
                w->step4 = 0;
            } else {
                if ((s8)w->unk1043[0] != 0) {
                    w->step = 4;
                } else {
                    w->step = 0;
                }
                w->step2 = 0;
                w->step3 = 0;
                w->step4 = 0;
            }
        }
        break;
    }
}

/* Takes one off the tries left; when the plaza has changed, takes that plaza's tries first.
   File 2 only. */
/* match: D_003131A0 is read as (u8) of an s8 array; with a u8 array mwcc keeps the first load */
void use_one_try(void) {
    if (D_0062E6D4[0] != 0) {
        if ((u8)D_003131A0[0] != (D_0062E6D4[0] & 0xFF)) {
            D_003131A0[0] = D_0062E6D4[0];
            D_003131A0[1] = D_0062E6D5[0];
        }
        D_003131A0[1] = (u8)D_003131A0[1] - 1;
    }
}
