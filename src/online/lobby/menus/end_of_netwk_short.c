/* BOTH GAMES | online > lobby > menus > end_of_netwk_short.c */
/* NETWK.BIN: short functions at the end of the overlay. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

extern s8 D_0062E230[];
extern s8 D_0062E240[];
extern u8 D_0062E65B[];
int stop_three_stream_channels();
int load_font_and_start_text_list();
int free_channel_slots_4200_and_flush();

void enter_auto_frontend_mode13(void);
void request_modal_close_by_id_or_all_marker(s32);
void reset_to_frontend_mode_11();

extern s8 D_0062E230[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062DCBC[], D_0062DCC0[];
extern NetPlazaInfo PlazaInfo[];
void func_00542840(u8 *);
void *memset(void *, int, unsigned int);

extern s16 D_0062E23C[];
extern s8 D_0062E238[];
extern u8 D_00306645[], D_005FFF42[];
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_00822A30(void *);
void cnLBS_Send_UserMiniData();
void func_005D2E90(NetResult);
s32 cnLbc_CheckInFloorOrder(s32);
void cnLBS_RoomEntry();
void func_005D2F00(NetResult);
void Room_RequestLists(void);
void func_0055B020(void (*)(NetResult));
void func_005D2F90(NetResult);
s32 cnLBS_Read_RoomAllocation();
void func_005D2D10(NetResult);

/* Step 2 of the quick entry (screen 13): sends our short record, enters the chosen room (up to 0x708 frames for the
   answer in unk979), asks for func_0055B020's answer and reads the plaza list again. */
void func_005D1AE0(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetMiniData *d;

    switch (w->unk10) {
    case 0:
        timeout_counter_reset();
        w->unk42B = 0xC;
        d = (NetMiniData *)(b + 0x19F8);
        memset(d, 0, sizeof(NetMiniData));
        func_00822A30(d);
        d->id = D_0062E23C[0];
        d->sub = D_0062E238[0];
        d->kind = 0;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), func_005D2E90);
        w->unk10++;
        w->unk456 = 0;
        break;
    case 1:
    case 3:
    case 6:
    case 8:
        timeout_counter_tick();
        break;
    case 2:
        timeout_counter_reset();
        w->unk42B = 0x10;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, func_005D2F00);
        w->unk10++;
        w->unk974 = 0x708;
        break;
    case 4:
        w->unk974--;
        if (!w->unk979) {
            Room_RequestLists();
        } else if (w->unk979 == 1) {
            w->unk10++;
        } else if (w->unk974 <= 0) {
            w->unk10++;
        }
        break;
    case 5:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 0x13;
        func_0055B020(func_005D2F90);
        break;
    case 7:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2D10);
        break;
    }
}

void ui_sound_play_a(s32, s32);
void clear_overlay_callback_pool(void);
void clear_lobby_avatar_slots(void);
void create_predefined_modal_text_callback(s32);
s32 ui_sound_is_idle(void);
s32 input_pressed(s32);
void request_modal_close_by_id_or_all_marker(s32);

/* Waits for the message's sound, then up to 0x708 frames or a button, and returns to screen 11. */
#ifdef VERSION_F2
/* File 2 does not wait for the message sounds. */
void SoftKeyboard_exit(void);
void func_005D20C0(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        SoftKeyboard_exit();
        create_predefined_modal_text_callback(-0x52);
        w->unk10++;
        break;
    case 1:
        w->unk10++;
        w->unk16 = 8;
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unk10++;
            w->unk16 = 0x708;
        }
        break;
    case 3:
        if (--w->unk16 < 0 || input_pressed(0x30) != 0) {
            w->unk10++;
        }
        break;
    case 4:
        request_modal_close_by_id_or_all_marker(0x4C);
        reset_to_frontend_mode_11((NetFrontWork *)D_0062E230);
        break;
    }
}
#else
void func_005D20C0(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        ui_sound_play_a(0, 0xA);
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        create_predefined_modal_text_callback(-0x52);
        w->unk10++;
        break;
    case 1:
        if (ui_sound_is_idle() != 0) {
            w->unk10++;
            w->unk16 = 8;
        }
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unk10++;
            w->unk16 = 0x708;
        }
        break;
    case 3:
        if (--w->unk16 < 0 || input_pressed(0x30) != 0) {
            w->unk10++;
        }
        break;
    case 4:
        if (ui_sound_is_idle() != 0) {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11((NetFrontWork *)D_0062E230);
        }
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* 6 words: the floor index sits in v1, the original holds it in a0 and the entry size in v1 */
/* One song of the lobby's table, as far as its id. */
typedef struct { s32 id; u8 unk4[20]; } NetSong;
extern NetSong D_005DB040[];
extern u8 D_0030659C[];
extern NetPlazaInfo PlazaInfo[];
s32 cnLbc_CheckInFloorOrder(s32);
void ui_sound_play_a(s32, s32);
void ui_sound_play_b(s32, s32);
void configure_stream_channel_level_ramp(s32, s32, s32);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void func_0055FA80(s32, void (*)(NetResult));
void func_005D33E0(NetResult);
void func_00549200(s32);
void create_overlay_draw_item_26(s32);
void start_ADXT_archive_member(s32, s32, s32);
void activate_lobby_avatar_slot(s32, s32, s32);
void create_avatar_event_debounce_cb(void);
#define PLAYER_ID(i) (((NetMiniData *)((NetListedView *)w)->rec[i].info)->id)
/* The match-start steps (unk10): fades out, asks the server, plays the floor's music and speaks the lines of the
   other players, then ours, and arms the countdown (unk95C) when waiting. */
#pragma push
#pragma optimization_level 4
void func_005D22C0(NetFrontWork *w) {
    s32 i;
    u16 *count;
    s32 floor;

    switch (w->unk10) {
    case 0:
        ui_sound_play_b(0, 1);
        configure_stream_channel_level_ramp(0, 0, 0x10);
        w->unk16 = 0x10;
        w->unk10++;
        w->unk49C = 0;
        /* fallthrough */
    case 1:
        if (--w->unk16 < 0) {
            w->unk16 = 0;
            w->unk10++;
        }
        break;
    case 2:
        timeout_counter_reset();
        w->unk42B = 0x16;
        func_0055FA80(1, func_005D33E0);
        w->unk10++;
        break;
    case 3:
        timeout_counter_tick();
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
        w->unk10++;
        w->unk16 = 0x3C;
        create_avatar_event_debounce_cb();
        /* fallthrough */
    case 5:
        if (--w->unk16 < 0) {
            ui_sound_play_a(0, 0x10);
            floor = cnLbc_CheckInFloorOrder(2) - 1;
            for (i = 0; i < PlazaInfo[floor].unk2; i++) {
                if (w->unkC == PLAYER_ID(i)) {
                    activate_lobby_avatar_slot(0, PLAYER_ID(i), 1);
                    break;
                }
            }
            w->unk10++;
            w->unk16 = 0xB4;
        }
        break;
    case 6:
        if (w->unk94E != 0) {
            w->unk95C = (D_0030659C[0] != 0 ? 0x708 : 0xE10) * 2;
            w->unkF++;
        } else {
            w->unkF++;
        }
        w->unk10 = 0;
        w->unk456 = 1;
        break;
    case 7:
        break;
    }
}
#pragma pop
#endif

void init_auto_frontend_mode13(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 0xD;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}

void enter_auto_frontend_mode13(void) {
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E230[0] = 0xD;
    D_0062E23E[0] = 1;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCC0[0] = 0;
    memset(PlazaInfo, 0, 0x28C8);
}

void clear_task_busy_flag(u8 *);
void SoftKeyboard_exit(void);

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
        w[0x49C] = 1;
    }
    func_00542840((u8 *)w);
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = -1;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[0x459] = 2;
}

void func_005D2AF0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == 5) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            enter_auto_frontend_mode13();
        } else {
            request_modal_close_by_id_or_all_marker(0x4C);
            reset_to_frontend_mode_11(D_0062E230);
        }
    }
}

extern s8 D_0062E230[], D_0062E23F[], D_0062E240[];
extern u8 D_0062E65B[];
extern s32 D_0062EBA0[];
extern u8 D_0062E7F8[], D_0062DCC2[];
void cnLBS_Get_AllocationProgressCount(s32 *);
void func_0055A630(u16 *);
void cnLBS_Read_PlazaName(u16, u8 *);
void func_0055A700(u16, u8 *);
void func_0055A980(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_LobbyStatus(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As consume_room_browse_results, for the plaza list shown with a wait: done or failed, it goes on to the next screen step
   (D_0062E23F) with D_0062EBA0 at 0x708. */
void func_005D2B60(NetResult res) {
    s8 sub = res.unk1[0];

    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(8, 9)) {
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
                func_0055A700(i + 1, (u8 *)&p->unk2);
                func_0055A980(i + 1, p->unk18);
                cnLBS_Get_RoomJoinInfo(i + 1, &p->unk4, &p->unk6, &p->unk8, &p->unkA, &p->unkC);
                cnLBS_Get_LobbyStatus(i + 1, &p->unkF);
                cnLBS_Get_RoomProperty(i + 1, &p->unk14);
            }
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
        } else {
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

extern s8 D_0062E230[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062E65B[];
extern s32 D_0062EBA0[];
extern u8 D_0062E7F8[], D_0062DCC2[];
void cnLBS_Get_AllocationProgressCount(s32 *);
void func_0055A630(u16 *);
void cnLBS_Read_PlazaName(u16, u8 *);
void func_0055A700(u16, u8 *);
void func_0055A980(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_LobbyStatus(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);

/* As func_005D2B60, reading less of each plaza's entry, and clearing D_0062E241 too. */
void func_005D2D10(NetResult res) {
    s8 sub = res.unk1[0];

    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(8, 9)) {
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
                func_0055A700(i + 1, counts);
#endif
                cnLBS_Read_PlazaName(i + 1, &p->unkE);
                cnLBS_Get_LobbyStatus(i + 1, &p->unkF);
                cnLBS_Get_RoomProperty(i + 1, &p->unk14);
#ifdef VERSION_F2
                func_0055A700(i + 1, counts);
#endif
            }
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
        } else {
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_005D2E90(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0xC, 0xD)) {
        if (res.val == 0 || res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        }
    }
}

extern s8 D_0062E241[];
extern u8 D_0062E7F8[];
void cnLBS_Get_ServerMessage(void *);

void func_005D2F00(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x10, 0x11)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E241[0] = 0;
            D_0062E240[0] = 5;
        }
    }
}

extern s8 D_0062EBA9[];
void enter_screen_mode(s32);

void func_005D2F90(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x13, 0x14)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E241[0] = 0;
            D_0062E240[0] = 7;
            D_0062EBA9[0] = -1;
        } else {
            enter_screen_mode(4);
        }
    }
}

extern s8 D_0062E23F[];
extern u8 D_0062EB7E[];
extern s32 D_0062EBA0[];

void func_005D3010(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(9, 10)) {
        if (res.val == 0) {
            D_0062E65B[0] = 0;
            D_0062EB7E[0] = 1;
            D_0062E240[0]++;
        } else if (res.val == -1) {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
            D_0062E240[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E241[0] = 0;
        }
    }
}

void func_005D30D0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0xA, 0xB)) {
        if (res.val == 0) {
            D_0062E65B[0] = 0;
            D_0062E240[0]++;
        } else if (res.val == -1) {
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 1;
            D_0062EBA0[0] = 0x708;
            D_0062E240[0] = 0;
            D_0062E241[0] = 0;
        }
    }
}

void func_005D3170(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xB)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005D31C0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xD)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

extern u16 D_0062E682[], D_0062E684[];
void cnetGet_Room_LastRecvNumber(u16 *);
void cnLBS_Get_MatchEntryJoinUser(u16, u16 *, u16 *);

extern u8 D_0062DCC0[];
typedef struct { u16 unk0; u8 unk2[0x15A]; } NetPlazaMark;
extern NetPlazaMark D_006294A6[];
void func_0055A700(u16, u8 *);

extern u8 D_00630BD4[];
typedef struct { u8 unk0[0x2C24]; u8 unk2C24[8]; u8 unk2C2C[0x14]; u8 unk2C40[0x3A8 - 0x1C]; } NetFrontRoom;
void func_0055BA20(u16, u8 *, u8 *, u8 *);

void func_005D3210(NetResult res) {
    s32 i;

    if (D_0062E230[0] != 6) {
        memset(D_00630BD4, 0, 0xEA0);
        if (res.val == 0) {
            for (i = 0; i < 4; i++) {
                u8 *r = (u8 *)D_0062E230 + i * 0x3A8;

                func_0055BA20(i, r + BY_GAME(0x2C24, 0x2E6C), r + BY_GAME(0x2C2C, 0x2E74), r + BY_GAME(0x2C40, 0x2E88));
            }
        }
    }
}

void func_005D32A0(NetResult res) {
    if (D_0062E230[0] != 6) {
        s32 n = D_0062DCC0[0];

        if (res.val == 0) {
            func_0055A700(n, (u8 *)&PlazaInfo[n - 1].unk2);
        } else {
            D_006294A6[n].unk0 = 0;
        }
    }
}

void func_005D3380(NetResult res) {
    if (res.val == 0) {
        cnetGet_Room_LastRecvNumber((u16 *)((u8 *)&res + 6));
        cnLBS_Get_MatchEntryJoinUser(res.unk6, D_0062E682, D_0062E684);
    } else {
        D_0062E682[0] = 0;
        D_0062E684[0] = 0;
    }
}

void func_005D33E0(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x16, 0x17)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E240[0]++;
        } else {
            D_0062E240[0] = 0;
            D_0062E23F[0] = 3;
        }
    }
}

void func_005D3450(NetResult res) {
    if (D_0062E230[0] != 6 && D_0062E65B[0] == BY_GAME(0x18, 0x19)) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062E241[0] = 0;
            D_0062E240[0]++;
        } else {
            enter_screen_mode(4);
        }
    }
}

void release_char_selection_assets(void) {
    stop_three_stream_channels();
    free_channel_slots_4200_and_flush(0x1B);
    load_font_and_start_text_list(7);
}

void publish_combined_render_mode(s32 a, s32 b);
void initialize_render_state_if_flag_clear(void);
void admit_texture_palette_residency(s32 n, s32 *handles);
typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;
s32 emit_textured_sprite_from_desc(Sprite2D *s);
void flSetRenderState(s32 cmd, u32 arg);

typedef struct { u8 pad0[0xBE]; s16 unkBE; u8 unkC0; } ObRowView;

extern u8 D_002F88B8[];
typedef struct { s16 x; s16 y; } NetSlotPos;
extern NetSlotPos D_005ED2C0[];
/* The eight room slots: which one is first and their drawing order. */
typedef struct { u8 unk0[4]; s32 first; u8 unk8[0x22A4 - 8]; s32 order[8]; } NetSlotWork;

extern s16 D_005ED2C2[], D_005ED2C8[], D_005ED2CA[];
/* Sets the mark's shown flag (w + 2) and place (w + 0x3C) for row n; rows 23 and 24 only set its size. */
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
   one going round the end also crosses its own width and the screen's 640. */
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

extern f32 D_00239E18;
f32 func_00191B60(f32);
/* One frame of the carousel's slide: moves each room by its speed times the sine of its swing, wrapping the end one
   round the screen, and stops each at its new place. */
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
        *from += *speed * func_00191B60(D_00239E18 * (u32)*(u16 *)&w->angle[i] / 65536.0f);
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
extern f32 D_00239E18;
f32 func_00191B60(f32);

/* Pictures 0x17 and 0x18 glow in a sine: up to full, held for 16 frames, down to nothing, and again. */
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
            p->alpha = 255.0f * func_00191B60(D_00239E18 * (u32)*(u16 *)&p->angle / 65536.0f);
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
            p->alpha = 255.0f * func_00191B60(D_00239E18 * (u32)*(u16 *)&p->angle / 65536.0f);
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
    s8 unk16;                       /* 0x16 */
    u8 unk17[0x1CC - 0x17];
    s16 frames;                     /* 0x1CC */
    u8 unk1CE[0x214 - 0x1CE];
    s32 unk214;                     /* 0x214: set to skip the menu */
} NetBootWork;
extern u8 D_002F88B3[];
void func_005D4C70(NetBootWork *);
s32 func_0034B080(u8);
void func_0034ABF0(s32);
void func_0034AAE0(void);
void func_001BA7A0(s32);
void release_common_ui_keys_1_to_6(void);
void cancel_profile_fade_clear_fullscreen(void);
static inline void StartFadeOut(NetBootWork *w) {
    w->step++;
    w->frames = 0;
    func_0034ABF0(func_0034B080(D_002F88B3[0]));
    func_001BA7A0(0xA);
}

/* A screen's steps: waits for its menu (unless skipped) to choose 5, plays out for 0x78 frames and returns 1. */
s32 func_005D4A70(void) {
    NetBootWork *w = (NetBootWork *)D_003065FC[0];

    switch (w->step) {
    case 0:
        if (w->unk214 == 0) {
            func_005D4C70(w);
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
            func_001BA7A0(9);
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
        cancel_profile_fade_clear_fullscreen();
        return 1;
    }
    return 0;
}

/* The same code as func_005415E0, other symbols. */
void func_005D4BD0(s32 tex, Sprite2D *s) {
    if (tex != 0) {
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(s);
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

/* Sets up the new account fields from the typed ones for the page chosen (unk68E7A); page 0x52 clears them all. */
void func_005D57A0(void) {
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

extern u8 D_0035E270[];
extern u8 D_006BF0C0[], D_006BF0D0[];
void *memcpy(void *, const void *, unsigned int);
void func_005D57A0(void);
s32 func_00595B30(void);
void Dialog_ResetBoxState(void);

/* Writes the changed account into the save file (at 0x960 and 0x96B), keeping the old fields to put back if the
   save (func_00595B30) fails. */
void func_005D5960(void) {
    u8 *file = D_0035E270;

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
        func_005D57A0();
        memcpy(file + 0x960, D_0023C090 + 0x57F, 0xB);
        memcpy(file + 0x96B, D_0023C090 + 0x590, 9);
        D_0023C08C->unk68E7B++;
        break;
    case 4:
        switch (func_00595B30()) {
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

void func_005D5B30(u8 v) {
    D_0023C08C->unk68E85 = 4;
    D_0023C08C->unk68E87 = v;
}

extern u8 D_006BF0E0[];
extern u8 tmp_friend_data[];
s32 func_005AB210(u8 *, u8 *, u8 *);
void func_005AB2F0(u8 *, u8 *);

#ifdef VERSION_F2
void FriendTimers_Fill(void);
s32 upsert_pending_contact_rows(u8 *w, s8 *s) {
    s32 i;
    s32 found = 0;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &D_006BF0E0[i * 0x30];

        if (func_005AB210(tmp_friend_data, e, e + 8) != -1) {
            found = 1;
            func_005AB2F0(tmp_friend_data, e);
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
s32 upsert_pending_contact_rows(u8 *w, s8 *s) {
    s32 i;

    for (i = 0; i < s[5]; i++) {
        u8 *e = &D_006BF0E0[i * 0x30];

        if (func_005AB210(tmp_friend_data, e, e + 8) != -1) {
            func_005AB2F0(tmp_friend_data, e);
        }
    }
    s[0]++;
    return 0;
}
#endif

void func_00542E30(void);
void func_00542E50(void);
void func_00542E70(void);
s32 func_00595450(void);

/* A friend list row (0x30 bytes). */
typedef struct { char name[8]; char comment[0x10]; s32 unk18; u8 unk1C[0x14]; } NetFriend;
typedef struct { s8 step; u8 unk1[4]; s8 count; } NetFriendStep;
extern char D_008B9120[];
s32 func_00824140(s8, s8 *, s8 *, char *, char *);
s32 find_first_name_row(void *, u8, char *);
int strcmp(const char *, const char *);
char *strncpy(char *, const char *, int);

/* Takes in the four players of the match: their comment into the friend list (counting the meeting), or, for a new
   one that func_00824140 allows, a row of the new-friend list D_006BF0E0. */
s32 collect_contact_identities(void *front, NetFriendStep *s) {
    s8 a;
    s8 b;
    char name[0x1E];
    char comment[0x20];
    s32 i;
    s32 n;
    s32 add;

    func_00542E70();
    s->count = 0;
    for (i = 0; i < 4; i++) {
        add = func_00824140(i, &a, &b, name, comment);
        if (name[0] != 0 && strcmp(D_008B9120, name) != 0) {
            n = find_first_name_row(tmp_friend_data, 0x32, name);
            if (n != -1) {
                NetFriend *f = &((NetFriend *)tmp_friend_data)[n];
                s32 *met;

                strncpy(f->comment, comment, 0x10);
                met = &f->unk18;
                if (*met != -1) {
                    (*met)++;
                }
            } else if (add != 0) {
                strncpy(((NetFriend *)D_006BF0E0)[s->count].name, name, 8);
                strncpy(((NetFriend *)D_006BF0E0)[s->count].comment, comment, 0x10);
                ((NetFriend *)D_006BF0E0)[s->count].unk18 = 0;
                s->count++;
            }
        }
    }
    s->step++;
    return 0;
}

/* Waits for func_00595450 and closes the window as it answered; 1 once done. */
s32 presence_list_net_tick(s32 unused, s8 *state) {
    s32 result;

    switch (state[1]) {
    case 0:
        func_00542E30();
        state[1]++;
        break;
    case 1:
        result = func_00595450();
        if (result != 0) {
            state[1]++;
            if (result < 0) {
                func_00542E70();
            } else {
                func_00542E50();
            }
        }
        break;
    case 2:
        return 1;
    }
    return 0;
}

void create_predefined_modal_text_callback(s32);
/* Plays a sound, waits a second, plays another and moves on. */
s32 presence_list_delay_sfx(s32 unused, s8 *state) {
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
void func_0055A090(u16, u8 *);
void func_0055A310(u16, u8 *);
/* The lobby list's reply: asks for each lobby's status, name and explanation, or shows the server's message. */
void func_005D29E0(NetResult res) {
    s32 i;
    u8 *lobby;

    if (D_0062E230[0] != 6 && D_0062E65B[0] == 7 && res.val != 2) {
        if (res.val == 0) {
            func_00559E90(D_0062DCBE);
            for (i = 0; i < *(u16 *)D_0062DCBE; i++) {
                lobby = D_0062BED0 + i * 0x15C;
                *(u16 *)lobby = i + 1;
                func_0055A1D0(i + 1, lobby + 0xE);
                func_0055A090(i + 1, lobby + 2);
                func_0055A310(i + 1, lobby + 0x59);
            }
            D_0062E65B[0] = 0;
            D_0062E240[0] = 0;
            D_0062E23F[0]++;
        } else {
            D_0062E65B[0] = 0;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void draw_status_sprite(void);
void timeout_counter_reset(void);
void func_00559DC0();
void func_0034AAE0(void);
void clear_overlay_callback_pool(void);
void clear_lobby_avatar_slots(void);
void ui_sound_play_a(s32, s32);
void timeout_counter_tick();
s32 read_profile_record_byte_two_when_valid(s32);
s32 cnLbc_CheckInFloorOrder(s32);
int cnLBS_LobbyEntry();
int cnLBS_Read_RoomAllocation();
void func_005D2B60();
/* The lobby list screen: asks for the lobbies, waits, then enters the chosen one. */
void request_dir2_then_join_option(s8 *w) {
    draw_status_sprite();
    w[0x44A] = 1;
    switch (w[0xF]) {
    case 0:
        timeout_counter_reset();
        w[0x42B] = 7;
        func_00559DC0(0, 0xB, func_005D29E0);
        w[0xF]++;
        func_0034AAE0();
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        ui_sound_play_a(0, 1);
        break;
    case 1:
    case 3:
        timeout_counter_tick();
        break;
    case 2:
        D_0062DCBC[0] = read_profile_record_byte_two_when_valid(w[6]);
        timeout_counter_reset();
        w[0x42B] = 5;
        cnLBS_LobbyEntry((u16)cnLbc_CheckInFloorOrder(1), func_005D2AF0);
        w[0xF]++;
        w[0x49C] = 0;
        *(s32 *)(w + 0x970) = 0x708;
        break;
    }
}

/* Opens the plaza list: clears the 30 entries, numbers them and asks the server for them. */
void initialize_thirty_rooms_and_start_browse(s8 *w) {
    s32 i;

    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        w[0x445] = 0;
        w[0x444] = 0;
        w[0x94C] = 0;
        w[0x456] = 0;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        break;
    case 1:
        w[0x10]++;
        memset(PlazaInfo, 0, 0x28C8);
        for (i = 29; i >= 0; i--) {
            PlazaInfo[i].unk0 = i + 1;
        }
        timeout_counter_reset();
        w[0x42B] = 8;
        cnLBS_Read_RoomAllocation(0, 0xB7, func_005D2B60);
        break;
    case 2:
        timeout_counter_tick();
        break;
    }
}
