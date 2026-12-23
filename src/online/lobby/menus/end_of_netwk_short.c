/* BOTH GAMES | online > lobby > menus > end_of_netwk_short.c */
/* NETWK.BIN: short functions at the end of the overlay. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_ver.h"
#include "demoui.h"

extern s8 gNetFront[];
extern s8 gNetFrontStep3[];
extern u8 gNetFrontAwaitedRequest[];
int stop_three_stream_channels();
int load_font_and_start_text_list();
void release_selection_textures(s32 n);

void enter_auto_frontend_mode13(void);
void request_modal_close_by_id_or_all_marker(s32);
void reset_to_frontend_mode_11();

extern s8 gNetFront[], gNetFrontStep[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u8 gLobbyArea[], gLobbyFloor[];
extern NetPlazaInfo PlazaInfo[];
void NetFront_ResetBackground(u8 *);
void *memset(void *, int, unsigned int);

extern s16 D_0062E23C[];
extern s8 D_0062E238[];
extern u8 D_00306645[], D_005FFF42[];
void start_request_timeout(void);
void wait_request_or_leave(void);
void build_play_statistics();
void cnLBS_Send_UserMiniData();
void on_user_mini_data_answer(NET_RES_T);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_RoomEntry();
void on_room_entry_answer(NET_RES_T);
void Room_RequestLists(void);
void func_0055B020(void (*)(NET_RES_T));
void func_005D2F90(NET_RES_T);
s32 cnLBS_Read_RoomAllocation();
void func_005D2D10(NET_RES_T);

/* Step 2 of the quick entry (screen 13): sends our short record, enters the chosen room (up to 0x708 frames for the
   answer in unk979), asks for func_0055B020's answer and reads the plaza list again.
   File 1 only. */
void func_005D1AE0(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetMiniData *d;

    switch (w->step3) {
    case 0:
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)(b + 0x19F8);
        memset(d, 0, sizeof(NetMiniData));
        build_play_statistics(d);
        d->id = D_0062E23C[0];
        d->sub = D_0062E238[0];
        d->kind = 0;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), on_user_mini_data_answer);
        w->step3++;
        w->unk456 = 0;
        break;
    case 1:
    case 3:
    case 6:
    case 8:
        wait_request_or_leave();
        break;
    case 2:
        start_request_timeout();
        w->awaitedRequest = 0x10;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, on_room_entry_answer);
        w->step3++;
        w->unk974 = 0x708;
        break;
    case 4:
        w->unk974--;
        if (!w->unk979) {
            Room_RequestLists();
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
        func_0055B020(func_005D2F90);
        break;
    case 7:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2D10);
        break;
    }
}

void fade_screen_in(s32, s32);
void clear_overlay_callback_pool(void);
void clear_lobby_avatar_slots(void);
void create_predefined_modal_text_callback(s32);
s32 is_fade_idle(void);
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s32);

/* Waits for the message's sound, then up to 0x708 frames or a button, and returns to screen 11.
   File 1 only. */
#ifdef VERSION_F2
/* File 2 does not wait for the message sounds. */
void SoftKeyboard_exit(void);
/* File 2 only. */
void show_notice_then_return_to_menu(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        SoftKeyboard_exit();
        create_predefined_modal_text_callback(-0x52);
        w->step3++;
        break;
    case 1:
        w->step3++;
        w->countdown = 8;
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step3++;
            w->countdown = 0x708;
        }
        break;
    case 3:
        if (--w->countdown < 0 || input_pressed(0x30) != 0) {
            w->step3++;
        }
        break;
    case 4:
        request_modal_close_by_id_or_all_marker(0x4C);
        reset_to_frontend_mode_11((NetFrontWork *)gNetFront);
        break;
    }
}
#else
void show_notice_then_return_to_menu(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        fade_screen_in(0, 0xA);
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        create_predefined_modal_text_callback(-0x52);
        w->step3++;
        break;
    case 1:
        if (is_fade_idle() != 0) {
            w->step3++;
            w->countdown = 8;
        }
        break;
    case 2:
        if (--w->countdown < 0) {
            w->step3++;
            w->countdown = 0x708;
        }
        break;
    case 3:
        if (--w->countdown < 0 || input_pressed(0x30) != 0) {
            w->step3++;
        }
        break;
    case 4:
        if (is_fade_idle() != 0) {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11((NetFrontWork *)gNetFront);
        }
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* 6 words: the floor index sits in v1, the original holds it in a0 and the entry size in v1 */
/* One song of the lobby's table, as far as its id. */
typedef struct { s32 id; u8 unk4[20]; } NetSong;
extern NetSong D_005DB040[];
extern u8 gOptionsHalfRate[];
extern NetPlazaInfo PlazaInfo[];
s32 cnLbc_CheckInFloorOrder(s32);
void fade_screen_in(s32, s32);
void fade_screen_out(s32, s32);
void configure_stream_channel_level_ramp(s32, s32, s32);
void start_request_timeout(void);
s32 wait_request_or_leave(void);
int Lobby_AskMatchEntry(int enter, int cb);
void on_match_entry_answer(NET_RES_T);
void func_00549200(s32);
void create_overlay_draw_item_26(s32);
void start_ADXT_archive_member(s32, s32, s32);
void activate_lobby_avatar_slot(s32, s32, s32);
void create_avatar_hold_task(void);
#define PLAYER_ID(i) (((NetMiniData *)((NetListedView *)w)->rec[i].info)->id)
/* The match-start steps (unk10): fades out, asks the server, plays the floor's music and speaks the lines of the
   other players, then ours, and arms the countdown (unk95C) when waiting.
   File 1 only. */
#pragma push
#pragma optimization_level 4
void func_005D22C0(NetFrontWork *w) {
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
            w->step3++;
        }
        break;
    case 2:
        start_request_timeout();
        w->awaitedRequest = 0x16;
        Lobby_AskMatchEntry(1, on_match_entry_answer);
        w->step3++;
        break;
    case 3:
        wait_request_or_leave();
        break;
    case 4:
        func_00549200(w->unk6);
        create_overlay_draw_item_26(w->unk6);
        start_ADXT_archive_member(0, D_005DB040[w->unk6].id, 0);
        configure_stream_channel_level_ramp(0, 0x7F, 1);
        floor = cnLbc_CheckInFloorOrder(2) - 1;
        count = &PlazaInfo[floor].unk2;
        for (i = 0; i < *count; i++) {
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
            for (i = 0; i < PlazaInfo[floor].unk2; i++) {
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
            w->unk95C = (gOptionsHalfRate[0] != 0 ? 0x708 : 0xE10) * 2;
            w->step2++;
        } else {
            w->step2++;
        }
        w->step3 = 0;
        w->unk456 = 1;
        break;
    case 7:
        break;
    }
}
#pragma pop
#endif

/* Restarts the front end on screen 13 at its first step, clearing its step counters, the background, the lobby
   area and floor and the plaza list.
   File 1 only. */
void init_auto_frontend_mode13(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFront[0] = 0xD;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyArea[0] = 0;
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}

/* Moves the front end to screen 13 at step 1 (the lobby area stays), clearing the step counters, the floor and the
   plaza list.
   File 1 only. */
void enter_auto_frontend_mode13(void) {
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = 0;
    gNetFront[0] = 0xD;
    gNetFrontStep[0] = 1;
    gNetFrontStep4[0] = 0;
    NetFront_ResetBackground((u8 *)gNetFront);
    gLobbyFloor[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}

void clear_task_busy_flag(u8 *);
void SoftKeyboard_exit(void);

/* Sets up the room exit: clears the background and the busy flag, closes the keyboard and marks state 2; with
   reopen it also sets two more flags.
   File 1 only. */
void init_auto_room_exit(s8 *w, s32 reopen) {
    if (reopen == 0) {
        w[1] = 0;
        w[0xE] = 2;
        w[0xF] = 3;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        w[1] = 0;
        w[0xE] = 2;
        w[0xF] = 3;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x443] = 1;
        w[NFU(0x49C)] = 1;
    }
    NetFront_ResetBackground((u8 *)w);
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = -1;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[0x459] = 2;
}

/* File 1 only. */
void func_005D2AF0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 5) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            enter_auto_frontend_mode13();
        } else {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11(gNetFront);
        }
    }
}

extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[];
extern u8 gNetFrontAwaitedRequest[];
extern s32 D_0062EBA0[];
extern u8 gNetFrontServerMessage[], D_0062DCC2[];
void cnLBS_Get_AllocationProgressCount(s32 *);
void func_0055A630(u16 *);
void cnLBS_Read_PlazaName(u16, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);
void Lobby_ReadRoomName(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_LobbyStatus(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As consume_room_browse_results, for the plaza list shown with a wait: done or failed, it goes on to the next screen step
   (gNetFrontStep2) with D_0062EBA0 at 0x708.
   Both games. */
void func_005D2B60(NET_RES(res)) {
    NET_RES_TAKE(res)
    s8 sub = res.unk1[0];

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)sub) {
            case 10: {
                s32 count;

                cnLBS_Get_AllocationProgressCount(&count);
                break;
            }
            case 11:
                break;
            }
        } else if (res.val == 0) {
            s32 i;

            func_0055A630((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &PlazaInfo[i];

                p->unk0 = i + 1;
                cnLBS_Read_PlazaName(i + 1, &p->unkE);
                Lobby_ReadRoomJoinedUsers(i + 1, (u8 *)&p->unk2);
                Lobby_ReadRoomName(i + 1, p->unk18);
                cnLBS_Get_RoomJoinInfo(i + 1, &p->unk4, &p->unk6, &p->unk8, &p->unkA, &p->unkC);
                cnLBS_Get_LobbyStatus(i + 1, &p->unkF);
                cnLBS_Get_RoomProperty(i + 1, &p->unk14);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

extern s8 gNetFront[], gNetFrontStep2[], gNetFrontStep3[], gNetFrontStep4[];
extern u8 gNetFrontAwaitedRequest[];
extern s32 D_0062EBA0[];
extern u8 gNetFrontServerMessage[], D_0062DCC2[];
void cnLBS_Get_AllocationProgressCount(s32 *);
void func_0055A630(u16 *);
void cnLBS_Read_PlazaName(u16, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);
void Lobby_ReadRoomName(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_LobbyStatus(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As func_005D2B60, reading less of each plaza's entry, and clearing gNetFrontStep4 too.
   Both games. */
void func_005D2D10(NET_RES(res)) {
    NET_RES_TAKE(res)
    s8 sub = res.unk1[0];

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)sub) {
            case 10: {
                s32 count;

                cnLBS_Get_AllocationProgressCount(&count);
                break;
            }
            case 11:
                break;
            }
        } else if (res.val == 0) {
            s32 i;

            func_0055A630((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &PlazaInfo[i];
#ifdef VERSION_F2
                u8 *counts = (u8 *)&p->unk2;
#endif

                p->unk0 = i + 1;
#ifdef VERSION_F2
                Lobby_ReadRoomJoinedUsers(i + 1, counts);
#endif
                cnLBS_Read_PlazaName(i + 1, &p->unkE);
                cnLBS_Get_LobbyStatus(i + 1, &p->unkF);
                cnLBS_Get_RoomProperty(i + 1, &p->unk14);
#ifdef VERSION_F2
                Lobby_ReadRoomJoinedUsers(i + 1, counts);
#endif
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

/* Both games. */
void on_user_mini_data_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        }
    }
}

extern s8 gNetFrontStep4[];
extern u8 gNetFrontServerMessage[];
void cnLBS_Get_ServerMessage(void *);

/* Both games. */
void on_room_entry_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x10, 0x11)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep4[0] = 0;
            gNetFrontStep3[0] = 5;
        }
    }
}

extern s8 D_0062EBA9[];
void enter_screen_mode(s32);

/* Both games. */
void func_005D2F90(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x13, 0x14)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep4[0] = 0;
            gNetFrontStep3[0] = 7;
            D_0062EBA9[0] = -1;
        } else {
            enter_screen_mode(4);
        }
    }
}

extern s8 gNetFrontStep2[];
extern u8 D_0062EB7E[];
extern s32 D_0062EBA0[];

/* Both games. */
void func_005D3010(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(9, 10)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            D_0062EB7E[0] = 1;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep4[0] = 0;
        }
    }
}

/* Both games. */
void func_005D30D0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0xA, 0xB)) {
        if (res.val == 0) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0]++;
        } else if (res.val == -1) {
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep2[0] = 1;
            D_0062EBA0[0] = 0x708;
            gNetFrontStep3[0] = 0;
            gNetFrontStep4[0] = 0;
        }
    }
}

/* File 1 only. */
void func_005D3170(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xB)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

/* File 1 only. */
void func_005D31C0(void) {
    if ((gNetFront[0] != 6) && (gNetFrontAwaitedRequest[0] == 0xD)) {
        gNetFrontAwaitedRequest[0] = 0;
        gNetFrontStep3[0] += 1;
    }
}

extern u16 D_0062E682[], D_0062E684[];
void cnetGet_Room_LastRecvNumber(u16 *);
void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

extern u8 gLobbyFloor[];
typedef struct { u16 unk0; u8 unk2[0x15A]; } NetPlazaMark;
extern NetPlazaMark D_006294A6[];
void Lobby_ReadRoomJoinedUsers(u16, u8 *);

extern u8 D_00630BD4[];
typedef struct { u8 unk0[0x2C24]; u8 unk2C24[8]; u8 unk2C2C[0x14]; u8 unk2C40[0x3A8 - 0x1C]; } NetFrontRoom;
void cnLBS_Get_RoomMemberList(u16, u8 *, u8 *, u8 *);

/* Both games. */
void func_005D3210(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;

    if (gNetFront[0] != 6) {
        memset(D_00630BD4, 0, 0xEA0);
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * 0x3A8;

                cnLBS_Get_RoomMemberList(i, r + BY_GAME(0x2C24, 0x2E6C), r + BY_GAME(0x2C2C, 0x2E74),
                        r + BY_GAME(0x2C40, 0x2E88));
            }
        }
    }
}

/* Both games. */
void func_005D32A0(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6) {
        s32 n = gLobbyFloor[0];

        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].unk2);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

/* Both games. */
void func_005D3380(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (res.val == 0) {
#ifdef VERSION_F1_US
        u16 num; /* SLUS_207.65 keeps the room number in a local of its own */

        cnetGet_Room_LastRecvNumber(&num);
        cnLBS_Get_MatchEntryJoinUser(num, D_0062E682, D_0062E684);
#else
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
#endif
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}

/* Both games. */
void on_match_entry_answer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x16, 0x17)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep3[0]++;
        } else {
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0] = 3;
        }
    }
}

/* Both games. */
void func_005D3450(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(0x18, 0x19)) {
        gNetFrontAwaitedRequest[0] = 0;
        if (res.val == 0) {
            gNetFrontStep4[0] = 0;
            gNetFrontStep3[0]++;
        } else {
            enter_screen_mode(4);
        }
    }
}

/* The character screen's work as its drawing reads it: the picked character and costume, the step, the screen's
   elements (0x48 bytes each from 0xBC) and each character's costumes. */
typedef struct {
    u8 unk0[4];
    s32 cursor;                     /* 0x4: the character picked, 8 for none */
    s32 costumePick;                /* 0x8 */
    u8 unkC[8];
    s8 state;                       /* 0x14: CharSelect_Step's */
    s8 sel;                         /* 0x15: func_005D40A0's step, 2 while the carousel turns */
    s8 dir;                         /* 0x16: 0 turning left, 1 right */
    u8 unk17;
    u8 unk18[2];
    u16 pressed;                    /* 0x1A */
    u16 nav;                        /* 0x1C */
    u8 unk1E[2];
    s32 turn;                       /* 0x20: frames left of the turn */
    u8 unk24[0xC];
    s32 timer;                      /* 0x30 */
    s32 result;                     /* 0x34: 1 when the pick was taken */
    u8 unk38[4];
    s32 tex[0x20];                  /* 0x3C: the textures */
    UiElem elems[0x74];             /* 0xBC */
    u8 unk215C[0x22A4 - 0x215C];
    s32 order[8];                   /* 0x22A4: each picture's slot */
    u8 unk22C4[0x237C - 0x22C4];
    s32 count;                      /* 0x237C: frames in the step */
    s32 costume[8][3];              /* 0x2380: which costumes each has */
    s32 costumes[8];                /* 0x23E0: how many */
    s32 idle;                       /* 0x2400: frames on the screen */
    s16 blink;                      /* 0x2404: the frame's texture row */
} NetCharDraw;

/* Copies a table entry's picture into a screen element (as DEMO.BIN's, without d). */
#define CHAR_UI_SET(e, def)         \
    do {                            \
        (e)->used = 1;              \
        (e)->page = (def)->page;    \
        (e)->b = (def)->b;          \
        (e)->c = (def)->c;          \
        (e)->x = (def)->x;          \
        (e)->y = (def)->y;          \
        (e)->w = (def)->w;          \
        (e)->h = (def)->h;          \
        (e)->u0 = (def)->u0;        \
        (e)->v0 = (def)->v0;        \
        (e)->u1 = (def)->u1;        \
        (e)->v1 = (def)->v1;        \
        (e)->bx = (e)->x;           \
        (e)->by = (e)->y;           \
        (e)->bw = (e)->w;           \
        (e)->bh = (e)->h;           \
    } while (0)

extern u8 gBootInfo[];
extern u8 *D_003065FC[];
extern u8 D_002F88B3[];
extern s32 D_005ED300[];            /* the pictures' places in the texture file */
extern UiDef D_005ECDD0[];          /* the screen's pictures, 0xFF ended */
extern UiDef D_005ED250[];          /* four more */
void load_start_sound_bank(void);
void set_background_colour(s32 i);
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n);

/* Sets up the character screen: the sound bank and font, clears the boot settings and the work, loads the 0x1B
   textures and copies the pictures from their tables into the elements.
   File 1 only. */
void CharSelect_Init(void) {
    NetCharDraw *s;
    UiElem *e;
    UiDef *d;
    u8 *opt;
    s32 i;

    load_start_sound_bank();
    load_font_and_start_text_list(6);
    set_background_colour(0);
    D_002F88B3[0] = 0;
    opt = gBootInfo;
    for (i = 0; i < 4; i++) {
        opt[8 + i] = 0;
        opt[0xC + i] = 0;
        ((s16 *)opt)[8 + i] = 0;
    }
    opt[4] = 1;
    opt[5] = 0;
    s = (NetCharDraw *)D_003065FC[0];
    memset(s, 0, 0x2408);
    load_selection_textures_key_4200(D_005ED300, s->tex, 0x1B);
    e = s->elems;
    d = D_005ECDD0;
    for (i = 0; i < 0x38; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        CHAR_UI_SET(e, d);
        e->color = -1;
    }
    d = D_005ED250;
    for (i = 0; i < 4; i++, d++, e++) {
        if (d->page == 0xFF) {
            break;
        }
        CHAR_UI_SET(e, d);
        e->color = -1;
    }
}
/* Stops the three music streams, frees the character selection's textures and reloads the lobby font.
   File 1 only. */
void release_char_selection_assets(void) {
    stop_three_stream_channels();
    release_selection_textures(0x1B);
    load_font_and_start_text_list(7);
}

void set_blend_mode(s32 a, s32 b);
void begin_render_pass_once(void);
s32 flReloadTexture(s32 n, s32 *handles);
typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
void flSetRenderState(s32 cmd, u32 arg);

typedef struct { u8 pad0[0xBE]; s16 unkBE; u8 unkC0; } ObRowView;

extern u8 D_002F88B8[];
typedef struct { s16 x; s16 y; } NetSlotPos;
extern NetSlotPos D_005ED2C0[];
/* The eight room slots: which one is first and their drawing order. */
typedef struct { u8 unk0[4]; s32 first; u8 unk8[0x22A4 - 8]; s32 order[8]; } NetSlotWork;

extern s16 D_005ED2C2[], D_005ED2C8[], D_005ED2CA[];
/* Sets the mark's shown flag (w + 2) and place (w + 0x3C) for row n; rows 23 and 24 only set its size.
   File 1 only. */
void init_sprite_layout(u8 *w, s32 n) {
    switch (n) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        *(s16 *)(w + 2) = 0;
        *(s16 *)(w + 0x3C) = D_005ED2C8[0];
        *(s16 *)(w + 0x3E) = D_005ED2CA[0];
        break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        n -= 9;
        *(s16 *)(w + 2) = 1;
        *(s16 *)(w + 0x3C) = ((s16 *)D_005ED2C0)[n * 2];
        *(s16 *)(w + 0x3E) = D_005ED2C2[n * 2];
        break;
    case 18:
        *(s16 *)(w + 2) = 1;
        break;
    case 23: case 24:
        *(s16 *)(w + 0x40) = 0x1E;
        *(s16 *)(w + 0x42) = 0x1E;
        break;
    case 19: case 20: case 21: case 22:
    case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36:
    case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48:
    case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59:
        *(s16 *)(w + 2) = 1;
        break;
    default:
        *(s16 *)(w + 2) = 0;
        break;
    }
}

/* The room carousel's slide (the screen work): the eight rooms' places and speeds. */
typedef struct {
    u8 unk0[0x16];
    s8 back;                        /* 0x16: sliding backwards */
    u8 wrap;                        /* 0x17: a slot goes round the end */
    u8 unk18[0x736 - 0x18];
    s16 unk736;                     /* 0x736 */
    u8 unk738[0x77E - 0x738];
    s16 unk77E;                     /* 0x77E */
    u8 unk780[0x22A4 - 0x780];
    s32 order[9];                   /* 0x22A4: each room's slot */
    f32 from[9];                    /* 0x22C8 */
    f32 to[9];                      /* 0x22EC */
    s32 unk2310[9];                 /* 0x2310 */
    s32 unk2334[9];                 /* 0x2334 */
    f32 speed[9];                   /* 0x2358 */
} NetSlideWork;
/* One carousel picture, as far as its width. */
typedef struct { u8 unk0[0x24]; s16 width; } NetSlidePic;
#pragma push
#pragma optimization_level 4
/* Starts the carousel's slide by one slot: each room's old and new x (D_005ED2C0) and its speed for 8 frames; the
   one going round the end also crosses its own width and the screen's 640.
   File 1 only. */
void init_char_carousel(NetSlideWork *w) {
    s32 i;
    s32 k;
    s32 next;
    f32 d;
    NetSlidePic *o;

    for (i = 0; i < 8; i++) {
        if (w->back == 0) {
            k = w->order[i];
            next = (k + 1) & 7;
        } else {
            k = w->order[i];
            next = (k - 1) & 7;
        }
        w->from[i] = D_005ED2C0[k].x;
        w->to[i] = D_005ED2C0[next].x;
        w->unk2310[i] = 0;
        o = (NetSlidePic *)((u8 *)w + (i + 9) * 0x48 + 0xBC);
        if (w->back == 0) {
            if (w->order[i] == 7) {
                d = ((640.0f + o->width) - w->from[i]) + (w->to[i] + o->width);
                w->wrap = 1;
            } else {
                d = w->to[i] - w->from[i];
            }
            w->speed[i] = 2.0f * (d / 8.0f);
        } else {
            if (w->order[i] == 0) {
                d = w->from[i] + ((640.0f - w->to[i]) + o->width);
                w->wrap = 1;
            } else {
                d = w->from[i] - w->to[i];
            }
            w->speed[i] = -1.0f * (2.0f * (d / 8.0f));
        }
        w->unk2334[i] = 0x1000;
    }
    w->unk736 = 0;
    w->unk77E = 0;
}
#pragma pop

/* One picture of the carousel (0x48 bytes). */
typedef struct { u8 unk0[0x24]; s16 width; u8 unk26[0x3C - 0x26]; s16 x; u8 unk3E[0x48 - 0x3E]; } NetSwingPic;
/* The room carousel's slide (the screen work): the eight rooms' places, speeds and swing. */
typedef struct {
    u8 unk0[0x16];
    s8 back;                        /* 0x16: sliding backwards */
    s8 wrap;                        /* 0x17: a slot goes round the end */
    u8 unk18[0xBC - 0x18];
    NetSwingPic pic[17];            /* 0xBC: the rooms' own are from 9 on */
    u8 unk584[0x22A4 - 0xBC - 17 * 0x48];
    s32 order[9];                   /* 0x22A4: each room's slot */
    f32 from[9];                    /* 0x22C8: where each is */
    f32 to[9];                      /* 0x22EC */
    s32 angle[9];                   /* 0x2310 */
    s32 turn[9];                    /* 0x2334 */
    f32 speed[9];                   /* 0x2358 */
} NetSwingWork;

extern f32 kTwoPi;
f32 flSin(f32);
/* One frame of the carousel's slide: moves each room by its speed times the sine of its swing, wrapping the end one
   round the screen, and stops each at its new place.
   File 1 only. */
void advance_char_carousel(NetSwingWork *w) {
    s32 i;
    NetSwingPic *o;
    f32 *from;
    f32 *speed;
    s32 *turn;

    for (i = 0; i < 8; i++) {
        turn = &w->turn[i];
        o = &w->pic[i + 9];
        w->angle[i] = (w->angle[i] + *turn) & 0x7FFF;
        speed = &w->speed[i];
        from = &w->from[i];
        *from += *speed * flSin(kTwoPi * (u32)*(u16 *)&w->angle[i] / 65536.0f);
        if (w->back == 0) {
            if (w->order[i] == 7 && 640.0f <= *from) {
                *from = -1.0f * o->width;
                w->wrap = 0;
            }
            if (w->wrap == 0 && !(*from < w->to[i])) {
                *from = w->to[i];
                *speed = 0.0f;
                *turn = 0;
            }
        } else {
            if (w->order[i] == 0 && !(-1.0f * o->width < *from)) {
                *from = 640.0f;
                w->wrap = 0;
            }
            if (w->wrap == 0 && *from <= w->to[i]) {
                *from = w->to[i];
                *speed = 0.0f;
                *turn = 0;
            }
        }
        o->x = *from;
    }
}

/* File 1 only. */
void restore_char_carousel(NetSlotWork *w) {
    s32 i;
    s32 k;
    s32 first;

    w->first = D_002F88B8[0];
    first = w->first;
    for (i = 0; i < 8; i++) {
        w->order[i] = (i - first) & 7;
    }
    k = w->first;
    for (i = 0; i < 8; i++) {
        *(s16 *)((u8 *)w + (k + 9) * 0x48 + 0xF8) = D_005ED2C0[i].x;
        k = (k + 1) & 7;
    }
}

/* One picture of the boot screen's carousel, as its glow reads it. */
typedef struct {
    u8 unk0[2];
    s16 shown;                      /* 0x2 */
    u8 step;                        /* 0x4 */
    u8 unk5[3];
    s16 wait;                       /* 0x8 */
    u8 unkA[6];
    s32 alpha;                      /* 0x10 */
    s32 angle;                      /* 0x14: 0x10000 a turn */
    u8 unk18[0x44 - 0x18];
    s32 color;                      /* 0x44 */
} NetGlowPic;
extern f32 kTwoPi;
f32 flSin(f32);

/* Pictures 0x17 and 0x18 glow in a sine: up to full, held for 16 frames, down to nothing, and again.
   File 1 only. */
void func_005D3E30(NetGlowPic *p, s32 n) {
    if (n == 0x17 || n == 0x18) {
        switch (p->step) {
        case 0:
            p->shown = 1;
            p->alpha = 0;
            p->angle = 0;
            p->step++;
            break;
        case 1:
            p->alpha = 255.0f * flSin(kTwoPi * (u32)*(u16 *)&p->angle / 65536.0f);
            if (p->alpha >= 0xFF) {
                p->alpha = 0xFF;
                p->wait = 0x10;
                p->angle = 0x4000;
                p->step++;
            } else {
                p->angle = (p->angle + 0x400) & 0xFFFF;
            }
            break;
        case 2:
            if (--p->wait == 0) {
                p->step++;
            }
            break;
        case 3:
            p->alpha = 255.0f * flSin(kTwoPi * (u32)*(u16 *)&p->angle / 65536.0f);
            if (p->alpha <= 0) {
                p->alpha = 0;
                p->angle = 0;
                p->step = 1;
            } else {
                p->angle = (p->angle + 0x400) & 0xFFFF;
            }
            break;
        }
        p->color = (p->alpha << 24) | 0xFFFFFF;
    }
}

/* File 1 only. */
void func_005D4060(u8 *w) {
    s32 i;

    w[0x738] = 0;
    w[0x780] = 0;
    *(s16 *)(w + 0x736) = 0;
    *(s16 *)(w + 0x77E) = 0;
    for (i = 0; i < 8; i++) {
        ((ObRowView *)(w + i * 0x48))->unkC0 = 0;
        ((ObRowView *)(w + i * 0x48))->unkBE = 0;
    }
}

extern u8 *D_003065FC[];
void load_demo_common_textures(void *);

extern s16 D_005ED2E0[2][5];        /* the five labels' places: for one costume and for more */
extern UiDef D_005ECF38[];
extern s16 D_005ECDB0[5][3];        /* the labels' x, y and size */
extern char *D_005ECD10[];          /* the labels, five for each character */
extern char *D_005ECD00[];          /* the costume names */
extern s16 D_0023B8E8[2];           /* where the costume name goes */
void draw_lobby_pictures(void *s, UiElem *e, s32 n);
void set_active_font_draw_order(s32 order);
void set_active_font_palette_index(s32 index);
void set_font_square_size(s32 size);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);

/* The same code as DEMO.BIN's character select drawing (title.c), without the extra characters: the carousel, the
   picked character's labels with their shadows, the frame, and the costume name when there is more than one.
   File 1 only. */
void CharSelect_Draw(NetCharDraw *s) {
    UiElem *e;
    s16 *pos;
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;
    s16 *lbl;

    e = &s->elems[25];
    pos = s->costumes[s->cursor] < 2 ? D_005ED2E0[0] : D_005ED2E0[1];
    for (i = 0; i < 5; i++, e++, pos++) {
        if (*pos == 0) {
            e->visible = 0;
        } else {
            e->bx = *pos;
        }
    }
    s->elems[18].page = D_005ECF38[0].page;
    s->elems[18].page += s->cursor;
    e = s->elems;
    for (i = 0; i < 8; i++, e++) {
        e->visible = 0;
    }
    e = &s->elems[9];
    for (i = 0; i < 8; i++, e++) {
        if (s->sel == 2) {
            e->color = 0xFF808080;
        } else if (((i - 2) & 7) == s->cursor) {
            e->color = -1;
            s->elems[s->cursor].visible = 1;
        } else {
            e->color = 0xFF808080;
        }
    }
    draw_lobby_pictures(s, &s->elems[0], 0x36);
    set_active_font_draw_order(-2);
    set_active_font_palette_index(0);
    lbl = D_005ECDB0[0];
    for (i = 0; i < 5; i++) {
        x = lbl[0];
        y = lbl[1];
        k = lbl[2];
        lbl += 3;
        set_font_square_size(k);
        set_active_font_packed_rgba(0x80000000);
        set_active_font_cursor_xy(x + 2, y + 2);
        draw_text_at_cursor(D_005ECD10[i + s->cursor * 5]);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(D_005ECD10[i + s->cursor * 5]);
    }
    s->elems[56].visible = 1;
    s->elems[57].visible = 1;
    s->elems[59].visible = 1;
    draw_lobby_pictures(s, &s->elems[56], 1);
    e = &s->elems[59];
    e->v0 = s->blink;
    draw_lobby_pictures(s, e, 1);
    draw_lobby_pictures(s, &s->elems[57], 1);
    flSetRenderState(0x6C, 0);
    if (s->sel != 2 && s->cursor != 8) {
        if (s->costumes[s->cursor] <= 1) {
            return;
        }
        draw_lobby_pictures(s, &s->elems[54], 2);
        set_active_font_cursor_xy(D_0023B8E8[0], D_0023B8E8[1]);
        set_font_square_size(0x12);
        k = 0;
        for (j = 0; j < 3; j++) {
            if (s->costume[s->cursor][j] != 0) {
                if (k == s->costumePick) {
                    break;
                }
                k++;
            }
        }
        draw_text_at_cursor(D_005ECD00[j]);
    }
}
extern u8 gSystemSave[];
void AreaFade_Start(s32);
void AreaFade_ResetAndClearPause(void);
extern u8 D_002F88BC[];             /* the costume picked, D_002F88B8 the character */
void func_348DA0(void);
void func_824380(u8 pick);
void Frame_RunSystemFrames(s32 n);
void Movie_Destroy(void);
s32 disabled_feature_query_zero(s32 flag);
void request_bank_twelve_sound_by_event(s32 event);
void CharSelect_SetPortraits(void *w);

#ifdef NON_MATCHING /* 7 words short (393 against 400) */
/* The original keeps the element pointer and count in a0 and a3 across init_sprite_layout, leaves some branch delays
   empty and shares one exit. */
/* The character screen's input and steps (sel): sets up the costumes each character has, turns the carousel on left
   and right, steps the costume on up and down, takes the pick on the decide key (or after 9000 idle frames) and
   leaves on cancel, then plays out and remembers the pick; every step but the last two ends by drawing the screen.
   File 1 only. */
void func_005D40A0(NetCharDraw *s) {
    UiElem *e;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 mask;

    s->blink--;
    if (s->blink < 0) {
        s->blink += 0x20;
    }
    s->count++;
    s->idle++;
    if (s->idle >= 9000) {
        s->pressed |= 0x20;
    }
    switch (s->sel) {
    case 0:
        for (i = 0; i < 8; i++) {
            s->costumes[i] = 0;
            s->costume[i][0] = 1;
            mask = gSystemSave[i + 4];
            for (j = 0; j < 2; j++) {
                if (mask & (1 << j)) {
                    s->costume[i][j + 1] = 1;
                } else {
                    s->costume[i][j + 1] = 0;
                }
            }
            for (j = 0; j < 3; j++) {
                if (s->costume[i][j] != 0) {
                    s->costumes[i]++;
                }
            }
        }
        e = s->elems;
        for (i = 0; i < 0x3C; i++, e++) {
            init_sprite_layout((u8 *)e, i);
        }
        s->cursor = 0;
        s->costumePick = 0;
        CharSelect_SetPortraits(s);
        s->result = 0;
        restore_char_carousel((NetSlotWork *)s);
        s->costumePick = D_002F88BC[0];
        s->timer = 0x14;
        AreaFade_Start(8);
        s->sel++;
        s->count = 0;
        func_348DA0();
        break;
    case 1:
        if (s->timer != 0) {
            s->timer--;
            break;
        }
        k = s->cursor;
        if (s->nav & 4) {
            k = (k + 1) & 7;
            s->dir = 0;
        } else if (s->nav & 8) {
            k = (k - 1) & 7;
            s->dir = 1;
        }
        if (k != s->cursor) {
            func_005D4060((u8 *)s);
            request_bank_twelve_sound_by_event(5);
            s->unk17 = 0;
            init_char_carousel((NetSlideWork *)s);
            s->turn = 8;
            s->sel++;
            s->count = 0;
            break;
        }
        n = s->costumes[s->cursor];
        if (n != 1) {
            if (s->nav & 1) {
                if (s->costumePick != 0) {
                    s->costumePick--;
                } else {
                    s->costumePick = n - 1;
                }
                request_bank_twelve_sound_by_event(2);
            }
            if (s->nav & 2) {
                if (s->costumePick != n - 1) {
                    s->costumePick++;
                } else {
                    s->costumePick = 0;
                }
                request_bank_twelve_sound_by_event(2);
            }
        }
        if (s->pressed & 0x10) {
            func_005D4060((u8 *)s);
            request_bank_twelve_sound_by_event(1);
            s->result = 1;
            s->sel = 4;
            s->timer = 0x14;
            AreaFade_Start(7);
            configure_stream_channel_level_ramp(0, 0, 0x1C);
        } else if (s->pressed & 0x20) {
            func_005D4060((u8 *)s);
            request_bank_twelve_sound_by_event(s->cursor + 8);
            s->sel = 3;
            AreaFade_Start(4);
            s->timer = 8;
            configure_stream_channel_level_ramp(0, 0, 0x1C);
        } else if (s->sel == 1) {
            func_005D3E30((NetGlowPic *)&s->elems[23], 0x17);
            func_005D3E30((NetGlowPic *)&s->elems[24], 0x18);
            s->elems[23].visible = 1;
            s->elems[24].visible = 1;
            for (i = 0; i < 8; i++) {
                func_005D3E30((NetGlowPic *)&s->elems[i], i);
                s->elems[i].visible = 1;
            }
        }
        break;
    case 2:
        if (--s->turn == 0) {
            if (s->dir == 0) {
                s->cursor = (s->cursor - 1) & 7;
                for (i = 0; i < 8; i++) {
                    s->order[i] = (s->order[i] + 1) & 7;
                }
            } else {
                s->cursor = (s->cursor + 1) & 7;
                for (i = 0; i < 8; i++) {
                    s->order[i] = (s->order[i] - 1) & 7;
                }
            }
            if (s->cursor < 5 && s->costumePick > 1) {
                s->costumePick = 1;
            }
            s->sel--;
        } else {
            advance_char_carousel((NetSwingWork *)s);
        }
        break;
    case 3:
        if (--s->timer == 0) {
            s->timer = 0x14;
            AreaFade_Start(7);
            s->sel++;
        }
        break;
    case 4:
        if (--s->timer != 0) {
            break;
        }
        if (disabled_feature_query_zero(0xE) != 0) {
            s->timer = 1;
        } else {
            Movie_Destroy();
            s->timer = 10;
        }
        s->sel++;
        return;
    case 5:
        if (--s->timer != 0) {
            return;
        }
        AreaFade_ResetAndClearPause();
        if (s->result != 1) {
            D_002F88B8[0] = s->cursor;
            j = 0;
            for (i = 0; i < 3; i++) {
                if (s->costume[s->cursor][i] != 0) {
                    if (j == s->costumePick) {
                        break;
                    }
                    j++;
                }
            }
            D_002F88BC[0] = i;
            func_824380(D_002F88B8[0]);
        }
        Frame_RunSystemFrames(3);
        release_char_selection_assets();
        s->state++;
        return;
    }
    CharSelect_Draw(s);
}
#endif
/* File 1 only. */
void func_005D4A10(s32 v) {
    u8 *w = D_003065FC[0];

    memset(w, 0, 0x218);
    *(s32 *)(w + 0x214) = v;
    if (*(s32 *)(w + 0x214) == 0) {
        load_demo_common_textures(w + 0x1D4);
    }
}

/* The screen work at D_003065FC as func_005D4A70 reads it. */
typedef struct {
    u8 unk0[0x14];
    s8 step;                        /* 0x14 */
    u8 unk15;
    s8 unk16;                       /* 0x16: NetBoot_AnimatePictures's step */
    u8 unk17[0x3C - 0x17];
    u8 shown[4];                    /* 0x3C: the opening pictures drawn */
    u8 unk40[0xC];
    s32 tex[4];                     /* 0x4C: their textures */
    u8 unk5C[0x30];
    Sprite2D spr[4];                /* 0x8C: their sprites */
    u8 unkDC[0x1CC - 0xDC];
    s16 frames;                     /* 0x1CC */
    s16 unk1CE;                     /* 0x1CE */
    u8 unk1D0[4];
    s32 textures[0x10];             /* 0x1D4: load_demo_common_textures */
    s32 unk214;                     /* 0x214: set to skip the menu */
} NetBootWork;
extern u8 D_002F88B3[];
void NetBoot_AnimatePictures(NetBootWork *);
s32 func_0034B080(u8);
void func_0034ABF0(s32);
void func_0034AAE0(void);
void release_common_ui_keys_1_to_6(void);
/* File 1 only. */
static inline void StartFadeOut(NetBootWork *w) {
    w->step++;
    w->frames = 0;
    func_0034ABF0(func_0034B080(D_002F88B3[0]));
    AreaFade_Start(0xA);
}

/* A screen's steps: waits for its menu (unless skipped) to choose 5, plays out for 0x78 frames and returns 1.
   File 1 only. */
s32 func_005D4A70(void) {
    NetBootWork *w = (NetBootWork *)D_003065FC[0];

    switch (w->step) {
    case 0:
        if (w->unk214 == 0) {
            NetBoot_AnimatePictures(w);
            if (w->unk16 == 5) {
                StartFadeOut(w);
            }
        } else {
            StartFadeOut(w);
        }
        break;
    case 1:
        w->frames++;
        if (w->frames == 0x6E) {
            AreaFade_Start(9);
        }
        if (w->frames >= 0x78) {
            func_0034AAE0();
            w->step++;
        }
        break;
    case 2:
        if (w->unk214 == 0) {
            release_common_ui_keys_1_to_6();
        }
        w->step++;
        /* fallthrough */
    case 3:
        AreaFade_ResetAndClearPause();
        return 1;
    }
    return 0;
}

/* The same code as draw_title_picture, other symbols.
   File 1 only. */
void func_005D4BD0(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(s);
    }
}

extern u8 D_0023B8ED;               /* the pictures shown: the first, the second (twice) and the third */
extern u8 D_0023B8EE;
extern u8 D_0023B8EF;
extern Sprite2D D_005ED384;         /* where they start */
extern Sprite2D D_005ED398;
extern Sprite2D D_005ED3AC;

/* The opening pictures (unk16 the step): sets up four sprites from the loaded textures, opens the second one out
   upwards, fades a copy of it out while it spreads, dims the first two, waits a second and then draws nothing new;
   every step ends by drawing each shown sprite (func_005D4BD0).
   File 1 only. */
void NetBoot_AnimatePictures(NetBootWork *w) {
    s32 i;
    s32 c;

    switch (w->unk16) {
    case 0:
        for (i = 0; i < 4; i++) {
            w->tex[i] = 0;
            w->shown[i] = 0;
        }
        w->tex[0] = w->textures[D_0023B8ED];
        w->spr[0] = D_005ED384;
        w->spr[0].color = 0xFFFFFFFF;
        w->shown[0] = 1;
        w->tex[1] = w->textures[D_0023B8EE];
        w->spr[1] = D_005ED398;
        w->spr[1].y += 0x50;
        w->spr[1].h = 0;
        w->spr[1].color = 0xFFFFFFFF;
        w->shown[1] = 1;
        w->tex[2] = w->textures[D_0023B8EE];
        w->spr[2] = D_005ED398;
        w->spr[2].color = 0xFFFFFFFF;
        w->tex[3] = w->textures[D_0023B8EF];
        w->spr[3] = D_005ED3AC;
        w->spr[3].color = 0xFFFFFFFF;
        w->shown[3] = 1;
        w->frames = 0;
        w->unk1CE = 0;
        w->unk16++;
        break;
    case 1:
        w->spr[1].y -= 10;
        w->spr[1].h += 0x14;
        if (w->spr[1].h >= 0xA0) {
            w->spr[1].h = 0xA0;
        }
        if (w->spr[1].y <= 0x60) {
            w->spr[1].y = 0x60;
            w->spr[1].h = 0xA0;
            w->shown[2] = 1;
            w->unk16++;
        }
        break;
    case 2:
        c = (w->spr[2].color >> 24) & 0xFF;
        c -= 0x10;
        if (c <= 0) {
            w->shown[2] = 0;
            c = 0;
            w->unk16++;
        }
        w->spr[2].color = (c << 24) | 0xFFFFFF;
        w->spr[2].x -= 0x10;
        w->spr[2].w += 0x20;
        if (w->spr[2].h != 0) {
            w->spr[2].y += 10;
            w->spr[2].h -= 0x14;
            if (w->spr[2].h <= 0) {
                w->spr[2].h = 0;
            }
        }
        break;
    case 3:
        c = (w->spr[0].color & 0xFF) - 0x22;
        if (c <= 0x55) {
            c = 0x55;
        }
        w->spr[0].color = c | ((c << 16) | 0xFF000000 | (c << 8));
        c = (w->spr[1].color & 0xFF) - 10;
        if (c <= 0xCD) {
            c = 0xCD;
        }
        w->spr[1].color = c | ((c << 16) | 0xFF000000 | (c << 8));
        if (w->spr[0].color == 0xFF555555 || w->spr[1].color == 0xFFCDCDCD) {
            w->spr[0].color = 0xFF555555;
            w->spr[1].color = 0xFFCCCCCC;
            w->unk16++;
            w->frames = 0;
        }
        break;
    case 4:
        w->frames++;
        if (w->frames >= 0x3C) {
            w->unk16++;
        }
        break;
    case 5:
        break;
    }
    for (i = 0; i < 4; i++) {
        if (w->shown[i] != 0 && w->tex[i] != 0) {
            func_005D4BD0(w->tex[i], &w->spr[i]);
        }
    }
}
/* The browser page's account fields (D_0023C090). */
typedef struct {
    u8 unk0[0x55D];
    char id[0x11];                  /* 0x55D */
    char pass[0x11];                /* 0x56E */
    char newId[0x11];               /* 0x57F */
    char newPass[0x11];             /* 0x590 */
    char name[0x11];                /* 0x5A1 */
    char word[0x11];                /* 0x5B2 */
} NetAccountPage;
extern u8 *D_0023C090;
extern char D_005FEBF8[];
char *strcpy(char *, const char *);
#define ACCOUNT ((NetAccountPage *)D_0023C090)

/* Sets up the new account fields from the typed ones for the page chosen (unk68E7A); page 0x52 clears them all.
   Both games. */
void BsMcSetupIDPW(void) {
    switch (D_0023C08C->unk68E7A) {
    case 0xB:
        strcpy(ACCOUNT->newId, ACCOUNT->id);
        strcpy(ACCOUNT->newPass, D_005FEBF8);
        break;
    case 0xC:
        strcpy(ACCOUNT->newId, ACCOUNT->id);
        strcpy(ACCOUNT->newPass, ACCOUNT->pass);
        break;
    case 0x1F:
        strcpy(ACCOUNT->newId, ACCOUNT->name);
        strcpy(ACCOUNT->newPass, D_005FEBF8);
        break;
    case 0x20:
        strcpy(ACCOUNT->newId, ACCOUNT->name);
        strcpy(ACCOUNT->newPass, ACCOUNT->word);
        break;
    case 0x33:
        strcpy(ACCOUNT->newId, ACCOUNT->id);
        strcpy(ACCOUNT->newPass, D_005FEBF8);
        break;
    case 0x34:
        strcpy(ACCOUNT->newPass, ACCOUNT->word);
        break;
    case 0x50:
        break;
    case 0x52:
        memset(ACCOUNT->newId, 0, 0x11);
        memset(ACCOUNT->newPass, 0, 0x11);
        memset(ACCOUNT->id, 0, 0x11);
        memset(ACCOUNT->pass, 0, 0x11);
        break;
    }
}

extern u8 CNFile[];
extern u8 D_006BF0C0[], D_006BF0D0[];
void *memcpy(void *, const void *, unsigned int);
void BsMcSetupIDPW(void);
s32 save_net_settings_card_screen(void);
void Dialog_ResetBoxState(void);

/* Writes the changed account into the save file (at 0x960 and 0x96B), keeping the old fields to put back if the
   save (save_net_settings_card_screen) fails.
   Both games. */
void func_005D5960(void) {
    u8 *file = CNFile;

    switch (D_0023C08C->unk68E7B) {
    case 0:
        D_0023C08C->unk68E7B++;
        break;
    case 1:
        D_0023C08C->unk68E7B++;
        break;
    case 2:
        D_0023C08C->unk68E7B++;
        break;
    case 3:
        memcpy(D_006BF0D0, file + 0x960, 0xB);
        memcpy(D_006BF0C0, file + 0x96B, 9);
        BsMcSetupIDPW();
        memcpy(file + 0x960, D_0023C090 + 0x57F, 0xB);
        memcpy(file + 0x96B, D_0023C090 + 0x590, 9);
        D_0023C08C->unk68E7B++;
        break;
    case 4:
        switch (save_net_settings_card_screen()) {
        case 0:
            break;
        case 1:
            D_0023C08C->unk68E7B++;
            break;
        case -1:
            memcpy(file + 0x960, D_006BF0D0, 0xB);
            memcpy(file + 0x96B, D_006BF0C0, 9);
            Dialog_ResetBoxState();
            break;
        }
        break;
    case 5:
        Dialog_ResetBoxState();
        break;
    case 0x64:
        D_0023C08C->unk68E7B++;
        break;
    case 0x65:
        Dialog_ResetBoxState();
        break;
    }
}

/* Both games. */
void func_005D5B30(u8 v) {
    D_0023C08C->dlgBoxKind = 4;
    D_0023C08C->unk68E87 = v;
}

extern u8 D_006BF0E0[];
extern u8 tmp_friend_data[];
s32 func_005AB210(u8 *, u8 *, u8 *);
void func_005AB2F0(u8 *, u8 *);

#ifdef VERSION_F2
void FriendTimers_Fill(void);
/* File 2 only. */
s32 upsert_pending_contact_rows(u8 *w, s8 *s) {
    s32 i;
    s32 found = 0;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &D_006BF0E0[i * NET_FRIEND_SIZE];
#ifdef VERSION_F1_US
        u8 *key = e + NET_KEY_OFS;

        if (func_005AB210(tmp_friend_data, e, key) != -1) {
#else

        if (func_005AB210(tmp_friend_data, e, e + NET_ID_LEN) != -1) {
#endif
            found = 1;
#ifdef VERSION_F1_US
            func_005AB2F0(tmp_friend_data, key);
#else
            func_005AB2F0(tmp_friend_data, e);
#endif
        }
    }
    if (found == 0) {
        s[0]++;
    } else {
        s[0]++;
        FriendTimers_Fill();
    }
    return 0;
}
#else
/* File 1 only. */
s32 upsert_pending_contact_rows(u8 *w, s8 *s) {
    s32 i;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &D_006BF0E0[i * NET_FRIEND_SIZE];
#ifdef VERSION_F1_US
        u8 *key = e + NET_KEY_OFS;

        if (func_005AB210(tmp_friend_data, e, key) != -1) {
#else

        if (func_005AB210(tmp_friend_data, e, e + NET_ID_LEN) != -1) {
#endif
#ifdef VERSION_F1_US
            func_005AB2F0(tmp_friend_data, key);
#else
            func_005AB2F0(tmp_friend_data, e);
#endif
        }
    }
    s[0]++;
    return 0;
}
#endif

void copy_temp_friends_to_cnfile(void);
void restore_friends_from_temp(void);
void FriendData_CopyToTemp(void);
s32 save_net_settings_lobby_screen(void);

/* A friend list row (0x30 bytes). */
typedef struct { char name[NET_ID_LEN]; char comment[0x10]; s32 unk18; u8 unk1C[0x14]; } NetFriend;
typedef struct { s8 step; u8 unk1[4]; s8 count; } NetFriendStep;
extern char D_008B9120[];
s32 read_shop_slot(s8 id, s8 *a, s8 *b, void *name, void *second);
s32 find_first_name_row(void *, u8, char *);
int strcmp(const char *, const char *);
void *strncpy(void *dst, const void *src, u32 n);

/* Takes in the four players of the match: their comment into the friend list (counting the meeting), or, for a new
   one that read_shop_slot allows, a row of the new-friend list D_006BF0E0.
   Both games. */
s32 collect_contact_identities(void *front, NetFriendStep *s) {
    s8 a;
    s8 b;
    char name[0x1E];
    char comment[0x20];
    s32 i;
    s32 n;
    s32 add;

    FriendData_CopyToTemp();
    s->count = 0;
    for (i = 0; i < 4; i++) {
        add = read_shop_slot(i, &a, &b, name, comment);
        /* SLUS_207.65 knows a member by the second field. */
        if (US_F1(comment, name)[0] != 0 && strcmp(D_008B9120, US_F1(comment, name)) != 0) {
            n = find_first_name_row(tmp_friend_data, 0x32, US_F1(comment, name));
            if (n != -1) {
                NetFriend *f = &((NetFriend *)tmp_friend_data)[n];
                s32 *met;

                strncpy(f->comment, comment, 0x10);
                met = &f->unk18;
                if (*met != -1) {
                    (*met)++;
                }
            } else if (add != 0) {
                strncpy(((NetFriend *)D_006BF0E0)[s->count].name, name, NET_ID_LEN);
                strncpy(((NetFriend *)D_006BF0E0)[s->count].comment, comment, 0x10);
                ((NetFriend *)D_006BF0E0)[s->count].unk18 = 0;
                s->count++;
            }
        }
    }
    s->step++;
    return 0;
}

/* Waits for save_net_settings_lobby_screen and closes the window as it answered; 1 once done.
   Both games. */
s32 presence_list_net_tick(s32 unused, s8 *state) {
    s32 result;

    switch (state[1]) {
    case 0:
        copy_temp_friends_to_cnfile();
        state[1]++;
        break;
    case 1:
        result = save_net_settings_lobby_screen();
        if (result != 0) {
            state[1]++;
            if (result < 0) {
                FriendData_CopyToTemp();
            } else {
                restore_friends_from_temp();
            }
        }
        break;
    case 2:
        return 1;
    }
    return 0;
}

void create_predefined_modal_text_callback(s32);
/* Shows modal message 0x7A, waits 60 frames, closes the modal (id 0x4C) and moves on to the next step.
   Both games. */
s32 show_notice_one_second(s32 unused, s8 *state) {
    switch (state[1]) {
    case 0:
        create_predefined_modal_text_callback(0x7A);
        state[1]++;
        *(s32 *)(state + 0x18) = 0x3C;
        break;
    case 1:
        if (--*(s32 *)(state + 0x18) < 0) {
            *(s32 *)(state + 0x18) = 0;
            state[1]++;
        }
        break;
    case 2:
        request_modal_close_by_id_or_all_marker(0x4C);
        state[1]++;
        break;
    case 3:
        state[0]++;
        state[1] = 0;
        break;
    }
    return 0;
}

void func_00559E90();
extern s8 D_0062DCBE[];
extern u8 D_0062BED0[];
void func_0055A1D0(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u8 *);
void func_0055A310(u16, u8 *);
/* The lobby list's reply: asks for each lobby's status, name and explanation, or shows the server's message.
   File 1 only. */
void func_005D29E0(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;
    u8 *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            func_00559E90(D_0062DCBE);
            for (i = 0; i < *(u16 *)D_0062DCBE; i++) {
                lobby = D_0062BED0 + i * 0x15C;
                *(u16 *)lobby = i + 1;
                func_0055A1D0(i + 1, lobby + 0xE);
                Lobby_ReadLobbyJoinedUsers(i + 1, lobby + 2);
                func_0055A310(i + 1, lobby + 0x59);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
        }
    }
}

void Loading_DrawPicture(void);
void start_request_timeout(void);
void func_00559DC0();
void func_0034AAE0(void);
void clear_overlay_callback_pool(void);
void clear_lobby_avatar_slots(void);
void fade_screen_in(s32, s32);
void wait_request_or_leave();
s32 read_profile_record_byte_two_when_valid(s32);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_LobbyEntry();
int cnLBS_Read_RoomAllocation();
void func_005D2B60();
/* The lobby list screen: asks for the lobbies, waits, then enters the chosen one.
   File 1 only. */
void request_dir2_then_join_option(s8 *w) {
    Loading_DrawPicture();
    w[0x44A] = 1;
    switch (w[0xF]) {
    case 0:
        start_request_timeout();
        w[0x42B] = 7;
        func_00559DC0(0, 0xB, func_005D29E0);
        w[0xF]++;
        func_0034AAE0();
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        fade_screen_in(0, 1);
        break;
    case 1:
    case 3:
        wait_request_or_leave();
        break;
    case 2:
        gLobbyArea[0] = read_profile_record_byte_two_when_valid(w[6]);
        start_request_timeout();
        w[0x42B] = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), func_005D2AF0);
        w[0xF]++;
        w[NFU(0x49C)] = 0;
        *(s32 *)(w + NFU(0x970)) = 0x708;
        break;
    }
}

/* Opens the plaza list: clears the 30 entries, numbers them and asks the server for them.
   File 1 only. */
void initialize_thirty_rooms_and_start_browse(s8 *w) {
    s32 i;

    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[NFU(0x94C)] = 0;
        w[0x456] = 0;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
#ifdef VERSION_F1_US
        w[NFU(0x94E)] = 0; /* US File 1 also clears this flag (SLUS_207.65 0x5EF200) */
#endif
        break;
    case 1:
        w[0x10]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            PlazaInfo[i].unk0 = i + 1;
        }
        start_request_timeout();
        w[0x42B] = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2B60);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}
