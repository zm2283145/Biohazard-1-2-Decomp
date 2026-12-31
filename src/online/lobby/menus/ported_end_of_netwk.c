/* BOTH GAMES | online > lobby > menus > ported_end_of_netwk.c */
#include "netwk_arealist.h"
/* BOTH GAMES | online > lobby > menus > ported_end_of_netwk.c */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "keyboard_functions.h"
#include "netwk_message_boxes.h"
#include "netwk_ext_decls.h"
#include "online_game_session_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_types.h"
#include "capcom/browser.h"
#include "shot_pose.h"
#include "web_pages.h"
#include "end_of_netwk_short_externs.h"
#include "sprite2d.h"

#ifdef VERSION_F2
/* File 2 sends the attributes before it makes the room, and its short record names the picked entry. */
/* The quick entry's own room, File 2's order: makes a room on the floor, reads the floor's room rules and copies them
   to the found rooms, sends our short record (with the picked entry's kind and level), sets the room's attributes
   (the disc and the mode), makes the room from the entry's name, password and picked values, and reads the room lists.
   File 2 only. */
void QuickEntry_MakeRoom(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    s32 floor;
    NetMiniData *d;
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetAreaList *r;
    u8 *n;
    s32 j;
    NetSnapList list;
    NetRoomMake make;
    u32 attr;

    switch (w->step3) {
    case 0:
        w->unk456 = 0;
        w->step3++;
        start_request_timeout();
        w->unk94E = 0;
        w->awaitedRequest = 0xA;
        cnLBS_RoomCreate((u16)cnLbc_CheckInFloorOrder(2), func_005D3010);
        break;
    case 1:
    case 3:
        wait_request_or_leave();
        break;
    case 2:
        floor = cnLbc_CheckInFloorOrder(2);
        start_request_timeout();
        w->awaitedRequest = 0xB;
        cnLBS_Read_RoomRuleAllocation((u16)floor, (int)RoomRules_OnResult);
        w->step3++;
        break;
    case 4:
        snapshot_area_data_block((u16)cnLbc_CheckInFloorOrder(2), &list);
        memset(gNetAreaList, 0, 0x29555);
        *(u8 *)gNetAreaList = list.data[0];
        D_005FFF41[0] = list.data[1];
        D_005FFF94[0] = list.data[2];
        for (i = 0; i < D_005FFF94[0]; i++) {
            s = (NetSnapRoom *)&list.data[i * NET_SNAP_ROOM_SIZE];
            r = &gNetAreaList[i];
            strcpy(r->name, s->name);
            r->enabled = s->unk45;
            r->count = s->count;
            r->unk99 = r->cur = s->unk47;
            for (n = &r->count, k = 0; k < *n; k++) {
                strcpy(r->member[k], s->member[k]);
            }
            for (k = 0; k < 32; k++) {
                r->linkCount[k] = s->unk888[k];
                for (j = 0; j < 32; j++) {
                    r->link[k][j].row = s->grid[k][j][0];
                    r->link[k][j].lo = s->grid[k][j][1];
                    r->link[k][j].hi = s->grid[k][j][2];
                }
            }
        }
        w->step3++;
        break;
    case 5:
        start_request_timeout();
        w->awaitedRequest = 0xD;
        d = (NetMiniData *)(b + NET_FRONT_MINI_DATA);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        d->id = D_0062E23C[0];
        d->kind = (s8)v->e[*(s16 *)&gNetFront[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&gNetFront[4]].sub;
        d->scenario = D_00306645[0];
        PersonalData_RequestSendF2((u8 *)d, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        break;
    case 7:
        start_request_timeout();
        w->awaitedRequest = 0xE;
        attr = w->unkC | (D_003065A1[0] == 2 ? 0x20000 : 0x10000);
        if (D_003065A1[0] == 2) {
            attr |= 0x20000;
        }
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr, (int)func_005D2EF0);
        w->step3++;
        break;
    case 9:
        start_request_timeout();
        w->awaitedRequest = 0xC;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < D_005FFF94[0]; i++) {
            make.pick[i] = gNetAreaList[i].cur;
        }
        create_slot_sm_arm(&make, func_005D2EA0);
        w->step3++;
        break;
    case 6:
    case 8:
    case 10:
        wait_request_or_leave();
        break;
    case 11:
        Room_RequestLists();
        break;
    }
}
#else
/* US File 1 fills in a room record whose name is 0x10 bytes, not 0x41 (SLUS_207.65 0x5EF6C0). */
#ifdef VERSION_F1_US
typedef struct { char name[0x10]; char pass[9]; u8 pick[0x20]; } NetRoomMakeUsF1;
#define QUICK_ROOM_MAKE NetRoomMakeUsF1
#else
#define QUICK_ROOM_MAKE NetRoomMake
#endif

/* The quick entry's own room: makes a room on the floor, reads the floor's room rules and copies them to the found
   rooms, sends our short record, makes the room from the entry's name, password and picked values, sets its
   attributes (the disc and the mode), and reads the room lists.
   File 1 JP/US only.
   File 1 only. */
void QuickEntry_MakeRoom(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    s32 floor;
    NetMiniData *d;
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetAreaList *r;
    u8 *n;
    s32 j;
    NetSnapList list;
    QUICK_ROOM_MAKE make;
    u32 attr;

    switch (w->step3) {
    case 0:
        w->unk456 = 0;
        w->step3++;
        start_request_timeout();
        w->unk94E = 0;
        w->awaitedRequest = 9;
        cnLBS_RoomCreate((u16)cnLbc_CheckInFloorOrder(2), func_005D3010);
        break;
    case 1:
    case 3:
        wait_request_or_leave();
        break;
    case 2:
        floor = cnLbc_CheckInFloorOrder(2);
        start_request_timeout();
        w->awaitedRequest = 0xA;
        cnLBS_Read_RoomRuleAllocation((u16)floor, (int)RoomRules_OnResult);
        w->step3++;
        break;
    case 4:
        snapshot_area_data_block((u16)cnLbc_CheckInFloorOrder(2), &list);
        memset(gNetAreaList, 0, 0x29555);
        *(u8 *)gNetAreaList = list.data[0];
        D_005FFF41[0] = list.data[1];
        D_005FFF94[0] = list.data[2];
        for (i = 0; i < D_005FFF94[0]; i++) {
            s = (NetSnapRoom *)&list.data[i * NET_SNAP_ROOM_SIZE];
            r = &gNetAreaList[i];
            strcpy(r->name, s->name);
            r->enabled = s->unk45;
            r->count = s->count;
            r->unk99 = r->cur = s->unk47;
            for (n = &r->count, k = 0; k < *n; k++) {
                strcpy(r->member[k], s->member[k]);
            }
            for (k = 0; k < 32; k++) {
                r->linkCount[k] = s->unk888[k];
                for (j = 0; j < 32; j++) {
                    r->link[k][j].row = s->grid[k][j][0];
                    r->link[k][j].lo = s->grid[k][j][1];
                    r->link[k][j].hi = s->grid[k][j][2];
                }
            }
        }
        w->step3++;
        break;
    case 5:
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)(b + NET_FRONT_MINI_DATA);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        d->id = D_0062E23C[0];
        d->sub = D_0062E238[0];
        d->kind = 0;
        d->scenario = D_00306645[0];
#ifdef VERSION_F1_US
        d->unkD0 = 1;
#endif
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        break;
    case 7:
        start_request_timeout();
        w->awaitedRequest = 0xB;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < D_005FFF94[0]; i++) {
            make.pick[i] = gNetAreaList[i].cur;
        }
        create_slot_sm_arm(&make, func_005D3170);
        w->step3++;
        break;
    case 9:
        start_request_timeout();
        w->awaitedRequest = 0xD;
        attr = w->unkC | (D_003065A1[0] == 2 ? 0x20000 : 0x10000);
        if (D_003065A1[0] == 2) {
            attr |= 0x20000;
        }
        attr |= D_00306645[0] << 20;
        cnLBS_Set_RoomProperty(attr, (int)func_005D31C0);
        w->step3++;
        break;
    case 6:
    case 8:
    case 10:
        wait_request_or_leave();
        break;
    case 11:
        Room_RequestLists();
        break;
    }
}
#endif

#ifndef VERSION_F2
void on_match_entry_answer(NetResult);
/* match: built at optimization level 4; without the pragma this function compiles differently. */
#pragma push
#pragma optimization_level 4
#define PLAYER_ID(i) (((NetMiniData *)((NetListedView *)w)->rec[i].info)->id)
#ifdef VERSION_F1_US
extern u8 gLobbyFloor[];
void cnLBS_Read_RoomMemberList(u16, void *);
void LobbyReq_Level2Name(u16, void *);
void RoomMembers_TakeAllRooms();
void RoomMembers_TakeAnswer();
#endif
/* The match-start steps (unk10): fades out, asks the server, plays the floor's music, brings the other players'
   avatars into the room (activate_lobby_avatar_slot), then ours, and arms the countdown (unk95C) when waiting.
   File 1 JP/US only.
   File 1 only. */
void MatchStart_Run(NetFrontWork *w) {
    s32 i;
    u16 *count;
    s32 floor;

    switch (w->step3) {
    case 0:
        fade_screen_out(0, 1);
        configure_stream_channel_level_ramp(0, 0, 0x10);
        w->countdown = 0x10;
        w->step3++;
        w->unk49C = 0;
        /* fallthrough */
    case 1:
        if (--w->countdown < 0) {
            w->countdown = 0;
#ifdef VERSION_F1_US
            w->step3 = 8;
#else
            w->step3++;
#endif
        }
        break;
    case 2:
        start_request_timeout();
        w->awaitedRequest = 0x16;
#ifdef VERSION_F1_US
        w->step3++;
        w->unk456 = 1;
        Lobby_AskMatchEntry(1, on_match_entry_answer);
#else
        Lobby_AskMatchEntry(1, on_match_entry_answer);
        w->step3++;
#endif
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        /* The original passes the work's unk6 to both, which take nothing. */
        LobbyCamera_LoadSpot(w->unk6);
        create_overlay_draw_item_26(w->unk6);
        start_ADXT_archive_member(0, D_005DB040[w->unk6].id, 0);
        configure_stream_channel_level_ramp(0, 0x7F, 1);
        floor = cnLbc_CheckInFloorOrder(2) - 1;
        /* match: i cleared before the count's address is taken, as the original's registers show */
        i = 0;
        count = &PlazaInfo[floor].joined;
        for (; i < *count; i++) {
            if (w->unkC != PLAYER_ID(i)) {
                activate_lobby_avatar_slot(-1, PLAYER_ID(i), 0);
            }
        }
        w->step3++;
        w->countdown = 0x3C;
        create_avatar_hold_task();
        /* fallthrough */
    case 5:
        if (--w->countdown < 0) {
            fade_screen_in(0, 0x10);
            floor = cnLbc_CheckInFloorOrder(2) - 1;
            for (i = 0; i < PlazaInfo[floor].joined; i++) {
                if (w->unkC == PLAYER_ID(i)) {
                    activate_lobby_avatar_slot(0, PLAYER_ID(i), 1);
                    break;
                }
            }
            w->step3++;
            w->countdown = 0xB4;
        }
        break;
    case 6:
        if (w->unk94E != 0) {
            w->unk95C = (gOptionsHalfRate[0] != 0 ? 0x708 : 0xE10) * F1_US(2, 1);
            w->step2++;
        } else {
            w->step2++;
        }
        w->step3 = 0;
        w->unk456 = 1;
        break;
    case 7:
        break;
#ifdef VERSION_F1_US
    /* US refreshes the room member list and names before asking for match entry */
    case 8:
        w->step3++;
        floor = gLobbyFloor[0];
        start_request_timeout();
        cnLBS_Read_RoomMemberList((u16)floor, RoomMembers_TakeAllRooms);
        break;
    case 9:
    case 11:
        wait_request_or_leave();
        break;
    case 10:
        w->step3++;
        floor = gLobbyFloor[0];
        start_request_timeout();
        LobbyReq_Level2Name((u16)floor, RoomMembers_TakeAnswer);
        break;
    case 12:
        w->step3 = 2;
        break;
#endif
    }
}
#pragma pop

#endif
