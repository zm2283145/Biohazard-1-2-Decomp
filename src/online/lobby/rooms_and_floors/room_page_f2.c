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

s32 func_00542840(void *);
void PlazaMenu_StepEnter();
void PlazaMenu_StepEnterFirstLobby(NetFrontWork *w);
void func_005A5EC0();
void PlazaMenu_TakeChoice();
void func_005407F0();
void PlazaMenu_TakeLobbyEntryAnswer(NetResult res);
void enter_screen_mode(s32);
s32 func_00542890();
void MemberPage_Run(NetF2Work *);
void UserSearch_Close(NetF2Work *, s32);
void func_005ADF40(NetF2Work *);
void func_005B2AD0();
void func_005B3B30();
void func_005B31B0();
void func_005B2C10();
void RoomPage_StepAskMembers();
void func_0055ED40(void (*)(NetResult));
void func_0055EC20(void (*)(NetResult));
void func_005B4390(NetResult);
extern u8 D_00630BD4[];
s32 func_0055EDC0();
extern s16 D_0024AA10[2][2], D_0024AA18;
extern s8 D_0062EBAA[], D_0062EBAE[];
extern s32 D_003065F4[];
extern s16 f2_D_005E88B0[];  /* 5 an id */
void func_005B98C0(NetF2Work *);
s32 f2_func_005B1E90();
extern u8 D_0062E6D4[];
extern u8 D_0062E6D5[];
void room_subpage_dispatcher(NetF2Work *w);
void RoomSlots_TakePlayers(NetResult res);

/* Goes back to the plaza menu and closes the message box. */
void PlazaMenu_Return(NetF2Work *work, s32 how) {
    work->unk1 = 0;
    work->unkE = 3;
    if (how == 0) {
        work->unkF = 0;
        work->unk10 = 2;
    } else {
        work->unkF = 0;
        work->unk10 = 0;
    }
    func_00542840(work);
    request_modal_close_by_id_or_all_marker(0x4C);
    work->unk45B = 2;
}

/* Runs one frame of the menu inside a plaza (choose a lobby, mail, friends, players, search): the step it is on. */
void PlazaMenu_Run(NetF2Work *w) {
    w->unk45A = 1;
    switch (w->unkE) {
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
        func_005407F0(w);
        break;
    case 4:
        PlazaMenu_StepEnterFirstLobby((NetFrontWork *)w);
        break;
    }
}

/* Does nothing. */
void unused_screen_check(void) {
    if (D_0062E230[0] == 6) {
        return;
    }
}

/* Takes the server's answer to entering the plaza and lobby levels. */
void Levels_TakeEnterAnswer(NetResult res) {
    NetF2Work *w = (NetF2Work *)D_0062E230;

    if (D_0062E230[0] != 6 && w->unk42B == 8) {
        w->unk42B = 0;
        w->unk10++;
        if (res.val == 0) {
            w->unk98F = 1;
        } else {
            w->unk98F = 2;
        }
    }
}

/* Menu row 0: asks the server to enter the first lobby and waits. */
void PlazaMenu_StepEnterFirstLobby(NetFrontWork *w) {
    switch (w->unkF) {
    case 0:
        D_0062DCBC[0] = 1;
        timeout_counter_reset();
        w->unk42B = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), PlazaMenu_TakeLobbyEntryAnswer);
        break;
    case 1:
        timeout_counter_tick();
        break;
    }
}

/* Takes the server's answer to entering a lobby: opens its room list, or stays on the menu. */
void PlazaMenu_TakeLobbyEntryAnswer(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 5) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            RoomList_Enter(0);
        } else {
            D_0062E23E[0] = 0;
            D_0062E23F[0] = 0;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
    }
}

/* Widget callback: sets up the left or right panel (byte 3). */
void Panel_Setup(NetWidget *w) {
    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk0 = 1;
        w->unk1 = 1;
    case 1:
        if (w->unk3 == 0) {
            if (D_0062DCC0[0] != 0) {
                w->unk1 = 0;
            } else {
                w->unk1 = 1;
            }
            w->unk22 = 0x10B;
        } else {
            w->unk22 = 0x10C;
        }
        w->unk26 = w->unk3 * 0x68 + 0x18;
        w->unk28 = 0x140;
        break;
    }
}

/* Takes the server's answer to entering the match: goes on, or shows the failure. */
void Match_TakeEntryAnswer(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 0x14) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* Runs the lobby page: the sub-page it is on, then the row cursor when there is a list. */
void lobby_page_dispatcher(NetF2Work *w) {
    if (func_00542890(w) == 0) {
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
            func_005ADF40(w);
        }
    }
}

/* Runs the part of the room page it is on. */
void room_subpage_dispatcher(NetF2Work *w) {
    switch (w->unkE) {
    case 0:
        func_005B2AD0(w);
        break;
    case 1:
        RoomPage_StepAskMembers(w);
        break;
    case 2:
        func_005B2C10(w);
        break;
    case 3:
        func_005B31B0(w);
        break;
    case 4:
        func_005B3B30(w);
        break;
    }
}

/* The room page's second part: asks for the four slots' players, waits 16 frames and goes on to the next part. */
void RoomPage_StepAskMembers(NetF2Work *w) {
    switch (w->unkF) {
    case 0:
        func_0055ED40(RoomSlots_TakePlayers);
        func_0055EC20(func_005B4390);
        w->unkF++;
        w->unk16 = 0x10;
        break;
    case 1:
        if (--w->unk16 < 0) {
            w->unkF++;
            w->unk16 = 0;
        }
        break;
    case 2:
        w->unkE++;
        w->unkF = 0;
        break;
    }
}

/* Takes the server's list of the four slots' players and fills in their name rows. */
void RoomSlots_TakePlayers(NetResult res) {
    s32 i;
    u8 *row;
    NetListedView *slot;

    if (D_0062E230[0] != 6) {
        memset(D_00630BD4, 0, 0xEA0);
        if (res.val == 0) {
            row = (u8 *)(D_00313814[0] + 0xC3048);
            for (i = 0; i < 4; i++, row += 0x820) {
                /* match: the view is moved by a record, so that each member keeps its whole offset; rec[i] adds rec's
                   offset first */
                slot = (NetListedView *)((u8 *)D_0062E230 + i * sizeof(NetRoomRec));
                func_0055EDC0((u16)i, slot->rec[0].name, slot->rec[0].unk288, slot->rec[0].info);
                memset(row, 0, 0x820);
                strcpy((char *)row + 4, slot->rec[0].name);
                if ((s8)row[4] != 0) {
                    row[0] = 1;
                    row[1] = 1;
                }
            }
        }
    }
}

/* Places the member list's cursor mark and sizes its scroll bar. */
void RoomSlots_DrawMark(NetWidget *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    w->unk26 = D_0024AA10[w->unk2][0];
    w->unk28 = D_0024AA10[w->unk2][1];
    if (w->unk2 != 0) {
        w->unk24 |= 0x200;
        w->unk3C = D_0024AA18;
        count = D_0062EBAA[0];
        length = (s32)(160.0f * (count < 10 ? 1.0f : 9.0f / count));
        over = count - 9;
        if (over <= 0) {
            step = 0.0f;
        } else {
            step = (188.0f - length) / over;
        }
        w->unk28 = (s16)(step * D_0062EBAE[0]) + 0x90;
        w->unk3E = length;
        if (w->unk3E < 2) {
            w->unk3E = 2;
        }
    }
}

/* Widget callback: picks the label for the picked room's scenario or rule, and where it goes. */
void RoomIcon_SetLabel(NetWidget *w) {
    NetMiniData *s = (NetMiniData *)(D_003065F4[0] + 0xC9180);
    s16 msg;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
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
                w->unk26 = 0x35;
                break;
            case 2:
                if (s->sub == 2) {
                    w->unk26 = 0x3A;
                } else {
                    w->unk26 = 0x35;
                }
                break;
            case 7:
                if (s->sub == 2) {
                    w->unk26 = 0x31;
                } else {
                    w->unk26 = 0x35;
                }
                break;
            }
        } else {
            msg = 0xCD;
            w->unk26 = 0x3E;
        }
        w->unk28 = 0xE5;
        w->unk22 = msg;
        break;
    }
}

/* Makes the member page the screen's page. */
void MemberPage_Open(NetF2Work *work) {
    work->unk1 = 1;
    work->unkE = 0;
    work->unkF = 0;
    work->unk10 = 0;
    work->unk11 = 0;
}

/* Runs the member page; when it closes, goes back to the page it was opened from. */
void MemberPage_Run(NetF2Work *w) {
    switch (w->unkE) {
    case 0:
        w->unkE = 1;
        func_005B98C0(w);
        break;
    case 1:
        if (f2_func_005B1E90() == 0) {
            w->unk1 = 0;
            if ((s8)w->unk0 == 0xC) {
                w->unkE = 3;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                w->unk8FF = 0;
                w->unk900 = w->unk44C;
                w->unk901 = 0;
                clear_overlay_callback_pool();
            } else if ((s8)w->unk0 == 4) {
                w->unkE = 0;
                w->unkF = 6;
                w->unk10 = 0;
                w->unk11 = 0;
            } else {
                if ((s8)w->unk1043[0] != 0) {
                    w->unkE = 4;
                } else {
                    w->unkE = 0;
                }
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
            }
        }
        break;
    }
}

/* Takes one off the tries left; when the plaza has changed, takes that plaza's tries first. */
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
