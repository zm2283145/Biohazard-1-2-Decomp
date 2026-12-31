/* BOTH GAMES | online > lobby > menus > ported_front_end_small.c */
#include "common.h"
#include "capcom/types_4.h"
#include "object.h"
#include "capcom/sk_g.h"
#include "netwk_personal.h"
#include "netwk_front.h"
#include "netwk_f2.h"
#include "model.h"
#include "options.h"
#include "netwk_widget.h"
#include "netwk_cnfwork.h"
#include "netwk_ver.h"
#include "vu0.h"
#include "netwk_ext_decls.h"
#include "netwk_boot_info.h"
#define ROOM_AT(i) ((NetListedView *)(gNetFront + (i) * sizeof(NetRoomRec)))
typedef struct ResultScreen {
    u8 pad0[8];
    u8 unk8;
    s8 unk9;
    u8 padA[2];
    s16 unkC;
    u8 padE[0x42B];
    u8 unk439;
} ResultScreen;
typedef struct SlotMap { u16 from; u8 to; u8 pad[9]; } SlotMap;
extern SlotMap gNpcIdRecords[];
extern u8 D_008B9110[], D_008B9120[];
extern s8 D_008B90AA[], D_008B90AB[];
extern u8 D_008B90A7[];
extern s16 D_008B90A8[];
extern u8 D_003063A0[];
void cnLBS_Set_BattleResult(void *src);


/* An offset in File 1, in File 2, and on File 2's US and PAL discs, where the texts are shorter. */
#define NSW(f1, f2, west) BY_GAME(f1, F2_WEST(f2, west))

typedef struct {
    u8 unk_0x0[0xE];
    s8 unk_0xE;
    s8 step;
    u8 unk_0x10[6];
    s16 timer;                      /* 0x16 */
    s16 unk_0x18;                   /* 0x18 */
    u8 unk_0x1A[BY_GAME(0x456, 0x45A) - 0x1A];
    s8 unk_0x456;                   /* 0x456 / 0x45A */
    u8 unk_0x457[NSW(0x534, 0x548, 0x550) - BY_GAME(0x457, 0x45B)];
    s32 unk_0x534;                  /* 0x534 / 0x548 / 0x550 */
    s32 unk_0x538;                  /* 0x538 / 0x54C / 0x554 */
    u8 unk_0x53C[BY_GAME(F1_US(0x5C8, 0x5D0), F2_WEST(0x5E4, 0x5EC)) - NSW(0x53C, 0x550, 0x558)];
    char screenText[BY_GAME(F1_US(0x4BF0 - 0x5C8, 0x3E2A - 0x5D0), F2_WEST(0x4E38 - 0x5E4, 0x4092 - 0x5EC))]; /* 0x5C8 / 0x5E4 / 0x5EC: the message screen's text */
    u8 level;                       /* 0x4BF0 / 0x4E38 / 0x4092: the top information's level */
    u8 unk_0x4BF1[3];
    char message[BY_GAME(F1_US(0xA578 - 0x4BF4, 0x4F28 - 0x3E2E), F2_WEST(0x66AC - 0x4E3C, 0x5190 - 0x4096))]; /* 0x4BF4 / 0x4E3C / 0x4096: the top information */
    u8 warnLevel;                   /* 0xA578 / 0x66AC / 0x5190: the login warning's level (test_notice_priority) */
    u8 unk_0xA579;
    u16 warnWait;                   /* 0xA57A / 0x66AE / 0x5192: seconds before the warning can be closed */
    char warnText[F2_WEST(0x300, 0xE)]; /* 0xA57C / 0x66B0 / 0x5194: the login warning */
#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
    u8 unk_0xA87C[BY_GAME(0xB57C - 0xA87C, 0x76BC - 0x69B0)];
#endif
    u8 unk_0xB57C[0x31C];           /* 0xB57C / 0x76BC / 0x51A2 */
} NetSessionTextWork;

typedef struct { char id[F2_WEST(8, 0x10)]; char handle[0x14]; u8 prop[0xF0]; } NetLeaver;



typedef struct BattleResultF2 {
    u8 played;                  /* 0x00 */
    s8 unk1;
    s8 unk2;
    u8 unk3;
    s32 time0;                  /* 0x04 */
    u32 time1;                  /* 0x08 */
    u8 kind[3];                 /* 0x0C */
    u8 slot[3];                 /* 0x0F */
    char id[3][F2_WEST(8, 0x10)]; /* 0x12 */
    char handle[3][17];         /* 0x2A / 0x42 */
    char name[16];              /* 0x5D / 0x75 */
    u8 unk6D;
    u8 unk6E;                   /* 0x6E / 0x86: D_0086BDF0 */
    u8 unk6F;                   /* 0x6F / 0x87: D_0086BDF1 */
    u8 pad70[2];
    s16 error;                  /* 0x72 / 0x8A */
    u8 pad74[4];
    s16 sendPeaks[4];           /* 0x78 / 0x90: gMcsPeakQueueSize and the first three of gMcsSendPeaks */
    u8 pad80[4];
} BattleResultF2;

typedef struct {
    s8 *start;      /* 0x0 */
    u32 flags;      /* 0x4 */
    u8 color;       /* 0x8 */
    u8 size;        /* 0x9 */
    u8 lines;       /* 0xA */
    u8 len;         /* 0xB */
} NetTextSeg;
extern NetTextSeg D_0064AD00[];
extern char gPressCircleText[];
#if defined(VERSION_F1_US) || defined(VERSION_F2_US)
extern char gTopInfoPressText[];
#define gPressCircleText gTopInfoPressText
#endif
extern u8 gUpdatePatch[], gUpdatePatchInfo[];   /* the downloaded update patch and its header */

void draw_overlay_pool_and_avatars(void);
void cnLBS_Set_BattleResult(void *src);
s32 split_text_into_segments(void);
void read_markup_tags(NetTextSeg *);
#include "online_connection_decls.h"
#include "online_decls.h"
#include "online_game_session_decls.h"
#include "online_lobby_chat_decls.h"
#include "online_lobby_decls.h"
#include "online_lobby_network_settings_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "shared_types.h"
#include "capcom/lobby_f.h"
#include "cri/string_2.h"
#include "netwk_ext_decls.h"
#include "lobby_lights_and_grid_f1_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "online_front_end_small_externs.h"
#include "capcom/common_9.h"
#include "capcom/cnet_login.h"


/* The start-up's login step: registers the lobby server's notice handlers and the first data the login sends (the
   game's version and the network device's state), then fades in and logs in to the lobby server with the account's
   key and password.
   File 1 JP/US + File 2 only.
   Both games. */
void LobbyLogin_RunStep(NetSessionTextWork *w) {
    s16 vendor = 0;
    s16 product = 0;
    s16 kbReady = 0;
    s16 speed = 0;
    CNET_LOGIN login;
    CNET_FIRSTDATA first;

    switch (w->step) {
    case 0:
        cnLBS_Init_LoginLobbyServer();
        memset(w->unk_0xB57C, 0, sizeof(w->unk_0xB57C));
        memset(&w->warnLevel, 0, F2_WEST(0x1004, 6));
        memset(&w->level, 0, 0x1004);
        cnLBS_Set_CallBackNoticeEvent(1, BY_GAME(ServerMessage_BlockOnScreens, RoomScreen_NoteUpdate));
        cnLBS_Set_CallBackNoticeEvent(2, flag_server_notice_1);
        cnLBS_Set_CallBackNoticeEvent(5, BY_GAME(Chat_FetchMessage, Chat_ShowPushedLine));
        cnLBS_Set_CallBackNoticeEvent(3, BY_GAME(func_0054DA20, func_0054CAC0));
        cnLBS_Set_CallBackNoticeEvent(4, capture_session_text_notice);
        cnLBS_Set_CallBackNoticeEvent(6, mark_mode_five_session_notice_state_one);
        cnLBS_Set_CallBackNoticeEvent(7, mark_mode5_notice_state2);
        cnLBS_Set_CallBackNoticeEvent(8, flag_server_notice_2);
        cnLBS_Set_CallBackNoticeEvent(0xF, BY_GAME(store_plaza_joined_users, PlazaRecord_ReadPlayerCount));
        cnLBS_Set_CallBackNoticeEvent(0x15, BY_GAME(store_lobby_joined_users, LobbyRecord_ReadPlayerCount));
        cnLBS_Set_CallBackNoticeEvent(0x14, BY_GAME(store_lobby_joined_users, LobbyRecord_ReadPlayerCount));
        cnLBS_Set_CallBackNoticeEvent(0x18, BY_GAME(store_room_name, RoomRecord_ReadName));
        cnLBS_Set_CallBackNoticeEvent(0x1A, BY_GAME(CallBack_Event_RoomStatus, RoomRecord_ReadStatus));
        cnLBS_Set_CallBackNoticeEvent(0x19, BY_GAME(store_room_joined_users, RoomRecord_ReadPlayerCount));
        cnLBS_Set_CallBackNoticeEvent(0x1D, CallBack_Event_RoomCapacity);
        cnLBS_Set_CallBackNoticeEvent(0x1E, BY_GAME(store_lobby_status, RoomRecord_ReadPasswordInfo));
        cnLBS_Set_CallBackNoticeEvent(0x29, CallBack_Event_RoomProperty);
        cnLBS_Set_CallBackNoticeEvent(9, BY_GAME(empty_registered_session_callback, PlazaScreen_TakeNotice));
        cnLBS_Set_CallBackNoticeEvent(0xA, latch_mode3_event);
        cnLBS_Set_CallBackNoticeEvent(0xB, latch_mode_3_4_13_event);
        cnLBS_Set_CallBackNoticeEvent(0x1F, BY_GAME(Room_TakeJoiner, RoomMembers_TakeJoiner));
        cnLBS_Set_CallBackNoticeEvent(0x20, BY_GAME(Room_RemoveLeaver, RoomMembers_DropLeaver));
        cnLBS_Set_CallBackNoticeEvent(0x21, BY_GAME(MatchEntry_ReadJoin, RoomScreen_ReadJoinCount));
        cnLBS_Set_CallBackNoticeEvent(0x23, BY_GAME(Annex_ReadPlayerCount, copy_lobby_halfword));
        cnLBS_Set_CallBackNoticeEvent(0x24, Room_OtherLeftCallback);
        cnLBS_Set_CallBackNoticeEvent(0x25, RoomMember_Leave);
        cnLBS_Set_CallBackNoticeEvent(0xC, ChatBinary_OnReceive);
#ifdef VERSION_F2
        cnLBS_Set_CallBackNoticeEvent(0x2B, PlazaSettings_TakeChanged);
#endif
        w->step++;
        w->unk_0x534 = 1;
        w->unk_0x538 = 0;
        w->unk_0x456 = 1;
        memset(&first, 0, sizeof(first));
        DeviceGetOptionalStatus(&vendor, &product, &kbReady, &speed);
        first.x00[1] = 1;
        first.x00[2] = BY_GAME(2, 5);
        first.x00[0] = 0;
#ifdef VERSION_F2
        if (D_003065A1[0] != 0) {
            kbReady |= 4;
        }
#endif
        strncpy(first.version, D_002F87F0, 0xA);
        first.state[4] = 0;
        first.state[5] = 0;
        first.state[0] = vendor;
        first.state[1] = product;
        first.state[2] = kbReady;
        first.state[3] = speed;
        first.state[6] = 0;
        first.state[7] = 0;
        cnLBS_Set_LoginFirstData(&first);
#ifdef VERSION_F2
        BattleResult_RecordF2(w);
#if defined(NETFRONT_REGIONAL)
        Lb_mix_init_member();
#endif
#else
        record_battle_result(w);
        Movie_PlaySmallLoop();
        start_music_if_idle(0x3D);
#endif
        break;
    case 1:
        clear_overlay_callback_pool();
        create_predefined_modal_text_callback(0x51);
        fade_screen_in(0, 0xA);
        enable_special_black_overlay_pass();
        w->step++;
        break;
    case 2:
        if (is_fade_idle() != 0) {
            memset(&login, 0, sizeof(login));
            w->step++;
            start_request_timeout();
            login.x00[0] = 1;
            login.patch_buf = (s32)BY_GAME(gUpdatePatch, D_00672AB0);
            login.x00[1] = 0;
            strncpy(login.key, D_008B5BC1, 0xA);
            strncpy(login.pass, gAccountTexts, 0x10);
            cnLBS_LoginLobbyServer(login, CallBack_Event_Login);
        }
        break;
    case 3:
        wait_request_or_leave();
        break;
    }
}

/* The start-up's login warning step: shows the server's warning message when its level calls for it (after the
   seconds it asks to wait, until the confirm button), else hands it to the message screen, then tells the server it
   was seen.
   File 1 JP/US + File 2 only.
   Both games. */
void LoginWarning_RunStep(NetSessionTextWork *w) {
    switch (w->step) {
    case 0:
        if (test_notice_priority(w->warnLevel) == 0) {
            w->step = 7;
            start_request_timeout();
            cnLBS_Answer_LoginWarningMessage(0);
        } else {
            w->step++;
            fade_screen_out(0, 0xA);
        }
        break;
    case 1:
        if (is_fade_idle() != 0) {
            w->step++;
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
            fade_screen_in(0, 0xA);
        }
        break;
    case 2:
        if (is_fade_idle() != 0) {
            w->step++;
            w->timer = 0x1E;
        }
        break;
    case 3:
        w->step++;
        if (w->warnLevel != 0) {
            w->unk_0x18 = 0x10;
            create_modal_for_tagged_text(0x14, w->warnText);
        } else {
            memcpy(w->screenText, w->warnText, 0x300);
            enter_screen_mode(5);
        }
        break;
    case 4:
        if (w->warnWait != 0) {
            w->timer--;
            if ((s8)w->timer <= 0) {
                w->timer = 0x1E;
                w->warnWait--;
                if ((s16)w->warnWait < 0) {
                    w->warnWait = 0;
                }
            }
        } else {
            if (input_pressed(US_F1(0x10, 0x20)) != 0) {
                w->step++;
                request_bank12_sound_by_event(1);
            }
            ui_draw_set_color(4);
#ifdef VERSION_F2
            ui_draw_set_size(0x14);
#endif
#ifdef VERSION_F2_PAL
            {
                s32 len = measure_text_width(PalLobby_GetText8(0xD));

                draw_lobby_text(0x140 - len * 10 / 2, 0x160, 2, PalLobby_GetText8(0xD));
            }
#else
            draw_lobby_text(US_F1(0xA0, 0xD2), 0x160, 2, gPressCircleText);
#endif
        }
        break;
    case 5:
        w->step++;
        fade_screen_out(0, 0xA);
        break;
    case 6:
        if (is_fade_idle() != 0) {
            w->step++;
            start_request_timeout();
            cnLBS_Answer_LoginWarningMessage(1);
        }
        break;
    case 7:
        wait_request_or_leave();
        break;
    }
}

/* The start-up's patch step: reads the patch information, fades out, runs the network screens that apply the patch
   until they finish (or fail), then reports the patch done to the server and goes back to the lobby screen.
   File 1 JP/US + File 2 only.
   Both games. */
void LobbyPatch_RunStep(s8 *w) {
    s32 r;

    switch (w[0xF]) {
    case 0:
        w[0xF]++;
        w[BY_GAME(0x456, 0x45A)] = 0;
        cnLBS_Get_PatchInformation(w + BY_GAME(F1_US(0xB898, 0x524C), F2_WEST(0x79D8, 0x54C0)));
        ms_net_patch_set_init();
        fade_screen_out(0, 0xA);
        break;
    case 1:
        if (is_fade_idle() != 0) {
            Movie_EndAndLoadFont();
            clr_set_work();
            clear_frame_callbacks();
            unregister_render_callback(draw_overlay_pool_and_avatars);
            clear_frame_callbacks();
            clear_overlay_callback_pool();
            reset_net_screens(0);
#ifdef VERSION_F2
            NetScreens_LoadTextures(net_common_w.tex, net_common_w.tex2);
#else
            load_net_pictures(&net_common_w.tex[1], net_common_w.tex2);
#endif
            w[0xF]++;
        }
        break;
    case 2:
        r = ms_net_patch_set();
        Net_trans_set(0);
        if (r == 1) {
            w[0xF]++;
            reset_net_screens(0);
            clear_overlay_callback_pool();
            clr_set_work();
            enable_special_black_overlay_pass();
        } else if (r == -1) {
            w[0xF] = 6;
            reset_net_screens(0);
            clear_overlay_callback_pool();
            clr_set_work();
            enable_special_black_overlay_pass();
        }
        break;
    case 3:
        w[0xF]++;
        load_missing_lobby_textures(0, 0, 0);
        clear_frame_callbacks();
        register_unique_render_callback_up(draw_overlay_pool_and_avatars);
        break;
    case 4:
        w[0xF]++;
        w[BY_GAME(0x456, 0x45A)] = 1;
        start_request_timeout();
        cnLBS_Answer_PatchFinish();
        break;
    case 5:
        wait_request_or_leave();
        break;
    case 6:
        w[0xF]++;
        load_missing_lobby_textures(0, 0, 0);
        clear_frame_callbacks();
        register_unique_render_callback_up(draw_overlay_pool_and_avatars);
        break;
    case 7:
        w[BY_GAME(0x456, 0x45A)] = 1;
        enter_screen_mode(1);
        break;
    }
}

/* The start-up's account step: reads the accounts the login server returned (ids, handles and mini data) into the
   configuration list, lets the player choose one (or goes straight to the dictionary step when there is none), and
   logs in to it with this save's play statistics.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountChoice_RunStep(NetFrontWork *w) {
    NetMiniData mini;
    s32 i;
    s32 slot;
    u8 *rec;
    ConfigList *list;

    switch (w->step2) {
    case 0:
        list = &gLoginUsers;
        memset(gLoginUsers.ids, 0, sizeof(gLoginUsers.ids));
        memset(gLoginUsers.names, 0, sizeof(gLoginUsers.names));
        memset(D_0062E124, 0, 0x14);
        gLoginUsers.used = cnetGet_Login_NoOfUserAccount();
        for (i = 0; i < list->used; i++) {
            cnetGet_Login_UserID(i, list->ids[i]);
            cnetGet_Login_UserHandle(i, list->names[i]);
            cnetGet_Login_UserMiniData(i, (char *)list->mini[i]);
        }
        w->step2++;
        if (list->used == 0) {
            w->step = 9;
            w->step2 = 0;
            w->step3 = 0;
        }
        break;
    case 1:
        w->step2++;
        memset(w->unk8D0, 0, sizeof(w->unk8D0));
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        fade_screen_in(0, 0xA);
        break;
    case 2:
        if (is_fade_idle() != 0) {
            w->step2++;
        }
        break;
    case 3:
        switch (dispatch_config_selection_modes((u8 *)w)) {
        case 0:
            break;
        case 1:
            w->step2++;
            break;
        case 2:
            break;
        }
        break;
    case 4:
        fade_screen_out(0, 0xA);
        w->step2++;
        clear_overlay_callback_pool();
        enable_special_black_overlay_pass();
        break;
    case 5:
        if (is_fade_idle() != 0) {
            list = &gLoginUsers;
            w->step2++;
            slot = ((s8 *)w->unk8D0)[BY_GAME(6, 7)];
            rec = list->mini[slot];
            memset(rec, 0, sizeof(NetMiniData));
            build_play_statistics(rec);
            if (gLoginUsers.ids[slot][0] == 0) {
                cnLBS_Send_LoginUserAccount(NULL, list->names[slot], list->mini[slot]);
            } else {
                cnLBS_Send_LoginUserAccount(list->ids[slot], list->names[slot], list->mini[slot]);
            }
            start_request_timeout();
        }
        break;
    case 6:
    case 8:
        wait_request_or_leave();
        break;
    case 7:
        w->step2++;
        start_request_timeout();
        memset(&mini, 0, sizeof(mini));
        build_play_statistics(&mini);
        mini.id = D_008B90A8[0];
        mini.kind = D_008B90AA[0];
        mini.sub = D_008B90A7[0];
        mini.scenario = D_00306645[0];
        w->unkC = mini.id;
        w->unk9 = mini.kind;
        w->unk8 = mini.sub;
        cnLBS_Send_LoginUserAccount(D_008B9120, D_008B9128, &mini);
        break;
    }
}

#ifdef VERSION_F2
/* Takes a player who joins our room (File 1's Room_TakeJoiner): on screen 5 it only tells the joiner 2. On screens
   4 and 0xE, when one of the members already plays the same character (kinds alike and ids the same, or id 0x5B of
   one kind against id 6 of the other), it tells the joiner 1 (refused); otherwise it tells it 0, puts it in the
   first free member place and, on screen 0xE, sends the room's property to the lobby again.
   File 2 only. */
void RoomMembers_TakeJoiner(void) {
    s32 msg[2];
    NetLeaver u;
    struct {
#if !defined(NETFRONT_REGIONAL)
        u8 unused[16];         /* match: the frame keeps 0x10 bytes below the copy */
#endif
        NetMiniData mini;
    } copy;
    s32 i;
    NetListedView *at;
    NetMiniData *p;
#if !defined(NETFRONT_REGIONAL)
    s32 attr;
#endif
    s16 id;
    s16 kind;

    if (gNetFront[0] == 5) {
        cnLBS_Get_RoomLeaveUser(&u);
        if (D_0062EB7E[0] != 0) {
            msg[1] = F2_WEST(2, 1);
            msg[0] = 0;
            LobbyReq_ChatData(&u, msg, 8, 0);
        }
        return;
    }
    if (gNetFront[0] == 4 || gNetFront[0] == 0xE) {
        cnLBS_Get_RoomLeaveUser(&u);
        memcpy(&copy.mini, u.prop, sizeof(copy.mini));
        id = copy.mini.id;
        kind = copy.mini.kind;
        msg[0] = 0;
        for (i = 0; i < 4; i++) {
            if (F2_WEST(ROOM_AT(i)->rec[0].name[0], ROOM_AT(i)->rec[0].unk288[0]) == 0) {
                continue;
            }
            p = (NetMiniData *)ROOM_AT(i)->rec[0].info;
            if (kind != 0) {
                if (p->kind != 0) {
                    if (p->id == id) {
                        goto clash;
                    }
                } else if (id - 1 == 0x5A && p->id == 6) {
                    goto clash;
                }
            } else {
                if (p->kind == 0) {
                    if (p->id == id) {
                        goto clash;
                    }
                } else if (id == 6 && p->id - 1 == 0x5A) {
                    goto clash;
                }
            }
            continue;
        /* match: the four tests jump to one answer, as the original's do */
        clash:
            if (D_0062EB7E[0] != 0) {
                msg[1] = 1;
                LobbyReq_ChatData(&u, msg, 8, 0);
            }
            return;
        }
        if (D_0062EB7E[0] != 0) {
            msg[1] = 0;
            LobbyReq_ChatData(&u, msg, 8, 0);
        }
        for (i = 0; i < 4; i++) {
            at = ROOM_AT(i);
            if (F2_WEST(at->rec[0].name[0], at->rec[0].unk288[0]) == 0) {
                strcpy(at->rec[0].name, u.id);
                strcpy(at->rec[0].unk288, u.handle);
                memcpy(at->rec[0].info, u.prop, 0xF0);
                break;
            }
        }
#if !defined(NETFRONT_REGIONAL)
        attr = 0;
        if (gNetFront[0] == 0xE) {
            if (D_0062EB7E[0] != 0) {
                attr |= D_003065A1[0] == 2 ? 0x20000 : 0x10000;
                cnLBS_Set_RoomProperty(attr, 0);
            }
        }
#endif
    }
}
#endif

#ifdef VERSION_F2
/* File 2's record_battle_result: fills in the record of the match just played and hands it to the lobby client to
   send. The times and the played flag are cleared when the game was started with one of the boot flags 1, 2 or 8 or
   with the online option at 0x25 set.
   match: the screen is taken as a plain pointer and given its type in a local; the boot information is read as
   bytes through a pointer declared last (its flags at 1, the online option at 0x25). With BootInfo's members the
   code is two instructions longer. The state MatchPlayer_GetStateByCode returns is tested as a signed byte (the
   caller narrows it before the test).
   File 2 only. */
void BattleResult_RecordF2(void *arg) {
#if defined(NETFRONT_REGIONAL)
    ResultScreen *w = arg;
    BattleResultF2 r;
    char id[17];
    char handle[17];
    s8 a;
    s8 b;
    s32 n;
    s32 i;
    s32 k;
    s8 base;
    s32 cheated;
    u8 *boot;
#else
    BattleResultF2 r;
    char handle[17];
    char id[9];
    s8 a;
    s8 b;
    s32 i;
    s32 n;
    s32 k;
    s8 base;
    s32 cheated;
    ResultScreen *w = arg;
    u8 *boot = (u8 *)&gBootInfo;
#endif

    memset(&r, 0, sizeof(r));
    r.unk6D = D_008B910C[0];
    memcpy(r.name, D_008B9110, 16);
    get_stored_times(&r.time0, &r.time1);
    r.played = r.time0 != 0;
    r.unk1 = D_008B90A3[0];
#if defined(NETFRONT_REGIONAL)
    boot = (u8 *)&gBootInfo;
#endif
    cheated = 0;
    if (boot[1] & 8) {
        cheated = 1;
    }
    if (boot[1] & 2) {
        cheated = 1;
    }
    if (boot[1] & 1) {
        cheated = 1;
    }
    if (boot[0x25] != 0) {
        cheated = 1;
    }
    if (cheated) {
        r.time0 = 0;
        r.time1 = 0;
        r.played = 0;
    }
    w->unkC = r.unk3 = D_008B90A8[0];
    w->unk9 = D_008B90AA[0];
    if (D_008B90AA[0] != 0) {
        r.unk3 += 8;
    }
    w->unk8 = D_008B90A7[0];
    r.unk2 = D_008B90AB[0] - 1;
    r.unk6E = D_0086BDF0[0];
    r.unk6F = D_0086BDF1[0];
    r.error = get_session_status_code();
    r.sendPeaks[0] = gMcsPeakQueueSize;
    r.sendPeaks[1] = gMcsSendPeaks[0];
    r.sendPeaks[2] = gMcsSendPeaks[1];
    r.sendPeaks[3] = F2_WEST(gMcsSendPeaks[2], *(u16 *)(D_003063A0 + 0x40));
    for (i = 0, n = 0; i < 4; i++) {
        memset(id, 0, F2_WEST(9, 17));
        memset(handle, 0, 17);
        base = 0;
        MatchPlayer_Get(i, &a, &b, id, handle);
        if (F2_WEST(id[0], handle[0]) != 0 && strcmp(F2_WEST(id, handle), (char *)D_008B9120) != 0) {
            r.slot[n] = a;
            if (b != 0) {
                r.slot[n] += 8;
                base = a;
                k = 0;
                while (1) {
                    if (gNpcIdRecords[k].from == 999) {
                        break;
                    }
                    if (base - 1 == gNpcIdRecords[k].from) {
                        a = gNpcIdRecords[k].to;
                        break;
                    }
                    k++;
                }
            }
            if ((s8)MatchPlayer_GetStateByCode(a, base) != 0) {
                r.kind[n] = 1;
            } else {
                r.kind[n] = 2;
            }
            strcpy(r.id[n], id);
            strcpy(r.handle[n], handle);
            n++;
        }
    }
    cnLBS_Set_BattleResult(&r);
    w->unk439 = 0;
    if (gLobbyEntryKind[0] == 3) {
        if (r.time0 == 0) {
            w->unk439 = 0;
        } else if (NetAuxFlag_GetF2() == 0) {
            w->unk439 = 1;
        }
    }
}
#endif


/* IsSjisLead: is Shift-JIS text lead.
   Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free
   segment.
   File 1 JP/US + File 2 only.
   Both games. */
static inline int IsSjisLead(s32 c) {
    u8 b = c;

    return (b >= 0x80 && b < 0xA0) || (b >= 0xE0 && b < 0x100);
}

/* Both games. */
s32 split_text_into_segments(void) {
    NetTextSeg *seg;
    NetTextSeg *last;
    u8 n;
    u8 st;
    s8 ch;

    memset(D_0064AD00, 0, 0x258);
    gNetTextDraw.count = 0;
    seg = D_0064AD00;
    last = D_0064AD00;
    gNetTextDraw.unk22[0] = 0;
    n = 0;
    while (gNetTextDraw.unk22[0] != 4 && gNetTextDraw.unk22[0] != 8 && gNetTextDraw.unk22[0] != 9) {
        for (;;) {
        if (n > 30) {
            gNetTextDraw.end = 1;
            return (s32)seg;
        }
        ch = *gNetTextDraw.text;
        if (!IsSjisLead((s8)*gNetTextDraw.text)) {
            if (ch == 0) {
                gNetTextDraw.end = 1;
                return (s32)seg;
            }
            gNetTextDraw.unk22[0] = 0;
            read_markup_tags(seg);
            st = gNetTextDraw.unk22[0];
            if (st == 0) {
                gNetTextDraw.count += 1;
                if ((s8)*gNetTextDraw.text == 0x5C) {
                    gNetTextDraw.text += 1;
                    seg->flags = 1;
                    n++;
                    last = seg;
                    seg->start = (s8 *)gNetTextDraw.text;
                    seg->len = 1;
                    seg++;
                } else {
                    gNetTextDraw.text += 1;
                    last->len += 1;
                }
            } else if (st == 8 || st == 4 || st == 9) {
                if (gNetTextDraw.end != 2 && st == 8) {
                    gNetTextDraw.end = 1;
                }
                return (s32)seg;
            } else {
                if ((s8)*gNetTextDraw.text == 0x5C) {
                    gNetTextDraw.text += 1;
                    seg->len = 1;
                    gNetTextDraw.count += 1;
                } else {
                    seg->len = 0;
                }
                seg->start = (s8 *)gNetTextDraw.text;
                n++;
                last = seg;
                seg++;
            }
            continue;
        } else {
            if (gNetTextDraw.unk20 == 2) {
                gNetTextDraw.unk20 = 1;
                last = seg;
                seg->flags = 1;
                seg->start = (s8 *)gNetTextDraw.text;
                seg->len = 0;
                seg++;
            }
            gNetTextDraw.text += 2;
            last->len += 2;
            gNetTextDraw.count += 2;
        }
        }
    }
    return (s32)seg;
}
