/* BOTH GAMES | online > lobby > menus > end_of_netwk_short.c */
/* NETWK.BIN: short functions at the end of the overlay. */
#include "common.h"
#include "menu_ver.h"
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
void Room_RequestLeave(void (*)(NET_RES_T));
void func_005D2F90(NET_RES_T);
s32 cnLBS_Read_RoomAllocation();
void func_005D2D10(NET_RES_T);

#ifndef VERSION_F2
extern u8 D_00600032[];
extern u8 D_00600050[];
#endif

#ifndef VERSION_F2
UiDef D_005ED250[5] = {
    { 0x1A, 2, 0, 0, 184, 72, 56, 32, 0, 0, 56, 32 },
    { 4, 4, 0, 0, 160, 76, 106, 18, 0, 190, 96, 18 },
    { 4, 0, 0, 0, 176, 144, 72, 16, 96, 190, 72, 16 },
    { 0x19, 3, 0, 0, 184, 72, 56, 32, 0, 0, 32, 32 },
    { 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

s32 D_005ED300[48] = {
    0, 66816, 0x20A00, 0x30F00, 0x41400, 0x51900, 0x71E00, 0x92300, 0xA2800, 0xB2D00, 0xC3200, 0xD3700, 0xE3C00,
    0xF4100, 0x104600, 0x114B00, 0x125000, 0x125900, 0x12DA80, 0x135C00, 0x13DD80, 0x145F00, 0x14E080, 0x156200,
    0x15E380, 0x166500, 0x166880, 0, (s32)D_00600032, 0x100021C, -1, 0, 0x1000200, 0x300000, 0x1600280, -1, 0,
    0x1600200, (s32)D_00600050, 0xA001DF, -1, 0x1600000, 0x20001DF, 0x190009C, 0x100150, -1, 0x1800000, 0x1900150,
};
#endif

/* Step 2 of the quick entry (screen 13): sends our short record, enters the chosen room (up to 0x708 frames for the
   answer in unk979), asks for Room_RequestLeave's answer and reads the plaza list again.
   File 1 only. */
#ifdef VERSION_F1_US
int UsLobby_CloseRoom(int property, void (*cb)());
void clear_lobby_avatar_slots(void);
void clear_overlay_callback_pool(void);
#endif

void func_005D1AE0(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetMiniData *d;

    switch (w->step3) {
    case 0:
        start_request_timeout();
        w->awaitedRequest = 0xC;
        d = (NetMiniData *)(b + F1_US(0x19F8, 0x1BE8));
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
#ifdef VERSION_F1_US    /* US File 1 closes the room when the wait runs out */
            UsLobby_CloseRoom(0, 0);
#endif
        }
        break;
    case 5:
        w->step3++;
        start_request_timeout();
        w->awaitedRequest = 0x13;
        NET_ROOMS_STEP(w);
        Room_RequestLeave(func_005D2F90);
        break;
    case 7:
        w->step3++;
        start_request_timeout();
#ifdef VERSION_F1_US    /* US File 1 clears the callbacks and the avatars before the rooms are read again */
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
#endif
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
        if (--w->countdown < 0 || input_pressed((PAD_OK | PAD_BACK)) != 0) {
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
void Cnet_GetRoomCount(u16 *);
void cnLBS_Get_RoomStatus(u16, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);
void Lobby_ReadRoomName(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_RoomPasswordInfo(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As consume_room_browse_results, for the plaza list shown with a wait: done or failed, it goes on to the next screen step
   (gNetFrontStep2) with D_0062EBA0 at 0x708.
   Both games. */
void PlazaList_OnResult(NET_RES(res)) {
    NET_RES_TAKE(res)
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
/* match: US File 1 and File 2's US and PAL discs read the second byte where it is used */
#define PLAZA_SUB res.unk1[0]
#else
#define PLAZA_SUB sub
    s8 sub = res.unk1[0];
#endif

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)PLAZA_SUB) {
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

            Cnet_GetRoomCount((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &PlazaInfo[i];

                p->unk0 = i + 1;
                cnLBS_Get_RoomStatus(i + 1, &p->unkE);
                Lobby_ReadRoomJoinedUsers(i + 1, (u8 *)&p->unk2);
                Lobby_ReadRoomName(i + 1, p->unk18);
                cnLBS_Get_RoomJoinInfo(i + 1, &p->unk4, &p->unk6, &p->unk8, &p->unkA, &p->unkC);
                cnLBS_Get_RoomPasswordInfo(i + 1, &p->unkF);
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
void Cnet_GetRoomCount(u16 *);
void cnLBS_Get_RoomStatus(u16, u8 *);
void Lobby_ReadRoomJoinedUsers(u16, u8 *);
void Lobby_ReadRoomName(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_RoomPasswordInfo(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As PlazaList_OnResult, reading less of each plaza's entry, and clearing gNetFrontStep4 too.
   Both games. */
void func_005D2D10(NET_RES(res)) {
    NET_RES_TAKE(res)
#ifdef VERSION_F1_US    /* match: US File 1 reads the second byte where it is used */
#define ROOMS_SUB res.unk1[0]
#else
#define ROOMS_SUB sub
    s8 sub = res.unk1[0];
#endif

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)ROOMS_SUB) {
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

            Cnet_GetRoomCount((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &PlazaInfo[i];
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* US File 1 reads the counts as File 2 does */
                u8 *counts = (u8 *)&p->unk2;
#endif

                p->unk0 = i + 1;
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* US File 1 reads the counts as File 2 does */
                Lobby_ReadRoomJoinedUsers(i + 1, counts);
#endif
                cnLBS_Get_RoomStatus(i + 1, &p->unkE);
                cnLBS_Get_RoomPasswordInfo(i + 1, &p->unkF);
                cnLBS_Get_RoomProperty(i + 1, &p->unk14);
#if defined(VERSION_F2) || defined(VERSION_F1_US)   /* US File 1 reads the counts as File 2 does */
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
void RoomRules_OnResult(NET_RES(res)) {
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

extern u8 gRoomMembers[];
typedef struct { u8 unk0[0x2C24]; u8 unk2C24[8]; u8 unk2C2C[0x14]; u8 unk2C40[0x3A8 - 0x1C]; } NetFrontRoom;
void cnLBS_Get_RoomMemberList(u16, u8 *, u8 *, u8 *);

/* Both games. */
void RoomMembers_TakeAllRooms(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;

#ifdef VERSION_F1_US    /* US File 1 takes the answer only on screen 13, and moves its step on */
    if (gNetFront[0] != 6 && gNetFront[0] == 0xD) {
        gNetFrontStep3[0]++;
#else
    if (gNetFront[0] != 6) {
#endif
        memset(gRoomMembers, 0, US_F1(0xEC0, 0xEA0));
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)gNetFront + i * US_F1(0x3B0, 0x3A8);

                cnLBS_Get_RoomMemberList(i, r + BY_GAME(F1_US(0x2C24, 0x2E34), F2_WEST(0x2E6C, 0x309C)),
                        r + BY_GAME(F1_US(0x2C2C, 0x2E44), F2_WEST(0x2E74, 0x30AC)),
                        r + BY_GAME(F1_US(0x2C40, 0x2E58), F2_WEST(0x2E88, 0x30C0)));
            }
        }
    }
}

/* Both games. */
void RoomMembers_TakeAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
#ifdef VERSION_F1_US    /* US File 1 takes the answer only on screen 13, and moves its step on */
    if (gNetFront[0] != 6 && gNetFront[0] == 0xD) {
        s32 n;

        gNetFrontStep3[0]++;
        n = gLobbyFloor[0];
#else
    if (gNetFront[0] != 6) {
        s32 n = gLobbyFloor[0];
#endif

        if (res.val == 0) {
            Lobby_ReadRoomJoinedUsers(n, (u8 *)&PlazaInfo[n - 1].unk2);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

/* Both games. */
void MatchEntry_TakeJoinAnswer(NET_RES(res)) {
    NET_RES_TAKE(res)
    if (res.val == 0) {
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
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
void init_sprite_layout(u8 *w, s32 n);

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
void init_char_carousel(NetSlideWork *w);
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
void advance_char_carousel(NetSwingWork *w);

/* File 1 only. */
void restore_char_carousel(NetSlotWork *w);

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
void func_005D3E30(NetGlowPic *p, s32 n);

/* File 1 only. */
void func_005D4060(u8 *w);

extern u8 *D_003065FC[];
void load_demo_common_textures(void *);

extern s16 D_005ED2E0[2][5];        /* the five labels' places: for one costume and for more */
extern UiDef D_005ECF38[];
extern s16 D_005ECDB0[5][3];        /* the labels' x, y and size */
extern char *D_005ECD10[];          /* the labels, five for each character */
extern char *D_005ECD00[];          /* the costume names */
extern s16 D_0023B8E8[2];           /* where the costume name goes */
void NetSelect_DrawPictures(void *s, UiElem *e, s32 n);
void set_active_font_draw_order(s32 order);
void set_active_font_palette_index(s32 index);
void set_font_square_size(s32 size);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);

/* The same code as DEMO.BIN's character select drawing (title.c), without the extra characters: the carousel, the
   picked character's labels with their shadows, the frame, and the costume name when there is more than one.
   File 1 only. */
void CharSelect_Draw(NetCharDraw *s);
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

/* File 1 only. */
void DemoWork_Setup(s32 v) {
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
    s8 unk16;                       /* 0x16: DemoWork_StepPictures's step */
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
void DemoWork_StepPictures(NetBootWork *);
s32 func_0034B080(u8);
void func_0034ABF0(s32);
void Movie_EndAndLoadFont(void);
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
            DemoWork_StepPictures(w);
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
            Movie_EndAndLoadFont();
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
void DemoWork_StepPictures(NetBootWork *w) {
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
/* The browser page's account fields (gBrowserState). */
typedef struct {
    u8 unk0[0x55D];
    char id[0x11];                  /* 0x55D */
    char pass[0x11];                /* 0x56E */
    char newId[0x11];               /* 0x57F */
    char newPass[0x11];             /* 0x590 */
    char name[0x11];                /* 0x5A1 */
    char word[0x11];                /* 0x5B2 */
} NetAccountPage;
extern u8 *gBrowserState;
extern const char D_005FEBF8[];
char *strcpy(char *, const char *);
#define ACCOUNT ((NetAccountPage *)gBrowserState)

/* Sets up the new account fields from the typed ones for the page chosen (unk68E7A); page 0x52 clears them all.
   Both games. */
void BsMcSetupIDPW(void) {
    switch (gBrowserWork->unk68E7A) {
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
s32 SaveNetFileBr(void);
void Dialog_ResetBoxState(void);

/* Writes the changed account into the save file (at 0x960 and 0x96B), keeping the old fields to put back if the
   save (SaveNetFileBr) fails.
   Both games. */
void Account_SaveChanged(void) {
    u8 *file = CNFile;

    switch (gBrowserWork->unk68E7B) {
    case 0:
        gBrowserWork->unk68E7B++;
        break;
    case 1:
        gBrowserWork->unk68E7B++;
        break;
    case 2:
        gBrowserWork->unk68E7B++;
        break;
    case 3:
        memcpy(D_006BF0D0, file + 0x960, 0xB);
        memcpy(D_006BF0C0, file + 0x96B, 9);
        BsMcSetupIDPW();
        memcpy(file + 0x960, gBrowserState + 0x57F, 0xB);
        memcpy(file + 0x96B, gBrowserState + 0x590, 9);
        gBrowserWork->unk68E7B++;
        break;
    case 4:
        switch (SaveNetFileBr()) {
        case 0:
            break;
        case 1:
            gBrowserWork->unk68E7B++;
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
        gBrowserWork->unk68E7B++;
        break;
    case 0x65:
        Dialog_ResetBoxState();
        break;
    }
}

/* Both games. */
void func_005D5B30(u8 v) {
    gBrowserWork->dlgBoxKind = 4;
    gBrowserWork->unk68E87 = v;
}

extern u8 D_006BF0E0[];
extern u8 tmp_friend_data[];
s32 FriendList_PutName(u8 *, u8 *, u8 *);
void FriendList_CountName(u8 *, u8 *);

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

        if (FriendList_PutName(tmp_friend_data, e, key) != -1) {
#else

        if (FriendList_PutName(tmp_friend_data, e, e + NET_ID_LEN) != -1) {
#endif
            found = 1;
#ifdef VERSION_F1_US
            FriendList_CountName(tmp_friend_data, key);
#else
            FriendList_CountName(tmp_friend_data, e);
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

        if (FriendList_PutName(tmp_friend_data, e, key) != -1) {
#else

        if (FriendList_PutName(tmp_friend_data, e, e + NET_ID_LEN) != -1) {
#endif
#ifdef VERSION_F1_US
            FriendList_CountName(tmp_friend_data, key);
#else
            FriendList_CountName(tmp_friend_data, e);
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
s32 SaveNetFile_ForLobby(void);

/* A friend list row (0x30 bytes). */
typedef struct { char name[NET_ID_LEN]; char comment[0x10]; s32 unk18; u8 unk1C[0x14]; } NetFriend;
typedef struct { s8 step; u8 unk1[4]; s8 count; } NetFriendStep;
extern char D_008B9120[];
#if defined(VERSION_F1_US) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
/* Western lobby work keeps this player's match identity 0x10 past LOGIN_ID_COPY. */
extern char gOwnMatchIdentity[];
#define D_008B9120 gOwnMatchIdentity
#endif
s32 MatchPlayer_Get(s8 id, s8 *a, s8 *b, void *name, void *second);
s32 find_first_name_row(void *, u8, char *);
int strcmp(const char *, const char *);
void *strncpy(void *dst, const void *src, u32 n);

/* Takes in the four players of the match: their comment into the friend list (counting the meeting), or, for a new
   one that MatchPlayer_Get allows, a row of the new-friend list D_006BF0E0.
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
        add = MatchPlayer_Get(i, &a, &b, name, comment);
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
#if defined(VERSION_F1_US) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
#undef D_008B9120
#endif

/* Waits for SaveNetFile_ForLobby and closes the window as it answered; 1 once done.
   Both games. */
s32 presence_list_net_tick(s32 unused, s8 *state) {
    s32 result;

    switch (state[1]) {
    case 0:
        copy_temp_friends_to_cnfile();
        state[1]++;
        break;
    case 1:
        result = SaveNetFile_ForLobby();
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

void Cnet_GetLobbyCount();
extern s8 gLobbyCount[];
extern u8 gLobbyList[];
void Cnet_GetLobbyStatusAt(u16, u8 *);
void Lobby_ReadLobbyJoinedUsers(u16, u8 *);
void Lobby_CopyExplanation(u16, u8 *);
/* The lobby list's reply: asks for each lobby's status, name and explanation, or shows the server's message.
   File 1 only. */
void func_005D29E0(NET_RES(res)) {
    NET_RES_TAKE(res)
    s32 i;
    u8 *lobby;

    if (gNetFront[0] != 6 && gNetFrontAwaitedRequest[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            Cnet_GetLobbyCount(gLobbyCount);
#ifdef VERSION_F1_US
            if (*(u16 *)gLobbyCount == 0) {
                gNetFrontAwaitedRequest[0] = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
                reset_to_frontend_mode_11(gNetFront);
                return;
            }
#endif
            for (i = 0; i < *(u16 *)gLobbyCount; i++) {
                lobby = gLobbyList + i * 0x15C;
                *(u16 *)lobby = i + 1;
                Cnet_GetLobbyStatusAt(i + 1, lobby + 0xE);
                Lobby_ReadLobbyJoinedUsers(i + 1, lobby + 2);
                Lobby_CopyExplanation(i + 1, lobby + 0x59);
            }
            gNetFrontAwaitedRequest[0] = 0;
            gNetFrontStep3[0] = 0;
            gNetFrontStep2[0]++;
        } else {
            gNetFrontAwaitedRequest[0] = 0;
#ifdef VERSION_F1_US
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11(gNetFront);
#else
            cnLBS_Get_ServerMessage(gNetFrontServerMessage);
#endif
        }
    }
}

void Loading_DrawPicture(void);
void start_request_timeout(void);
void Lbs_RefreshLobbyList();
void Movie_EndAndLoadFont(void);
void clear_overlay_callback_pool(void);
void clear_lobby_avatar_slots(void);
void fade_screen_in(s32, s32);
void wait_request_or_leave();
s32 read_profile_record_byte_two_when_valid(s32);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_LobbyEntry();
int cnLBS_Read_RoomAllocation();
void PlazaList_OnResult();
/* The lobby list screen: asks for the lobbies, waits, then enters the chosen one.
   File 1 only. */
void request_dir2_then_join_option(s8 *w) {
    Loading_DrawPicture();
    w[0x44A] = 1;
    switch (w[0xF]) {
    case 0:
        start_request_timeout();
        w[0x42B] = 7;
        Lbs_RefreshLobbyList(0, 0xB, func_005D29E0);
        w[0xF]++;
        Movie_EndAndLoadFont();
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
        cnLBS_Read_RoomAllocation(0, 0xB7, PlazaList_OnResult);
        break;
    case 2:
        wait_request_or_leave();
        break;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

/* Clears the new password. */
const char D_005FEBF8[] = "";
