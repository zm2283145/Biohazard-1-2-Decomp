/* FILE 2 ONLY | online > lobby > rooms and floors > room_steps_f2.c */
/* NETWK.BIN, File 2: steps of the area, room list and room screens (screen parts of the front-end work). */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "options.h"

extern u16 D_005E81A0[][2], D_005E81A2[][2];
extern u16 D_0024AA00[2], D_0024AA04[2];
extern u8 D_0062E231[], f2_D_0062E239[], f2_D_0062E23C[], D_0062E680[], D_0062E674[];
void Lb_mix_init_member(void);
void cnLBS_Read_RoomJoinInfo(u16, void *);
void handle_room_member_slots_answer();
void handle_room_user_count_answer();
void func_005B3DB0();
void handle_match_entry_answer();
void handle_room_join_info_answer();
extern s8 gNetFront[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u16 D_0062E682[], D_0062E684[];
extern u8 D_0062E765[], D_0062E767[];
extern s32 D_0062E76C[], D_0062E770[], gRoomRestTime[];
extern u8 gLobbyFloor[];
extern u16 D_0062DCC2[];
extern s32 gNetPad[], gNetPadPressed[], gNetPadRepeat[];
extern NetPlazaInfo PlazaInfo[];
extern char tmp_friend_data[];
void NetFront_ResetBackground();
void cnLBS_Read_RoomMemberList(s32, void *);
void LobbyReq_Level2Name(u16, void *);
#if defined(NETFRONT_REGIONAL)
void Lobby_AskRoomTimeLeft(s32, void *);        /* the US and PAL discs pass the room as it is */
#else
void Lobby_AskRoomTimeLeft(u16, void *);
#endif
void cnLBS_Read_MatchEntryJoinUser(u16, void *);
int Lobby_AskMatchEntry();
void LobbyReq_EnterLevels(u16, s32, s32, void *);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_MatchStart(void);
void func_005D2B90(void);
void RoomSlots_Build(void);
void RoomMembers_TakeAllRooms();
void RoomMembers_TakeAnswer();
void handle_room_count_answer();
void MatchEntry_TakeJoinAnswer();
void on_match_entry_answer();
void RoomMembers_TakeList(NetResult res);
void RoomPlayers_TakeCount(NetResult res);
void Room_TakeEnterLevelsAnswer();
void start_request_timeout(void);
s32 wait_request_or_leave(void);
void request_bank12_sound_by_event(s32);
void SoftKeyboard_exit(void);
void init_dir3_room_frontend(void);
void reset_to_frontend_mode_11(NetF2Work *);
void FrontEnd_ResetToSecondScreen(void);
s32 input_pressed(s32);
s32 cursor_nav_byte(void *, s32, s32);
void Room_UiBuildTasks(void *);
s32 SoftKeyboard_move(char *, s32, s32);
s32 find_first_name_row(void *, s32, char *);
void *memset(void *, int, unsigned int);
void *strncpy(void *dst, const void *src, u32 n);

u16 D_005E81A0[12][2] = {
    {80, 318},  {196, 318}, {268, 318}, {342, 318}, {412, 318}, {484, 318},
    {556, 316}, {556, 260}, {556, 212}, {556, 164}, {556, 116}, {556, 68},
};

/* Widget task: the cursor over the area list, hidden unless the first area is chosen.
   File 2 only. */
void LobbyList_DrawCursor(NetWidget *w) {
    s8 *area = gLobbySelection.b;

    switch (w->step) {
    case 0:
        w->step++;
        w->inUse = 1;
        w->drawn = 1;
        w->unk8 = 0;
        w->unk9 = 0;
        w->unkA = 0;
        if (w->unk3 != 0) {
            w->flags |= 0x400;
            w->colour = 0x1EC86400;
            w->fadeSpeed = 1;
        }
    case 1:
        w->x = D_005E81A0[area[7]][0];
        w->y = D_005E81A2[area[7]][0];
        if (area[7] < 6) {
            w->pic = D_0024AA00[w->unk3];
        } else {
            w->pic = D_0024AA04[w->unk3];
        }
        if (w->unk3 != 0) {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->fade = w->fade - w->fadeSpeed;
            w->fade &= 0x3F;
        }
        if (gLobbyFloor[0] != 0) {
            w->drawn = 0;
        } else {
            w->drawn = 1;
        }
        break;
    }
}

/* Enters the room list screen at page n (1 up; 5 and over are the fifth row's later pages).
   File 2 only. */
void RoomList_Enter(s32 n) {
    SoftKeyboard_exit();
    D_0062E231[0] = 0;
    gNetFront[0] = 3;
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground(gNetFront);
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
    if (n <= 0) {
        n = 1;
    }
    if (n > 4) {
        f2_D_0062E239[0] = 4;
        D_0062E674[0] = n - 5;
    } else {
        D_0062E674[0] = 0;
        f2_D_0062E239[0] = n - 1;
    }
}

/* Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more
   lists.
   File 2 only. */
void Room_EnterScreen(void) {
    s32 n;

    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 4;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    f2_D_0062E23C[0] = 0;
    Lb_mix_init_member();
    NetFront_ResetBackground(gNetFront);
    D_0062E684[0] = 0;
    D_0062E682[0] = 0;
    D_0062E765[0] = 1;
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E680[0] = 1;
    gRoomRestTime[0] = 0;
    D_0062E767[0] = 0;
    n = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(n, handle_room_member_slots_answer);
    LobbyReq_Level2Name(n, handle_room_user_count_answer);
    Lobby_AskRoomTimeLeft((u16)n, func_005B3DB0);
    cnLBS_Read_MatchEntryJoinUser(n, handle_match_entry_answer);
    cnLBS_Read_RoomJoinInfo(n, handle_room_join_info_answer);
}

/* Handles the answer of the name entry for a message's target: on 1 fills in the name from the friend list and clears
   the three entries; returns 1 once the entry is over.
   File 2 only. */
s32 MsgTarget_StepNameEntry(NetF2Work *w, s32 unused, NetF2Target *t) {
    s32 i;

    switch ((s8)SoftKeyboard_move(t->id, gNetPad[0], gNetPadPressed[0] | gNetPadRepeat[0])) {
    case 0:
        break;
    case 1:
        memset(t->name, 0, sizeof(t->name));
        i = find_first_name_row(tmp_friend_data, 0x32, t->id);
        if (i != -1) {
            strncpy(t->name, ((NetF2Friend *)tmp_friend_data)[i].name, 0x10);
        } else if (t->id[0] == 0) {
            memset(t->id, 0, sizeof(t->id));
            memset(t->name, 0, sizeof(t->name));
        }
        memset(w->entry, 0, sizeof(w->entry));
    case -1:
        SoftKeyboard_exit();
        return 1;
    }
    return 0;
}

/* Screen step: picks an entry of the area list; the cancel button leaves.
   File 2 only. */
void LobbyList_StepChoose(NetF2Work *w) {
    switch (w->step2) {
    case 0:
        w->step2++;
        w->step3 = 1;
        Room_UiBuildTasks(&w->step3);
    case 1:
        if (input_pressed(PAD_BACK) != 0) {
            FrontEnd_ResetToSecondScreen();
        } else if (input_pressed(PAD_OK) != 0) {
            w->step++;
            w->step2 = 0;
            w->step3 = 0;
            {
                /* match: the id's address is taken first; e[w->unk4].id adds the operands in the other order */
                u8 *id = &((NetListView *)w)->e[0].id;

                w->unkC = id[w->unk4 * sizeof(NetListEntry)];
            }
            request_bank12_sound_by_event(1);
        } else {
            cursor_nav_byte(&w->unk4, (u8)(w->unkA - 1), 1);
        }
        break;
    }
}

/* Picks the room to enter by itself: a waiting room (state 3) the player's kind may join, else an open one (state 1);
   after a set number of frames without either, gives up.
   File 2 only. */
void QuickEntry_PickRoom(NetF2Work *w) {
    s32 i;
    u8 kind;

    w->unk45A = 1;
    kind = gOptions.unk10[1];
    for (i = 0; i < D_0062DCC2[0]; i++) {
        if (PlazaInfo[i].unkE == 3 && w->unk9A4[i] == 0) {
            if (PlazaInfo[i].unk14 & 0x20000) {
                if (kind != 2) {
                    continue;
                }
            } else if (PlazaInfo[i].unk14 & 0x10000) {
                if (kind == 2) {
                    continue;
                }
            }
            gLobbyFloor[0] = PlazaInfo[i].unk0;
            w->step2 = 2;
            w->step3 = 0;
            w->unk45A = 0;
            return;
        }
    }
    for (i = 0; i < D_0062DCC2[0]; i++) {
        if (PlazaInfo[i].unkE == 1) {
            gLobbyFloor[0] = PlazaInfo[i].unk0;
            w->step2 = 3;
            w->step3 = 0;
            w->unk45A = 0;
            request_bank12_sound_by_event(0xB);
            return;
        }
    }
    if (--w->unk998 < 0) {
        w->step2 = 4;
        w->step3 = 0;
        w->step4 = 0;
        w->unk45A = 0;
    }
}

/* Screen step: reads the chosen room's member list and name, asks the server for one more list, then restarts the
   countdown for the next part.
   File 2 only. */
void Room_StepReadMembers(NetF2Work *w) {
    s32 n;

    switch (w->step3) {
    case 0:
        n = gLobbyFloor[0];
        start_request_timeout();
        cnLBS_Read_RoomMemberList((u16)n, RoomMembers_TakeList);
        w->unk4AF = 0;
        w->step3++;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        n = gLobbyFloor[0];
        start_request_timeout();
        LobbyReq_Level2Name(n, RoomPlayers_TakeCount);
        w->step3++;
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        w->step3++;
        break;
    case 5:
        start_request_timeout();
        w->request = 0x17;
        w->step3++;
        Lobby_AskMatchEntry(1, on_match_entry_answer);
        break;
    case 6:
        wait_request_or_leave();
        break;
    case 7:
        if (w->unk976 != 0) {
            w->unk984 = gOptions.halfRate != 0 ? 0x708 : 0xE10;
            w->step2++;
        } else {
            w->step2++;
        }
        w->step3 = 0;
        w->unk45A = 1;
        w->unk13F4 = 0x708;
        w->unk13F6 = 0;
        w->unk13F7 = 1;
        break;
    }
}

/* Screen step: the room's yes/no choice (always yes from four members); yes goes to part 2, and start sends the
   match start.
   File 2 only. */
void Room_StepStartChoice(NetF2Work *w) {
#if !defined(NETFRONT_REGIONAL)
    func_005D2B90();
#endif
    switch (w->step3) {
    case 0:
        w->step3++;
        RoomSlots_Build();
        w->unk445 = 0;
        w->unk444 = 0;
    case 1:
        if (w->unk456 >= 4) {
            w->unk444 = 1;
        } else {
            cursor_nav_byte(&w->unk444, 1, 2);
        }
        if (input_pressed(PAD_OK) != 0) {
            if (w->unk444 != 0) {
                w->step2 = 2;
                w->step3 = 0;
                w->unk445 = 1;
                w->unk45A = 0;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
            if (w->unk456 < 4) {
                if (w->unk444 == 0) {
                    request_bank12_sound_by_event(2);
                }
                w->unk444 = 1;
            } else {
                request_bank12_sound_by_event(5);
            }
        }
        break;
    case 2:
        cnLBS_MatchStart();
        w->step3++;
        w->countdown = 0;
        break;
    case 3:
        if (--w->countdown < 0) {
            w->step3 = 0;
        }
        break;
    }
}

/* Screen step: goes back from the room to the chosen plaza and follows the server's answer.
   File 2 only. */
void Room_StepReturnToPlaza(NetF2Work *w) {
    switch (w->step3) {
    case 0:
        w->step3++;
        start_request_timeout();
        w->request = 0x23;
        w->unk98F = 0;
        LobbyReq_EnterLevels(cnLbc_CheckInFloorOrder(0), 0, 0, Room_TakeEnterLevelsAnswer);
        SoftKeyboard_exit();
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w->unk13F7 = 0;
        request_bank12_sound_by_event(0xA);
        if (w->unk98F == 1) {
            init_dir3_room_frontend();
        } else if (w->unk98F == 2) {
            reset_to_frontend_mode_11(w);
        }
        break;
    }
}

/* Moves to screen part 3 and asks for the room's lists: members, name and two more.
   File 2 only. */
void Room_RequestLists(void) {
    s32 n;

    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFrontStep[0] = 3;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground(gNetFront);
    D_0062E684[0] = 0;
    D_0062E765[0] = 1;
#if defined(NETFRONT_REGIONAL)
    /* the US and PAL discs clear the member records here and ask for the time left and who has joined only */
    D_0062E682[0] = 0;
    {
        extern u8 gRoomMembers[];
        void *memset(void *, int, unsigned int);

        memset(gRoomMembers, 0, 0xEC0);
    }
    gRoomRestTime[0] = 0;
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E767[0] = 0;
    n = gLobbyFloor[0];
    Lobby_AskRoomTimeLeft(n, handle_room_count_answer);
    cnLBS_Read_MatchEntryJoinUser(n, MatchEntry_TakeJoinAnswer);
#else
    D_0062E76C[0] = 0x3C;
    D_0062E770[0] = 0x14;
    D_0062E682[0] = 0;
    gRoomRestTime[0] = 0;
    D_0062E767[0] = 0;
    n = gLobbyFloor[0];
    cnLBS_Read_RoomMemberList(n, RoomMembers_TakeAllRooms);
    LobbyReq_Level2Name(n, RoomMembers_TakeAnswer);
    Lobby_AskRoomTimeLeft(n, handle_room_count_answer);
    cnLBS_Read_MatchEntryJoinUser(n, MatchEntry_TakeJoinAnswer);
#endif
}
