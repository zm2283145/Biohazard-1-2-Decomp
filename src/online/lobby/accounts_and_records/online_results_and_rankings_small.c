/* BOTH GAMES | online > lobby > accounts and records > online_results_and_rankings_small.c */
/* NETWK.BIN: short functions of the online results and rankings screens. */
#include "common.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#define lpSKey D_0023C050

extern s8 D_0062F1D7[];
extern s32 D_0023C1D0;
extern s32 D_0023C1CC;
typedef struct { s16 a, b, c; } InetRetry; /* retry count and two cleared values */
extern InetRetry D_0023C1F8;
int start_game_from_lobby();
extern s8 D_0023C1F0;
extern s16 D_0023C1EC;
extern s8 D_0023BD3C;
void func_005BDD00(void);
extern s32 D_0023C1E4;
extern s8 D_0062E6C8[];
extern s8 D_0062E6C9[];
extern s8 D_0062E6CA[];
extern s8 D_0062E6CB[];

void *memset(void *, s32, u32);
extern s32 D_003065F4[];
extern void *D_005DDD1C[];
extern s8 D_0062E673[];
extern u8 D_0023C200[8];
void draw_displaylist_loop(void *);
void spawn_menu_widgets_from_table(s32, s32, u8 *, s32);

#define F(T, p, o) (*(T *)((u8 *)(p) + (o)))
u32 strlen(const char *);
void func_005B8B60(s32, u8 *);
extern s32 D_0031E814[];
void CpInetTcpAbort(s32);
void CpInetTcpDelete(void *);
s32 InetDisconnectAll(void *, void *);
extern s8 D_0062E23E[], D_0062E23F[], D_0062E64A[], D_0062E240[], D_0062E241[];
extern u8 D_008B8F00[];
extern u8 D_008B90A0[];
extern s8 D_0023C1E0;

#define NULL 0
extern u8 D_006A7D60[], D_006A7D50[];
extern s8 D_0062E64A[];
u8 *allocate_first_free_overlay_callback();
void func_005BDAC0(u8 *);
void func_005BFC60(s32, s32);

extern s8 D_0062E65A[];
extern u8 D_0062E246[];
void func_005AACC0(u8 *);
void func_005AB3B0(u8 *);
extern s8 D_0062E230[], D_0062E231[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];

typedef struct CNET_RES { s8 val; s8 id; u8 _pad02[6]; } CNET_RES;
char *strcpy(char *, const char *);
typedef struct { u16 id; u8 val; u8 pad[9]; } IdEntry;
extern IdEntry D_00358F00[];
void timeout_counter_reset(void);
void func_0055FA80(s32, void (*)(void));
void func_005B4060(void);
/* The lobby entry selection (D_0062EB00). */
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    u8 unk4[2];
    s8 unk6;
    u8 unk7[0x18 - 7];
    s32 unk18;
} NetLobbySel;
extern NetLobbySel D_0062EB00[];

typedef struct { s8 used; u8 pad1[0x2F]; } ObSlot30;
typedef struct { s8 name[0x30]; } NetListName;
typedef struct { u8 unk0[0x18]; s32 unk18; u8 unk1C[0x14]; } ObUser30b;
extern ObUser30b D_006A7330[];
extern s8 D_0062E230[], D_0062E65B[], D_0062E777[], D_0062EBAA[];
extern s16 D_006294A2[];
void func_0055EC90(void *);
void func_005407B0(void *);

typedef struct { u32 unk0; u32 unk4; u32 unk8; u32 unkC; u32 unk10; u32 unk14; u8 unk18; u8 unk19; u8 unk1A; } NetPadState;
extern NetPadState D_0062DCD0;
extern u8 D_0023C1C0;

s32 func_005A80E0(void) {
    NetPadState *pad = &D_0062DCD0;

    if (D_0062DCD0.unk8 & 0x20002) {
        D_0023C1C0 = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x51) {
        D_0023C1C0 = 0x14;
        return 1;
    }
    if (pad->unk1A == 0x4E) {
        D_0023C1C0 = 0x14;
        return 5;
    }
    if (D_0023C1C0 != 0) {
        D_0023C1C0--;
        return 0;
    }
    if (pad->unk0 & 0x20002) {
        D_0023C1C0 = 4;
        return 1;
    }
    if (pad->unk18 == 0x51) {
        D_0023C1C0 = 4;
        return 1;
    }
    if (pad->unk18 == 0x4E) {
        D_0023C1C0 = 4;
        return 5;
    }
    return 0;
}

extern s32 D_003065F4[];
void func_005A7F60(void);
char *strcpy(char *, const char *);
u32 strlen(const char *);

static inline s32 IsLead0(s8 c) {
    return ((u8)c >= 0x80 && (u8)c < 0xA0) || ((u8)c >= 0xE0 && (u8)c < 0x100);
}

/* Adds a chat message to the window: a line of at most 0x40 columns counting the sender's name, the rest on the
   next line. */
void func_005A81D0(char *from, char *name, char *text, s32 a, s32 b, s32 c, s32 d) {
    char buf[0x30];
    NetChatLog *log = (NetChatLog *)(D_003065F4[0] + BY_GAME(0xD7640, 0xC2100));
    s32 width;
    s32 room;
    s32 n;

    strcpy(log->from[log->next], from);
    strcpy(log->name[log->next], name);
    log->unkE80[log->next] = a;
    log->unkEB2[log->next] = b;
    log->unkEE4[log->next] = c;
    log->unkF16[log->next] = d;
    if (*from != 0) {
        width = strlen(name) + 7 + strlen(text);
        room = 0x40 - (strlen(name) + 0xD);
    } else {
        width = strlen(name) + 1 + strlen(text);
        room = 0x40 - (strlen(name) + 1);
    }
    n = 0;
    if (width > 0x40) {
        do {
            if (IsLead0(*text)) {
                if (n + 1 >= room) {
                    break;
                }
                buf[n] = *text;
                buf[n + 1] = text[1];
                n += 2;
                text += 2;
            } else {
                buf[n] = *text;
                text++;
                n++;
            }
        } while (n < room);
        buf[n] = 0;
        strcpy(log->line[log->next], buf);
        func_005A7F60();
        log->name[log->next][0] = 0;
        strcpy(log->line[log->next], text);
        func_005A7F60();
    } else {
        strcpy(log->line[log->next], text);
        func_005A7F60();
    }
}

void Lb_shop_tag_init(void) {
    memset((void *)(D_003065F4[0] + BY_GAME(0xD7640, 0xC2100)), 0, 0xF48);
}

void func_005A9050(NetFrontWork *);
void func_005A9280(NetFrontWork *);
void update_chat_row_markers(s8 *);

extern s32 D_003065F4[];
extern s8 D_002193E9[];             /* the C library's character classes, from entry 1 (4: digit) */
extern u8 D_0023B7C8[8];
extern char D_0062FC0C[];
extern s8 D_0062E777[];
int strcmp(const char *, const char *);
void ui_draw_set_color(s16);

/* Sets the colour of a line of the list at D_003065F4 + 0xD7640: kind 0 its entry i's mark (a digit picks one of
   D_0023B7C8), kind 1 its name (D_0062FC0C's stands out), kind 2 the text. */
void func_005A8490(s32 i, u8 kind) {
    u8 *work = (u8 *)(D_003065F4[0] + BY_GAME(0xD7640, 0xC2100));
    s32 c;                          /* match: held unmasked, each use takes its byte */

    switch (kind) {
    case 0:
        c = work[i + 0xEB2];
        if (c == 0 || !(D_002193E9[(u8)c] & 4)) {
            ui_draw_set_color(0x10);
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    case 1:
        c = work[i + 0xEE4];
        if (c == 0 || !(D_002193E9[(u8)c] & 4)) {
            if (strcmp((char *)work + i * 0x10, D_0062FC0C) == 0) {
                ui_draw_set_color(0x15);
            } else {
                ui_draw_set_color(0x11);
            }
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    case 2:
        c = work[i + 0xF16];
        if (c == 0 || !(D_002193E9[(u8)c] & 4) || D_0062E777[0] != 0) {
            if (D_0062E777[0] == 0) {
                ui_draw_set_color(0);
            } else {
                ui_draw_set_color(0x14);
            }
        } else {
            ui_draw_set_color(D_0023B7C8[((u8)c - 0x30) & 7]);
        }
        break;
    }
}

void alloc_chat_row_marker_cbs(u8 kind) {
    s32 i;
    s32 n;

    for (i = 0, n = kind ? 5 : 0xA; i < n; i++) {
        u8 *t = allocate_first_free_overlay_callback();

        if (t == 0) {
            break;
        }
        t[0] = 1;
        t[1] = 0;
        t[2] = kind;
        t[3] = i;
        *(void (**)(void))(t + 0xC) = (void (*)(void))update_chat_row_markers;
    }
}

void create_predefined_modal_text_callback();
extern u8 D_0062E7F8[];
void create_modal_for_tagged_text();

void play_transition_sfx(s8 kind) {
    switch (kind) {
    case 0:
    case 2:
        break;
    case 1:
        create_predefined_modal_text_callback(-0x64);
        break;
    case 3:
        create_predefined_modal_text_callback(0x2A);
        break;
    case 4:
    case 6:
        create_predefined_modal_text_callback(0x11);
        break;
    case 5:
    case 7:
        create_modal_for_tagged_text(0, (s32)D_0062E7F8);
        break;
    }
}

/* Runs the step byte 0x10 of o selects. */
void connect_flow_router(u8 *o) {
    switch (*(s8 *)(o + 0x10)) {
    case 0:
    case 1:
    case 2:
        func_005A9050((NetFrontWork *)o);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        func_005A9280((NetFrontWork *)o);
        break;
    }
}

void configure_stream_channel_level_ramp(s32, s32, s32);
void ui_sound_play_a(s32, s32);
void ui_sound_play_b(s32, s32);
void func_0034AAE0(void);
s32 ui_sound_is_idle(void);
void release_audio_channel_zero_adapter(void);
void clear_overlay_callback_pool(void);
void clear_lobby_avatar_slots(void);
void request_modal_close_by_id_or_all_marker(s32);
void reset_wait_overlay_state(u8 *);
void play_transition_sfx(s8);
s32 func_005A9690(NetFrontWork *, u8);
void clr_move_work(void);

/* The fade-out sound; File 2 leaves it out while read_boot_state_byte holds. */
#ifdef VERSION_F2
s32 read_boot_state_byte(void);
#define FADE_OUT_SOUND()             \
    if (!read_boot_state_byte()) {          \
        ui_sound_play_b(0, 0xA);     \
    }
#else
#define FADE_OUT_SOUND() ui_sound_play_b(0, 0xA)
#endif

/* The connection-lost steps (unk11): fades, plays the reason's sound, leaves the lobby and closes the socket,
   then goes back by the reason: to the memory card save (0 and 2) or out of the online mode (1). */
void func_005A9050(NetFrontWork *w) {
    switch (w->unk11) {
    case 0:
        if (w->unk94B != 0) {
            w->unk11++;
            configure_stream_channel_level_ramp(0, 0, 0x10);
            FADE_OUT_SOUND();
        } else {
            w->unk11 = 2;
            configure_stream_channel_level_ramp(0, 0, 0x10);
            func_0034AAE0();
        }
        break;
    case 1:
        if (ui_sound_is_idle() != 0) {
            func_0034AAE0();
            release_audio_channel_zero_adapter();
            w->unk11 = 2;
        }
        break;
    case 2:
        w->unk11 = 3;
        clear_overlay_callback_pool();
#ifndef VERSION_F2
        clear_lobby_avatar_slots();
#endif
        reset_wait_overlay_state((u8 *)w);
        if (w->unk94B == 1) {
            w->unk16 = 0x10;
            play_transition_sfx(w->unk94B);
            ui_sound_play_a(0, 1);
        } else {
            w->unk16 = 1;
        }
        break;
    case 3:
        if (--w->unk16 > 0) {
            break;
        }
        w->unk11 = 4;
        /* fallthrough */
    case 4:
        if (func_005A9690(w, w->unk94B) != 0) {
            w->unk11++;
            CpInetTcpAbort(D_0031E814[0]);
            CpInetTcpDelete(D_0031E814);
        }
        break;
    case 5:
        w->unk11++;
        FADE_OUT_SOUND();
        break;
    case 6:
        if (ui_sound_is_idle() != 0) {
            clear_overlay_callback_pool();
#ifndef VERSION_F2
            clear_lobby_avatar_slots();
#endif
            request_modal_close_by_id_or_all_marker(0x4C);
            func_0034AAE0();
            release_audio_channel_zero_adapter();
            w->unk11++;
        }
        break;
    case 7:
        if (w->unk94B == 0 || w->unk94B == 2) {
            func_005BDD00();
        } else if (w->unk94B == 1) {
            D_0023BD3C = 0;
            clr_move_work();
        }
        break;
    }
}

void func_00542DD0(void);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void func_00542BF0(s32, s32, s8, void *);
extern char **D_005DE1F4[];

/* The error screen's steps (unk11, from 3): shows the message, leaves the lobby, closes the socket, waits for the
   decide button (kind 7 waits 0x5A frames instead) and goes back to the memory card save or out of online mode. */
#ifdef VERSION_F2
extern char **D_005DCD94[];
void ui_draw_set_size(s32);
void LobbyPage_RequestReload(void);
void draw_overlay_pool_and_avatars(void);
void register_unique_render_callback_up(void (*)(void));

void func_005A9280(NetFrontWork *w) {
    s32 kind;

    switch (w->unk11) {
    case 0:
        w->unk11++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        func_00542DD0();
        ui_sound_play_a(0, 1);
        w->unk11 = 4;
        break;
    case 1:
        w->unk11++;
        clear_overlay_callback_pool();
        func_0034AAE0();
        release_audio_channel_zero_adapter();
        break;
    case 2:
        w->unk11++;
        w->unk456 = 0;
        break;
    case 3:
        w->unk456 = 1;
        w->unk11++;
        ui_sound_play_a(0, 1);
        break;
    case 4:
        w->unk11++;
        reset_wait_overlay_state((u8 *)w);
        break;
    case 5:
        w->unk11++;
        clear_overlay_callback_pool();
        w->unk16 = 0x10;
        play_transition_sfx(w->unk94B);
        break;
    case 6:
        if (--w->unk16 > 0) {
            break;
        }
        w->unk11 = 7;
        /* fallthrough */
    case 7:
        if (func_005A9690(w, w->unk94B) != 0) {
            if (w->unk94B == 7) {
                w->unk11 = 9;
                w->unk16 = 0x5A;
            } else {
                w->unk11++;
            }
            CpInetTcpAbort(D_0031E814[0]);
            CpInetTcpDelete(D_0031E814);
        }
        break;
    case 8:
        if (input_pressed(0x20) != 0) {
            w->unk11 = 0xA;
            request_bank12_sound_by_event(1);
            ui_sound_play_b(0, 0xA);
            clr_eft_work();
            break;
        }
        if ((u32)(w->unk94B - 3) <= 1 || w->unk94B == 6) {
            ui_draw_set_color(4);
            ui_draw_set_size(0x14);
            func_00542BF0(0xD2, 0x11B, 2, D_005DCD94[0][0]);
        }
        break;
    case 9:
        if (--w->unk16 <= 0) {
            w->unk11++;
            ui_sound_play_b(0, 0xA);
            clr_eft_work();
        }
        break;
    case 10:
        if (ui_sound_is_idle() != 0) {
            clear_overlay_callback_pool();
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk11++;
            w->unk16 = 4;
        }
        break;
    case 11:
        if (--w->unk16 != 0) {
            break;
        }
        func_0034AAE0();
        w->unk16 = 0xA;
        w->unk11++;
        /* fallthrough */
    case 12:
        if (--w->unk16 <= 0) {
            kind = w->unk94B;
            if (kind == 7) {
                func_005BDD00();
                clr_eft_work();
                register_unique_render_callback_up(draw_overlay_pool_and_avatars);
            } else if (kind == 3) {
                D_0023BD3C = 0;
                clr_move_work();
            } else {
                D_0023BD3C = 0;
                LobbyPage_RequestReload();
            }
        }
        break;
    }
}
#else
void func_005A9280(NetFrontWork *w) {
    switch (w->unk11) {
    case 0:
        w->unk11++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        func_00542DD0();
        ui_sound_play_a(0, 1);
        w->unk11 = 4;
        break;
    case 1:
        w->unk11++;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        func_0034AAE0();
        release_audio_channel_zero_adapter();
        break;
    case 2:
        w->unk11++;
        w->unk456 = 0;
        break;
    case 3:
        w->unk456 = 1;
        w->unk11++;
        ui_sound_play_a(0, 1);
        break;
    case 4:
        w->unk11++;
        reset_wait_overlay_state((u8 *)w);
        break;
    case 5:
        w->unk11++;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        w->unk16 = 0x10;
        play_transition_sfx(w->unk94B);
        break;
    case 6:
        if (--w->unk16 > 0) {
            break;
        }
        w->unk11 = 7;
        /* fallthrough */
    case 7:
        if (func_005A9690(w, w->unk94B) != 0) {
            if (w->unk94B == 7) {
                w->unk11 = 9;
                w->unk16 = 0x5A;
            } else {
                w->unk11++;
            }
            CpInetTcpAbort(D_0031E814[0]);
            CpInetTcpDelete(D_0031E814);
        }
        break;
    case 8:
        if (input_pressed(0x20) != 0) {
            w->unk11 = 0xA;
            request_bank12_sound_by_event(1);
            ui_sound_play_b(0, 0xA);
        }
        if ((u32)(w->unk94B - 3) <= 1 || w->unk94B == 6) {
            ui_draw_set_color(4);
            func_00542BF0(0xD2, 0x11B, 2, D_005DE1F4[0][0]);
        }
        break;
    case 9:
        if (--w->unk16 <= 0) {
            w->unk11++;
            ui_sound_play_b(0, 0xA);
        }
        break;
    case 10:
        if (ui_sound_is_idle() != 0) {
            clear_overlay_callback_pool();
            clear_lobby_avatar_slots();
            request_modal_close_by_id_or_all_marker(0x4C);
            func_0034AAE0();
            w->unk11++;
            w->unk16 = 4;
        }
        break;
    case 11:
        if (--w->unk16 <= 0) {
            if (w->unk94B == 7) {
                func_005BDD00();
            } else {
                D_0023BD3C = 0;
                clr_move_work();
            }
        }
        break;
    }
}
#endif

void reset_wait_overlay_state(u8 *o) {
    o[0x429] = 0;
    o[0x42A] = 0;
}

s32 CpInetGetStatus(void);
void cnLBS_LogoutLobbyServer();
void LobbyReq_LobbyLeave();
void func_005A98C0();
s32 check_confirm_input(void);
void func_005A9570(s32, u8);

/* Leaves the lobby from the screen's "leave" question (steps by unk429): logs out (kind 0, 2 and 7) or leaves the
   lobby (1 to 5), waits up to 0x384 frames, then shows the caption (func_005A9570) until it is confirmed. Returns 1
   when done. */
s32 func_005A9690(NetFrontWork *w, u8 kind) {
    s32 r = 0;

    switch (w->unk429) {
    case 0:
        w->unk429 = 1;
        break;
    case 1:
        w->unk16 = 0x384;
        switch (kind) {
        case 0:
        case 2:
        case 7:
            w->unk429 = 2;
            w->unk42B = BY_GAME(0x1F, 0x20);
            cnLBS_LogoutLobbyServer(func_005A98C0);
            break;
        case 1:
        case 3:
        case 4:
        case 5:
            w->unk429 = 2;
            w->unk42B = BY_GAME(0x1F, 0x20);
            LobbyReq_LobbyLeave(func_005A98C0);
            break;
        case 6:
            w->unk429 = 3;
            break;
        }
        break;
    case 2:
        w->unk16--;
        if (CpInetGetStatus() != 0 || w->unk16 < 0) {
            w->unk429 = 3;
        }
        func_005A9570(0, kind);
        break;
    case 3:
        w->unk429 = 4;
        w->unk16 = 0x1E;
        func_005A9570(0, kind);
        break;
    case 4:
        if (--w->unk16 < 0) {
            w->unk429 = 5;
            w->unk42A = 0;
        }
        func_005A9570(0, kind);
        break;
    case 5:
        switch (kind) {
        case 0:
        case 2:
        case 7:
            r = 1;
            break;
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
            if (check_confirm_input() != 0) {
                r = 1;
            } else {
                func_005A9570(1, kind);
            }
            break;
        }
        break;
    }
    return r;
}

s32 check_confirm_input(void) {
    if (InetDisconnectAll(D_0062E65A, D_0062E246) == 1) {
        D_0062E65A[0] = 0;
        return 1;
    }
    return 0;
}

void func_005A9900(u8 *o) {
    o[1] = 3;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

s8 func_005A9920(void) {
    return D_0062F1D7[0];
}

typedef struct { s16 unk0; s16 unk2; u8 unk4; s8 unk5; u8 unk6[2]; s32 unk8; } NetRowDef;
typedef struct { s16 a, b; } NetRowSize;
extern NetRowDef *D_0023B7D0[2];
extern NetRowSize D_005E9710[];
void clear_overlay_callback_pool(void);
void spawn_room_header_widget();
void enable_special_black_overlay_pass(void);

void func_005AAA10(s8 kind) {
    NetRowDef *d;
    NetWidget *o;

    clear_overlay_callback_pool();
    for (d = D_0023B7D0[kind]; d->unk0 >= 0; d++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = d->unk0;
        o->unkC = (void *)d->unk8;
        o->unk3 = d->unk5;
        o->unk26 = D_005E9710[d->unk2].a;
        o->unk28 = D_005E9710[d->unk2].b;
    }
    spawn_room_header_widget(0xD);
    enable_special_black_overlay_pass();
}

void alloc_message_browser_text_cb(s32 chan) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        t[3] = chan;
        *(void (**)(u8 *))(t + 0xC) = func_005AACC0;
    }
}

void draw_message_browser_resource(void) {
    draw_displaylist_loop(D_005DDD1C[0]);
}

extern u8 D_0062EBB0[], D_0062EBB4[];
void release_overlay_callback_record();

void update_unread_marker(s8 *w) {
    switch (w[4]) {
    case 0:
        w[4]++;
    case 1:
        if (D_0062EBB0[0] > w[3]) {
            w[1] = 1;
            if (D_0062EBB4[w[3] * 0x9D] == 0) {
                *(s16 *)(w + 0x22) = BY_GAME(0x7A, 0x82);
            } else {
                *(s16 *)(w + 0x22) = BY_GAME(0x7B, 0x83);
            }
        } else {
            w[1] = 0;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

typedef struct { char name[8]; char comment[0x10]; s32 unk18; u8 unk1C[0x14]; } NetFriendRow;
s32 find_first_name_row(NetListName *, u8, char *);
s32 find_empty_name_slot(ObSlot30 *, u8);
char *strncpy(char *, const char *, int);

/* Puts name and comment in a list of 50 rows: 0 if the name was there, 1 if a free row was taken, -1 if none. */
s32 func_005AB210(NetFriendRow *list, char *name, char *comment) {
    s32 i;
    s32 isNew;

    if ((i = find_first_name_row((NetListName *)list, 0x32, name)) != -1) {
        isNew = 0;
    } else if ((i = find_empty_name_slot((ObSlot30 *)list, 0x32)) != -1) {
        isNew = 1;
        strcpy(list[i].name, name);
        list[i].unk18 = 0;
    } else {
        return -1;
    }
    strncpy(list[i].comment, comment, 0x10);
    return isNew;
}

/* Bumps unk18 of the friend row named name (of 50), unless it is -1; 1 if there is such a row, else -1. */
s32 func_005AB2F0(NetFriendRow *list, char *name) {
    s32 i = find_first_name_row((NetListName *)list, 0x32, name);

    if (i != -1) {
        if (list[i].unk18 != -1) {
            list[i].unk18++;
        }
        return 1;
    }
    return -1;
}

void func_005AB360(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = 0x39;
        *(s32 *)(t + 0x30) = 1;
        t[2] = 0;
        *(void (**)(u8 *))(t + 0xC) = func_005AB3B0;
    }
}

extern s8 D_0062E230[], D_0062E23E[], D_0062E23F[], D_0062E240[], D_0062E241[];
extern u8 D_0062DCBC[], D_0062DCC0[], D_0062BED0[];
void func_00542840(u8 *);
void *memset(void *, int, unsigned int);

void Lb_mix_init_member(void);
extern u8 D_0062EB00raw[];

void request_bank12_sound_by_event(s32);

void func_005AB3B0(u8 *obj) {
    s8 *w = (s8 *)obj;
    s8 *f = (s8 *)D_0062E230;

    switch (w[4]) {
    case 0:
        if (f[0x981] != 0) {
            w[4] = 1;
            w[8] = 0xC;
            w[9] = 0;
            if (f[0x983] != 0) {
                request_bank12_sound_by_event(3);
                f[0x983] = 0;
            }
        } else {
            *(s16 *)(w + 0x22) = 0x39;
        }
        break;
    case 1:
        if (f[0x981] == 0) {
            w[4] = 0;
            *(s16 *)(w + 0x22) = 0x39;
        } else if (--w[8] < 0) {
            w[9] ^= 1;
            w[8] = 0xC;
            *(s16 *)(w + 0x22) = w[9] + 0x39;
        }
        break;
    }
}

void func_005AB490(void) {
    Lb_mix_init_member();
    D_0062E231[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(D_0062BED0, 0, 0x1B30);
    memset(D_0062EB00, 0, 0x20);
}

#ifdef VERSION_F2
extern u8 D_0024B480[8];
void func_005AB530(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = 2;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCC0[0] = 0;
    memset(D_0062EB00, 0, 0x20);
    memset(D_0024B480, 0xFF, 8);
}
#else
void func_005AB530(void) {
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E230[0] = 2;
    D_0062E23E[0] = 7;
    D_0062E241[0] = 0;
    func_00542840((u8 *)D_0062E230);
    D_0062DCBC[0] = 0;
    D_0062DCC0[0] = 0;
    memset(D_0062BED0, 0, 0x1B30);
    memset(D_0062EB00, 0, 0x20);
}
#endif

#ifdef VERSION_F2
extern u8 D_0062EE36[];
extern s8 D_0062EB06[];
void func_005AB5C0(void) {
    D_0062E230[0] = 2;
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    D_0062EB06[0] = D_0062EE36[0];
}
#else
void func_005AB5C0(void) {
    if (((s8 *)D_008B90A0)[3] == 0) {
        D_0062E230[0] = 0xC;
    } else {
        D_0062E230[0] = 2;
    }
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
}
#endif

void func_005A9930();
void func_005AB6A0();
void service_member_lookup_modal();
void service_chat_member_selection();
/* Runs the step byte 0x1 of o selects. */
#ifdef VERSION_F2
/* File 2's room screens use its own steps. */
s32 func_00542890(u8 *w);
void PlayerList_Leave(u8 *w);
void PlazaMenu_Run(u8 *w);
void MemberPage_Run(u8 *w);
s32 UserSearch_Step(u8 *w);
void UserSearch_Close(u8 *w, s32 on);
s32 Mailbox_Run(u8 *w);
void Mailbox_Close(u8 *w);
void FriendPage_Run(u8 *w);
s32 playerlist_ui_dispatch(void);
void func_005AB620(u8 *o) {
    s32 r;

    if (func_00542890(o) == 0) {
        switch (*(s8 *)(o + 0x1)) {
        case 0:
            PlazaMenu_Run(o);
            break;
        case 2:
            if (UserSearch_Step(o) != 0) {
                UserSearch_Close(o, 0);
            }
            break;
        case 3:
            r = Mailbox_Run(o);
            if (r == 1 || r == -2) {
                Mailbox_Close(o);
            }
            break;
        case 1:
            MemberPage_Run(o);
            break;
        case 9:
            FriendPage_Run(o);
            break;
        case 10:
            if (playerlist_ui_dispatch() != 0) {
                PlayerList_Leave(o);
            }
            break;
        }
    }
}
#else
void func_005AB620(u8 *o) {
    switch (*(s8 *)(o + 0x1)) {
    case 0:
        func_005AB6A0(o);
        break;
    case 2:
        service_member_lookup_modal(o);
        break;
    case 3:
        func_005A9930(o);
        break;
    case 1:
        service_chat_member_selection(o);
        break;
    }
}
#endif

void func_005AD680();
void func_005AD980();
void func_005ADDF0();
void func_005AE130();
void set_prompt_state(s32);
void check_selected_room_region();
void check_room_mode_compat();

typedef struct { s16 a, b, c; } NetTabDef;
extern NetTabDef D_005E97B0[];
void func_005ABAB0(NetWidget *o);
void spawn_menu_widgets_from_table();
void func_0054F080(s32, s32, void *);
void func_005AB360(void);
void alloc_chat_row_marker_cbs(u8);

void func_005AB9D0(u8 *w) {
    NetWidget *o;
    s32 i;

    for (i = 0; i < 3; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == 0) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = D_005E97B0[i].a;
        o->unk34 = D_005E97B0[i].b;
        o->unk30 = D_005E97B0[i].c;
        o->unk2 = i;
        o->unkC = func_005ABAB0;
    }
    spawn_menu_widgets_from_table(1, 0, w + 0x8D6, 3);
    func_0054F080(4, 2, w + 0x8D6);
    func_005AB360();
    spawn_room_header_widget(5);
    alloc_chat_row_marker_cbs(0);
    enable_special_black_overlay_pass();
}

s32 func_00543AC0();
extern u8 D_0062DCC0[], D_0062DCC2[], PlazaInfo[];
extern NetRowFlag D_0062960E[];
extern u8 D_005E97D8[];
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void route_directory_errors(s8 *, s32);
void set_prompt_state(s32);

/* Step 1 of joining a room: the plaza list's cursor (unk444, unk445); circle goes on by the chosen plaza's state
   (D_0062960E): 3 to room entry, 1 to the plaza, else the state's prompt (D_005E97D8); cross goes back. */
extern NetListLine *D_005DDFC0[];
extern u16 D_0062DB5E[];
extern s8 D_0062E230[], D_0062E777[];
extern u8 D_0062EBB0[];
extern char D_005FA380[], D_005FA388[];
void ui_draw_set_size(s32);
void func_005A8650(s32);
int sprintf(char *, const char *, ...);

/* The member list's widgets: with unk2 0 the floor's name and how many of its members are marked; with unk2 1 the
   chat window's arrow. */
void func_005ABAB0(NetWidget *o) {
    char buf[0x50];
    NetListLine *line;
    s32 count;
    s32 marked;
    u8 kind;
    s32 i;

    switch (o->unk4) {
    case 0:
        o->unk4++;
        /* fallthrough */
    case 1:
        kind = o->unk2;
        if (kind == 0) {
            line = D_005DDFC0[0];
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            sprintf(buf, D_005FA380, D_0062DB5E[0], line[0].text);
            func_00542BF0(line[0].x, line[0].y, line[0].align, buf);
            ui_draw_set_size(line[1].size);
            ui_draw_set_color((s8)line[1].unk2);
            count = D_0062EBB0[0];
            for (i = 0, marked = 0; i < count; i++) {
                if (((u8 *)D_0062E230)[i * 0x9D + 0x984] != 0) {
                    marked++;
                }
            }
            sprintf(buf, D_005FA388, marked, i);
            func_00542BF0(line[1].x, line[1].y, line[1].align, buf);
            func_005A8650(0);
        } else if ((u8)(s32)kind == 1) {
            if (D_0062E777[0] != 0) {
                o->unk1 = 0;
            } else {
                o->unk1 = 1;
                o->unk22 = 0x35;
            }
        }
        break;
    case 2:
        release_overlay_callback_record(o);
        break;
    }
}

void select_room_status_route(NetFrontWork *w) {
    s32 row;

    switch (w->unkF) {
    case 0:
        w->unk962 = 1;
        if (func_00543AC0(&w->unk444, &w->unk445, D_0062DCC2[0], 5, BY_GAME(0, 2)) != 0) {
            break;
        }
        if (input_pressed(0x20) != 0) {
            w->unkF++;
            request_bank12_sound_by_event(1);
#ifdef VERSION_F2
            w->unk962 = 0;
#endif
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            route_directory_errors((s8 *)w, 0);
        }
        break;
    case 1:
        row = (s8)(w->unk444 + w->unk445);
        switch (D_0062960E[row].unk0) {
        case 3:
            D_0062DCC0[0] = ((NetPlazaInfo *)PlazaInfo)[row].unk0;
            w->unkE = 2;
            w->unkF = BY_GAME(5, 6);
            w->unk10 = 0;
            w->unk11 = 0;
            break;
        case 1:
            D_0062DCC0[0] = ((NetPlazaInfo *)PlazaInfo)[row].unk0;
            w->unkE = 3;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            break;
        case 0:
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            set_prompt_state(D_005E97D8[D_0062960E[row].unk0]);
            break;
        }
        break;
    }
}

extern u8 D_005FFF42[], D_005FFF52[];
void SoftKeyboard_pos_set(f32, s16);
void SoftKeyboard_set(s32, u8, u16, char *);
s32 SoftKeyboard_move();
s32 func_005A8E20(char *);
void SoftKeyboard_exit(void);

/* Step 3 of joining a room: after the wait, opens the soft keyboard on the field the cursor (unk8D7) is on: 0 the
   room's name (D_005FFF52), 1 the password (D_005FFF42), 10 none (on to step 4); the keyboard's answer goes back to
   step 2. */
extern u8 D_005FFF40[], D_005FFF41[], D_005FFF52[], D_0062DCC0[], PlazaInfo[];
char *strcpy(char *, const char *);
s32 RoomSearch_SettleCursor(u8, u8);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void route_directory_errors(s8 *, s32);
s32 cursor_nav_byte(s8 *, s32, s32);
void RoomSearch_UpdateRanges(void);
void RoomSearch_StepChoice(u8);
void cycle_scenario_choices(NetFrontWork *);
void rebuild_room_views();
void clear_overlay_callback_pool(void);

/* Step 2 of joining a room: the search screen's cursor (unk8D0[7]: 0 name, 1 password, 2 to 7 the areas, 8 and 9 the
   page controls, 10 the search button); first fills the name from the plaza's if none is typed. */
void func_005ACA70(NetFrontWork *w) {
    u8 old;
    s32 cur;

    switch (w->unk10) {
    case 0:
        w->unk10++;
        if (D_005FFF40[0] == 0) {
            strcpy((char *)D_005FFF52, (char *)((NetPlazaInfo *)PlazaInfo)[D_0062DCC0[0] - 1].unk18);
            if (D_005FFF41[0] == 0) {
                w->unk8D0[BY_GAME(7, 8)] = 2;
            } else {
                w->unk8D0[BY_GAME(7, 8)] = 1;
            }
        }
        w->unk8D0[BY_GAME(7, 8)] = RoomSearch_SettleCursor(w->unk8D0[BY_GAME(7, 8)], 0);
        break;
    case 1:
        if (input_pressed(0x20) != 0) {
            switch ((s8)w->unk8D0[BY_GAME(7, 8)]) {
            case 0:
            case 1:
            case 10:
                w->unkF++;
                w->unk10 = 0;
                request_bank12_sound_by_event(1);
                break;
            }
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            route_directory_errors((s8 *)w, 3);
        } else {
            old = w->unk8D0[BY_GAME(7, 8)];
            if (cursor_nav_byte((s8 *)&w->unk8D0[BY_GAME(7, 8)], 0xA, 2) != 0) {
                w->unk8D0[BY_GAME(7, 8)] = RoomSearch_SettleCursor(w->unk8D0[BY_GAME(7, 8)], old);
                cur = (s8)w->unk8D0[BY_GAME(7, 8)];
                if (cur >= 2 && cur != 0xA) {
                    RoomSearch_UpdateRanges();
                }
            } else if (input_pressed(0x200) != 0) {
                w->unk10++;
                w->unk11 = 0;
                rebuild_room_views(3);
            } else {
                cur = (s8)w->unk8D0[BY_GAME(7, 8)];
                if (cur >= 2 && cur < 8) {
                    RoomSearch_StepChoice(cur - 2);
                } else if (cur == 8) {
                    cycle_scenario_choices(w);
                } else if (cur == 9) {
                    cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1);
                }
            }
        }
        break;
    case 2:
        if (input_pressed(0x210) != 0) {
            w->unk10 = 1;
            w->unk11 = 0;
            clear_overlay_callback_pool();
            rebuild_room_views(2);
        }
        break;
    }
}

void func_005ACCE0(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
        }
        break;
    case 1:
        switch (*(s8 *)&w->unk8D0[BY_GAME(7, 8)]) {
        case 0:
            w->unk10++;
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(BY_GAME(0, 2), 0, 0x14, (char *)D_005FFF52);
            break;
        case 1:
            w->unk10 = 3;
            SoftKeyboard_pos_set(76.0f, 0x118);
            SoftKeyboard_set(1, 0, 8, (char *)D_005FFF42);
            break;
        case 10:
            w->unkF = 4;
            w->unk10 = 0;
            break;
        }
        break;
    case 2:
        switch ((s8)SoftKeyboard_move(D_005FFF52, D_0062DCD0.unk0, D_0062DCD0.unk8 | D_0062DCD0.unk10)) {
        case 0:
            break;
        case 1:
        case -1:
            func_005A8E20((char *)D_005FFF52);
            w->unkF = 2;
            w->unk10 = 0;
            SoftKeyboard_exit();
            break;
        }
        break;
    case 3:
        switch ((s8)SoftKeyboard_move(D_005FFF42, D_0062DCD0.unk0, D_0062DCD0.unk8 | D_0062DCD0.unk10)) {
        case 0:
            break;
        case 1:
        case -1:
            w->unkF = 2;
            w->unk10 = 0;
            SoftKeyboard_exit();
            break;
        }
        break;
    }
}

/* a room to make, as create_slot_sm_arm copies it (0x6A bytes) */
typedef struct { char name[0x41]; char pass[9]; u8 pick[0x20]; } NetRoomMake;
extern s8 D_0062E230[];
extern u8 D_00306645[], D_003065A1[];
extern u8 D_005FFF40[], D_005FFF42[], D_005FFF52[], D_005FFF94[];
void func_00822A30(void *);
char *strcpy(char *, const char *);
void timeout_counter_reset();
void timeout_counter_tick();
void func_005AF9F0();
void func_005AFA40();
void func_005AFA90();
s32 create_slot_sm_arm();
int func_0055B230(int, int);
void Room_EnterScreen(void);
int cnLBS_Send_UserMiniData();

/* Step 3 of making a room: sends our short record, makes the room from the search screen's name, password and
   picks, sets its attributes (scenario and, by D_003065A1, bit 16 or 17) and waits (Room_EnterScreen). */
#ifdef VERSION_F2
/* File 2 sends the attributes before it makes the room. */
void func_00555FB0(void *, s32, void (*)());
void Room_EnterScreen(void);
void func_005AA770();
void func_005AA7C0();
void func_005ACEE0(NetFrontWork *w) {
    NetListView *v = (NetListView *)w;
    NetMiniData *d;
    NetRoomMake make;
    u32 attr;
    s32 i;

    switch (w->unk10) {
    case 0:
        w->unk10 = 1;
        timeout_counter_reset();
        w->unk42B = 0xD;
        d = (NetMiniData *)((u8 *)w + 0x1C40);
        memset(d, 0, sizeof(NetMiniData));
        func_00822A30(d);
        /* match: as File 1, the entry read through the byte view */
        d->id = v->e[*(s16 *)&D_0062E230[4]].id;
        d->kind = (s8)v->e[*(s16 *)&D_0062E230[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&D_0062E230[4]].sub;
        d->scenario = D_00306645[0];
        func_00555FB0(d, sizeof(NetMiniData), func_005AFA90);
        break;
    case 2:
        timeout_counter_reset();
        w->unk42B = 0xE;
        attr = D_003065A1[0] == 2 ? 0x20000 : 0x10000;
        attr |= D_00306645[0] << 20;
        func_0055B230(attr | w->unk6, (int)func_005AA7C0);
        w->unk10 = 3;
        break;
    case 4:
        w->unk10 = 5;
        timeout_counter_reset();
        w->unk42B = 0xC;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < D_005FFF94[0]; i++) {
            make.pick[i] = ((NetFoundRoom *)(D_005FFF40 + i * 0x14A8))->unk9A;
        }
        create_slot_sm_arm(&make, func_005AA770);
        break;
    case 6:
        Room_EnterScreen();
        break;
    case 1:
    case 3:
    case 5:
        timeout_counter_tick();
        break;
    }
}
#else
void func_005ACEE0(NetFrontWork *w) {
    NetListView *v = (NetListView *)w;
    NetMiniData *d;
    NetRoomMake make;
    u32 attr;
    s32 i;

    switch (w->unk10) {
    case 0:
        w->unk10 = 1;
        timeout_counter_reset();
        w->unk42B = 0xC;
        d = (NetMiniData *)((u8 *)w + 0x19F8);
        memset(d, 0, sizeof(NetMiniData));
        func_00822A30(d);
        /* match: the entry (the front work's unk4) read through the byte view, so each store through d reloads it */
        d->id = v->e[*(s16 *)&D_0062E230[4]].id;
        d->kind = (s8)v->e[*(s16 *)&D_0062E230[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&D_0062E230[4]].sub;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), func_005AFA90);
        break;
    case 2:
        w->unk10 = 3;
        timeout_counter_reset();
        w->unk42B = 0xB;
        strcpy(make.name, (char *)D_005FFF52);
        strcpy(make.pass, (char *)D_005FFF42);
        for (i = 0; i < D_005FFF94[0]; i++) {
            make.pick[i] = ((NetFoundRoom *)(D_005FFF40 + i * 0x14A8))->unk9A;
        }
        create_slot_sm_arm(&make, func_005AF9F0);
        break;
    case 4:
        timeout_counter_reset();
        w->unk42B = 0xD;
        attr = D_003065A1[0] == 2 ? 0x20000 : 0x10000;
        attr |= D_00306645[0] << 20;
        func_0055B230(attr | w->unk6, (int)func_005AFA40);
        w->unk10 = 5;
        break;
    case 6:
        Room_EnterScreen();
        break;
    case 1:
    case 3:
    case 5:
        timeout_counter_tick();
        break;
    }
}
#endif

void dispatch_room_join_frontend_seven_phases(s8 *w) {
    switch (w[0xF]) {
    case 0:
        func_005AD680();
        break;
    case 1:
        func_005AD980();
        break;
    case 2:
        func_005ADDF0();
        break;
    case 3:
        func_005AE130();
        break;
    case 4:
        w[BY_GAME(0x94C, 0x974)] = 4;
        set_prompt_state(0x89);
        break;
    case 5:
        check_selected_room_region();
        break;
    case 6:
        check_room_mode_compat();
        break;
#ifdef VERSION_F2
    case 7:
        w[0x974] = 4;
        set_prompt_state(0xB8);
        break;
    case 8:
        w[0x974] = 4;
        set_prompt_state(0xB9);
        break;
#endif
    }
}

extern u8 PlazaInfo[], D_005FFF40[], D_005FFF41[], D_005FFF52[], D_005FFF92[], D_005FFF94[];
extern NetRowFlag D_0062960F[];
extern NetRoomAttr D_00629614[];
void CharChoice_Build(u8 *w);
void func_005AFB00();
void func_005AFB80();
void cnLBS_Read_RoomRuleAllocation(u16, void (*)());
void cnLBS_Read_RoomMemberList(u16, void (*)());
void func_0055BA20(u16, char *, char *, void *);
void snapshot_area_data_block(u16, void *);
void timeout_counter_reset();
void timeout_counter_tick();
void create_predefined_modal_text_callback();
s32 cnLbc_CheckInFloorOrder(s32);
char *strcpy(char *, const char *);
void *memset(void *, s32, u32);

/* The chosen room's page: keeps its names, asks for its rules and the found rooms (copied to D_005FFF40 as
   refresh_joined_room_directory does), then its four members, and goes to the next step. */
void func_005AD680(NetFrontWork *w) {
    s32 j;
    NetSnapList list;
    s32 i;
    s32 k;
    NetSnapRoom *s;
    NetFoundRoom *r;
    u8 *n;

    switch (w->unk10) {
    case 0:
        CharChoice_Build((u8 *)w);
        w->unk10++;
        w->unk94E = 0;
        memset(D_005FFF40, 0, 0x29555);
        j = cnLbc_CheckInFloorOrder(2) - 1;
        strcpy((char *)D_005FFF52, (char *)((NetPlazaInfo *)PlazaInfo)[j].unk18);
        D_005FFF92[0] = D_0062960F[j].unk0;
        w->unk6 = *(u8 *)&D_00629614[j].attr;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            timeout_counter_reset();
            w->unk42B = BY_GAME(0xE, 0xF);
            cnLBS_Read_RoomRuleAllocation(cnLbc_CheckInFloorOrder(2), func_005AFB00);
        }
        break;
    case 2:
        timeout_counter_tick();
        break;
    case 3:
        w->unk10++;
        snapshot_area_data_block(cnLbc_CheckInFloorOrder(2), &list);
        D_005FFF40[0] = list.room[0].unk0[0];
        D_005FFF41[0] = list.room[0].unk0[1];
        D_005FFF94[0] = list.room[0].unk0[2];
        for (i = 0; i < D_005FFF94[0]; i++) {
            s = &list.room[i];
            r = (NetFoundRoom *)(D_005FFF40 + i * 0x14A8);
            strcpy(r->name, s->name);
            r->unk98 = s->unk45;
            r->count = s->count;
            r->unk99 = r->unk9A = s->unk47;
            for (n = &r->count, k = 0; k < *n; k++) {
                strcpy(r->member[k], s->member[k]);
            }
        }
        timeout_counter_reset();
        w->unk42B = BY_GAME(0xF, 0x10);
        cnLBS_Read_RoomMemberList(cnLbc_CheckInFloorOrder(2), func_005AFB80);
        break;
    case 4:
        timeout_counter_tick();
        break;
    case 5:
        w->unkF++;
        w->unk10 = 0;
        memset(((NetListedView *)w)->rec, 0, sizeof(((NetListedView *)w)->rec));
        for (j = 0; j < 4; j++) {
            func_0055BA20(j, ((NetListedView *)w)->rec[j].name, ((NetListedView *)w)->rec[j].unk288, ((NetListedView *)w)->rec[j].info);
        }
        ((NetListedView *)w)->cur = 1;
        w->unk94C = 4;
        break;
    }
}

s32 guard_selected_room_status();
void rebuild_room_views();
void CharChoice_MoveCursor(NetFrontWork *, s16);
void alloc_room_browser_rows();
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);

/* The scenario list screen: its entry cursor and page tabs (unk11), 0x200 for the details page, 0x10 back to the
   room list. */
#ifdef VERSION_F2
/* File 2 opens the chosen room's page at once (CharChoice_AllTaken) and reads both shoulder buttons apart. */
s32 guard_selected_room_status(void);
s32 CharChoice_AllTaken(NetFrontWork *w, s32 row);
void func_005A8B70(NetFrontWork *w);
void func_005AD980(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        w->unk10++;
        w->unk11 = 1;
        w->unk428 = 0;
        rebuild_room_views(w->unk11);
        w->unk8D0[9] = 0;
        if (CharChoice_AllTaken(w, w->unk4) != 0) {
            w->unkF = 8;
            w->unk10 = 0;
        } else {
            func_005A8B70(w);
        }
        break;
    case 1:
        if (guard_selected_room_status() != 0) {
            w->unkF = 4;
            w->unk10 = 0;
        } else if (cursor_nav_byte((s8 *)&w->unk8D0[9], 1, 2) == 0) {
            if (input_pressed(0x10) != 0) {
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                alloc_room_browser_rows();
            } else if (input_pressed(0x800) != 0 || input_pressed(0x400) != 0) {
                w->unk11 ^= 1;
                rebuild_room_views(w->unk11);
            } else if (input_pressed(0x200) != 0) {
                w->unk10++;
                w->unk11 = 0;
                rebuild_room_views(3);
            } else if ((s8)w->unk8D0[9] == 0) {
                if (cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1) == 0) {
                    if (input_pressed(0x200) != 0) {
                        w->unk10++;
                        w->unk11 = 0;
                        rebuild_room_views(3);
                    }
                } else {
                    func_005A8B70(w);
                }
            } else if (input_pressed(0x20) != 0) {
                w->unkF++;
                w->unk10 = 0;
                w->unk11 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        if (guard_selected_room_status() != 0) {
            w->unkF = 4;
            w->unk10 = 0;
        } else if (input_pressed(0x210) != 0) {
            w->unk10 = 0;
            w->unk11 = 0;
        }
        break;
    }
}
#else
void func_005AD980(NetFrontWork *w) {
    s16 prev;

    switch (w->unk10) {
    case 0:
        w->unk10++;
        w->unk11 = 1;
        w->unk428 = 0;
        rebuild_room_views(w->unk11);
        w->unk8D0[BY_GAME(8, 9)] = 0;
        CharChoice_MoveCursor(w, w->unk4);
        break;
    case 1:
        if (guard_selected_room_status() != 0) {
            w->unkF = 4;
            w->unk10 = 0;
        } else if (cursor_nav_byte((s8 *)&w->unk8D0[BY_GAME(8, 9)], 1, 2) == 0) {
            if (input_pressed(0x10) != 0) {
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                alloc_room_browser_rows();
            } else if (input_pressed(0xC00) != 0) {
                w->unk11 ^= 1;
                rebuild_room_views(w->unk11);
            } else if (input_pressed(0x200) != 0) {
                w->unk10++;
                w->unk11 = 0;
                rebuild_room_views(3);
            } else if ((s8)w->unk8D0[BY_GAME(8, 9)] == 0) {
                prev = w->unk4;
                if (cursor_nav_byte((s8 *)&w->unk4, (u8)(((NetListView *)w)->count - 1), 1) == 0) {
                    if (input_pressed(0x200) != 0) {
                        w->unk10++;
                        w->unk11 = 0;
                        rebuild_room_views(3);
                    }
                } else {
                    CharChoice_MoveCursor(w, prev);
                }
            } else if (input_pressed(0x20) != 0) {
                w->unkF++;
                w->unk10 = 0;
                w->unk11 = 0;
                request_bank12_sound_by_event(1);
            }
        }
        break;
    case 2:
        if (guard_selected_room_status() != 0) {
            w->unkF = 4;
            w->unk10 = 0;
        } else if (input_pressed(0x210) != 0) {
            w->unk10 = 0;
            w->unk11 = 0;
        }
        break;
    }
}
#endif

/* the id table D_00358F00 ends with id 999; ids there are stored minus 1 */
s32 lookup_id_to_byte(s32 id) {
    s32 i = 0;

    for (;;) {
        if (D_00358F00[i].id == 999) {
            return 999;
        }
        if (id - 1 == D_00358F00[i].id) {
            return D_00358F00[i].val;
        }
        i++;
    }
}

s32 wrap_index_mod(u8 *o, s32 i) {
    if (i < 0) {
        i = *(s16 *)(o + 0xA) - 1;
    } else {
        i %= *(s16 *)(o + 0xA);
    }
    return i;
}

void schedule_leave_after_error();
void acknowledge_room_error();
void func_005AEDA0();
s32 cnLbc_CheckInFloorOrder(s32);
extern NetRowFlag D_0062960E[];
extern s8 D_0062E673[], D_0062E66E[], D_0062E66D[];
void clear_task_busy_flag(u8 *);
void SoftKeyboard_exit(void);
void request_modal_close_by_id_or_all_marker(s32);

extern u8 D_00306645[];
extern NetRoomAttr D_00629614[];
s32 guard_selected_room_status();
s32 cnLbc_CheckInFloorOrder(s32);
void create_predefined_modal_text_callback();
void request_modal_close_by_id_or_all_marker(s32);
void request_bank12_sound_by_event(s32);
s32 input_pressed(s32);

/* Waits out the chosen room: when its scenario (attribute bits 20-23) is not ours, says so and goes back to the
   list. */
extern u8 D_00306645[];
extern u8 D_005FFF42[];
void func_00822A30(void *);
int cnLBS_Send_UserMiniData();
void func_005AFA90();
void cnLBS_RoomEntry();
void func_005AFD40();
void func_0055B020(void (*)());
void func_005AFCC0();
void Room_EnterScreen(void);
void timeout_counter_reset();
void timeout_counter_tick();
s32 cnLbc_CheckInFloorOrder(s32);
extern s8 D_0062E230[];

/* Enters the chosen room: sends our short record (func_00822A30 and the entry's settings), asks to enter and waits
   up to 0x708 frames for the answer (unk979: 0 yes, 1 no). */
#ifdef VERSION_F2
/* File 2 sends the record with its own call and has more steps. */
s32 guard_selected_room_status(void);
void func_00555FB0(void *, s32, void (*)());
void Room_EnterScreen(void);
void Match_TakeEntryAnswer();
s32 cnLbc_CheckInFloorOrder(s32);
void func_005AE130(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    NetMiniData *d;

    switch (w->unk10) {
    case 0:
        w->unk10 = 1;
        timeout_counter_reset();
        w->unk42B = 0xD;
        d = (NetMiniData *)(b + 0x1C40);
        memset(d, 0, sizeof(NetMiniData));
        func_00822A30(d);
        /* match: as File 1, the entry read through the byte view */
        d->id = v->e[*(s16 *)&D_0062E230[4]].id;
        d->kind = (s8)v->e[*(s16 *)&D_0062E230[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&D_0062E230[4]].sub;
        d->scenario = D_00306645[0];
        func_00555FB0(d, sizeof(NetMiniData), func_005AFA90);
        /* fallthrough */
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 0x11;
        w->unk974 = 0x708;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, func_005AFD40);
        break;
    case 3:
    case 6:
    case 9:
        timeout_counter_tick();
        break;
    case 4:
        if (guard_selected_room_status() != 0) {
            w->unkF = 3;
            w->unk10 = 8;
            w->unk11 = 0;
            break;
        }
        w->unk974--;
        if (w->unk979 == 0) {
            Room_EnterScreen();
        } else if (w->unk979 == 1) {
            w->unk10++;
        } else if (w->unk979 == 2) {
            w->unkF = 3;
            w->unk10 = 8;
            w->unk11 = 1;
        } else if (w->unk974 <= 0) {
            w->unk10++;
        }
        break;
    case 5:
    case 8:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 0x14;
        func_0055B020(Match_TakeEntryAnswer);
        break;
    case 7:
        w->unkF = 0;
        w->unk10 = 0;
        w->unk11 = 0;
        w->unk979 = -1;
        break;
    case 10:
        if (w->unk11 == 0) {
            w->unkF = 4;
        } else {
            w->unkF = 7;
        }
        w->unk10 = 0;
        w->unk11 = 0;
        w->unk979 = -1;
        break;
    }
}
#else
void func_005AE130(u8 *b) {
    NetFrontWork *w = (NetFrontWork *)b;
    NetListView *v = (NetListView *)b;
    NetMiniData *d;

    switch (w->unk10) {
    case 0:
        w->unk10 = 1;
        timeout_counter_reset();
        w->unk42B = 0xC;
        d = (NetMiniData *)(b + 0x19F8);
        memset(d, 0, sizeof(NetMiniData));
        func_00822A30(d);
        /* match: the entry (the front work's unk4) read through the byte view, so each store through d reloads it */
        d->id = v->e[*(s16 *)&D_0062E230[4]].id;
        d->kind = (s8)v->e[*(s16 *)&D_0062E230[4]].kind;
        d->sub = (s8)v->e[*(s16 *)&D_0062E230[4]].sub;
        d->scenario = D_00306645[0];
        cnLBS_Send_UserMiniData(d, sizeof(NetMiniData), func_005AFA90);
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 0x10;
        w->unk974 = 0x708;
        w->unk979 = -1;
        cnLBS_RoomEntry((u16)cnLbc_CheckInFloorOrder(2), D_005FFF42, func_005AFD40);
        break;
    case 3:
    case 6:
        timeout_counter_tick();
        break;
    case 4:
        w->unk974--;
        if (w->unk979 == 0) {
            Room_EnterScreen();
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
        func_0055B020(func_005AFCC0);
        break;
    }
}
#endif

#ifdef VERSION_F2
/* File 2 goes straight on: its rooms are not tied to a scenario file. */
void check_selected_room_region(NetFrontWork *w) {
    if (guard_selected_room_status() != 0) {
        w->unkF = 4;
        w->unk10 = 0;
    } else {
        w->unkF++;
        w->unk10 = 0;
    }
}
#else
void check_selected_room_region(NetFrontWork *w) {
    u32 scenario;
    s32 n;

    if (guard_selected_room_status() != 0) {
        w->unkF = 4;
        w->unk10 = 0;
        return;
    }
    switch (w->unk10) {
    case 0:
        n = cnLbc_CheckInFloorOrder(2) - 1;
        scenario = (u32)(D_00629614[n].attr & 0xF00000) >> 20;
        if (D_00306645[0] == scenario) {
            w->unkF++;
            w->unk10 = 0;
        } else {
            w->unk10++;
            w->unk49D = scenario;
        }
        break;
    case 1:
        create_predefined_modal_text_callback(-0x60);
        w->unk16 = 0x10;
        w->unk10++;
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unk10++;
        }
        break;
    case 3:
        if (input_pressed(0x30) != 0) {
            w->unkE = 1;
            w->unkF = 0;
            w->unk10 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            request_bank12_sound_by_event(1);
        }
        break;
    }
}
#endif

extern u8 D_003065A1[];
extern NetRoomAttr D_00629614[];
s32 guard_selected_room_status();
void confirm_resident_mode_switch(NetFrontWork *, s32);
s32 cnLbc_CheckInFloorOrder(s32);
void create_predefined_modal_text_callback();
void request_modal_close_by_id_or_all_marker(s32);
void request_bank12_sound_by_event(s32);
s32 input_pressed(s32);

/* Checks the chosen room's restrictions (attribute bits 0x10000 and 0x20000) against D_003065A1 and goes on, asks
   (confirm_resident_mode_switch) or refuses with message -0x5F. */
void check_room_mode_compat(NetFrontWork *w) {
    s32 attr;
    s32 n;

    switch (w->unk10) {
    case 0:
        if (guard_selected_room_status() != 0) {
            w->unkF = 4;
            w->unk10 = 0;
            w->unk11 = 0;
        } else {
            n = cnLbc_CheckInFloorOrder(2) - 1;
            attr = D_00629614[n].attr;
            if (attr & 0x10000) {
                if (D_003065A1[0] == 2) {
                    w->unk10 = 3;
                    w->unk11 = 0;
                    w->unk966 = 1;
                } else {
                    w->unkF = 0;
                    w->unk10 = 0;
                    w->unk11 = 0;
                }
            } else if (attr & 0x20000) {
                if (D_003065A1[0] == 2) {
                    w->unkF = 0;
                    w->unk10 = 0;
                    w->unk11 = 0;
                } else if (D_003065A1[0] != 0) {
                    w->unk10 = 1;
                    w->unk11 = 0;
                    w->unk966 = 1;
                } else {
                    w->unk10 = 2;
                    w->unk11 = 0;
                }
            } else {
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
            }
        }
        break;
    case 1:
        confirm_resident_mode_switch(w, 1);
        break;
    case 2:
        switch (w->unk11) {
        case 0:
            create_predefined_modal_text_callback(-0x5F);
            w->unk16 = 0x10;
            w->unk11++;
            break;
        case 1:
            if (--w->unk16 < 0) {
                w->unk16 = 0;
                w->unk11++;
            }
            break;
        case 2:
            if (input_pressed(0x30) != 0) {
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
                request_bank12_sound_by_event(1);
            }
            break;
        }
        break;
    case 3:
        confirm_resident_mode_switch(w, 0);
        break;
    }
}

extern u8 D_0062DCEA[], D_0062DCEB[];
s32 guard_selected_room_status();
void func_0034AA60();
void net_action_if_link_ready();
void create_modal_with_choice_cursor();
void create_predefined_modal_text_callback();
void request_modal_close_by_id_or_all_marker(s32);
void request_bank12_sound_by_event(s32);
void begin_resource_root_switch(s32);
s32 service_resource_root_switch(void);
s32 input_pressed(s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);

/* Asks yes or no before entering a restricted room (message -0x55 or -0x54), then runs the dialog of begin_resource_root_switch
   and its answer; kind picks the messages. */
void confirm_resident_mode_switch(NetFrontWork *w, s32 kind) {
    if (guard_selected_room_status() != 0) {
        w->unkF = 4;
        w->unk10 = 0;
        w->unk11 = 0;
        w->unk456 = 1;
        if (w->unk966 == 0) {
            func_0034AA60();
            net_action_if_link_ready(BY_GAME(0x3D, 0x3));
        }
        return;
    }
    switch (w->unk11) {
    case 0:
        w->unk43C = 1;
        w->unk43F = 0;
        w->unk11++;
        if (kind != 0) {
            create_modal_with_choice_cursor(-0x55, &w->unk43C);
        } else {
            create_modal_with_choice_cursor(-0x54, &w->unk43C);
        }
        break;
    case 1:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 0x50 ||
            (D_0062DCEA[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
            if (w->unk43C != 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 0x4F || D_0062DCEA[0] == 0x2B) {
            if (w->unk43C == 0) {
                request_bank12_sound_by_event(0);
            }
            w->unk43C = 1;
        } else if (input_pressed_L() != 0) {
            if (w->unk43C == 0) {
                w->unk11++;
                w->unk43F = 1;
                w->unk16 = 8;
                w->unk456 = 0;
            } else {
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                request_modal_close_by_id_or_all_marker(0x4C);
            }
            request_bank12_sound_by_event(1);
        } else if (input_pressed_R() != 0) {
            w->unkE = 1;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unk11++;
            w->unk43F = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            begin_resource_root_switch(kind);
        }
        break;
    case 3:
        switch (service_resource_root_switch()) {
        case 1:
            w->unk966 = 0;
            break;
        case 0:
            w->unk966 = 1;
            func_0034AA60();
            net_action_if_link_ready(BY_GAME(0x3D, 0x3));
            if (kind != 0) {
                create_predefined_modal_text_callback(-0x5C);
            } else {
                create_predefined_modal_text_callback(-0x5D);
            }
            w->unk11++;
            w->unk16 = 0x5A;
            break;
        case -1:
            w->unk11 = 5;
            func_0034AA60();
            net_action_if_link_ready(BY_GAME(0x3D, 0x3));
            create_predefined_modal_text_callback(-0x53);
            w->unk16 = 0x1E;
            break;
        }
        break;
    case 4:
        if (--w->unk16 < 0) {
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk456 = 1;
        }
        break;
    case 5:
        if (--w->unk16 < 0) {
            w->unk11++;
            w->unk16 = 0x5A;
        }
        break;
    case 6:
        w->unk16--;
        if (input_pressed(0x30) != 0 || w->unk16 < 0) {
            w->unkE = 1;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
            w->unk456 = 1;
        }
        break;
    }
}

s32 guard_selected_room_status(void) {
    s32 n;

    n = cnLbc_CheckInFloorOrder(2) - 1;
    switch (D_0062960E[n].unk0) {
    case 3:
    case 4:
        return 0;
    }
#ifdef VERSION_F2
    D_0062E673[0] = 1;
#else
    D_0062E23F[0] = 4;
    D_0062E673[0] = 1;
    D_0062E240[0] = 0;
#endif
    clear_task_busy_flag((u8 *)D_0062E230);
    D_0062E66E[0] = 0;
    D_0062E66D[0] = 0x4C;
    SoftKeyboard_exit();
    request_modal_close_by_id_or_all_marker(0x4C);
    return 1;
}

/* Runs the step byte 0xf of o selects. */
void dispatch_room_leave_modal(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        schedule_leave_after_error(o);
        break;
    case 1:
        acknowledge_room_error(o);
        break;
    case 2:
        func_005AEDA0(o);
        break;
#ifdef VERSION_F2
    case 3:
        Lobby_StepEnterLevels(o);
        break;
#endif
    }
}

void timeout_counter_tick();
void func_005AFBD0();
void func_0055A4B0(void (*)());

void schedule_leave_after_error(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        create_modal_for_tagged_text(0x14, w + BY_GAME(0x5C8, 0x5E4));
        *(s16 *)(w + 0x16) = 0x2E;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x11, 0x12);
        func_0055A4B0(func_005AFBD0);
        break;
    case 3:
        timeout_counter_tick();
        break;
    }
}

void func_005AFC50();
void func_0055B020(void (*)());

void create_modal_for_tagged_text();
void create_predefined_modal_text_callback();
void request_modal_close_by_id_or_all_marker(s32);
s32 input_pressed(s32);
void alloc_room_browser_rows();

/* Shows message w->unk15 until 0x20 or 0x10, then goes on by the entry chosen (unk94C). */
void acknowledge_room_error(NetFrontWork *w) {
    s8 msg;

    switch (w->unk10) {
    case 0:
        w->unk10++;
        msg = w->unk15;
        if (msg == 0x14) {
            create_modal_for_tagged_text(0x14, w->unk5C8);
        } else {
            create_predefined_modal_text_callback(msg);
        }
        break;
    case 1:
        if (input_pressed(0x30) != 0) {
            switch (w->unk94C) {
            case 0:
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                break;
            case 1:
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                break;
            case 2:
                w->unkE = 1;
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                break;
            case 3:
                w->unkE = 2;
                w->unkF = 1;
                w->unk10 = 0;
                w->unk11 = 0;
                break;
            case 4:
                w->unkE = BY_GAME(1, 0);
                w->unkF = 0;
                w->unk10 = 0;
                w->unk11 = 0;
                w->unk444 = 0;
                w->unk445 = 0;
                w->unk94C = 1;
                alloc_room_browser_rows();
                break;
            }
            w->unk440 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

void func_005AEDA0(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        create_modal_for_tagged_text(0x14, w + BY_GAME(0x5C8, 0x5E4));
        *(s16 *)(w + 0x16) = 0x2E;
        break;
    case 1:
        if (--*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x12, 0x13);
        func_0055B020(func_005AFC50);
        break;
    case 3:
        timeout_counter_tick();
        break;
    }
}

typedef struct { s16 x, y; } NetRowPos;
extern NetRowPos D_005E9800[];
extern s8 D_0062E674[];
extern NetRowFlag D_0062960F[];

extern u8 D_0062DCC2[];
void clear_overlay_callback_pool(void);
void draw_room_browser_rows_status_details_and_selection_highlight();
void update_room_mode_icon();
void roomlist_row_marker_widget_cb();
void spawn_room_header_widget();
void enable_special_black_overlay_pass(void);

/* The five-row room list's widgets: the frame, then for each row its three texts, its marker and its cursor
   (update_room_mode_icon); the page's table widgets last. Gives up when the widgets run out. */
void alloc_room_browser_rows(void) {
    NetWidget *o;
    s32 i;

    clear_overlay_callback_pool();
    D_0062E66D[0] = -1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = BY_GAME(0x3E, 0x42);
    o->unk30 = 1;
    for (i = 0; i < 5; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 0;
        o->unk22 = BY_GAME(0x45, 0x49);
        o->unkC = (void *)draw_room_browser_rows_status_details_and_selection_highlight;
        o->unk3 = i;
        o->unk2 = 2;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 0;
        o->unk22 = BY_GAME(0x43, 0x47);
        o->unkC = (void *)draw_room_browser_rows_status_details_and_selection_highlight;
        o->unk3 = i;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 0;
        o->unk22 = BY_GAME(0x44, 0x48);
        o->unkC = (void *)draw_room_browser_rows_status_details_and_selection_highlight;
        o->unk3 = i;
        o->unk2 = 1;
        o->unk2C = 0xFF804000;
        o->unk3A = 1;
        o->unk24 |= 0x400;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x5F, 0x63);
        o->unkC = (void *)roomlist_row_marker_widget_cb;
        o->unk3 = i;
        o->unk30 = 1;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x60, 0x64);
        o->unkC = (void *)update_room_mode_icon;
        o->unk3 = i;
        o->unk30 = 1;
    }
    spawn_menu_widgets_from_table(8, 0, D_0062DCC2, 0);
    spawn_room_header_widget(6);
    enable_special_black_overlay_pass();
}

/* views of the room list's entries (0x15C bytes) at their members' addresses */
extern NetRoomAttr D_00629614[];
extern s8 D_0062E230[];
s32 func_005432C0(void);
char *resolve_profile_record_name(s8);

/* The cursor of the five-row room list (row w->unk3 from the list's first, unk444): beside the room's name, its
   shape by the room's attribute bits 20-23; lit while the room is open (state 3) and the pad is free. */
void update_room_mode_icon(NetWidget *w) {
    NetFrontWork *f = (NetFrontWork *)D_0062E230;
    s32 *attr;
    s32 k;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk1 = 1;
        w->unk30 = 0;
    case 1:
        k = (s8)(f->unk444 + w->unk3);
#ifdef VERSION_F2
        if (D_0062960E[k].unk0 >= 3) {
#else
        if (D_0062960E[k].unk0 == 3) {
#endif
            if (func_005432C0() != 0) {
                w->unk1 = 1;
            } else {
                w->unk1 = 0;
            }
        } else {
            w->unk1 = 0;
        }
        attr = &D_00629614[k].attr;
        w->unk26 = strlen(resolve_profile_record_name(*(s8 *)attr)) * 0xA + 0x70;
        w->unk28 = w->unk3 * 0x38 + 0x77;
        w->unk22 = ((u32)(*attr & 0xF00000) >> 20) + BY_GAME(0x60, 0x64);
        break;
    }
}

void roomlist_row_marker_widget_cb(s8 *w) {
    switch (w[4]) {
    case 0:
        w[4]++;
        *(s16 *)(w + 0x26) = D_005E9800[w[3]].x;
        *(s16 *)(w + 0x28) = D_005E9800[w[3]].y;
    case 1:
        if (D_0062960F[D_0062E674[0] + w[3]].unk0 != 0) {
            w[1] = 1;
        } else {
            w[1] = 0;
        }
        break;
    case 2:
        release_overlay_callback_record(w);
        break;
    }
}

extern s8 D_0062E66D[];
extern WidgetDef *D_005E9A00[], D_005E9820[];
extern NetMenuPos D_005E9A10[];
void clear_overlay_callback_pool(void);
void spawn_room_header_widget();
void enable_special_black_overlay_pass(void);
void place_room_config_field_frames();
void animate_pulsing_arrows_beside_active_room_configuration_value();
u8 *alloc_menu_widget_obj();

/* Builds a room entry dialog's widgets: kind 0 and 1 the question and its two texts, 2 the same with the texts off,
   3 three of D_005E9820's; then the kind's table (D_005E9A00) and its header. */
extern s8 D_0062E230[], D_0062E65B[], D_0062E23F[], D_0062E23E[];
extern u8 D_0062E7F8[];
extern u8 D_0062DCC2[], PlazaInfo[];
void cnLBS_Get_AllocationProgressCount(s32 *);
void create_progress_overlay(s32);
void progress_gauge_advance(void);
void progress_gauge_dismiss(void);
void func_0055A630(u16 *);
void cnLBS_Read_PlazaName(u16, u8 *);
void func_0055A700(u16, u8 *);
void func_0055A980(u16, u8 *);
void cnLBS_Get_RoomJoinInfo(u16, u16 *, u16 *, u16 *, u16 *, u16 *);
void cnLBS_Get_LobbyStatus(u16, u8 *);
void cnLBS_Get_RoomProperty(u16, s32 *);
void cnLBS_Get_ServerMessage(void *);
void request_modal_close_by_id_or_all_marker(s32);

/* The plaza list's answer (cnLBS_Read_RoomAllocation): while it runs (val 2), moves the progress gauge; done
   (val 0), reads every plaza's entry into PlazaInfo; else keeps the server's message. */
void consume_room_browse_results(NetResult res) {
    s8 sub = res.unk1[0];

    if (D_0062E230[0] != 6 && (u8)(u8)D_0062E65B[0] == BY_GAME(8, 9)) {
        if (res.val == 2) {
            switch ((s8)sub) {
            case 10: {
                s32 count;

                cnLBS_Get_AllocationProgressCount(&count);
                create_progress_overlay(count);
                break;
            }
            case 11:
                progress_gauge_advance();
                break;
            }
        } else if (res.val == 0) {
            s32 i;

            func_0055A630((u16 *)D_0062DCC2);
            for (i = 0; i < *(u16 *)D_0062DCC2; i++) {
                NetPlazaInfo *p = &((NetPlazaInfo *)PlazaInfo)[i];

                p->unk0 = i + 1;
                cnLBS_Read_PlazaName(i + 1, &p->unkE);
                func_0055A700(i + 1, (u8 *)&p->unk2);
                func_0055A980(i + 1, p->unk18);
                cnLBS_Get_RoomJoinInfo(i + 1, &p->unk4, &p->unk6, &p->unk8, &p->unkA, &p->unkC);
                cnLBS_Get_LobbyStatus(i + 1, &p->unkF);
                cnLBS_Get_RoomProperty(i + 1, &p->unk14);
            }
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 0;
            D_0062E23E[0]++;
            request_modal_close_by_id_or_all_marker(0x4C);
            progress_gauge_dismiss();
        } else {
            D_0062E65B[0] = 0;
            D_0062E23F[0] = 0;
            D_0062E23E[0]++;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void rebuild_room_views(s32 kind) {
    s8 k;
    NetWidget *o;
    WidgetDef *d;
    s32 j;

    D_0062E66D[0] = -1;
    clear_overlay_callback_pool();
    k = kind;
    switch (k) {
    case 0:
    case 1:
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4C, 0x50);
        o->unkC = (void *)place_room_config_field_frames;
        o->unk2 = 2;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4D, 0x51);
        o->unkC = (void *)place_room_config_field_frames;
        o->unk2 = 2;
        o->unk3 = 1;
        for (j = 0; j < 2; j++) {
            o = (NetWidget *)allocate_first_free_overlay_callback();
            o->unk0 = 1;
            o->unk1 = 1;
            o->unk2 = j;
            o->unk3 = 1;
            o->unk22 = j + BY_GAME(0xC4, 0xD9);
            o->unkC = (void *)animate_pulsing_arrows_beside_active_room_configuration_value;
        }
        goto last;
    case 2:
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4C, 0x50);
        o->unkC = (void *)place_room_config_field_frames;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4D, 0x51);
        o->unkC = (void *)place_room_config_field_frames;
        o->unk3 = 1;
        for (j = 0; j < 2; j++) {
            o = (NetWidget *)allocate_first_free_overlay_callback();
            o->unk0 = 1;
            o->unk1 = 1;
            o->unk2 = j;
            o->unk3 = 0;
            o->unk22 = j + BY_GAME(0xC4, 0xD9);
            o->unkC = (void *)animate_pulsing_arrows_beside_active_room_configuration_value;
        }
    last:
        o = (NetWidget *)allocate_first_free_overlay_callback();
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x4C, 0x50);
        o->unkC = (void *)place_room_config_field_frames;
        o->unk2 = 1;
        break;
    case 3:
        for (j = 0; (u32)j < 3; j++) {
            d = &D_005E9820[j];
            o = (NetWidget *)alloc_menu_widget_obj(d);
            if (o == NULL) {
                return;
            }
            o->unk26 = D_005E9A10[d->pos].x;
            o->unk28 = D_005E9A10[d->pos].y;
            o->unk2 = kind & 0xFF;
            if (j == 2) {
                o->unk2C = 0x32003CFF;
            }
            o->unk30 = 1;
        }
        break;
    }
    for (d = D_005E9A00[k]; d->kind >= 0; d++) {
        o = (NetWidget *)alloc_menu_widget_obj(d);
        if (o == NULL) {
            return;
        }
        o->unk26 = D_005E9A10[d->pos].x;
        o->unk28 = D_005E9A10[d->pos].y;
        o->unk2 = kind & 0xFF;
        o->unk30 = 1;
    }
    if (k == 1) {
        spawn_room_header_widget(0x1C);
    } else if (kind == 0 || k == 2) {
        spawn_room_header_widget(0xB);
    }
    enable_special_black_overlay_pass();
}

void enable_frontend_record(u8 *o) {
    o[1] = 1;
    *(s32 *)(o + 0x30) = 0;
    *(s32 *)(o + 0x34) = -0x1A;
}

extern s8 D_00630E54[];
typedef struct { u8 unk0[0x3A8]; } NetSlot3A8;
typedef struct { u8 unk0[0xC8]; s16 unkC8; s16 unkCA; u8 unkCC[0x3A8 - 0xCC]; } NetRoom3A8;
typedef struct { u8 unk0[BY_GAME(0x2C40, 0x2E88)]; NetRoom3A8 rooms[8]; } NetRoomView;

s32 func_005432C0(void);
char *resolve_profile_record_name(s8);
s32 read_profile_record_byte_one_when_valid(s8);
unsigned int strlen(const char *);
extern s16 gLobbyDialogGrow[];

void place_scenario_icon_in_config(s8 *w) {
    char *s;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 1;
    case 1:
        if (func_005432C0() != 0) {
            w[1] = 1;
        } else {
            w[1] = 0;
        }
        if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != 0) {
            *(s16 *)(w + 0x26) = strlen(s) * 10 + 0x84;
            *(s16 *)(w + 0x28) = 0x6C;
            *(s16 *)(w + 0x22) = (s8)read_profile_record_byte_one_when_valid(*(s8 *)gLobbyDialogGrow) + BY_GAME(0x5F, 0x63);
        } else {
            w[1] = 0;
        }
        break;
    }
}

/* where the room entry dialog's widgets go, by the dialog's step: position, frame and lit frame */
typedef struct {
    s16 x;
    s16 y;
    s16 frame;
    s16 lit;
} NetDlgFrame;
extern NetDlgFrame D_005E9A50[], D_005E9A98[];
/* match: the steps (D_0062E230 + 0x8D7/0x8D8) read through a byte view, so every store through w reloads them */
extern u8 D_0062EB07[], D_0062EB08[];
extern s16 D_0062E234[];
extern NetListEntry D_0062E24A[];

extern u8 D_005FFF40[], D_005FFF41[], D_005FFF42[], D_005FFF52[], D_005FFF94[];
extern char **D_005DE254[], **D_005DE250[], **D_005DE1E4[], **D_005DE1E8[], **D_005DE1EC[], **D_005DE1F0[];
extern char D_005FA4D0[], D_005FA4D8[], D_005FA4F0[], D_005FA508[];
extern char *D_005DE358[];
char *get_default_char_name_table_2(s32);
char *get_alternate_character_name(s32);
s32 lookup_id_to_index(s32);
int sprintf(char *, const char *, ...);

/* The room entry page: the headings, the room's name and rule (marks stand in for a blank one), each found room's
   name and first member, the chosen scenario's name and the chosen character with its title. */
void draw_editable_room_name_password_rules_and_character_summary(s8 *w);
void draw_editable_room_name_password_rules_and_character_summary(s8 *w) {
    char buf[0x80];
    char *s;
    char *name;
    s32 n;
    s32 j;
    s32 cnt;
    s32 y;
    NetFoundRoom *r;
    s32 i;
    s32 len;
    s32 k;

    if (w[4] == 0) {
        if ((s8)w[3] >= 2 && (s8)w[3] - 2 >= D_005FFF94[0]) {
            release_overlay_callback_record();
            return;
        }
        w[4]++;
        w[1] = 1;
    }
    if ((s8)w[3] >= 0) {
        return;
    }
    ui_draw_set_size(0x10);
    ui_draw_set_color(0x15);
    func_00542BF0(0x48, 0x3C, 0, D_005DE250[0][0]);
    func_00542BF0(0x130, 0x3C, 0, D_005DE254[0][0]);
    ui_draw_set_size(0x12);
    if (D_005FFF40[0] == 1) {
        ui_draw_set_color(0);
        func_00542BF0(0x48, 0x56, 0, D_005DE1E4[0][0]);
        if (*(s8 *)D_0062EB07 == 0) {
            ui_draw_set_color(0xF);
        }
        strcpy(buf, (char *)D_005FFF52);
        len = strlen(buf);
        if (len == 0) {
            func_00542BF0(0x130, 0x56, 0, buf);
            for (i = len / 2; i < 10; i++) {
                func_00542BF0(i * 0x12 + 0x130, 0x56, 0, D_005FA4D0);
            }
        } else {
            func_00542BF0(0x130, 0x56, 0, buf);
        }
    } else {
        ui_draw_set_color(2);
        func_00542BF0(0x48, 0x56, 0, D_005DE1E4[0][0]);
        if (*(s8 *)D_0062EB07 == 0) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        strcpy(buf, (char *)D_005FFF52);
        strlen(buf);
        func_00542BF0(0x130, 0x56, 0, buf);
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x12);
    if (D_005FFF41[0] != 1) {
        ui_draw_set_color(2);
    }
    func_00542BF0(0x48, 0x72, 0, D_005DE1E8[0][0]);
    if (*(s8 *)D_0062EB07 == 1) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    if (D_005FFF41[0] == 1) {
        strcpy(buf, (char *)D_005FFF42);
        n = strlen(buf);
        if (n == 0) {
            func_00542BF0(0x130, 0x72, 0, buf);
            for (len = n / 2; len < 4; len++) {
                func_00542BF0(len * 0x12 + 0x130, 0x72, 0, D_005FA4D0);
            }
        } else {
            func_00542BF0(0x130, 0x72, 0, buf);
        }
    } else {
        func_00542BF0(0x130, 0x72, 0, D_005DE1EC[0][0]);
    }
    j = 0;
    cnt = D_005FFF94[0];
    ui_draw_set_size(0x12);
    for (k = 0; k < cnt; k++, j++) {
        memset(buf, 0, 0x80);
        ui_draw_set_color(0);
        r = (NetFoundRoom *)(D_005FFF40 + j * 0x14A8);
        if (r->unk98 != 1) {
            ui_draw_set_color(2);
        }
        strcpy(buf, r->name);
        strlen(buf);
        y = (k + 2) * 0x1C + 0x56;
        func_00542BF0(0x48, y, 0, buf);
        if (*(s8 *)D_0062EB07 == k + 2) {
            ui_draw_set_color(0xF);
        } else {
            ui_draw_set_color(0);
        }
        strcpy(buf, r->member[r->unk9A]);
        strlen(buf);
        func_00542BF0(0x130, y, 0, buf);
    }
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    func_00542BF0(0x48, 0x136, 0, D_005FA4D8);
    if (*(s8 *)D_0062EB07 == 8) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != NULL) {
        func_00542BF0(0x130, 0x136, 0, s);
    }
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    func_00542BF0(0x48, 0x152, 0, D_005FA4F0);
    if (*(s8 *)D_0062EB07 == 9) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    if ((s8)D_0062E24A[D_0062E234[0]].kind == 0) {
        if ((name = get_default_char_name_table_2(D_0062E24A[D_0062E234[0]].id)) != NULL) {
            s8 t = D_0062E24A[D_0062E234[0]].sub;

            if (t != 0) {
                sprintf(buf, D_005FA508, name, D_005DE358[(s8)(s32)t]);
                func_00542BF0(0x148, 0x152, 0, buf);
            } else {
                func_00542BF0(0x148, 0x152, 0, name);
            }
        }
    } else {
        n = lookup_id_to_index(D_0062E24A[D_0062E234[0]].id);
        if (n >= 0) {
            if ((s = get_alternate_character_name(n)) != NULL) {
                func_00542BF0(0x148, 0x152, 0, s);
            }
        }
    }
    ui_draw_set_size(0x12);
    if (*(s8 *)D_0062EB07 == 0xA) {
        ui_draw_set_color(0xF);
    } else {
        ui_draw_set_color(0);
    }
    func_00542BF0(0x11C, 0x16E, 0, D_005DE1F0[0][0]);
}

/* The room entry dialog's frames (w->unk2 0: the question, by D_0062EB07; 2: the texts, by D_0062EB08), lit ones
   cycling their colour; 1: the chosen scenario's picture. */
void place_room_config_field_frames(NetWidget *w) {
    s32 n;
    s32 step = w->unk2;

    if (step == 0) {
        w->unk26 = D_005E9A50[*(s8 *)D_0062EB07].x;
        w->unk28 = D_005E9A50[*(s8 *)D_0062EB07].y;
        w->unk22 = D_005E9A50[*(s8 *)D_0062EB07].frame;
        if (w->unk3 != 0) {
            w->unk22 = D_005E9A50[*(s8 *)D_0062EB07].lit;
            if (w->unk4 == 0) {
                w->unk4++;
                w->unk2C = 0xFF804000;
                w->unk3A = 1;
                w->unk24 |= 0x400;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
        }
    } else if ((u8)step == 1) {
        w->unk1 = 1;
        w->unk26 = 0x130;
        w->unk28 = 0x150;
        n = D_0062E234[0];
        if ((s8)D_0062E24A[n].kind != 0) {
            w->unk22 = BY_GAME(0xC1, 0xD6);
        } else {
            w->unk22 = D_0062E24A[n].id + BY_GAME(0xB9, 0xCE);
        }
    } else {
        w->unk26 = D_005E9A98[*(s8 *)D_0062EB08].x;
        w->unk28 = D_005E9A98[*(s8 *)D_0062EB08].y;
        w->unk22 = D_005E9A98[*(s8 *)D_0062EB08].frame;
        if (w->unk3 != 0) {
            w->unk22 = D_005E9A98[*(s8 *)D_0062EB08].lit;
            if (w->unk4 == 0) {
                w->unk4++;
                w->unk2C = 0xFF804000;
                w->unk3A = 1;
                w->unk24 |= 0x400;
            }
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
        }
    }
}

void func_005B0E70(u8 *o) {
    NetRoom3A8 *r;

    if (D_00630E54[*(s8 *)(o + 3) * 0x3A8] == 0) {
        o[1] = 0;
    } else {
        o[1] = 1;
    }
    r = &((NetRoomView *)D_0062E230)->rooms[*(s8 *)(o + 3)];
    if (r->unkCA != 0) {
        *(s16 *)(o + 0x22) = BY_GAME(0xC1, 0xD6);
    } else {
        *(s16 *)(o + 0x22) = r->unkC8 + BY_GAME(0xB9, 0xCE);
    }
}

void place_scenario_icon_in_summary(u8 *w) {
    char *s;

    *(s32 *)(w + 0x30) = 0;
    if (func_005432C0() != 0) {
        if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != 0) {
            *(s16 *)(w + 0x26) = strlen(s) * 9 + 0x138;
            *(s16 *)(w + 0x28) = 0x136;
            w[1] = 1;
            *(s16 *)(w + 0x22) = (s8)read_profile_record_byte_one_when_valid(*(s8 *)gLobbyDialogGrow) + BY_GAME(0x5F, 0x63);
        } else {
            w[1] = 0;
        }
    } else {
        w[1] = 0;
    }
}

typedef struct { u8 unk0[4]; u8 unk4[8]; u32 unkC[4]; } NetUnlocks;
extern NetUnlocks D_00301D60;

/* NOT USED BY FILE 2: its own is not finished yet. */
void CharChoice_Build(u8 *w) {
    NetListView *v = (NetListView *)w;
    s32 n = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        NetListEntry *e = &v->e[n++];
        u8 bits;

        e->kind = 0;
        e->sub = 0;
        e->id = i;
        bits = D_00301D60.unk4[i];
        for (j = 0; j < 2; j++) {
            if (bits & (1 << j)) {
                e = &v->e[n++];
                e->kind = 0;
                e->id = i;
                e->sub = j + 1;
            }
        }
    }
    for (i = 0; i < 128; i++) {
        if (D_00301D60.unkC[i >> 5] & (1 << (i % 32))) {
            v->e[n].kind = 1;
            v->e[n].sub = 0;
            v->e[n].id = D_00358F00[i].id + 1;
            n++;
        }
    }
    v->count = n;
}

s32 lookup_id_to_index(s32 id) {
    s32 i = 0;

    for (;;) {
        if (D_00358F00[i].id == 999) {
            i = -1;
            break;
        }
        if (id - 1 == D_00358F00[i].id) {
            break;
        }
        i++;
    }
    return i;
}

void reset_joined_room_selection();
void refresh_joined_room_directory(u8 *b);
void service_room_ready_menu();
void request_ready_action();
void wait_ready_callback();
void func_005B2040();
void func_005B2660();
void func_005B2730();
void screen_advance_step();
s32 func_00542890(u8 *);
void lobby_substate_dispatch(u8 *);
void service_chat_member_selection(u8 *);
void prepare_ctx_state_machine(u8 *, s32);
void service_member_lookup_modal(u8 *);
void func_005A9930(u8 *);

#ifdef VERSION_F2
void lobby_substate_dispatch(u8 *w);
void prepare_ctx_state_machine(u8 *w, s32 other);
void dispatch_joined_room_modes(u8 *w) {
    s32 r;

    if (func_00542890(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            lobby_substate_dispatch(w);
            break;
        case 1:
            MemberPage_Run(w);
            break;
        case 7:
            prepare_ctx_state_machine(w, 0);
            break;
        case 6:
            prepare_ctx_state_machine(w, 1);
            break;
        case 3:
            r = Mailbox_Run(w);
            if (r == 1 || r == -2) {
                Mailbox_Close(w);
                w[0xF] = 6;
            }
            break;
        case 10:
            if (playerlist_ui_dispatch() != 0) {
                PlayerList_Leave(w);
                w[0xF] = 6;
            }
            break;
        }
    }
}
#else
void dispatch_joined_room_modes(u8 *w) {
    if (func_00542890(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            lobby_substate_dispatch(w);
            break;
        case 1:
            service_chat_member_selection(w);
            break;
        case 7:
            prepare_ctx_state_machine(w, 0);
            break;
        case 6:
            prepare_ctx_state_machine(w, 1);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        case 3:
            func_005A9930(w);
            break;
        }
    }
}
#endif

/* Runs the step byte 0xf of o selects. */
void lobby_substate_dispatch(u8 *o) {
    switch (*(s8 *)(o + 0xf)) {
    case 0:
        reset_joined_room_selection(o);
        break;
    case 1:
        refresh_joined_room_directory(o);
        break;
    case 2:
        screen_advance_step(o);
        break;
    case 3:
        service_room_ready_menu(o);
        break;
    case 4:
        request_ready_action(o);
        break;
    case 5:
        wait_ready_callback(o);
        break;
    case 6:
        func_005B2040(o);
        break;
    case 7:
        func_005B2660(o);
        break;
    case 8:
        func_005B2730(o);
        break;
    }
}

#ifdef VERSION_F2
extern u8 D_0062EB07[], D_0062EB08[];
extern u8 D_0062EB7E[];
void reset_joined_room_selection(s8 *w) {
    if (w[0x975] != 0 || w[0x976] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[0x563] = 0;
    clear_overlay_callback_pool();
    if ((s8)D_0062EB7E[0] != 0) {
        D_0062EB06[0] = 1;
        D_0062EB08[0] = 1;
    } else {
        D_0062EB06[0] = 0;
        D_0062EB08[0] = 0;
    }
    D_0062EB07[0] = 0;
    *(s32 *)(w + 0x97C) = 0x3C;
    *(s32 *)(w + 0x980) = 0x14;
    w[0x977] = 0;
}
#else
void reset_joined_room_selection(s8 *w) {
    w[0x8D6] = 0;
    w[0x8D7] = 0;
    w[0x8D8] = 0;
    w[0x448] = 0;
    if (w[0x94D] != 0 || w[0x94E] != 0) {
        w[0xF] = 4;
        w[0x10] = 0;
    } else {
        w[0xF]++;
        w[0x10] = 0;
    }
    w[0x547] = 0;
    clear_overlay_callback_pool();
    *(s32 *)(w + 0x954) = 0x3C;
    *(s32 *)(w + 0x958) = 0x14;
    w[0x94F] = 0;
}
#endif

extern u8 PlazaInfo[], D_005FFF40[], D_005FFF41[], D_005FFF52[], D_005FFF92[], D_005FFF94[];
void func_005B3E70();
void func_005B3F00();
void func_005B3C00();
void func_005B3D30();
void func_005B3DB0();
void func_005B3E10();
void func_005B3C90();
void func_005B3FE0();
void cnLBS_Read_RoomName(u16, void (*)());
void func_0055AB90(u16, void (*)());
void cnLBS_Read_RoomMemberList(u16, void (*)());
void LobbyReq_Level2Name(u16, void (*)());
void func_0055C6A0(u16, void (*)());
void func_0055F0E0(u16, void (*)());
void func_0055B090(u16, void (*)());
void cnLBS_Read_RoomRuleAllocation(u16, void (*)());
void snapshot_area_data_block(u16, void *);
void create_predefined_modal_text_callback();
void request_modal_close_by_id_or_all_marker(s32);
s32 cnLbc_CheckInFloorOrder(s32);
void timeout_counter_reset();
char *strcpy(char *, const char *);

/* Searches the plaza's rooms: asks for their names, members and rules, copies the snapshot's rooms and members to
   D_005FFF40 and picks up the chosen plaza's name. */
void refresh_joined_room_directory(u8 *b) {
    s32 k;
    NetSnapRoom *s;
    s32 i;
    NetFrontWork *w = (NetFrontWork *)b;
    NetSnapList list;
    NetFoundRoom *r;
    u16 id = cnLbc_CheckInFloorOrder(2);
    u8 *n;

    switch (w->unk10) {
    case 0:
        w->unk10++;
        memset(PlazaInfo, 0, 0x28C8);
        memset(D_005FFF40, 0, 0x29555);
        for (i = 29; i >= 0; i--) {
            ((NetPlazaInfo *)PlazaInfo)[i].unk0 = i + 1;
        }
        timeout_counter_reset();
        cnLBS_Read_RoomName(id, func_005B3E70);
        func_0055AB90(id, func_005B3F00);
        cnLBS_Read_RoomMemberList(id, func_005B3C00);
        LobbyReq_Level2Name(id, func_005B3D30);
        func_0055C6A0(id, func_005B3DB0);
        func_0055F0E0(id, func_005B3E10);
        func_0055B090(id, func_005B3C90);
        w->unk16 = 0x10;
        create_predefined_modal_text_callback(0x76);
        break;
    case 1:
        w->unk10++;
        break;
    case 2:
        w->unk10++;
        break;
    case 3:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            timeout_counter_reset();
            w->unk42B = BY_GAME(0x15, 0x16);
            cnLBS_Read_RoomRuleAllocation(cnLbc_CheckInFloorOrder(2), func_005B3FE0);
        }
        break;
    case 4:
        timeout_counter_tick();
        break;
    case 5:
        w->unk10++;
        snapshot_area_data_block(cnLbc_CheckInFloorOrder(2), &list);
        D_005FFF40[0] = list.room[0].unk0[0];
        D_005FFF41[0] = list.room[0].unk0[1];
        D_005FFF94[0] = list.room[0].unk0[2];
        for (i = 0; i < D_005FFF94[0]; i++) {
            s = &list.room[i];
            r = (NetFoundRoom *)(D_005FFF40 + i * 0x14A8);
            strcpy(r->name, s->name);
            r->unk98 = s->unk45;
            r->count = s->count;
            r->unk99 = r->unk9A = s->unk47;
            for (n = &r->count, k = 0; k < *n; k++) {
                strcpy(r->member[k], s->member[k]);
            }
        }
        break;
    case 6:
        w->unkF = 4;
        w->unk10 = 0;
        w->unk94D = 1;
        i = (u16)(cnLbc_CheckInFloorOrder(2) - 1);
        strcpy((char *)D_005FFF52, (char *)((NetPlazaInfo *)PlazaInfo)[i].unk18);
        D_005FFF92[0] = D_0062960F[i].unk0;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    }
}

void screen_advance_step(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
}

s32 func_005A7CE0(void);
s32 func_005A7C90(void);
s32 input_pressed(s32);
s32 cursor_nav_byte(s8 *, s32, s32);
void func_005A8650(s32);
void func_005B3DB0();
void func_0055C6A0(u16, void (*)());
extern u8 D_0062DCC0[];

#ifdef VERSION_F2
void softkbd_try_open(void);
void func_005A3680(s32);
void service_room_ready_menu(u8 *obj) {
    s8 *w = (s8 *)obj;

    if (w[0x977] != 0) {
        w[0x977] = 0;
        func_0055C6A0(D_0062DCC0[0], func_005B3DB0);
    }
    softkbd_try_open();
    if (func_005A7CE0() == 0) {
        w[0x98A] = 1;
        if (input_pressed(0x20) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0x16) = 8;
            w[0x98A] = 0;
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            w[0x8FF] = 1;
            w[0x98A] = 0;
        } else {
            cursor_nav_byte(w + 0x8FF, 1, 3);
        }
    }
    func_005A3680(2);
}
#else
void service_room_ready_menu(u8 *obj) {
    s8 *w = (s8 *)obj;

    if (w[0x94F] != 0) {
        w[0x94F] = 0;
        func_0055C6A0(D_0062DCC0[0], func_005B3DB0);
    }
    if (func_005A7CE0() == 0) {
        w[0x962] = 1;
        if (func_005A7C90() != 0) {
            return;
        }
        if (input_pressed(0x20) != 0) {
            w[0xF]++;
            w[0x10] = 0;
            request_bank12_sound_by_event(1);
            *(s16 *)(w + 0x16) = 8;
            w[0x962] = 0;
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            w[0x8D6] = 1;
            w[0x962] = 0;
        } else {
            cursor_nav_byte(w + 0x8D6, 1, 3);
        }
    }
    func_005A8650(0);
}
#endif

void request_ready_action(u8 *o) {
    ((s8 *)o)[0xF]++;
    o[0x10] = 0;
    o[0x443] = 2;
    timeout_counter_reset();
    o[0x42B] = BY_GAME(0x16, 0x17);
    func_0055FA80(1, func_005B4060);
}

void func_005B2AD0();
void func_005B2B70();
void func_005B2C10();
void func_005B31B0();
void func_005B3B30();

void wait_ready_callback(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        timeout_counter_tick(w);
        break;
    case 1:
        w->unkF++;
        w->unk10 = 0;
        w->unk97E = 0;
        w->unk97D = 0;
        w->unk97B = 0;
        w->unk97A = 0;
        break;
    }
}

extern u16 D_0062E682[], D_0062E684[], D_0062E66A[];
extern s8 D_0062E680[];

void func_0055FA80(s32, void (*)());
void func_005B40E0();
void enter_room_leave_flow(s8 *, s32);

void func_005B3DB0();
void func_0055C6A0(u16, void (*)());
extern u8 D_0062DCC0[];
void build_joined_room_summary(NetFrontWork *);
void build_joined_room_detail_panels_and_menu(NetFrontWork *);
void func_005B5420();
void func_005B2380();
s32 func_005A7CE0();
s32 func_005A7C90();
s32 func_005B39B0();
void cnLBS_MatchStart();
s32 input_pressed(s32);
void *memcpy(void *, const void *, int);
extern s8 D_0062EBAA[];
extern s32 D_003065F4[];

/* The room's member screen: asks for the members again when they change (unk94F), lists them, lets the shown entry
   be browsed (0x80 and 0x40 turn its page, unk97B) and starts the match. */
#ifdef VERSION_F2
void func_005AF620(NetFrontWork *);
void func_005AF780(NetFrontWork *);
void func_005B05D0(NetFrontWork *);
void func_005AD3A0(NetFrontWork *);
s32 RoomList_ShiftShown(NetFrontWork *);
void softkbd_try_open(void);

void func_005B2040(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;

    if (w->unk94F != 0) {
        w->unk94F = 0;
        func_0055C6A0(D_0062DCC0[0], func_005B3DB0);
    }
    switch (w->unk10) {
    case 0:
        w->unk10++;
        if (w->unk11 == 0) {
            func_005AF620(w);
        } else {
            func_005AF780(w);
        }
        w->unk97E = 0;
        l->cur = w->unk448;
        w->unk16 = 0xA;
        func_005B05D0(w);
        memcpy((void *)(D_003065F4[0] + 0xC9180), l->rec[l->cur].info, 0xD0);
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 1:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            w->unk450 = 1;
        }
        func_005B05D0(w);
        memcpy((void *)(D_003065F4[0] + 0xC9180), l->rec[l->cur].info, 0xD0);
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
        w->unk962 = 1;
        if (w->unk11 == 0) {
            softkbd_try_open();
            if (func_005A7CE0() == 0) {
                func_005AD3A0(w);
            }
            break;
        }
        if (RoomList_ShiftShown(w) != 0) {
            memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
            memcpy((void *)(D_003065F4[0] + 0xC9180), l->rec[l->cur].info, 0xD0);
        } else if (input_pressed(0x80) != 0) {
            (*(s8 *)&w->unk97B)++;
            *(s8 *)&w->unk97B &= 3;
            w->unk97E = 0;
        } else if (input_pressed(0x40) != 0) {
            (*(s8 *)&w->unk97B)--;
            *(s8 *)&w->unk97B &= 3;
            w->unk97E = 0;
        } else if (D_0062EBAA[0] > 9) {
            if (cursor_nav_byte((s8 *)&w->unk97E, (u8)(D_0062EBAA[0] - 9), 2) == 0) {
                func_005AD3A0(w);
            }
        } else {
            func_005AD3A0(w);
        }
        func_005B05D0(w);
        break;
    case 3:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unkF++;
            w->unk10 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            w->unk443 = 1;
            w->unk16 = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10 = 0;
        }
        break;
    }
}
#else
void func_005B2040(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;

    if (w->unk94F != 0) {
        w->unk94F = 0;
        func_0055C6A0(D_0062DCC0[0], func_005B3DB0);
    }
    switch (w->unk10) {
    case 0:
        w->unk10++;
        if (w->unk11 == 0) {
            build_joined_room_summary(w);
        } else {
            build_joined_room_detail_panels_and_menu(w);
        }
        w->unk97E = 0;
        l->cur = w->unk448;
        w->unk8D0[8] = 0;
        w->unk16 = 0xA;
        func_005B5420(w);
        break;
    case 1:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            w->unk450 = 1;
        }
        func_005B5420(w);
        memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
        memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
        break;
    case 2:
        w->unk962 = 1;
        if (w->unk11 == 0) {
            if (func_005A7CE0() != 0 || func_005A7C90() != 0) {
                break;
            }
            func_005B2380(w);
        } else {
            if (func_005B39B0(w) != 0) {
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
            } else if (input_pressed(0x80) != 0) {
                (*(s8 *)&w->unk97B)++;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (input_pressed(0x40) != 0) {
                (*(s8 *)&w->unk97B)--;
                *(s8 *)&w->unk97B &= 3;
                w->unk97E = 0;
            } else if (D_0062EBAA[0] > 9) {
                if (cursor_nav_byte((s8 *)&w->unk97E, (u8)(D_0062EBAA[0] - 9), 2) == 0) {
                    func_005B2380(w);
                }
            } else {
                func_005B2380(w);
            }
            func_005B5420(w);
        }
        break;
    case 3:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unkF++;
            w->unk10 = 0;
            w->unk443 = 2;
        }
        break;
    case 4:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10++;
            w->unk443 = 1;
            w->unk16 = 0x384;
            cnLBS_MatchStart();
        }
        break;
    case 5:
        w->unk16--;
        if (w->unk16 < 0) {
            w->unk10 = 0;
        }
        break;
    }
}
#endif

/* a view of the room list's member counts at their address */
typedef struct { u16 v; u8 pad[0x15A]; } NetRoomCount;
extern NetRoomCount D_0062960A[];
s32 cnLbc_CheckInFloorOrder(s32);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
extern s32 D_003065F4[];

/* The room list's menu (4 entries when unk94E, else 3): joining checks the room has a free place, "turn" swaps the
   member and detail views (unk11) and 0x10 jumps to the back entry. */
void func_005B2380(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    s32 n;

    if (w->unk94E != 0) {
        cursor_nav_byte(&l->choice, 3, 3);
        if (input_pressed(0x20) != 0) {
            switch (l->choice) {
            case 0:
                n = cnLbc_CheckInFloorOrder(2) - 1;
                if (w->unk452 < D_0062960A[n].v) {
                    request_bank12_sound_by_event(5);
                    return;
                }
                w->unk10 = 4;
                w->unk962 = 0;
                w->unk450 = 0;
                w->unk962 = 0;
                w->unk443 = 1;
                break;
            case 2:
                w->unk10++;
                w->unk450 = 0;
                w->unk962 = 0;
                break;
            case 1:
                return;
            case 3:
                w->unk10 = 0;
                w->unk11 ^= 1;
                l->unk8D8 = l->choice;
                w->unk962 = 0;
                memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
            request_bank12_sound_by_event(1);
            w->unk16 = 1;
        } else if (input_pressed(0x10) != 0 && l->choice != 2) {
            request_bank12_sound_by_event(2);
            l->choice = 2;
            w->unk962 = 0;
        }
    } else {
        cursor_nav_byte(&l->choice, 2, 3);
        if (input_pressed(0x20) != 0) {
            switch (l->choice) {
            case 0:
                request_bank12_sound_by_event(5);
                break;
            case 1:
                w->unk10++;
                w->unk450 = 0;
                request_bank12_sound_by_event(1);
                w->unk16 = 1;
                w->unk962 = 0;
                break;
            case 2:
                w->unk10 = 0;
                w->unk11 ^= 1;
                l->unk8D8 = l->choice;
                memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
                memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
                break;
            }
        } else if (input_pressed(0x10) != 0 && l->choice != 1) {
            request_bank12_sound_by_event(2);
            l->choice = 1;
            w->unk962 = 0;
        }
    }
}

void func_005B2660(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x17, 0x18);
        func_0055FA80(0, func_005B40E0);
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w[0x10]++;
        w[BY_GAME(0x8D6, 0x8FF)] = 0;
        *(s16 *)(w + 0x16) = 0xA;
        break;
    case 3:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            enter_room_leave_flow(w, 0);
        }
        break;
    }
}

void func_005B4150();

void func_005B2730(s8 *w) {
    switch (w[0x10]) {
    case 0:
        w[0x10]++;
        *(s16 *)(w + 0x16) = 0x4C;
        create_modal_for_tagged_text(0x14, w + BY_GAME(0x5C8, 0x5E4));
        break;
    case 1:
        (*(s16 *)(w + 0x16))--;
        if (*(s16 *)(w + 0x16) < 0) {
            w[0x10]++;
        }
        break;
    case 2:
        w[0x10]++;
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x18, 0x19);
        func_0055B020(func_005B4150);
        break;
    case 3:
        timeout_counter_tick();
        break;
    }
}

#ifdef VERSION_F2
void Lb_mix_init_member();
#endif
void enter_room_leave_flow(s8 *w, s32 again) {
    if (again == 0) {
        w[1] = 0;
        w[0xE] = 0;
        w[0xF] = 8;
        w[0x10] = 2;
        w[0x11] = 0;
    } else {
        w[1] = 0;
        w[0xE] = 0;
        w[0xF] = 8;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x443] = 1;
    }
    func_00542840((u8 *)w);
#ifdef VERSION_F2
    Lb_mix_init_member();
#endif
    clear_task_busy_flag((u8 *)w);
    w[0x43D] = 0x4C;
    w[0x43E] = 0;
    SoftKeyboard_exit();
    w[BY_GAME(0x459, 0x45D)] = 2;
}

extern u8 D_0062EB7D[], D_0062EB7E[];

void init_joined_room_frontend_plain(void) {
    D_0062E231[0] = 0;
    D_0062E23E[0] = 0;
    D_0062E230[0] = 4;
    D_0062E23F[0] = 0;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    Lb_mix_init_member();
    func_00542840((u8 *)D_0062E230);
    D_0062E682[0] = 0;
    D_0062E680[0] = 1;
    D_0062E684[0] = 0;
    D_0062EB7D[0] = 0;
    D_0062EB7E[0] = 0;
}

void init_handoff_frontend_14(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E230[0] = BY_GAME(0xE, 0xC);
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    Lb_mix_init_member();
    func_00542840((u8 *)D_0062E230);
    D_0062E684[0] = 0;
    D_0062E680[0] = 1;
    D_0062E682[0] = 0;
    D_0062E66A[0] = 0;
}

void dispatch_handoff_phases(u8 *);
void func_005B2D90(u8 *);

void dispatch_handoff_frontend(u8 *w) {
    if (func_00542890(w) == 0) {
        switch (*(s8 *)(w + 1)) {
        case 0:
            dispatch_handoff_phases(w);
            break;
        case 1:
            service_chat_member_selection(w);
            break;
        case 2:
            service_member_lookup_modal(w);
            break;
        }
        if (*(s16 *)(w + 0x43A) != 0) {
            func_005B2D90(w);
        }
    }
}

/* Runs the step byte 0xe of o selects. */
void dispatch_handoff_phases(u8 *o) {
    switch (*(s8 *)(o + 0xe)) {
    case 0:
        func_005B2AD0(o);
        break;
    case 1:
        func_005B2B70(o);
        break;
    case 2:
        func_005B2C10(o);
        break;
    case 3:
        func_005B31B0(o);
        break;
    case 4:
        func_005B3B30(o);
        break;
    }
}

void func_005B41E0();
void cnLBS_Read_TimingValue(void (*)());

void func_005B2AD0(s8 *w) {
    switch (w[0xF]) {
    case 0:
        timeout_counter_reset();
        w[0x42B] = BY_GAME(0x20, 0x21);
        cnLBS_Read_TimingValue(func_005B41E0);
        w[0xF]++;
        memset((u8 *)(D_003065F4[0] + BY_GAME(0xD8588, 0xC3048)), 0, sizeof(u8[0x2080]));
        break;
    case 1:
        timeout_counter_tick();
        break;
    }
}

void func_005B4290();
void func_005B4390();
void func_0055ED40(void (*)());
void func_0055EC20(void (*)());

void func_005B2B70(s8 *w) {
    switch (w[0xF]) {
    case 0:
        timeout_counter_reset();
        func_0055ED40(func_005B4290);
        func_0055EC20(func_005B4390);
        w[0xF]++;
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        w[0xE]++;
        w[0xF] = 0;
        break;
    }
}

s32 func_005B3900(s32 i, s32 dir);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
int strcmp(const char *, const char *);

/* Steps through the listed entries with 0x800 and 0x400 (func_005B3900 gives the next one); 1 when the entry shown
   changed or is not the one picked. */
/* a player's character record at D_003065F4 + 0xD8588 (0x820 bytes each) */
typedef struct {
    s8 state;                       /* 0x00 */
    u8 unk1;
    u8 unk2;
    u8 unk3;
    char name[0x10];                /* 0x04 */
    s32 sent;                       /* 0x14: bytes of unk20 sent (func_005B2D90) */
    u8 unk18[4];
    s32 unk1C;                      /* 0x1C */
    u8 unk20[0x800];                /* 0x20: filled by netaq's func_00822DC0 */
} NetPlayerRec;
extern s32 D_003065F4[];
extern s16 D_0023C1C8;
void func_00822DC0(void *);
void ui_sound_play_a(s32, s32);
void func_005B4D60();
int strcmp(const char *, const char *);
char *strcpy(char *, const char *);

/* The room list's choice: finds our own room among the four, fills our player record with its name and match data
   and goes on to the next step. */
void func_005B2C10(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetPlayerRec *p;
    s32 i;

    D_0023C1C8 = 0;
    l->cur = 0;
    for (i = 0; i < 4; i++) {
        if (strcmp(l->rec[i].name, l->own) == 0) {
            l->cur = i;
            l->unk496 = i;
            w->unk15 = i;
            break;
        }
    }
    l->unk448 = l->cur;
    p = (NetPlayerRec *)(D_003065F4[0] + BY_GAME(0xD8588, 0xC3048));
    p += l->cur;
    memset(p, 0, sizeof(NetPlayerRec));
    strcpy(p->name, l->rec[l->cur].name);
    func_00822DC0(p->unk20);
    p->state = 4;
    p->unk1 = 4;
    p->unk3 = 1;
    w->unkE++;
    memcpy((void *)(D_003065F4[0] + BY_GAME(0xDA608, 0xC50C8)), p, sizeof(NetPlayerRec));
    memcpy((void *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180)), l->rec[l->cur].info, 0xD0);
    memcpy(&l->picked, &l->rec[l->cur], sizeof(NetRoomRec));
    ui_sound_play_a(0, 1);
    func_005B4D60(w);
}

s32 func_005B39B0(NetListedView *w) {
    s32 moved = 0;
    s8 cur;
    s32 i;

    if (input_pressed(0x800) != 0) {
        cur = w->cur;
        i = (u8)func_005B3900(cur, 0);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            request_bank12_sound_by_event(0);
        } else if (w->rec[w->cur].name[0] == 0) {
            w->cur = func_005B3900(w->cur, 0);
            moved = 1;
        } else if (strcmp(w->picked.name, w->rec[w->cur].name) != 0) {
            moved = 1;
        }
    } else if (input_pressed(0x400) != 0) {
        cur = w->cur;
        i = (u8)func_005B3900(cur, 1);
        if ((u8)cur != i) {
            w->cur = i;
            moved = 1;
            request_bank12_sound_by_event(0);
        } else if (w->rec[w->cur].name[0] == 0) {
            w->cur = func_005B3900(w->cur, 1);
            moved = 1;
        } else if (strcmp(w->picked.name, w->rec[w->cur].name) != 0) {
            moved = 1;
        }
    }
    if (w->picked.name[0] == 0) {
        w->cur = func_005B3900(w->cur, 0);
    }
    w->unk448 = w->cur;
    return moved;
}

extern s8 D_0062E230[];
extern u8 D_0062DCC0[];
extern s32 D_0062EB80[];
void func_0055C7C0(u16, u16 *);

/* A room's number request (func_0055C6A0's callback): asks for the count of D_0062DCC0's room into D_0062EB80, or
   clears it. */
void func_005B3DB0(NetResult res) {
    if (D_0062E230[0] != 6) {
        s32 id = D_0062DCC0[0];

        if (res.val == 0) {
            func_0055C7C0(id, (u16 *)D_0062EB80);
        } else {
            D_0062EB80[0] = 0;
        }
    }
}

void func_005B4390(CNET_RES res) {
    if (D_0062E230[0] != 6) {
        if (res.val == 0) {
            func_0055EC90(D_006294A2);
        } else {
            D_006294A2[0] = 0;
        }
    }
}

#ifdef VERSION_F2
extern s32 D_0086BDEC[];
void PlazaList_Open();
void Lb_mix_init_member();
void complete_handoff_exit(CNET_RES res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x22) {
        D_0062E65B[0] = 0;
        PlazaList_Open(D_0062E230, D_0086BDEC[0]);
        Lb_mix_init_member();
    }
}
#else
void complete_handoff_exit(CNET_RES res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x21) {
        D_0062E65B[0] = 0;
        func_005407B0(D_0062E230);
    }
}
#endif

void clear_overlay_callback_pool(void);
void func_005AB360(void);
void func_0054F080(s32, s32, void *);
void alloc_chat_row_marker_cbs(u8);
void enable_special_black_overlay_pass(void);
void func_005B4890();
void func_005B5330();
void draw_room_time_or_short_time_warning();
void func_005B6540();
void func_005B5000();
void select_preview_icon();
void func_005B6670();

void clear_overlay_callback_pool(void);
void func_005AB360(void);
void func_0054F080(s32, s32, void *);
void alloc_chat_row_marker_cbs(u8);
void enable_special_black_overlay_pass(void);
void func_005B4890();
void func_005B5330();
void draw_room_time_or_short_time_warning();
void func_005B6540();
void func_005B5000();
void select_preview_icon();
void func_005B6670();

/* The room menu (member view): its text, the 4 or 3 entry menu and the cursors. */
void build_joined_room_summary(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x33;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B4890;
    func_005AB360();
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->unk0 = 1;
    menu->unk1 = 1;
    if (w->unk94E != 0) {
        menu->unk22 = 0x51;
        func_0054F080(9, 2, &l->choice);
    } else {
        menu->unk22 = 0x52;
        func_0054F080(0xA, 2, &l->choice);
    }
    menu->unk30 = 1;
    if (w->unk94E != 0) {
        l->choice = 1;
        spawn_menu_widgets_from_table(0xE, 0, (u8 *)&l->choice, 4);
    } else {
        l->choice = 0;
        spawn_menu_widgets_from_table(0xD, 0, (u8 *)&l->choice, 3);
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->unkC = (void *)func_005B5330;
    o->unk3 = 0;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unkC = (void *)draw_room_time_or_short_time_warning;
    alloc_chat_row_marker_cbs(0);
    enable_special_black_overlay_pass();
}

void clear_overlay_callback_pool(void);
void func_005AB360(void);
void func_0054F080(s32, s32, void *);
void alloc_chat_row_marker_cbs(u8);
void enable_special_black_overlay_pass(void);
void func_005B4890();
void func_005B5330();
void draw_room_time_or_short_time_warning();
void func_005B6540();
void func_005B5000();
void select_preview_icon();
void func_005B6670();

/* The room menu (detail view): as build_joined_room_summary with the two detail pages. */
void build_joined_room_detail_panels_and_menu(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x63;
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)func_005B4890;
    func_005AB360();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x65;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B6540;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x66;
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)func_005B6540;
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->unk0 = 1;
    menu->unk1 = 1;
    if (w->unk94E != 0) {
        menu->unk22 = 0x51;
        func_0054F080(7, 2, &l->choice);
    } else {
        menu->unk22 = 0x52;
        func_0054F080(8, 2, &l->choice);
    }
    menu->unk30 = 1;
    if (w->unk94E != 0) {
        l->choice = 1;
        spawn_menu_widgets_from_table(0x1E, 0, (u8 *)&l->choice, 4);
    } else {
        l->choice = 0;
        spawn_menu_widgets_from_table(0x1D, 0, (u8 *)&l->choice, 3);
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x64;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unkC = (void *)draw_room_time_or_short_time_warning;
    enable_special_black_overlay_pass();
}

/* The room detail page after choosing a room: its text, our menu and the two side panels. */
#ifdef VERSION_F2
/* File 2's menu has no room picture, and adds the chat lines. */
void func_005B01C0();
void RoomIcon_SetLabel();
void chatlog_spawn_line_objs(s32);
void func_005B4D60(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x8A;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B01C0;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x8A;
    func_0054F080(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x37;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->unkC = (void *)func_005B5330;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->unkC = (void *)func_005B6670;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk30 = 0;
    o->unk2 = 0;
    o->unkC = (void *)RoomIcon_SetLabel;
    chatlog_spawn_line_objs(1);
    enable_special_black_overlay_pass();
}
#else
void func_005B4D60(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x81;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B5000;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)select_preview_icon;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x81;
    func_0054F080(0xC, 3, &l->choice);
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1B, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x35;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->unkC = (void *)func_005B5330;
    o->unk3 = 1;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    o->unkC = (void *)func_005B6670;
    o->unk3 = 1;
    alloc_chat_row_marker_cbs(1);
    enable_special_black_overlay_pass();
}
#endif

void clear_overlay_callback_pool(void);
void func_005AB360(void);
void func_0054F080(s32, s32, void *);
void alloc_chat_row_marker_cbs(u8);
void enable_special_black_overlay_pass(void);
void func_005B4890();
void func_005B5330();
void draw_room_time_or_short_time_warning();
void func_005B6540();
void func_005B5000();
void select_preview_icon();
void func_005B6670();

/* The match details page: its text, the two panels and the 3 entry menu. */
void func_005B4EB0(NetFrontWork *w) {
    NetListedView *l = (NetListedView *)w;
    NetWidget *o;
    NetWidget *menu;

    w->unk43D = -1;
    l->choice = l->unk8D8;
    clear_overlay_callback_pool();
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x63;
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)func_005B4890;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x65;
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)func_005B6540;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x66;
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)func_005B6540;
    if ((menu = (NetWidget *)allocate_first_free_overlay_callback()) == NULL) {
        return;
    }
    menu->unk0 = 1;
    menu->unk1 = 1;
    menu->unk22 = 0x52;
    func_0054F080(0xD, 2, &l->choice);
    menu->unk30 = 1;
    l->choice = 0;
    spawn_menu_widgets_from_table(0x1C, 0, (u8 *)&l->choice, 3);
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = 0x64;
    o->unk30 = 0;
    o->unk34 = -0x1A;
    enable_special_black_overlay_pass();
}

void func_005B5330(u8 *o) {
    if (D_0062E777[0] != 0) {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x36, 0x38);
        } else {
            *(s16 *)(o + 0x22) = BY_GAME(0x38, 0x3A);
        }
    } else {
        if (((s8 *)o)[3] == 0) {
            *(s16 *)(o + 0x22) = BY_GAME(0x35, 0x37);
        } else {
            *(s16 *)(o + 0x22) = BY_GAME(0x37, 0x39);
        }
    }
}

extern s8 D_006A72B0[];

s8 *copy_name_padded17(s8 *name) {
    s32 len;
    s32 i;

    memset(D_006A72B0, 0, 0x40);
    memset(D_006A72B0, 0x20, 0x24);
    len = strlen((char *)name);
    for (i = 0; i < len; i++) {
        D_006A72B0[i] = name[i];
    }
    return D_006A72B0;
}

u8 *emit_display_list_line(u8 *o, s16 kind, char *s) {
    *(s16 *)o = kind;
    if ((char *)(o + 2) != s) {
        strcpy((char *)(o + 2), s);
    }
    D_0062EBAA[0]++;
    return o + 0x80;
}

#ifdef VERSION_F2
extern s16 D_005E9AD0[];
#else
s16 D_005E9AD0[136] = {
    165, 166, 165, 167, 168, 167, 169, 170, 169, 171, 172, 171,
    173, 174, 173, 175, 176, 177, 178, 179, 180, 181, 182, 183,
    184, 184, 184, 0, 0, 0, 0, 0, 113, 0, 0, 0,
    -29232, 91, 126, 0, 0, 0, -27680, 91, 127, 0, 256, 0,
    -27680, 91, 128, 0, 512, 0, -27680, 91, -1, 0, 0, 0,
    0, 0, 0, 0, 118, 0, 0, 0, -28608, 91, 105, 0,
    0, 0, -28016, 91, 106, 0, 256, 0, -28016, 91, 104, 1,
    512, 0, -28016, 91, 104, 2, 768, 0, -28016, 91, 104, 3,
    1024, 0, -28016, 91, 104, 4, 1280, 0, -28016, 91, 104, 5,
    1536, 0, -28016, 91, 104, 6, 1792, 0, -28016, 91, 104, 7,
    2048, 0, -28016, 91, -1, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};
#endif

/* A name of the scrolling name list, in the match work at 0xDC688. */
typedef struct {
    s16 color;
    char name[0x7E];
} NetNameRow;
extern s8 D_0062EBAA[], D_0062EBAE[];
void ui_draw_set_size(s32);

/* Draws up to nine names of the list from the first one shown, each in its colour. */
void draw_scrolling_name_list(void) {
    s32 count;
    NetNameRow *row;
    s32 i;

    ui_draw_set_size(0x12);
    row = (NetNameRow *)(D_003065F4[0] + BY_GAME(0xDC688, 0xC7148));
    row += D_0062EBAE[0];
    count = D_0062EBAA[0];
    if (count > 9) {
        count = 9;
    }
    for (i = 0; i < count; i++, row++) {
        ui_draw_set_color(row->color);
        func_00542BF0(0x34, i * 0x14 + 0x92, 0, row->name);
    }
}

void select_preview_icon(s8 *w) {
    NetMiniData *info = (NetMiniData *)(D_003065F4[0] + BY_GAME(0xDD6C0, 0xC9180));
    s32 kind;
    s32 side;
    s16 x;
    s16 width;

    switch (w[4]) {
    case 0:
        w[4]++;
        w[1] = 1;
        w[3] = 0;
    case 1:
        if (info->kind == 0) {
            kind = info->id;
            side = info->sub;
            width = D_005E9AD0[side + kind * 3];
            switch (kind) {
            case 0: case 1: case 4: case 5: case 6:
                *(s16 *)(w + 0x26) = 0x35;
                break;
            case 2:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x31;
                } else {
                    *(s16 *)(w + 0x26) = 0x3A;
                }
                break;
            case 3:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x44;
                } else {
                    *(s16 *)(w + 0x26) = 0x2A;
                }
                break;
            case 7:
                if (side != 0) {
                    *(s16 *)(w + 0x26) = 0x3A;
                } else {
                    *(s16 *)(w + 0x26) = 0x35;
                }
                break;
            }
        } else {
            *(s16 *)(w + 0x26) = 0x31;
            width = 0xB8;
        }
        *(s16 *)(w + 0x28) = 0xE5;
        *(s16 *)(w + 0x22) = width;
        break;
    }
}

void reset_frontend_phases_and_set_mode_two(u8 *o) {
    o[1] = 2;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

/* match: static in the same file, so its callers keep the step pointer in a1 across the call. */
static s8 get_member_lookup_async_result_byte() {
    return D_0062F1D7[0];
}

void init_member_name_keyboard(u8 *, s8 *);
void func_005B7590(u8 *, s8 *);

void func_00542E70(void);
void func_005B8CE0(u8 *, s32);

s32 init_member_lookup_modal(u8 *w, s8 *step) {
    step[0]++;
    memset(w + 0xFA8, 0, 0x20A);
    func_00542E70();
    clear_overlay_callback_pool();
    func_005B8CE0(w, 0);
    spawn_menu_widgets_from_table(0x10, 0, (u8 *)step + 6, 4);
    return -1;
}

void init_saved_member_list(u8 *, s8 *);
void navigate_saved_members(u8 *, s8 *);
void apply_saved_member_selection(u8 *, s8 *);
void SavedMembers_StepDelete(u8 *, s8 *);

/* a friend screen's menu state */
typedef struct {
    s8 screen;                      /* 0x00 */
    s8 step;                        /* 0x01 */
    s8 sub;                         /* 0x02 */
    u8 unk3[3];
    s8 cursor;                      /* 0x06 */
    u8 unk7[3 + BY_GAME(0, 1)];
    s8 unkA;                        /* 0x0A: a yes/no cursor */
    u8 unkB;
    u8 unkC;
    u8 unkD[0x18 - 0xD - BY_GAME(0, 1)];
    s32 wait;                       /* 0x18 */
} NetFriendMenu;
s32 func_005B8930();
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
extern s8 D_0062E673[];

/* The friend screen's four-entry menu: 0x20 opens the chosen entry after 8 frames (the third and fourth only when
   func_005B8930 allows), 0x10 leaves with -2; -1 meanwhile. */
s32 func_005B6B00(u8 *w, NetFriendMenu *m) {
    switch (m->step) {
    case 0:
        m->unkC = 0;
        cursor_nav_byte(&m->cursor, 3, 3);
        if (input_pressed(0x20) != 0) {
            if ((m->cursor == 2 || m->cursor == 3) && func_005B8930(w) == 0) {
                request_bank12_sound_by_event(5);
            } else {
                m->step++;
                m->sub = 0;
                m->unkB = 1;
                m->wait = 8;
                request_bank12_sound_by_event(1);
            }
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            return -2;
        }
        break;
    case 1:
        m->wait--;
        if (m->wait < 0) {
            switch (m->cursor) {
            case 0:
                m->screen = 2;
                m->step = 0;
                m->sub = 0;
                break;
            case 1:
                m->screen = 3;
                m->step = 0;
                m->sub = 0;
                break;
            case 2:
                m->screen = 4;
                m->step = 0;
                m->sub = 0;
                D_0062E673[0] = 1;
                break;
            case 3:
                m->screen = 5;
                m->step = 0;
                m->sub = 0;
                break;
            }
        }
        break;
    }
    return -1;
}

s32 dispatch_saved_member_list(u8 *w, s8 *step) {
    switch (step[1]) {
    case 0:
        init_saved_member_list(w, step);
        break;
    case 1:
        navigate_saved_members(w, step);
        break;
    case 2:
        apply_saved_member_selection(w, step);
        break;
    case 3:
        SavedMembers_StepDelete(w, step);
        break;
    }
    return -1;
}

extern u8 tmp_friend_data[];
s32 count_nonempty_names(ObSlot30 *, u8);

void init_saved_member_list(u8 *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    step[5] = count_nonempty_names((ObSlot30 *)tmp_friend_data, 0x32);
    step[6] = 0;
    step[7] = 0;
    step[8] = 0;
    clear_overlay_callback_pool();
    func_005B8CE0(w, 1);
    if (step[5] != 0) {
        spawn_menu_widgets_from_table(0x11, 0, (u8 *)step + 8, step[5]);
    }
}

s32 dispatch_member_name_keyboard(void *w, s8 *p) {
    switch (p[1]) {
    case 0:
        init_member_name_keyboard(w, p);
        break;
    case 1:
        func_005B7590(w, p);
        break;
    }
    return -1;
}

void SoftKeyboard_pos_set(f32, s16);
void SoftKeyboard_set(s32, u8, u16, char *);

void init_member_name_keyboard(u8 *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    SoftKeyboard_pos_set(76.0f, 0x118);
    SoftKeyboard_set(1, 6, 6, (char *)w + 0xF0A);
}

void func_005B7720();
void func_005B7750();
void func_005B7880();
void func_005B7970();
void func_005B7D30();

s32 SoftKeyboard_move();

void func_005B7590(u8 *w, s8 *step) {
    s32 i;
    NetPadState *pad = &D_0062DCD0;
    s32 r = SoftKeyboard_move(w + 0xF0A, pad->unk0, pad->unk8 | pad->unk10);

    switch ((s8)r) {
    case 0:
        break;
    case 1:
        memset(w + 0xF12, 0, 0x14);
        i = find_first_name_row((NetListName *)tmp_friend_data, 0x32, (char *)w + 0xF0A);
        if (i != -1) {
            strncpy((char *)w + 0xF12, (char *)&((NetListName *)tmp_friend_data)[i].name[8], 0x10);
        }
    case -1:
        step[0] = 1;
        step[1] = 0;
        step[2] = 0;
        SoftKeyboard_exit();
        break;
    }
}

s32 func_005B7680(void *w, s8 *p) {
    switch (p[1]) {
    case 0:
        func_005B7720();
        break;
    case 1:
        func_005B7750();
        break;
    case 2:
        func_005B7880();
        break;
    case 3:
        func_005B7970();
        break;
    case 4:
        func_005B7D30();
        break;
    }
    return -1;
}

void func_005B7720(s32 a0, u8 *o) {
    ((s8 *)o)[1]++;
    o[2] = 0;
    o[6] = 1;
    spawn_menu_widgets_from_table(0x12, 0, o + 6, 3);
}

void func_005B7E40(u8 *, s8 *);
void func_005B7F60(s32, u8 *);
void func_005B7EC0(u8 *, s8 *);
void func_005B7F80(u8 *, s8 *);

s32 input_pressed_L(void);
s32 input_pressed_R(void);
void create_modal_with_choice_cursor();
void func_005B8970(NetFrontWork *);
extern u8 D_0062DCEA[], D_0062DCEB[];

void func_005B7970(s8 *w, s8 *p) {
    switch (p[2]) {
    case 0:
        p[2]++;
        w[0x43C] = 1;
        w[0x43F] = 0;
        *(s32 *)(p + 0x18) = 0x10;
        create_modal_with_choice_cursor(-0x7A, w + 0x43C);
        break;
    case 1:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
        }
        break;
    case 2:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 'P' || (D_0062DCEA[0] == '+' && (D_0062DCEB[0] & 0x22) != 0)) {
            if (w[0x43C] != 0) {
                request_bank12_sound_by_event(0);
            }
            w[0x43C] = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 'O' || D_0062DCEA[0] == '+') {
            if (w[0x43C] == 0) {
                request_bank12_sound_by_event(0);
            }
            w[0x43C] = 1;
        } else if (input_pressed_L() != 0) {
            p[2]++;
            w[0x43F] = 1;
            *(s32 *)(p + 0x18) = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed_R() != 0) {
            p[1] = 1;
            p[2] = 0;
            request_bank12_sound_by_event(2);
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 3:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) < 0) {
            p[2]++;
            w[0x43F] = 0;
            *(s32 *)(p + 0x18) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) < 0) {
            if (w[0x43C] != 0) {
                p[1] = 1;
                p[2] = 0;
            } else {
                p[2] = 5;
                *(s32 *)(p + 0x18) = 0x4C;
                create_predefined_modal_text_callback(0x5C);
            }
        }
        break;
    case 5:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            func_005B8970((NetFrontWork *)w);
        }
        break;
    case 6:
        switch ((s8)get_member_lookup_async_result_byte(0)) {
        case 0:
            break;
        case 1:
            p[2] = 7;
            *(s32 *)(p + 0x18) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            break;
        case 2:
            p[2] = 8;
            *(s32 *)(p + 0x18) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
            break;
        }
        break;
    case 7:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2] = 9;
            *(s32 *)(p + 0x18) = 0x4C;
            create_modal_for_tagged_text(0x14, w + 0x5C8);
        }
        break;
    case 8:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            *(s32 *)(p + 0x18) = 0x4C;
            create_predefined_modal_text_callback(0x73);
        }
        break;
    case 9:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[2]++;
            *(s32 *)(p + 0x18) = 6;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 10:
        (*(s32 *)(p + 0x18))--;
        if (*(s32 *)(p + 0x18) <= 0) {
            p[1] = 1;
            p[2] = 0;
        }
        break;
    }
}

void func_005B7D30(u8 *w, s8 *step) {
    switch (step[2]) {
    case 0:
        step[2]++;
        D_0062E673[0] = 1;
        break;
    case 1:
        w[0x456] = 1;
        step[0] = 1;
        step[1] = 0;
        step[2] = 0;
        step[6] = 2;
        spawn_menu_widgets_from_table(0x10, 0, (u8 *)step + 6, 4);
        break;
    }
}

s32 func_005B7DB0(u8 *w, s8 *step) {
    switch (step[1]) {
    case 0:
        func_005B7E40(w, step);
        break;
    case 1:
        func_005B7EC0(w, step);
        break;
    case 2:
        func_005B7F60((s32)w, (u8 *)step);
        break;
    case 3:
        func_005B7F80(w, step);
        break;
    }
    return -1;
}

void create_predefined_modal_text_callback(s32);
typedef struct { s8 unk0; s8 unk1; s8 unk2; u8 unk3[0x15]; s32 unk18; } NetStep;
void func_005B8A50(NetFrontWork *);

void func_005B7E40(u8 *w, s8 *step) {
    NetStep *p = (NetStep *)step;

    switch (p->unk2) {
    case 0:
        p->unk2++;
        p->unk18 = 0x2E;
        create_predefined_modal_text_callback(0x64);
        break;
    case 1:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk1++;
            p->unk2 = 0;
            func_005B8A50((NetFrontWork *)w);
        }
        break;
    }
}

void func_005B7EC0(u8 *w, s8 *p) {
    switch ((s8)get_member_lookup_async_result_byte(0)) {
    case 0:
        break;
    case 1:
        p[1] = 3;
        p[2] = 0;
        *(s32 *)(p + 0x18) = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        request_bank12_sound_by_event(5);
        break;
    case 2:
        p[1] = 2;
        p[2] = 0;
        *(s32 *)(p + 0x18) = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        request_bank12_sound_by_event(4);
        break;
    }
}

void func_005B7F60(s32 a0, u8 *o) {
    o[0] = 6;
    o[1] = 0;
    o[2] = 0;
    D_0062E673[0] = 1;
}

typedef struct { u8 unk0; s8 unk1; u8 unk2; u8 pad3[0x15]; s32 unk18; } ObStepTimer;

extern u8 ClassInfo_by39[];
extern u8 D_0062DCBC[], D_0062DCC0[];

typedef struct { s8 unk0; s8 unk1; s8 unk2; u8 unk3[0x15]; s32 unk18; } NetStepT;

void func_005B7F80(u8 *w, s8 *step) {
    NetStepT *p = (NetStepT *)step;

    switch (p->unk2) {
    case 0:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk2++;
            p->unk18 = 0x4C;
            /* match: w is passed as a third argument, which create_modal_for_tagged_text does not read */
            create_modal_for_tagged_text(0x14, (s32)w + 0x5C8, w);
        }
        break;
    case 1:
        p->unk18--;
        if (p->unk18 <= 0) {
            p->unk0 = 1;
            p->unk1 = 0;
            p->unk2 = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
}

void func_005B8150();
void func_005B81C0();
void show_member_join_progress();
void request_captured_member_join();
void poll_member_room_join_async_result();
void show_join_failure();
/* The state of a screen waiting to enter the chosen room (validate_captured_member_room's second argument). */
typedef struct {
    u8 unk0[2];
    s8 step;                        /* 0x2 */
    u8 unk3[0x11];
    s16 msg;                        /* 0x14: the message when entry is refused */
    u8 unk16[2];
    s32 wait;                       /* 0x18 */
} RoomEnterStep;
void validate_captured_member_room(NetFrontWork *, RoomEnterStep *);

s32 func_005B8030(void *w, s8 *p) {
    switch (p[1]) {
    case 0:
        func_005B8150();
        break;
    case 1:
        func_005B81C0();
        break;
    case 2:
        show_member_join_progress();
        break;
    case 3:
        request_captured_member_join();
        break;
    case 4:
        poll_member_room_join_async_result();
        break;
    case 5:
        show_join_failure();
        break;
    case 6:
        validate_captured_member_room((NetFrontWork *)w, (RoomEnterStep *)p);
        break;
    }
    return -1;
}

/* match: static in the same file, so func_005B8150 keeps the step pointer in a2 across the call. The step is
 * passed but not read. */
static s32 func_005B80E0(NetFrontWork *w, s8 *step) {
    s32 r = 0;
    u16 level = w->unkFA8;
    s32 sub;

    if (ClassInfo_by39[0] == level && level == 2 && w->unkFAF == 3) {
        sub = w->unkFAA;
        if (sub != 0 && ((u16)sub != D_0062DCBC[0] || w->unkFAC != D_0062DCC0[0])) {
            r = 1;
        }
    }
    return r;
}

void func_005B8150(NetFrontWork *w, s8 *step) {
    step[1]++;
    step[2] = 0;
    step[6] = 0;
    step[0xC] = 1;
    if (func_005B80E0(w, step) == 0) {
        spawn_menu_widgets_from_table(0x15, 1, (u8 *)step + 6, 2);
    } else {
        spawn_menu_widgets_from_table(0x13, 1, (u8 *)step + 6, 2);
    }
}

void func_005B81C0(NetFrontWork *w, s8 *step) {
    if (step[6] == 0) {
        if (input_pressed(0x80008) != 0) {
            step[6] = 1;
            request_bank12_sound_by_event(0);
        }
    } else {
        if (input_pressed(0x40004) != 0) {
            step[6] = 0;
            request_bank12_sound_by_event(0);
        }
    }
    if (input_pressed_L() != 0) {
        if (step[6] == 0) {
            if (func_005B80E0(w, step) != 0) {
                step[1]++;
                step[2] = 0;
                request_bank12_sound_by_event(1);
                *(s32 *)(step + 0x18) = 8;
            } else {
                request_bank12_sound_by_event(5);
            }
        } else {
            step[1] = 5;
            step[2] = 2;
            request_bank12_sound_by_event(1);
            *(s32 *)(step + 0x18) = 8;
        }
    } else if (input_pressed_R() != 0) {
        if (step[6] == 0) {
            step[6] = 1;
            request_bank12_sound_by_event(2);
        }
    }
}

void show_member_join_progress(void *w, ObStepTimer *p) {
    p->unk18--;
    if (p->unk18 <= 0) {
        p->unk1++;
        p->unk2 = 0;
        p->unk18 = 0x2E;
        create_predefined_modal_text_callback(0x34);
    }
}

void request_captured_member_join(s32 a0, u8 *o) {
    F(s32, o, 0x18)--;
    if (F(s32, o, 0x18) <= 0) {
        ((s8 *)o)[1]++;
        o[2] = 0;
        func_005B8B60(a0, o);
    }
}

extern u8 D_0062DCBC[];
extern s8 D_0062E230[];
extern s8 D_0062E65B[];
extern s8 D_0062EB02[];
extern u8 D_0062F1D6[];
extern u16 D_0062F1D8[];
extern u16 D_0062F1DA[];
void enter_screen_mode(s32);

void cnLBS_Get_ServerMessage(void *);

void poll_member_room_join_async_result(u8 *w, s8 *p) {
    switch ((s8)get_member_lookup_async_result_byte(0)) {
    case 0:
        break;
    case 1:
        p[1] = 5;
        p[2] = 0;
        *(s32 *)(p + 0x18) = 6;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    case 2:
        p[1] = 6;
        p[2] = 0;
        break;
    }
}

extern u16 D_0062F1DC[];
void func_005B87F0(NetResult);
void func_005B8890(NetResult);
s32 cnLBS_Read_RoomAllocation();
void func_005B8C80(NetFrontWork *);
void init_dir3_room_frontend(void);

/* Asks for the chosen room's allocation and checks its attributes against this disc and scenario file, then waits
   up to 0x708 frames for the answer; refusals show a message and go back (init_dir3_room_frontend). */
void validate_captured_member_room(NetFrontWork *w, RoomEnterStep *s) {
    s32 attr;
    u32 disc;

    switch (s->step) {
    case 0:
        timeout_counter_reset();
        w->unk42B = 8;
        cnLBS_Read_RoomAllocation(0, 0x80, func_005B87F0);
        s->step++;
        break;
    case 1:
        timeout_counter_tick();
        break;
    case 2:
        cnLbc_CheckInFloorOrder(2);
        cnLBS_Get_RoomProperty(D_0062F1DC[0], &attr);
        if (w->unk0 != 4 || w->unkFAC == 0) {
            s->step = 4;
            s->msg = 0xAA;
            break;
        }
        disc = (u32)(attr & 0xF00000) >> 20;
        if (disc != D_00306645[0]) {
            s->step = 4;
            s->msg = 0xA5;
            w->unk49D = disc;
            break;
        }
        if (attr & 0x10000) {
            if (D_003065A1[0] == 2) {
                s->step = 4;
                s->msg = 0xA8;
                break;
            }
        } else if ((attr & 0x20000) && D_003065A1[0] != 2) {
            s->step = 4;
            s->msg = 0xA6;
            break;
        }
        s->step++;
        w->unk974 = 0x708;
        break;
    case 3:
        w->unk974--;
        if (w->unk979 == 0) {
            func_005B8C80(w);
        } else if ((s8)(s32)w->unk979 == 1) {
            s->step = 4;
            s->msg = 0xA9;
        } else if (w->unk974 <= 0) {
            s->step = 4;
            s->msg = 0xA9;
        }
        break;
    case 4:
        s->step++;
        s->wait = 4;
        request_modal_close_by_id_or_all_marker(0x4C);
        break;
    case 5:
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
            s->wait = 0x88;
            create_predefined_modal_text_callback((s8)s->msg);
            timeout_counter_reset();
            w->unk42B = 0x13;
            func_0055B020(func_005B8890);
        }
        break;
    case 6:
        timeout_counter_tick();
        break;
    case 7:
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 8:
        s->wait--;
        if (s->wait <= 0) {
            s->step++;
        }
        break;
    case 9:
        init_dir3_room_frontend();
        break;
    }
}

void func_005B87F0(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)(u8)D_0062E65B[0] == 8) {
        NetLobbySel *s = D_0062EB00;

        if (res.val != 2) {
            if (res.val == 0) {
                D_0062E65B[0] = 0;
                s->unk2++;
                s->unk3 = 0;
            } else {
                D_0062E65B[0] = 0;
                s->unk1 = 5;
                s->unk2 = 0;
                s->unk18 = 6;
                request_modal_close_by_id_or_all_marker(0x4C);
                cnLBS_Get_ServerMessage(D_0062E7F8);
            }
        }
    }
}

void func_005B8890(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x13) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0062F1D6[0] = 0;
            D_0062EB02[0]++;
            ClassInfo_by39[0] = D_0062F1D8[0];
            D_0062DCBC[0] = D_0062F1DA[0];
        } else {
            enter_screen_mode(4);
        }
    }
}

s32 func_005B8930(u8 *o) {
    if (((s8 *)o)[0xF0A] != 0 && strlen((char *)o + 0xF0A) == 6) {
        return 1;
    }
    return 0;
}

void func_005B8BC0(NetResult);
void LobbyReq_EnterLevels(u16, u16, u16, void (*)(NetResult));

void func_005B89C0(NetResult);
void func_0055F540(char *, char *, void (*)(NetResult));

void func_005B8970(NetFrontWork *w) {
    w->unkE = 2;
    w->unkF = 0;
    w->unkFA7 = 0;
    timeout_counter_reset();
    w->unk42B = 0x1C;
    func_0055F540(w->unkF0A, w->unkF26, func_005B89C0);
}

void func_005B8AA0(NetResult);
void LobbyReq_SearchUser(char *, void (*)(NetResult));

extern s8 D_0062E23E[];
extern s8 D_0062E23F[];

void func_005B89C0(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x1C) {
        D_0062E65B[0] = 0;
        D_0062E23E[0] = 1;
        D_0062E23F[0] = 0;
        if (res.val == 0) {
            D_0062F1D7[0] = 2;
        } else {
            D_0062F1D7[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_005B8A50(NetFrontWork *w) {
    w->unkE = 2;
    w->unkF = 0;
    w->unkFA7 = 0;
    timeout_counter_reset();
    w->unk42B = 0x1D;
    LobbyReq_SearchUser(w->unkF0A, func_005B8AA0);
}

extern u16 D_0062F1DC[];
extern u8 D_0062F1DF[];
extern u8 D_0062F1E0[];
void cnLBS_Get_SerchUserPlace(u16 *, u16 *, u16 *, u8 *);
void cnLBS_Get_SerchUserPlaceMessage(u8 *);

void func_005B8AA0(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x1D) {
        D_0062E65B[0] = 0;
        D_0062E23E[0] = 1;
        D_0062E23F[0] = 0;
        if (res.val == 0) {
            D_0062F1D7[0] = 2;
            cnLBS_Get_SerchUserPlace(D_0062F1D8, D_0062F1DA, D_0062F1DC, D_0062F1DF);
            cnLBS_Get_SerchUserPlaceMessage(D_0062F1E0);
        } else {
            D_0062F1D7[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_005B8B60(s32 obj, u8 *o) {
    NetFrontWork *w = (NetFrontWork *)obj;

    w->unkE = 2;
    w->unkF = 0;
    w->unkFA7 = 0;
    w->unk979 = -1;
    timeout_counter_reset();
    w->unk42B = 0x1E;
    LobbyReq_EnterLevels(w->unkFA8, w->unkFAA, w->unkFAC, func_005B8BC0);
}

void init_dir3_room_frontend(void);
void init_joined_room_frontend_plain(void);

void func_005B8BC0(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x1E) {
        D_0062E65B[0] = 0;
        D_0062E23E[0] = 1;
        D_0062E23F[0] = 0;
        if (res.val == 0) {
            D_0062F1D7[0] = 2;
            ClassInfo_by39[0] = D_0062F1D8[0];
            D_0062DCBC[0] = D_0062F1DA[0];
            D_0062DCC0[0] = D_0062F1DC[0];
        } else {
            D_0062F1D7[0] = 1;
            cnLBS_Get_ServerMessage(D_0062E7F8);
        }
    }
}

void func_005B8C80(NetFrontWork *w) {
    ClassInfo_by39[0] = w->unkFA8;
    D_0062DCBC[0] = w->unkFAA;
    D_0062DCC0[0] = w->unkFAC;
    if (w->unkFAC == 0) {
        init_dir3_room_frontend();
    } else {
        init_joined_room_frontend_plain();
    }
}

/* match: the count read through a byte view, so the stores through w reload it */
extern u8 D_0062EB05[];
extern s8 D_0062EB06[];
extern s16 D_005E9C1C[], D_005E9C20[];

/* The friend list's cursor widgets (w->unk3 0: the arrow, 1: the lit arrow, 2 and up: the row marks), while the list
   has entries (D_0062EB05); D_0062EB06 is the row chosen. */
extern void *D_005DDD14[];
extern s8 D_0062EB06[];
extern s16 D_005E9C10[];
extern char **D_005DE1FC[], **D_005DE200[];
extern char D_005FA7D8[], D_005FA7E0[], D_005FA7E8[];
void draw_displaylist_entry(void *, char *);
int sprintf(char *, const char *, ...);
void *memset(void *, s32, u32);
char *strncpy(char *, const char *, int);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);

/* The friend list: its title (D_005DDD14) and up to 7 rows of name, comment, number and the friend's s32 at 0x18,
   from row D_0062EB00[7], the chosen one (D_0062EB06) lit. */
extern s8 D_0062E230[], D_0062EB0C[];
extern char D_0062F13A[], D_0062F142[];
extern s16 D_005E9C00[][2];
extern char **D_005DE234[], **D_005DE23C[], **D_005DE240[];
void copy_multibyte_font_pairs(const char *, char *);
void draw_tagged_text_default_font(f32, f32, f32, u8 *);

/* Draws a message's screen: the sender, the date and subject, then the body, four lines of 0x30 columns or the
   page draw_tagged_text_default_font draws. */
void func_005B8DD0(void) {
    char buf[0x80];
    u8 *w = (u8 *)D_0062E230;
    s32 i;
    s32 n;

    ui_draw_set_size(0x14);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    func_00542BF0(D_005E9C00[0][0], D_005E9C00[0][1], 0, D_005DE234[0][0]);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0x10);
    copy_multibyte_font_pairs(D_0062F13A, buf);
    func_00542BF0(D_005E9C00[0][0] + 0x34, D_005E9C00[0][1] + 2, 0, buf);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    func_00542BF0(D_005E9C00[1][0], D_005E9C00[1][1], 0, D_005DE23C[0][0]);
    ui_draw_set_color(0x11);
    ui_draw_set_size(0x12);
    strlen(D_0062F142);
    func_00542BF0(D_005E9C00[1][0] + 0x34, D_005E9C00[1][1] + 2, 0, D_0062F142);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    func_00542BF0(D_005E9C00[3][0], D_005E9C00[3][1], 0, D_005DE240[0][0]);
    if (D_0062EB0C[0] == 0) {
        ui_draw_set_color(0);
        ui_draw_set_size(0x14);
        n = strlen((char *)w + 0xF26);
        for (i = 0; i < 4; i++) {
            memset(buf, 0, 0x80);
            if (n <= 0) {
                break;
            }
            if (n < 0x30) {
                strncpy(buf, (char *)w + i * 0x30 + 0xF26, n);
            } else {
                strncpy(buf, (char *)w + i * 0x30 + 0xF26, 0x30);
            }
            n -= 0x30;
            func_00542BF0(D_005E9C00[2][0], D_005E9C00[2][1] + 22.0f * i, 0, buf);
        }
    } else {
        draw_tagged_text_default_font(70.0f, 136.0f, 0.0f, w + 0xFB0);
    }
}

void func_005B9040(void) {
    u8 *title = D_005DDD14[0];
    char buf[0x80];
    s32 i;
    s8 *list = (s8 *)D_0062EB00;
    s16 *y;

    draw_displaylist_loop(title);
    sprintf(buf, D_005FA7D8, *(char **)(title + 0x38), list[5], *(char **)(title + 0x44));
    draw_displaylist_entry(title + 0x30, buf);
    ui_draw_set_size(0x12);
    ui_draw_set_color(0);
    if (list[5] == 0) {
        func_00542BF0(0xF8, 0xC8, 0, D_005DE1FC[0][0]);
        return;
    }
    for (i = 0; i < 7; i++) {
        if (list[5] >= 7 || i < list[5]) {
            ui_draw_set_color(0x10);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].name, 8);
            y = &D_005E9C10[i];
            func_00542BF0(0x70, *y, 0, buf);
            ui_draw_set_color(0x11);
            memset(buf, 0, 0x40);
            strncpy(buf, ((NetFriendRow *)tmp_friend_data)[i + list[7]].comment, 0x10);
            func_00542BF0(0xD8, *y, 0, buf);
            if (D_0062EB06[0] == i) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            sprintf(buf, D_005FA7E0, i + 1 + list[7]);
            func_00542BF0(0x40, *y, 0, buf);
            sprintf(buf, D_005FA7E8, ((NetFriendRow *)tmp_friend_data)[i + list[7]].unk18, (s8 *)D_005DE200[0][0]);
            func_00542BF0(0x1F2, *y, 0, buf);
        }
    }
}

void func_005B9290(NetWidget *w) {
    if (*(s8 *)D_0062EB05 != 0) {
        switch (w->unk3) {
        case 0:
            w->unk28 = D_005E9C20[D_0062EB06[0]];
            w->unk1 = 1;
            break;
        case 1:
            if (w->unk4 == 0) {
                w->unk24 |= 0x400;
                w->unk2C = 0xFF804000;
                w->unk3A = 1;
                w->unk4++;
            }
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
            w->unk28 = D_005E9C20[D_0062EB06[0]];
            w->unk1 = 1;
            break;
        default:
            w->unk28 = D_005E9C1C[w->unk3];
            if (w->unk3 - 2 == D_0062EB06[0]) {
                w->unk1 = 0;
            } else {
                w->unk1 = 1;
            }
            if (w->unk3 - 2 >= *(s8 *)D_0062EB05) {
                w->unk1 = 0;
            }
            break;
        }
        w->unk26 = 0x28;
        w->unk42 = 0;
    } else {
        w->unk1 = 0;
    }
}

void func_005B93E0(s8 *w) {
    s8 *sel = (s8 *)D_0062EB00;
    s32 n;

    if (w[4] == 0) {
        *(s32 *)(w + 0x2C) = 0x32003CFF;
        w[4]++;
    }
    w[1] = 0;
    n = w[3];
    if (n == 0) {
        if (sel[0] == 3 && sel[1] == 1) {
            w[1] = 1;
        }
    } else if ((s8)n == 2) {
        if (sel[0] == 4 && sel[1] == 2 && sel[2] == 1) {
            w[1] = 1;
        }
    }
}

void func_005B9490(void) {
    D_0023C1D0 = 0;
    D_0023C1CC = 0;
}

extern s32 D_0023C1D0, D_0023C1CC;
void func_005B9680();

s32 func_005B94A0(s8 *w) {
    switch (D_0023C1D0) {
    case 0:
        w[0x456] = 0;
        if (w[0] == 4) {
            timeout_counter_reset();
            w[0x42B] = 0x17;
            func_0055FA80(0, func_005B9680);
            D_0023C1D0++;
        } else {
            w[0x456] = 1;
            return 2;
        }
        break;
    case 1:
        timeout_counter_tick((NetFrontWork *)w);
        break;
    case 2:
        return D_0023C1CC;
    }
    return 0;
}

void func_005B9610();

s32 func_005B9550(s8 *w) {
    switch (D_0023C1D0) {
    case 0:
        if (w[0] == 4) {
            timeout_counter_reset();
            w[0x42B] = 0x16;
            func_0055FA80(1, func_005B9610);
            D_0023C1D0++;
        } else {
            w[0x456] = 1;
            return 2;
        }
        break;
    case 1:
        timeout_counter_tick((NetFrontWork *)w);
        break;
    case 2:
        w[0x456] = 1;
        return D_0023C1CC;
    }
    return 0;
}

/* The answer to request 0x16: counts it, noting whether it worked. */
void func_005B9610(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x16) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0023C1D0++;
            D_0023C1CC = 1;
        } else {
            D_0023C1D0++;
            D_0023C1CC = -1;
        }
    }
}

/* The answer to request 0x17, counted the same way. */
void func_005B9680(NetResult res) {
    if (D_0062E230[0] != 6 && (u8)D_0062E65B[0] == 0x17) {
        D_0062E65B[0] = 0;
        if (res.val == 0) {
            D_0023C1D0++;
            D_0023C1CC = 1;
        } else {
            D_0023C1D0++;
            D_0023C1CC = -1;
        }
    }
}

void txn_set_action_1(u8 *o) {
    o[1] = 1;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

void txn_set_action_7(u8 *o) {
    o[1] = 7;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

void txn_set_action_6(u8 *o) {
    o[1] = 6;
    o[0xE] = 0;
    o[0xF] = 0;
    o[0x10] = 0;
    o[0x11] = 0;
}

#ifdef VERSION_F2
void restore_frontend_after_member_modes(s8 *w) {
    if (w[0] == 0xC) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x8FF] = 0;
        w[0x900] = w[0x44C];
        w[0x901] = 0;
        clear_overlay_callback_pool();
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (w[0x1043] != 0) {
            w[0xE] = 4;
        } else {
            w[0xE] = 0;
        }
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
    }
    w[1] = 0;
}
#else
void restore_frontend_after_member_modes(s8 *w) {
    if (w[0] == 0xE) {
        w[0xE] = 3;
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
        w[0x8D6] = 0;
        w[0x8D7] = w[0x448];
        w[0x8D8] = 0;
    } else if (w[0] == 4) {
        w[0xE] = 0;
        w[0xF] = 6;
        w[0x10] = 0;
        w[0x11] = 0;
    } else {
        if (w[0xFA6] != 0) {
            w[0xE] = 4;
        } else {
            w[0xE] = 0;
        }
        w[0xF] = 0;
        w[0x10] = 0;
        w[0x11] = 0;
    }
    w[1] = 0;
}
#endif

extern char D_0062FC0C[];
s32 strncmp(const char *, const char *, u32);
s32 strcmp(const char *, const char *);

void func_005B98C0(u8 *);
s32 func_005B9B20(u8 *);

void service_chat_member_selection(u8 *w) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        w[0xE] = 1;
        func_005B98C0(w);
        break;
    case 1:
        if (func_005B9B20(w) == 0) {
            w[1] = 0;
            if (*(s8 *)w == 0xE) {
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[0x8D6] = 0;
                w[0x8D7] = *(s8 *)(w + 0x448);
                w[0x8D8] = 0;
            } else if (*(s8 *)w == 4) {
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else {
                if (*(s8 *)(w + 0xFA6) != 0) {
                    w[0xE] = 4;
                } else {
                    w[0xE] = 0;
                }
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
            }
        }
        break;
    }
}

s32 func_005BA160(char *name) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (strncmp((char *)&D_006A7330[i], name, 8) == 0) {
            return 0;
        }
        if (strcmp(D_0062FC0C, name) == 0) {
            return 0;
        }
    }
    return 1;
}

s32 count_nonempty_names(ObSlot30 *p, u8 n) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < n; i++) {
        if (p[i].used == 0) {
            break;
        }
        count++;
    }
    return count;
}

s32 find_first_name_row(NetListName *list, u8 count, char *name) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (list[i].name[0] != 0 && strncmp((char *)list[i].name, name, 8) == 0) {
            return i;
        }
    }
    return -1;
}

s32 find_empty_name_slot(ObSlot30 *p, u8 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (p[i].used == 0) {
            return i;
        }
    }
    return -1;
}

s32 classify_pending_names(void) {
    s32 i;
    s32 found;

    for (found = 0, i = 0; i < 50; i++) {
        if (D_006A7330[i].unk18 == 1) {
            return 1;
        }
        if (D_006A7330[i].unk18 == 3) {
            found = 1;
        }
    }
    return found ? 2 : 0;
}

extern s16 D_005E9C30[];
void enable_chat_member_row_visual();
void UserList_DrawLine();
void draw_chat_member_counts();
void spawn_room_header_widget();
void enable_special_black_overlay_pass(void);

/* The friend list's widgets: its frame, a mark and a cursor for each of up to 7 friends (the front work's count,
   0x8D5), the two scroll arrows and, with friends, the menu. */
void alloc_chat_member_rows(NetFrontWork *w) {
    NetWidget *o;
    s32 i;
    s32 n;

    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 1;
    o->unk22 = BY_GAME(0x67, 0x6B);
    o->unk30 = 1;
    o->unk2 = 0;
    n = (s8)w->unk8D0[5];
    if (n > 7) {
        n = 7;
    }
    for (i = 0; i < n; i++) {
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x68, 0x6C);
        o->unk30 = 1;
        o->unk26 = 0x28;
        o->unk28 = D_005E9C30[i];
        o->unkC = (void *)enable_chat_member_row_visual;
        o->unk3 = i;
        o = (NetWidget *)allocate_first_free_overlay_callback();
        if (o == NULL) {
            return;
        }
        o->unk0 = 1;
        o->unk1 = 1;
        o->unk22 = BY_GAME(0x60, 0x64);
        o->unk30 = 1;
        o->unkC = (void *)UserList_DrawLine;
        o->unk3 = i;
    }
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 0;
    o->unk22 = BY_GAME(0x69, 0x6D);
    o->unk30 = 1;
    o->unk2 = 0;
    o->unkC = (void *)draw_chat_member_counts;
    o = (NetWidget *)allocate_first_free_overlay_callback();
    if (o == NULL) {
        return;
    }
    o->unk0 = 1;
    o->unk1 = 0;
    o->unk22 = BY_GAME(0x6A, 0x6E);
    o->unk30 = 1;
    o->unk2 = 1;
    o->unkC = (void *)draw_chat_member_counts;
    if ((s8)w->unk8D0[5] != 0) {
        spawn_menu_widgets_from_table(0xA, 0, (u8 *)&w->unk8D0[BY_GAME(8, 9)], 2);
    }
    spawn_room_header_widget(0xC);
    enable_special_black_overlay_pass();
}

extern u8 D_0062EB05[];
extern s8 D_0062EB06[];
extern s16 D_0062EB14[], D_005E9C50[];
extern NetListLine *D_005DDFD0[];
extern char **D_005DE1D4[];
extern char D_005FA808[], D_005FA818[], D_005FA828[];
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);

/* The friend list's title bar (w->unk2 0: the caption with the count and page, the friends in use, the keys) or its
   lit mark (1), beside the chosen row (D_0062EB06). */
extern s8 D_0062EB06[], D_0062E230[];
extern u8 D_0062EB07[];
extern s16 D_005E9C40[];
extern f32 D_00239E18;
f32 func_00191B60(f32);

/* The friend list's pulsing cursor beside row D_0062EB06: shown unless that friend is busy (the state at D_006A7348
   over 1) or the list is full (find_empty_name_slot); its alpha follows a sine of unk3A. */
void animate_chat_member_selection(NetWidget *w) {
    s32 n;
    s32 k;
    f32 s;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        w->unk8 = 0x14;
        w->unk9 = 0;
        *(s8 *)&w->unkA = -1;
        w->unk3A = 0;
        w->unk24 |= 0x80;
#ifndef VERSION_F2
        break;
#endif
    case 1:
        n = find_empty_name_slot((ObSlot30 *)tmp_friend_data, 0x32);
        k = (s8)D_0062EB07[0] + D_0062EB06[0];
        if ((u32)D_006A7330[k].unk18 > 1) {
            w->unk1 = 0;
        } else if (n == -1) {
            w->unk1 = 1;
        } else if (0x32 - n == 0) {
            w->unk1 = 0;
        } else {
            w->unk1 = 1;
        }
        /* match: the row read through the front work, so the store of unk1 reloads it */
        w->unk28 = D_005E9C40[((NetListedView *)D_0062E230)->choice];
        *(u16 *)&w->unk3A += 0x400;
        *(u16 *)&w->unk3A &= 0x7FFF;
        if (w->unk9 != 0) {
            w->unk3A = 0x4000;
            w->unk9 = 0;
        }
        s = func_00191B60(D_00239E18 * (s32)*(u16 *)&w->unk3A / 65536.0f);
        w->unk2C &= 0xFFFFFF;
        w->unk2C |= (u32)(255.0f * s) << 24;
        break;
    }
}

void draw_chat_member_counts(NetWidget *w) {
    char buf[0x80];
    NetListLine *line;
    s32 page;

    switch (w->unk4) {
    case 0:
        w->unk4++;
        if ((s8)D_0062EB05[0] != 0) {
            w->unk1 = 1;
        } else {
            w->unk1 = 0;
        }
        if (w->unk2 != 0) {
            w->unk24 |= 0x400;
            w->unk2C = 0xFF804000;
            w->unk3A = 1;
        }
    case 1:
        w->unk26 = 0x28;
        w->unk28 = D_005E9C50[D_0062EB06[0]];
        if (w->unk2 == 0) {
            line = D_005DDFD0[0];
            ui_draw_set_size(line[0].size);
            ui_draw_set_color((s8)line[0].unk2);
            if ((page = D_0062EB14[0]) != 0) {
                sprintf(buf, D_005FA808, line[0].text, (s8)D_0062EB05[0], line[1].text, line[2].text, (s16)page,
                        line[3].text);
            } else {
                sprintf(buf, D_005FA818, line[0].text, (s8)D_0062EB05[0], line[1].text, D_005DE1D4[0][0]);
            }
            func_00542BF0(line[0].x, line[0].y, line[0].align, buf);
            ui_draw_set_size(line[4].size);
            ui_draw_set_color((s8)line[4].unk2);
            sprintf(buf, D_005FA828, line[4].text, count_nonempty_names((ObSlot30 *)tmp_friend_data, 0x32), line[5].text);
            func_00542BF0(line[4].x, line[4].y, line[4].align, buf);
            for (line += 6;; line++) {
                ui_draw_set_size(line->size);
                ui_draw_set_color((s8)line->unk2);
                func_00542BF0(line->x, line->y, line->align, line->text);
                if ((s8)line->unk0 != 0) {
                    break;
                }
            }
        } else {
            w->unk42 = 0;
            w->unk44 = 0x40;
            w->unk46 = 0x40;
            w->unk40 = w->unk40 - w->unk3A;
            w->unk40 &= 0x3F;
        }
        break;
    }
}

void enable_chat_member_row_visual(u8 *o) {
    s8 k = o[4];

    switch (k) {
    case 0:
        o[4] = k + 1;
    case 1:
        o[1] = 1;
        break;
    case 2:
        break;
    }
}

u8 *alloc_draw_node(s32 id) {
    u8 *n = allocate_first_free_overlay_callback();

    if (n == NULL) {
        return NULL;
    }
    n[0] = 1;
    n[1] = 1;
    *(s16 *)(n + 0x22) = id;
    *(s32 *)(n + 0x30) = 1;
    n[2] = 0;
    return n;
}

extern s16 D_0023B800[4];
extern s16 D_005E9C60[];
extern u8 D_005FFF94[];
u8 *alloc_draw_node(s32 id);
void clear_overlay_callback_pool(void);
void func_005BAF50();
void func_005BB050();
void func_005BB280();
void func_005BB350();
void spawn_room_header_widget();
void enable_special_black_overlay_pass(void);

/* The room list page's widgets by kind: its frame and tabs, then a line and mark for each room listed (kind 0) or
   the room's two head lines, its members' lines and the last line. */
void func_005BAD00(u8 *w, s32 kind) {
    NetWidget *o;
    s32 i;

    clear_overlay_callback_pool();
    if (alloc_draw_node(D_0023B800[kind * 2]) == NULL) {
        return;
    }
    o = (NetWidget *)alloc_draw_node(BY_GAME(0x6D, 0x71));
    if (o == NULL) {
        return;
    }
    o->unk2 = kind;
    o->unkC = (void *)func_005BAF50;
    o = (NetWidget *)alloc_draw_node(BY_GAME(0x6E, 0x72));
    if (o == NULL) {
        return;
    }
    o->unk2 = kind;
    o->unk3 = 1;
    o->unkC = (void *)func_005BAF50;
    if (kind == 0) {
        for (i = 0; i < 4; i++) {
            if (i == 0 || ((NetListedView *)w)->rec[i].name[0] != 0) {
                o = (NetWidget *)alloc_draw_node(BY_GAME(0x49, 0x4D));
                if (o == NULL) {
                    return;
                }
                o->unk2 = i;
                o->unkC = (void *)func_005BB050;
                o->unk26 = 0x28;
                o->unk28 = D_005E9C60[i];
                o = (NetWidget *)alloc_draw_node(BY_GAME(0xB9, 0xCE));
                if (o == NULL) {
                    return;
                }
                o->unk2 = i;
                o->unkC = (void *)func_005BB280;
            }
        }
        spawn_room_header_widget(0x22);
    } else {
        for (i = 0; i < 2; i++) {
            o = (NetWidget *)alloc_draw_node(BY_GAME(0x49, 0x4D));
            if (o == NULL) {
                return;
            }
            o->unk2 = i;
            o->unk3 = 0;
            o->unkC = (void *)func_005BB350;
            o->unk26 = 0x28;
            o->unk28 = D_005E9C60[i];
        }
        for (i = 0; i < D_005FFF94[0]; i++) {
            o = (NetWidget *)alloc_draw_node(BY_GAME(0x49, 0x4D));
            if (o == NULL) {
                return;
            }
            o->unk2 = i;
            o->unk3 = 1;
            o->unkC = (void *)func_005BB350;
            o->unk26 = 0x28;
            o->unk28 = D_005E9C60[i + 2];
        }
        o = (NetWidget *)alloc_draw_node(BY_GAME(0x49, 0x4D));
        if (o == NULL) {
            return;
        }
        o->unk2 = i;
        o->unk3 = 9;
        o->unkC = (void *)func_005BB350;
        o->unk26 = 0x28;
        o->unk28 = D_005E9C60[9];
        spawn_room_header_widget(0x21);
    }
    enable_special_black_overlay_pass();
}

/* the listed room's match settings (a NetRoomRec's info) */
typedef struct {
    u8 unk0[0xC8];
    s16 scenario;                   /* 0xC8 */
    s16 unkCA;                      /* 0xCA: 1 a random one */
    s16 level;                      /* 0xCC */
} NetRoomInfo;
extern s8 D_0062E230[], D_0062EB06[], D_00630E54[];
extern s8 *D_005DDFD8[];
extern char D_005FA838[], D_005FA840[];
extern char *D_005DE358[];
char *get_default_char_name_table_2(s32);
char *get_alternate_character_name(s32);
s32 lookup_id_to_index(s32);
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);

/* One line of the room list (room w->unk2, row w->unk3): its comment and name, then its scenario (a random one's
   title, or get_default_char_name_table_2's and the level), or the empty line's text. */
void func_005BB050(NetWidget *w) {
    char buf[0x80];
    NetRoomInfo *info;
    NetListLine *line;
    char *s;
    s32 k;

    switch (w->unk4) {
    case 0:
        w->unk4++;
    case 1:
        if (D_00630E54[w->unk2 * 0x3A8] != 0) {
            if (D_0062EB06[0] == w->unk3) {
                ui_draw_set_color(0xF);
            } else {
                ui_draw_set_color(0);
            }
            ui_draw_set_color(0x11);
            sprintf(buf, D_005FA838, ((NetListedView *)D_0062E230)->rec[w->unk2].unk288);
            func_00542BF0(0x48, w->unk28 + 6, 0, buf);
            ui_draw_set_color(0x10);
            sprintf(buf, D_005FA838, ((NetListedView *)D_0062E230)->rec[w->unk2].name);
            func_00542BF0(0x120, w->unk28 + 6, 0, buf);
            info = (NetRoomInfo *)((NetListedView *)D_0062E230)->rec[w->unk2].info;
            ui_draw_set_color(0);
            if (info->unkCA == 0) {
                sprintf(buf, D_005FA840, get_default_char_name_table_2(info->scenario), D_005DE358[info->level]);
                func_00542BF0(0x1F8, w->unk28 + 6, 0, buf);
            } else {
                if ((k = lookup_id_to_index(info->scenario)) >= 0) {
                    if ((s = get_alternate_character_name(k)) != NULL) {
                        func_00542BF0(0x1F8, w->unk28 + 6, 0, s);
                    }
                }
            }
        } else {
            line = (NetListLine *)D_005DDFD8[0];
            ui_draw_set_size(line[4].size);
            ui_draw_set_color((s8)line[4].unk2);
            func_00542BF0(line[4].x, w->unk28 + 6, line[4].align, line[4].text);
        }
        break;
    }
}

extern u8 D_005FFF40[], D_005FFF52[], D_005FFF42[], D_005FFF92[], D_005FFF94[];
extern char **D_005DE254[], **D_005DE250[], **D_005DE1E4[], **D_005DE1E8[], **D_005DE264[];
extern char D_005FA848[];
extern s16 gLobbyDialogGrow[];
extern u8 D_0062EB7E[];
char *resolve_profile_record_name(s8);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);

/* The found rooms page (drawn by its first widget): the headings, the plaza's name and rule, each room found with
   its first member, and the chosen scenario's name. */
void func_005BB350(NetWidget *w) {
    s32 k;
    s32 n;
    s32 y;
    char buf[0x80];
    s32 i;
    char *s;
    NetFoundRoom *r;

    switch (w->unk4) {
    case 0:
        w->unk4++;
    case 1:
        if (w->unk3 == 0 && w->unk2 == 0) {
            ui_draw_set_size(0x10);
            ui_draw_set_color(0x15);
            func_00542BF0(0x48, 0x3C, 0, D_005DE254[0][0]);
            func_00542BF0(0x130, 0x3C, 0, D_005DE250[0][0]);
            ui_draw_set_size(0x12);
            ui_draw_set_color(0x14);
            func_00542BF0(0x48, 0x56, 0, D_005DE1E4[0][0]);
            func_00542BF0(0x130, 0x56, 0, D_005FFF52);
            ui_draw_set_size(0x12);
            func_00542BF0(0x48, 0x72, 0, D_005DE1E8[0][0]);
            if ((s8)D_0062EB7E[0] != 0 && (s8)D_005FFF42[0] != 0) {
                func_00542BF0(0x130, 0x72, 0, D_005FFF42);
            } else {
                func_00542BF0(0x130, 0x72, 0, D_005DE264[D_005FFF92[0]][0]);
            }
            for (i = 0, n = D_005FFF94[0], k = 0; k < n; k++, i++) {
                memset(buf, 0, sizeof(buf));
                r = (NetFoundRoom *)(D_005FFF40 + i * 0x14A8);
                y = (k + 2) * 0x1C + 0x56;
                func_00542BF0(0x48, y, 0, r->name);
                func_00542BF0(0x130, y, 0, r->member[r->unk9A]);
            }
            ui_draw_set_size(0x12);
            ui_draw_set_color(0x14);
            func_00542BF0(0x48, 0x152, 0, D_005FA848);
            if ((s = resolve_profile_record_name(*(s8 *)gLobbyDialogGrow)) != NULL) {
                func_00542BF0(0x130, 0x152, 0, s);
            }
        }
        break;
    }
}

extern s16 D_0031E834[];
extern u16 D_0031E83A[];
extern s32 D_0023C208, D_0023C20C;
extern u8 D_0023C210, D_0023C214;
s32 CpInetTcpGetStatus(s32, void *);
s32 CpInetTcpRecv(s32, void *, s16);
void LobbyRecv_Reset(void);

/* Reads one lobby message from sock: the 12 header bytes into hdr, then the payload (hdr bytes 4-5, big-endian,
   long) into data, part by part when it is longer than max. Returns -1 on a socket error, 1 when the message is
   complete, the part number when data filled up, else 0. The receive state is the one LobbyRecv_Reset clears. */
s32 func_005BB620(s32 sock, u8 *hdr, u8 *data, u32 max) {
    s32 got;
    s32 n;
    s32 r;

    if (CpInetTcpGetStatus(sock, D_0031E834) < 0) {
        return -1;
    }
    if (D_0031E834[0] != 4) {
        return -1;
    }
    if (D_0023C214 == 0 && D_0031E83A[0] >= 0xCU) {
        if (CpInetTcpRecv(sock, hdr, 0xC) != 0xC) {
            return -1;
        }
        D_0023C214 = 1;
        D_0023C20C = (u16)(hdr[4] << 8);
        D_0023C20C += hdr[5];
        D_0023C20C = (u16)D_0023C20C;
        D_0031E83A[0] -= 0xC;
        D_0023C208 = 0;
    }
    if (D_0023C214 != 0) {
        got = D_0023C208;
        n = D_0023C20C - got;
        if (n == 0) {
            LobbyRecv_Reset();
            return 1;
        }
        if (D_0031E83A[0] < n) {
            n = D_0031E83A[0];
        }
        if (max - got < n) {
            n = max - got;
        }
        if (0 < n) {   /* match: n > 0 compiles to blez */
            r = CpInetTcpRecv(sock, data + got, n);
            if (r < 0) {
                return -1;
            }
            D_0023C208 += r;
            if (D_0023C20C == D_0023C208) {
                LobbyRecv_Reset();
                return 1;
            }
            if (D_0023C208 == max) {
                D_0023C208 = 0;
                D_0023C20C -= max;
                return ++D_0023C210;
            }
        }
    }
    return 0;
}

void func_005BB800(void) {
    memset(D_0023C200, 0, 8);
}

s32 func_005BB870(s32);

s32 lobby_resolve_step_wrapper(void) {
    switch (func_005BB870(1)) {
    case -1:
        return -1;
    case -2:
        return 0;
    case 0:
        return 1;
    default:
        return -1;
    }
}

extern u8 D_0023C200[8];
extern s16 D_0023C202, D_0023C204, D_0023C206;
extern u16 D_0023C1D4, D_0023C1D8;
extern u8 D_006A7C90[0x40];
extern u8 D_008B8EE0[];
extern char gAccountTexts[];
extern s32 D_0031E814[];
extern s16 D_0031E834[];
s32 InetDnsGetIPAddress(s16 *, u16 *, u32 *, u8 *);
s32 connect_ps2(u32, u16, s32);
s32 CpInetTcpGetStatus(s32, void *);
void CpInetTcpAbort(s32);
void CpInetTcpDelete(void *);
s32 strncmp(const char *, const char *, u32);
char *strncpy(char *, const char *, int);

#ifdef VERSION_F2
extern u8 D_008B90AC[], D_0068BA70[];
#endif

/* Connects to the lobby server (D_0023C200's steps): takes the account's server entry ("host:port") from
   gAccountTexts, resolves it (InetDnsGetIPAddress), connects and waits for the socket to open. Returns 0 once connected, -1 on
   failure, -2 while working. */
s32 func_005BB870(s32 unused) {
    u32 addr = 0;
    u8 *p;
    s32 i;

    switch (*(s16 *)D_0023C200) {
    case 0:
        D_006A7C90[0] = 0;
        D_0023C1D4 = 0;
        D_0023C1D8 = 0;
        D_0023C206 = 0;
        memset(D_006A7C90, 0, 0x40);
        for (i = 0; i < 10; i++) {
            if (strncmp((char *)D_008B8EE0, gAccountTexts + i * 0x101 + 0x603, 0xC) == 0) {
                strncpy((char *)D_006A7C90, gAccountTexts + i * 0x62 + 0x22F, 0x40);
#ifdef VERSION_F2
                memcpy(D_008B90AC, D_0068BA70 + i * 0x104 + 0xD, 0x40);
#endif
                break;
            }
        }
        for (p = D_006A7C90;; p++) {
            if (*p == ':') {
                break;
            }
            if (*p == 0) {
                break;
            }
        }
        if (*p == ':') {
            *p++ = 0;
            while (*p != ' ' && *p != 0) {
                D_0023C1D4 *= 10;
                D_0023C1D4 += (u16)(*p++ - '0');
            }
        }
        *(s16 *)D_0023C200 = 1;
        return -2;
    case 1:
        switch (InetDnsGetIPAddress(&D_0023C206, &D_0023C1D8, &addr, D_006A7C90)) {
        case 0:
            return -2;
        case 1:
            D_0023C206 = 0;
            break;
        case -1:
            D_0023C206 = 0;
            return -1;
        }
        if ((D_0031E814[0] = connect_ps2(addr, (u16)(((D_0023C1D4 << 8) & 0xFF00) | ((D_0023C1D4 >> 8) & 0xFF)), 0)) < 0) {
            return -1;
        }
        D_0023C204 = 0;
        *(s16 *)D_0023C200 = 2;
        D_0023C202 = 0x3C;
        return -2;
    case 2:
        if (0 < --D_0023C202) {
            return -2;
        }
        D_0023C202 = 0x3C;
        D_0023C204++;
        if (D_0023C204 > 0x14) {
            CpInetTcpAbort(D_0031E814[0]);
            CpInetTcpDelete(D_0031E814);
            D_0023C202 = 0;
            D_0023C204 = 0;
            return -1;
        }
        if (CpInetTcpGetStatus(D_0031E814[0], D_0031E834) < 0) {
            CpInetTcpAbort(D_0031E814[0]);
            CpInetTcpDelete(D_0031E814);
            return -1;
        }
        if (D_0031E834[0] != 4) {
            return -2;
        }
        D_0023C202 = 0;
        D_0023C204 = 0;
        *(s16 *)D_0023C200 = 0;
        return 0;
    }
    return -1;
}

void func_005BBB80(void) {
    memset(&D_0023C1F8, 0, 8);
}

void func_005BBC90(void) {
    D_0023C1F8.a++;
    D_0023C1F8.b = 0;
    D_0023C1F8.c = 0;
    CpInetTcpAbort(D_0031E814[0]);
    CpInetTcpDelete(D_0031E814);
}

extern s8 D_0062EB90[];
extern s8 D_0023C0B4;
extern u8 D_0062E752[];
void LobbyToMcsInit(s8, s8, u8 *);
void LobbyToMcsInitSocket(s32);

extern u8 D_31F843[];
void cnLBS_Get_GameServerAddress(u32 *, u16 *);
s32 connect_ps2(u32, u16, s32);

void func_005BBCD0(void) {
    u32 addr;
    u16 port;

    if (--D_0023C1F8.b <= 0) {
        D_0023C1F8.c++;
        D_0023C1F8.b = 0;
        if (D_0023C1F8.c > 3) {
            D_0023C1F8.a = 0x63;
            D_0023C1F8.b = 0;
            D_31F843[0] = 5;
            D_0023C1F8.c = 0;
        } else {
            cnLBS_Get_GameServerAddress(&addr, &port);
            if ((D_0031E814[0] = connect_ps2(addr, port, 0)) < 0) {
                D_0023C1F8.b = 0x12C;
            } else {
                D_0023C1F8.a++;
                D_0023C1F8.b = 0x12C;
            }
        }
    }
}

void func_005BBE70(void) {
    D_0023C1F8.a++;
    LobbyToMcsInit(D_0062EB90[0], D_0023C0B4, D_0062E752);
    LobbyToMcsInitSocket(D_0031E814[0]);
    D_0023C1F8.b = 0x708;
}

/* The packet being built for the lobby server: its length, header and body. */
typedef struct { u16 len; u8 unk2[2]; u8 head[0xC]; u8 body[1]; } NetSendWork;
extern NetSendWork send_work;
extern u8 recv_header[], recv_work[];
extern u8 D_008B5BC1[];
extern u8 D_31F843[];
extern s32 D_0031E814[];
s32 func_005BB620(s32, u8 *, u8 *, u32);
void mmbbc_encode(u8 *, u8 *, u16);
void Mcs_SetSendCommand(NetSendWork *, s32);
void SetSendCategory(NetSendWork *, s32);
void SetSendStringData(NetSendWork *, u8 *, s32);
void SetSendCommandLen(NetSendWork *);
s32 CpInetTcpSend(s32, void *, s16);

/* A lobby connect step: answers the server's 0x1031 challenge (recv_header) with D_008B5BC1 encoded by its number;
   gives up (step 0x63) once D_0023C1F8.b runs out, on a read error or a short send. */
void func_005BBEC0(void) {
    u8 out[0x20];
    u8 coded[0x10];
    s32 size;

    if (D_0023C1F8.b-- < 0) {
        D_0023C1F8.a = 0x63;
        D_31F843[0] = 5;
        return;
    }
    switch (func_005BB620(D_0031E814[0], recv_header, recv_work, 0x600)) {
    case 1:
    default:
        break;
    case 0:
        return;
    case -1:
        D_0023C1F8.a = 0x63;
        D_31F843[0] = 5;
        return;
    }
    switch ((u16)((u16)(recv_header[2] << 8) | recv_header[3])) {
    case 0x1031:
        mmbbc_encode(coded, D_008B5BC1, (u16)(recv_header[6] << 8) + recv_header[7]);
        Mcs_SetSendCommand(&send_work, 0x1031);
        SetSendCategory(&send_work, 2);
        send_work.head[6] = recv_header[6];
        send_work.head[7] = recv_header[7];
        SetSendStringData(&send_work, coded, 0xA);
        SetSendCommandLen(&send_work);
        memcpy(out, send_work.head, 0xC);
        memcpy(out + 0xC, send_work.body, send_work.len);
        size = send_work.len + 0xC;
        if (CpInetTcpSend(D_0031E814[0], out, size) != size) {
            D_0023C1F8.a = 0x63;
            D_31F843[0] = 5;
        } else {
            D_0023C1F8.a++;
        }
        break;
    }
}

void func_005BC0B0(void) {
    D_0023C1F8.a = (s16) (D_0023C1F8.a + 1);
}

void func_005BC0C0(void) {
    start_game_from_lobby();
}

extern s32 D_008B910C[];
extern u8 D_0023C290;
void release_scene_model_motion_caches_and_mode3_service_candidate(void);
void init_lobby_avatar_workspace(void);
void register_unique_render_callback_up(void (*)(void));
void draw_overlay_pool_and_avatars(void);
void func_00553450(void);
void func_00540240(void);
void func_005BC9E0(void);

void func_005BC0D0(void) {
    D_008B910C[0] = 3;
    D_0023C290 = 1;
    release_scene_model_motion_caches_and_mode3_service_candidate();
    init_lobby_avatar_workspace();
    clear_overlay_callback_pool();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
    func_00553450();
    func_00540240();
    func_005BC9E0();
}

s32 internet_connect_minimum_cleanup(void) {
    CpInetTcpAbort(D_0031E814[0]);
    CpInetTcpDelete(D_0031E814);
    return 2;
}

void func_005BC160(void) {
    D_0023C1F0 = 0;
    D_0023C1EC = 0;
}

s32 func_005BC170(void) {
    if (InetDisconnectAll(&D_0023C1F0, &D_0023C1EC) == 1) {
        D_0023C1F0 = 0;
        return 1;
    }
    return 0;
}

void func_005BC1B0(void) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E64A[0] = 8;
    D_0062E240[0] = 0;
    D_0062E241[0] = 0;
    func_005BC160();
}

extern s8 D_0023C1E8;
extern s32 D_0031E814[];
void CpInetTcpAbort(s32);
void CpInetTcpDelete(void *);
void reset_lobby_sm_flags(void);
s32 func_005BC170(void);
void func_00542DD0(void);
void create_predefined_modal_text_callback();
void invoke_overlay_callbacks(void);
void clear_overlay_callback_pool(void);
s32 input_pressed(s32);

/* The lobby's disconnect task (front work's unkE by D_0062E23E): drops the connection, waits for InetDisconnectAll
   (func_005BC170; D_0023C1E8 holds why), shows message 0x50 until 0x20 and resets. */
void func_005BC1E0(void) {
    NetFrontWork *w = (NetFrontWork *)D_0062E230;

    switch (D_0062E23E[0]) {
    case 0:
        w->unkE++;
        clear_overlay_callback_pool();
#ifdef VERSION_F2
        create_predefined_modal_text_callback(-0x63);
#endif
        break;
    case 1:
        w->unkE++;
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 2:
        w->unkE++;
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 3:
        if (*(u8 *)&D_0023BD3C != 0) {
            CpInetTcpAbort(D_0031E814[0]);
            CpInetTcpDelete(D_0031E814);
            reset_lobby_sm_flags();
        } else if (D_0023C1E8 == -0x14D) {
            w->unkE++;
        } else if (func_005BC170() != 0) {
            if (D_0023C1E8 == -0x11) {
                w->unkE++;
            } else {
                reset_lobby_sm_flags();
            }
        }
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 4:
        clear_overlay_callback_pool();
        func_00542DD0();
        create_predefined_modal_text_callback(0x50);
        w->unkE++;
        break;
    case 5:
        if (input_pressed(0x20) != 0) {
            reset_lobby_sm_flags();
        }
        invoke_overlay_callbacks();
        break;
    }
}

void cnLbc_Init_NgServerId(void) {
    memset(D_008B8F00, 0, 0xC8);
    D_0023C1E0 = 0;
    D_008B90A0[6] = 0;
}

/* one entry of the connection settings' account list (0x14 bytes) */
typedef struct {
    char name[0xC];
    u8 unkC[2];
    u16 unkE;                       /* 0x0E: the account record's field at 0x2522 */
    u16 unk10;                      /* 0x10: its field at 0x266C; 0 for an unused entry */
    u16 unk12;                      /* 0x12: unk10 - unkE, at least 0: the list is sorted by it */
} NetAccount;
extern NetAccount D_008B8FD0[];
extern u8 D_008B8EE0[], D_008B90A4[], D_008B90A6[], D_008B90AC[], D_0068BA70[];
int strncmp(const char *, const char *, u32);

/* Takes the account D_008B90A4 picks: 0 when it is unused or (with D_008B90A6) already in the list at D_008B8F00, else
   copies it (to D_008B8EE0) and its settings (to D_008B90AC) and returns 1. */
extern u8 D_0023C0C0;
extern u8 D_008B90A4[], D_008B8EE0[];
extern char gAccountTexts[];
extern u8 D_0068BA70[];
s32 atoi(const char *);
int strncmp(const char *, const char *, u32);

/* Builds the account list (D_008B8FD0, up to 10): kind 0 from the account records, sorted by what is left; kind 1
   moves the current account (D_008B8EE0) to the front. */
void func_005BC500(s32 which) {
    NetAccount buf[10];
    s32 total[10];
    s32 j;
    NetAccount *cur;
    u8 kind = which;
    s32 used[10];
    s32 left[10];
    NetAccount *dst;
    s32 i;
    s32 n;
    s32 row;

    D_008B90A4[0] = 0;
    if (kind == 0) {
        memset(D_008B8FD0, 0, 10 * sizeof(NetAccount));
        for (row = 0; row < D_0023C0C0; row++) {
            total[row] = atoi(gAccountTexts + row * 0x21 + 0x266C);
            used[row] = atoi(gAccountTexts + row * 0x21 + 0x2522);
            left[row] = total[row] - used[row];
            if (left[row] < 0) {
                left[row] = 0;
            }
        }
        if (D_0023C0C0 == 1) {
            memcpy(D_008B8FD0, D_0068BA70, 0xC);
            D_008B8FD0[0].unk10 = total[0];
            D_008B8FD0[0].unkE = used[0];
            D_008B8FD0[0].unk12 = left[0];
        } else {
            for (i = 0; i < D_0023C0C0; i++) {
                dst = &D_008B8FD0[i];
                memcpy(dst, D_0068BA70 + i * 0x104, 0xC);
                dst->unk10 = total[i];
                dst->unkE = used[i];
                dst->unk12 = left[i];
            }
            for (i = 0; i < D_0023C0C0 - 1; i++) {
                u16 *k;
                NetAccount *a;

                for (j = i + 1, a = &D_008B8FD0[i], k = &a->unk12; j < D_0023C0C0; j++) {
                    NetAccount *b = &D_008B8FD0[j];

                    if (*k < b->unk12) {
                        memcpy(buf, b, sizeof(NetAccount));
                        memcpy(b, a, sizeof(NetAccount));
                        memcpy(a, buf, sizeof(NetAccount));
                    }
                }
            }
        }
    } else if (kind == 1) {
        memset(buf, 0, sizeof(buf));
        n = 0;
        for (i = 0; i < D_0023C0C0; i++) {
            cur = &D_008B8FD0[i];
            if (strncmp((char *)D_008B8EE0, cur->name, 0xC) == 0) {
                memcpy(buf, cur, sizeof(NetAccount));
                n = 1;
                break;
            }
        }
        for (i = 0; i < D_0023C0C0; i++) {
            cur = &D_008B8FD0[i];
            if (strncmp((char *)D_008B8EE0, cur->name, 0xC) != 0) {
                memcpy(&buf[n], cur, sizeof(NetAccount));
                n++;
            }
        }
        memcpy(D_008B8FD0, buf, sizeof(buf));
    }
}

s32 func_005BC860(void) {
    s32 i;

    if (D_008B8FD0[D_008B90A4[0]].unk10 != 0) {
        if (D_008B90A6[0] != 0) {
            for (i = 0; i < (u8)D_0023C1E0; i++) {
                if (strncmp(((NetAccount *)D_008B8F00)[i].name, D_008B8FD0[D_008B90A4[0]].name, 0xC) == 0) {
                    return 0;
                }
            }
        }
        memcpy(D_008B8EE0, &D_008B8FD0[D_008B90A4[0]], sizeof(NetAccount));
        memcpy(D_008B90AC, D_0068BA70 + D_008B90A4[0] * 0x104 + 0xD, 0x40);
        return 1;
    }
    return 0;
}

void func_005BC9E0(void) {
    memset(D_006A7D60, 0, 0xC);
    D_0062E64A[0] = 7;
}

void arm_screen_state1_mode7(void) {
    memset(D_006A7D60, 0, 0xC);
    D_006A7D60[0] = 1;
    D_0062E64A[0] = 7;
}

void func_005BCA60(void) {
    func_005BDD00();
    D_0023BD3C = 2;
}

void set_substate5_with_val(u8 *o, s32 v) {
    o[0] = 5;
    o[1] = 0;
    *(s32 *)(o + 8) = v;
}

#ifdef VERSION_F2
extern s32 D_0062E34C[];
#endif
extern u8 D_008B90A5[], D_008B90A6[];
extern u8 D_0023C290;
void func_005BC990(void);
void func_005BC500(s32);
s32 func_005BC860(void);
void arm_screen_state1_mode7(void);
s32 txn_substate_dispatch(s8 *);
void func_0034AA60();
void ui_sound_play_a(s32, s32);
void ui_sound_play_b(s32, s32);
void clear_overlay_callback_pool(void);

/* The mail screen's entry (D_008B90A5 says why it opened): reads the account, shows the account menu, or retries
   after D_0023C290's result. */
void func_005BCAB0(u8 *state) {
    u8 why = D_008B90A5[0];

    if (why == 0) {
        func_005BC990();
#ifdef VERSION_F2
        ui_sound_play_b(0, 1);
#endif
        func_005BC500(0);
        if (func_005BC860() == 0) {
            arm_screen_state1_mode7();
        }
    } else if (why == 1 || why == 2) {
        state[0] = 2;
        state[1] = 0;
        clear_overlay_callback_pool();
        memset(D_0062EB00, 0, 0x20);
        txn_substate_dispatch((s8 *)D_0062EB00);
        func_0034AA60();
        ui_sound_play_a(0, 0xA);
    } else if (why == 3) {
        if (D_0023C290 == 0) {
            if (D_008B90A6[0] == 0) {
                func_005BC990();
                func_005BC500(1);
            } else {
                func_005BC990();
                func_005BC500(0);
                if (func_005BC860() == 0) {
                    arm_screen_state1_mode7();
                    return;
                }
            }
            ui_sound_play_b(0, 1);
        } else if (D_0023C290 == 1) {
            func_005BDD00();
            D_0023BD3C = 1;
            D_0023C290 = 2;
        } else if (D_0023C290 == 2) {
            if (D_008B90A6[0] == 0) {
                func_005BC990();
                func_005BC500(0);
            } else {
                func_005BC990();
                func_005BC500(0);
                if (func_005BC860() == 0) {
                    arm_screen_state1_mode7();
                    return;
                }
            }
            ui_sound_play_b(0, 1);
        }
    }
}

void func_005BCE10(s8 *arg0) {
    *arg0 += 1;
#ifdef VERSION_F2
    D_0023C1E4 = D_0062E34C[0];
#else
    D_0023C1E4 = 0x4650;
#endif
}

typedef struct { u8 unk0; u8 unk1; u8 unk2[2]; s8 unk4; u8 unk5[0x1D]; s16 unk22; } ObMark;
extern s8 D_006A7CD0[][2];

s32 ui_sound_is_idle(void);
void func_0034AAE0(void);
void release_audio_channel_zero_adapter(void);
void func_00542DD0(void);
void func_005BCA60(void);

void func_005BCF80(s8 *w) {
    switch (w[1]) {
    case 0:
        if (ui_sound_is_idle() != 0) {
            w[1]++;
            func_0034AAE0();
            release_audio_channel_zero_adapter();
        }
        break;
    case 1:
#ifndef VERSION_F2
        func_00542DD0();
#endif
        clear_overlay_callback_pool();
        func_005BCA60();
        break;
    }
}

typedef struct { s16 id; u8 unk2[6]; void (*fn)(void); } NetNodeDef;
extern NetNodeDef D_005E9C90[];
void spawn_room_header_widget(s32);

extern s8 D_006A7CD0[][2];
extern s8 D_0023C1DC;
extern char gAccountTexts[];
extern s8 D_008B90A3[];
s32 atoi(const char *);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);

/* The mail folder menu (D_0023C1DC folders listed in D_006A7CD0): 0x20 opens the chosen one when it holds mail
   (its count at gAccountTexts + 0x266C), 0x10 goes back; answers 0 once opened, -2 on leaving, -1 meanwhile. */
#ifdef VERSION_F2
/* File 2 lists the folders in order (their count in D_0023C0C0) rather than through D_006A7CD0. */
extern u8 D_0023C0C0;
/* File 2's folder cursor is the byte after File 1's. */
s32 func_005BD590(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    (*(s16 *)(state + 0x14))++;
    switch (m->step) {
    case 0:
        cursor_nav_byte((s8 *)&m->unk7[0], (u8)(D_0023C0C0 - 1), 1);
        if (input_pressed(0x20) != 0) {
            if (atoi(gAccountTexts + (s8)m->unk7[0] * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = 0;
                request_bank12_sound_by_event(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(2);
            }
        } else if (input_pressed(0x10) != 0) {
            m->screen = 4;
            m->step = 0;
            request_bank12_sound_by_event(2);
        }
        break;
    case 1:
        m->wait--;
        if (m->wait < 0) {
            return 0;
        }
        break;
    case 2:
        m->wait--;
        if (m->wait < 0) {
            return -2;
        }
        break;
    }
    return -1;
}
#else
s32 func_005BD590(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    (*(s16 *)(state + 0x14))++;
    switch (m->step) {
    case 0:
        cursor_nav_byte(&m->cursor, (u8)(*(s32 *)&D_0023C1DC - 1), 1);
        if (input_pressed(0x20) != 0) {
            if (atoi(gAccountTexts + D_006A7CD0[m->cursor][1] * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = D_006A7CD0[m->cursor][0];
                request_bank12_sound_by_event(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(2);
            }
        } else if (input_pressed(0x10) != 0) {
            m->screen = 4;
            m->step = 0;
            request_bank12_sound_by_event(2);
        }
        break;
    case 1:
        m->wait--;
        if (m->wait < 0) {
            return 0;
        }
        break;
    case 2:
        m->wait--;
        if (m->wait < 0) {
            return -2;
        }
        break;
    }
    return -1;
}
#endif

s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void create_modal_with_choice_cursor(s32, void *);
void request_modal_close_by_id_or_all_marker(s32);

/* The friend screen's confirmation: asks (message 0x21) with a yes/no cursor; yes sends (unk43F) and answers after
   16 frames, no goes back. Always -1. */
s32 confirm_endpoint_picker_cancel(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    switch (m->step) {
    case 0:
        m->step++;
        m->wait = 0x10;
        m->unkA = 1;
        create_modal_with_choice_cursor(0x21, &m->unkA);
        break;
    case 1:
        if (--m->wait < 0) {
            m->step++;
        }
        break;
    case 2:
        if (input_pressed(0x20) != 0) {
            request_bank12_sound_by_event(1);
            m->step++;
            w->unk43F = 1;
            m->wait = 0x10;
        } else if (input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            m->screen = 2;
            m->step = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        } else {
            cursor_nav_byte(&m->unkA, 1, 3);
        }
        break;
    case 3:
        if (--m->wait < 0) {
            m->step++;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 4:
        if (--m->wait < 0) {
            if (m->unkA == 0) {
                m->screen = 2;
                m->step = 2;
                request_bank12_sound_by_event(2);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                m->screen = 2;
                m->step = 0;
            }
        }
        break;
    }
    return -1;
}

void build_menu_node_list(void) {
    NetNodeDef *d;

    for (d = D_005E9C90; d->id >= 0; d++) {
        u8 *t = allocate_first_free_overlay_callback();

        if (t == 0) {
            return;
        }
        t[0] = 1;
        t[1] = 1;
        *(s16 *)(t + 0x22) = d->id;
        *(void (**)(void))(t + 0xC) = d->fn;
    }
    spawn_room_header_widget(0x1F);
    enable_special_black_overlay_pass();
}

void switch_endpoint_picker_marker(ObMark *m) {
    NetLobbySel *sel = D_0062EB00;

    switch (m->unk4) {
    case 0:
        m->unk4++;
        m->unk1 = 1;
    case 1:
        if (D_006A7CD0[sel->unk6][0] == 0) {
            m->unk22 = 0x1F;
        } else {
            m->unk22 = 0x1E;
        }
        break;
    }
}

void register_render_callback(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        *(void (**)(u8 *))(t + 0xC) = func_005BDAC0;
    }
}

extern char *D_0023B808[2];
extern char **D_005DE2E0[], **D_005DE1DC[], **D_005DE2E4[];
extern char D_005FA928[];
void draw_tagged_text_default_font(f32, f32, f32, u8 *); /* the x, y and offset first here: the original loads them first */
int sprintf(char *, const char *, ...);
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);
u32 strlen(const char *);

/* NOT USED BY FILE 2: its own is in online/lobby/accounts_and_records/account_page_f2.c. */
/* The mail account page of the folder chosen (D_006A7CD0 by the menu's cursor): its mail's text, the account's name
   centred at the top and its two address fields. */
void func_005BDAC0(u8 *w) {
    char buf[0x20];
    char *rec;
    s32 n;
    s8 *sel = (s8 *)D_0062EB00;
    char *name;

    n = D_006A7CD0[sel[6]][1];
    if (D_006A7CD0[sel[6]][0] == 0) {
        draw_tagged_text_default_font(120.0f, 312.0f, 0.0f, (u8 *)gAccountTexts + n * 0x101 + 0x100D);
    } else {
        draw_tagged_text_default_font(120.0f, 312.0f, 0.0f, (u8 *)gAccountTexts + n * 0x101 + 0x1A17);
    }
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    name = (char *)D_0068BA70 + n * 0x104 + 0xD;
    func_00542BF0(0x140 - (s32)(strlen(name) >> 1) * 0x14 / 2, 0x48, 0, name);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    func_00542BF0(0xE8, 0x88, 0, D_0023B808[D_006A7CD0[sel[6]][0]]);
    func_00542BF0(0x158, 0xE8, 0, D_005DE2E0[0][0]);
    rec = gAccountTexts + n * 0x21;
    sprintf(buf, D_005FA928, rec + 0x2522, D_005DE1DC[0][0]);
    func_00542BF0(0x198, 0xF8, 0, buf);
    func_00542BF0(0x168, 0xC0, 0, D_005DE2E4[0][0]);
    sprintf(buf, D_005FA928, rec + 0x266C, D_005DE1DC[0][0]);
    func_00542BF0(0x198, 0xD0, 0, buf);
}

void func_005BDD00(void) {
    D_0062E64A[0] = 6;
    memset(D_006A7D50, 0, 0xC);
}

extern u8 D_0023C0C8;
extern s8 D_0023C1E8;
extern u8 *D_0023C090;
extern char D_0068C4A0[], D_008B5CCD[], D_008B5BCC[], D_005FA930[];
extern s32 D_003065DC[];
void FlushCache(s32);
void func_005749A0(s32);
void func_00560F90(s32);
s32 func_005615F0(void);
void func_00561350(void);
void set_active_font_control_word_a0(s32);
void func_00542DD0(void);
void func_005BC1B0(void);
void func_005BC9E0(void);
void func_0034AA60();
void func_0034AAE0(void);
void clear_overlay_callback_pool(void);
char *strcpy(char *, const char *);

/* Ends the transfer: File 2 has one routine of its own (screen_gfx_reset) where File 1 makes two calls. */
#ifdef VERSION_F2
void screen_gfx_reset(void);
void LobbyPage_RequestReload(void);
extern u8 D_0062E237[];
#define NET_END_TRANSFER() screen_gfx_reset()
#else
#define NET_END_TRANSFER() do { func_00561350(); set_active_font_control_word_a0(1); } while (0)
#endif

/* The mail settings' upload (D_006A7D50 the step): writes them (func_005749A0), uploads them to D_008B5BCC or
   D_008B5CCD by D_0023BD3C, retries (0x63) and shows the result. */
void func_005BDD20(void) {
    s8 *step = (s8 *)D_006A7D50;

    switch (((s8 *)D_006A7D50)[0]) {
    case 0:
        (*step)++;
        clear_overlay_callback_pool();
        func_0034AAE0();
        func_00542DD0();
#ifdef VERSION_F2
        D_0062E237[0] = 0;
#endif
        break;
    case 1:
        (*step)++;
        FlushCache(0);
        memset(D_0068C4A0, 0, 0x100);
        switch (*(u8 *)&D_0023BD3C) {
        case 1:
            func_005749A0(D_003065DC[0] + 0x2FF000);
            strcpy(D_0068C4A0, D_008B5BCC);
            D_0023C0C8 = 0;
            func_00560F90(0);
            break;
        case 2:
            func_005749A0(D_003065DC[0] + 0x2FF000);
            D_0023C0C8 = 1;
            strcpy(D_0068C4A0, D_008B5CCD);
            func_00560F90(0);
            break;
        default:
            func_005749A0(D_003065DC[0] + 0x2FF000);
            D_0023BD3C = 0;
            D_0023C0C8 = 0;
            strcpy(D_0068C4A0, D_005FA930);
            func_00560F90(0);
            break;
        }
        break;
    case 2:
        switch (func_005615F0()) {
        case 0:
            break;
        case 1:
            if (*(u8 *)&D_0023BD3C == 2 || (*(u8 *)&D_0023BD3C != 2 && D_0023C090[0x2E] == 0)) {
                NET_END_TRANSFER();
                D_0023BD3C = 0;
                func_005BC1B0();
            } else {
                (*step)++;
                D_0023BD3C = 1;
            }
            break;
        case 2:
            NET_END_TRANSFER();
            D_0023BD3C = 0;
            *step = 0x63;
            break;
        case -1:
            NET_END_TRANSFER();
            D_0023BD3C = 0;
            D_0023C1E8 = -0x7B;
            func_005BC1B0();
            break;
#ifdef VERSION_F2
        case -0x64:
            screen_gfx_reset();
            LobbyPage_RequestReload();
            break;
#endif
        }
        break;
    case 0x63:
        *step = 2;
        func_005749A0(D_003065DC[0] + 0x2FF000);
        memset(D_0068C4A0, 0, 0x100);
        strcpy(D_0068C4A0, D_005FA930);
        D_0023C0C8 = 0;
        func_00560F90(0);
        break;
    case 3:
        (*step)++;
        NET_END_TRANSFER();
        break;
    case 4:
        func_00542DD0();
        *step = 5;
        break;
    case 5:
        *step = 6;
        break;
    case 6:
        func_005BC9E0();
        func_0034AA60();
#ifdef VERSION_F2
        D_0062E237[0] = 1;
#endif
        break;
    }
}

#ifdef VERSION_F2
extern s32 D_0062E348[];
void func_005BE050(s32 *arg0) {
    *arg0 = D_0062E348[0];
}
#else
void func_005BE050(s32 *arg0) {
    *arg0 = 0xD2F0;
}
#endif

void func_823FD0(void);
#ifdef VERSION_F2
void func_823FF0(s8, s8, s8, u8 *, u8 *);
#else
void func_823FF0(s8, u8, s8, u8 *, u8 *);
#endif
extern s16 D_008B90A8[];
extern s8 D_008B90AA[], D_008B90A7[], D_008B90AB[];

/* The match room's chosen member data to netaq's lbShop entries, and the list's three settings to D_008B90A8. */
#define MATCH(i) (((NetListedView *)w)->match[i])
void func_005BE060(u8 *w) {
    s32 i;

    func_823FD0();
    for (i = 0; i < ((NetFrontWork *)w)->unk960; i++) {
        func_823FF0(i, MATCH(i).info[200], *(s8 *)&MATCH(i).info[202], (u8 *)MATCH(i).name, (u8 *)MATCH(i).unk288);
    }
    D_008B90A8[0] = ((NetListedView *)w)->unk1AC0;
    D_008B90AA[0] = ((NetListedView *)w)->unk1AC2;
    D_008B90A7[0] = ((NetListedView *)w)->unk1AC4;
    D_008B90AB[0] = ((NetFrontWork *)w)->unk6;
}

s8 func_005BE100(void) {
    if (D_0062E6C8[0] != 0) {
        return D_0062E6C9[0];
    }
    return D_0062E6CA[0];
}

s8 func_005BE130(void) {
    return D_0062E6CB[0];
}

int apiask_19_Henkan();
extern u8 *lpSKey;
#define SKS8(o) (*(s8 *)(lpSKey + SKO(o)))
int Han2zen();
#define SKB(o) (*(u8 *)(lpSKey + SKO(o)))
int get_kouho_suu(void);
void kata_kouho_set(void);
extern u8 D_005E9CB8[];
extern char D_005FAA90[];
#define SKS32(o) (*(s32 *)(lpSKey + SKO(o)))

extern u8 *D_0023C050;
extern u8 kouhogun[];
void comkan_init(void);

void sk_conv_init(char *unused) {
    memset(D_0023C050 + BY_GAME(0x148, 0x14C), 0, 0x514);
    memset(kouhogun, 0, 0x300);
    comkan_init();
}

// src: MH1 0x0020C840 (the code of cmd_henkan; calls kata_kouho_set, get_kouho_suu)
void cmd_henkan(void) {
    u8 *p = lpSKey + SKO(BY_GAME(0x158, 0x160));
    s8 c;

    if (SKS8(BY_GAME(0x36, 0x3A)) != 0) {
        strcpy((char *)p, D_005FAA90);
        SKS8(BY_GAME(0x458, 0x460)) = 0;
        SKS8(BY_GAME(0x558, 0x560)) = 0;
        SKS32(BY_GAME(0x150, 0x158)) = get_kouho_suu();
    } else {
        if (SKB(BY_GAME(0x2F, 0x33)) == 0 && SKB(BY_GAME(0x158, 0x160)) == 0) {
            return;
        }
        while ((s8)p[0] != 0) {
            c = p[2];
            if ((s8)p[0] == 0x4E || (s8)p[0] == 0x6E) {
                if (c != 0x59 && c != 0x79) {
                    strncpy((char *)p, *(char **)(D_005E9CB8 + (s8)p[1] * 4 - 4), 2);
                }
            }
            p += 2;
        }
        Han2zen(lpSKey + SKO(BY_GAME(0x158, 0x160)), lpSKey + SKO(BY_GAME(0x258, 0x260)));
        SKS32(BY_GAME(0x150, 0x158)) = apiask_19_Henkan(lpSKey + SKO(BY_GAME(0x258, 0x260)), lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
    }
    kata_kouho_set();
    SKS8(BY_GAME(0x358, 0x360)) = 0;
    SKB(BY_GAME(0x2F, 0x33)) = 1;
    SKS8(BY_GAME(0x26, 0x2A)) = 1;
}

int apiask_21_NextKouho();
int apiask_38_FirstHenkanToHira();
void Set_KouhoTable(void);

// src: MH1 0x0020C980 (the code of cmd_muhenkan; calls kata_kouho_set, get_kouho_suu, Set_KouhoTable)
void cmd_muhenkan(void) {
#ifdef VERSION_MH2
    if (SKS8(BY_GAME(0x36, 0x3A)) == 0 && lpSKey[BY_GAME(0x150, 0x158)] == 0) {
#else
    if (SKS8(BY_GAME(0x36, 0x3A)) == 0) {
#endif
        if (SKS32(BY_GAME(0x150, 0x158)) > 1) {
            apiask_38_FirstHenkanToHira(lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
            kata_kouho_set();
            SKS32(BY_GAME(0x150, 0x158)) = get_kouho_suu();
            Set_KouhoTable();
            return;
        }
        if (SKS32(BY_GAME(0x14C, 0x154)) == 1) {
            SKS32(BY_GAME(0x14C, 0x154)) = apiask_21_NextKouho(lpSKey + SKO(BY_GAME(0x458, 0x460)), lpSKey + SKO(BY_GAME(0x558, 0x560)));
            SKS32(BY_GAME(0x150, 0x158)) = get_kouho_suu();
            Set_KouhoTable();
        }
    }
}

#define SKU16(o) (*(u16 *)(lpSKey + SKO(o)))
int kbd_insert();
#define SKS16(o) (*(s16 *)(lpSKey + SKO(o)))

s32 sk_yn_check(void);
void sk_speaking(void);
void cmd_henkan(void);
s32 get_kouho_suu(void);

void sk_henkan_sub(void) {
    if (sk_yn_check() == 1 && *(s8 *)(D_0023C050 + 0x3A) == 0) {
        sk_speaking();
        request_bank12_sound_by_event(1);
    } else {
        cmd_henkan();
        *(s32 *)(D_0023C050 + BY_GAME(0x154, 0x158)) = get_kouho_suu();
        Set_KouhoTable();
        request_bank12_sound_by_event(0);
    }
}

// src: MH1 0x0020CAA0 (the code of kbd_yn_kigou_kakutei)
void kbd_yn_kigou_kakutei(void) {
    int r;

    if (SKS8(BY_GAME(0x458, 0x460)) != 0 && SKB(BY_GAME(0x2F, 0x33)) != 0) {
        r = kbd_insert(lpSKey + SKO(BY_GAME(0x44, 0x4C)), lpSKey + SKO(BY_GAME(0x458, 0x460)), SKU16(BY_GAME(0x2A, 0x2E)), SKU16(BY_GAME(0x3A, 0x3E)));
        SKU16(BY_GAME(0x2A, 0x2E)) = SKU16(BY_GAME(0x2A, 0x2E)) + r;
        memset(lpSKey + SKO(BY_GAME(0x158, 0x160)), 0, 0x100);
        SKB(BY_GAME(0x2F, 0x33)) = 0;
        SKS8(BY_GAME(0x26, 0x2A)) = 0;
        SKS16(BY_GAME(0x2C, 0x30)) = 0;
    }
}

s32 func_005BF9A0(s32 a0, u8 *o) {
    ((s8 *)o)[0]++;
    o[1] = 0;
    o[6] = 0;
    func_005BFC60(a0, ((s8 *)o)[4] + 1);
    return 1;
}

typedef struct { u8 unk0[0x26]; s16 unk26; s16 unk28; } ObWidgetPos;
void ui_draw_set_color(s16);
void ui_draw_set_size(s32);
void func_00542BF0(s32, s32, s8, void *);
extern u8 D_005FAB20[];

void func_005C0490(void *a, ObWidgetPos *p) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    func_00542BF0(p->unk26, (s16)(p->unk28 - 0x18), 0, D_005FAB20);
}

extern u8 D_005FAB50[], D_005FAB60[];

void func_005C0E70(void *a, ObWidgetPos *p) {
    ui_draw_set_color(0);
    ui_draw_set_size(0x18);
    func_00542BF0(p->unk26, (s16)(p->unk28 - 0x18), 0, D_005FAB20);
}

void func_005C1060(u8 *w) {
    w[1] = 0;
    ui_draw_set_size(0x18);
    ui_draw_set_color(0);
    func_00542BF0(0xFA, 0x54, 0, D_005FAB50);
    ui_draw_set_size(0x18);
    ui_draw_set_color(0);
    func_00542BF0(0x10E, 0xF4, 0, D_005FAB60);
}

void func_005C10D0(u8 *o) {
    o[0] = 0xA;
    o[1] = 0;
    o[0x11] = 0;
    o[0x10] = 0;
    o[0xF] = 0;
    o[0xE] = 0;
}

extern s8 D_0062EB7B[];
extern s16 D_0062E774[];
extern s8 D_0062E242[];
extern u8 D_008B90A6[];
void func_005BCAB0(u8 *state);
void MailScreen_NextAccount(u8 *state);
void func_005BCE10(s8 *state);
void func_005BCE30(u8 *state);
void func_005BCF80(s8 *state);
void func_005BD010(u8 *state);
void invoke_overlay_callbacks(void);
s32 func_005BD3A0(s8 *screen, s8 *state);
s32 func_005BD4D0(s8 *screen, s8 *state);
s32 func_005BD590(s8 *screen, s8 *state);
s32 txn_state3_recover_resend(s8 *screen, s8 *state);
s32 confirm_endpoint_picker_cancel(s8 *screen, s8 *state);
void mask_dictionary_terms(char *text);

void roomlist_screen_tick(void) {
    u8 *s = D_006A7D60;

    switch ((s8)s[0]) {
    case 0:
        func_005BCAB0(s);
        break;
    case 1:
        MailScreen_NextAccount(s);
        break;
    case 2:
        func_005BCE10((s8 *)s);
        break;
    case 3:
        func_005BCE30(s);
        break;
    case 4:
        func_005BCF80((s8 *)s);
        break;
    case 5:
        func_005BD010(s);
        break;
    }
    invoke_overlay_callbacks();
}

s32 txn_substate_dispatch(s8 *state) {
    s8 *screen = D_0062E230;

    switch (state[0]) {
    case 0:
        return func_005BD3A0(screen, state);
    case 1:
        return func_005BD4D0(screen, state);
    case 2:
        return func_005BD590(screen, state);
    case 3:
        return txn_state3_recover_resend(screen, state);
    case 4:
        return confirm_endpoint_picker_cancel(screen, state);
    }
    return -1;
}

void enter_screen_mode(int mode) {
    D_0062E23E[0] = 0;
    D_0062E23F[0] = 0;
    D_0062E240[0] = mode;
    D_0062E230[0] = 6;
    D_0062EB7B[0] = mode;
    D_0062E774[0] = -1;
    D_0062E241[0] = 0;
    D_0062E242[0] = 0;
    SoftKeyboard_exit();
    clear_task_busy_flag((u8 *)D_0062E230);
    if ((u8)mode == 7) {
        D_008B90A6[0] = 1;
        cnLbc_Set_NgServerId();
    } else {
        cnLbc_Init_NgServerId();
    }
}

/* 1, after mask_dictionary_terms on the text, unless it holds only full-width spaces. */
s32 func_005A8E20(char *text) {
    u16 c;
    s32 i;
    s32 found;
    s32 length;

    length = strlen(text);
    found = 0;
    i = 0;
    for (length /= 2; i < length; i++) {
        c = (u16)((u8)text[i * 2] << 8) | (u8)text[i * 2 + 1];
        if (c != 0x8140) {
            found |= 1;
        }
    }
    if (!found) {
        return 0;
    }
    mask_dictionary_terms(text);
    return 1;
}

extern s8 D_0023C1DC;
/* Waits about five seconds, cut short by the confirm button after half a second. */
s32 txn_state3_recover_resend(s8 *screen, s8 *state) {
    switch (state[1]) {
    case 0:
        state[1]++;
        *(s32 *)(state + 0x18) = 0x13C;
        create_predefined_modal_text_callback(-0x65);
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) < 0x11E && input_pressed(0x20) != 0) {
            request_bank12_sound_by_event(1);
            state[0] = 2;
            state[1] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        } else if (*(s32 *)(state + 0x18) < 0) {
            state[0] = 2;
            state[1] = 0;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    }
    return -1;
}

s32 func_005BD4D0(s8 *screen, s8 *state) {
    switch (state[1]) {
    case 0:
        state[1]++;
        *(s16 *)(state + 0x14) = 0;
        *(s16 *)(state + 0x16) = 0x15;
        spawn_menu_widgets_from_table(0x20, 0, (u8 *)state + BY_GAME(6, 7), BY_GAME(D_0023C1DC, *(s8 *)&D_0023C0C0));
        break;
    case 1:
        (*(s16 *)(state + 0x14))++;
        if (*(s16 *)(state + 0x16) == 0) {
            screen[BY_GAME(0x450, 0x454)] = 1;
            if (state[4] == 0) {
                state[0]++;
                state[1] = 0;
            } else {
                state[0] = 3;
                state[1] = 0;
                state[4] = 0;
            }
        } else {
            (*(s16 *)(state + 0x16))--;
        }
        break;
    }
    return -1;
}

extern u8 D_0023C0C0;
extern u8 D_0068BA70[];
extern s16 D_005E9C80[][2];
/* Splits the room list into the rooms of kind 1 and kind 2 (kind 3 counts as both) for the two-column list. */
#ifdef VERSION_F2
void build_menu_node_list();
void register_render_callback();
s32 func_005BD3A0(s8 *screen, s8 *state) {
    state[0]++;
    state[7] = 0;
    state[8] = 0;
    screen[0x454] = 0;
    clear_overlay_callback_pool();
    build_menu_node_list();
    register_render_callback();
    return -1;
}
#else
s32 func_005BD3A0(s8 *screen, s8 *state) {
    s32 count = 0;
    s32 i;
    s32 kind;
    u8 total;

    state[0]++;
    state[6] = 0;
    state[7] = 0;
    screen[0x450] = 0;
    *(s32 *)&D_0023C1DC = 0;
    for (i = 0; i < D_0023C0C0; i++) {
        kind = *(s32 *)(D_0068BA70 + i * 0x104 + 0x100);
        if (kind == 1 || kind == 3) {
            D_006A7CD0[count][0] = 0;
            D_006A7CD0[count][1] = i;
            count++;
        }
    }
    total = D_0023C0C0;
    for (i = 0; i < total; i++) {
        kind = *(s32 *)(D_0068BA70 + i * 0x104 + 0x100);
        if (kind == 2 || kind == 3) {
            D_006A7CD0[count][0] = 1;
            D_006A7CD0[count][1] = i;
            count++;
        }
    }
    *(s32 *)&D_0023C1DC = count;
    clear_overlay_callback_pool();
    build_menu_node_list();
    register_render_callback();
    return -1;
}
#endif

/* Places the cursor beside the player in slot w[2]. */
void func_005BB280(s8 *w) {
    u8 *slot;
    u8 *row;

    switch (w[4]) {
    case 0:
        w[4]++;
    case 1:
        if (D_00630E54[(u8)w[2] * 0x3A8] == 0) {
            w[1] = 0;
        } else {
            w[1] = 1;
            slot = (u8 *)D_0062E230 + (u8)w[2] * 0x3A8;
            row = slot + BY_GAME(0x2C40, 0x2E88);
            if (*(s16 *)(slot + BY_GAME(0x2D0A, 0x2F52)) == 0) {
                *(s16 *)(w + 0x22) = *(s16 *)(row + 0xC8) + BY_GAME(0xB9, 0xCE);
            } else {
                *(s16 *)(w + 0x22) = BY_GAME(0xC1, 0xD6);
            }
        }
        *(s16 *)(w + 0x26) = D_005E9C80[(u8)w[2]][0];
        *(s16 *)(w + 0x28) = D_005E9C80[(u8)w[2]][1];
        break;
    }
}

extern s8 D_0062EBAE[];
void show_join_failure(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2]++;
            *(s32 *)(state + 0x18) = 0x88;
            create_modal_for_tagged_text(0x14, screen + 0x5C8);
        }
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2] = 2;
            request_modal_close_by_id_or_all_marker(0x4C);
        }
        break;
    case 2:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) <= 0) {
            state[2]++;
            D_0062E673[0] = 1;
        }
        break;
    case 3:
        state[0] = 1;
        state[1] = 0;
        state[2] = 0;
        state[6] = 3;
        spawn_menu_widgets_from_table(0x10, 0, state + 6, 4);
        break;
    }
}

extern s16 D_0023C1C4;
extern s16 D_0023C1C8;
extern u8 *D_0023B7F8[2];
extern s16 D_005E9BE0[][2];
/* Sizes and places a scroll bar for D_0023C1C4 entries, six to a page, scrolled to D_0023C1C8. */
void func_005B6670(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = 0x240;
    *(s16 *)(w + 0x28) = 0xEE;
    *(s16 *)(w + 0x22) = BY_GAME(0x66, 0x6A);
    *(u16 *)(w + 0x24) |= 0x200;
    *(s16 *)(w + 0x3C) = 0x10;
    count = D_0023C1C4;
    length = 84.0f * (count < 6 ? 1.0f : 5.0f / count);
    over = count - 5;
    if (over <= 0) {
        step = 0.0f;
    } else {
        step = (84.0f - length) / over;
    }
    *(s16 *)(w + 0x28) = (s16)(step * D_0023C1C8) + 0xEE;
    *(s16 *)(w + 0x3E) = length;
    if (*(s16 *)(w + 0x3E) < 2) {
        *(s16 *)(w + 0x3E) = 2;
    }
}

/* Types a name with the soft keyboard; confirming or cancelling closes it. */
void func_005B7880(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        state[2]++;
        SoftKeyboard_pos_set(76.0f, 0x118);
        SoftKeyboard_set(0, 0, 0x60, (char *)screen + 0xF26);
        break;
    case 1:
        switch ((s8)SoftKeyboard_move(screen + 0xF26, D_0062DCD0.unk0, D_0062DCD0.unk8 | D_0062DCD0.unk10)) {
        case 0:
            break;
        case 1:
        case -1:
            state[1] = 0;
            state[2] = 0;
            D_0062E673[0] = 1;
            SoftKeyboard_exit();
            request_bank12_sound_by_event(1);
            break;
        }
        break;
    }
}

/* Makes the room header's widgets from the list of its kind, which ends with a negative entry. */
void func_005B8CE0(u8 *unused, int kind) {
    u8 *entry = D_0023B7F8[kind];
    u8 *w;

    while (*(s16 *)entry >= 0) {
        w = allocate_first_free_overlay_callback();
        if (w == 0) {
            return;
        }
        w[0] = 1;
        w[1] = 1;
        *(s16 *)(w + 0x22) = *(s16 *)entry;
        *(s32 *)(w + 0xC) = *(s32 *)(entry + 8);
        w[3] = *(s8 *)(entry + 5);
        *(s16 *)(w + 0x26) = D_005E9BE0[*(s16 *)(entry + 2)][0];
        *(s16 *)(w + 0x28) = D_005E9BE0[*(s16 *)(entry + 2)][1];
        entry += 0xC;
    }
    switch (kind) {
    case 0:
        spawn_room_header_widget(0x12);
        break;
    case 1:
        spawn_room_header_widget(9);
        break;
    }
    enable_special_black_overlay_pass();
}

void *memcpy(void *, const void *, int);
s32 func_00543AC0();
void func_005BBD90(void);
void func_005BBEC0(void);
void apiask_37_FirstHenkanToKata();
extern u8 *D_005E9F60[];
extern s16 D_005E9F78[][2];
u8 *alloc_menu_widget_obj();
/* Appends a received chunk to the slot with this name, starting the slot's state by whether more follows. */
void func_005B30A0(u8 *msg) {
    u8 *row = (u8 *)(D_003065F4[0] + BY_GAME(0xD8588, 0xC3048));
    s32 i = 0;
    s32 found = -1;
    u8 *body;
    s32 length;
    u8 *to;

    for (; i < 4; i++, row += 0x820) {
        if (strcmp((char *)row + 4, (char *)msg) == 0) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        body = msg + 8;
        if (*(s32 *)(msg + 0xC) != 0) {
            row[1] = 2;
        } else {
            row[1] = 4;
            row[3] = 1;
        }
        length = *(s32 *)(body + 8);
        *(s32 *)(row + 0x1C) += length;
        to = row + 0x20;
        to += *(s32 *)(row + 0x18);
        *(s32 *)(row + 0x18) += length;
        memcpy(to, body + 0xC, length);
    }
}

void navigate_saved_members(u8 *screen, s8 *state) {
    if (state[5] != 0) {
        func_00543AC0(state + 7, state + 6, (u8)state[5], 7, 0);
        cursor_nav_byte(state + 8, 1, 3);
    }
    if (state[5] != 0 && input_pressed(0x20) != 0) {
        state[1]++;
        state[2] = 0;
        state[0xB] = 1;
        *(s32 *)(state + 0x18) = 8;
        request_bank12_sound_by_event(1);
    } else if (input_pressed(0x10) != 0) {
        request_bank12_sound_by_event(2);
        state[0] = 1;
        state[1] = 0;
        state[2] = 0;
        state[6] = 0;
        clear_overlay_callback_pool();
        func_005B8CE0(screen, 0);
        spawn_menu_widgets_from_table(0x10, 0, state + 6, 4);
    }
}

/* A three-way choice: confirm picks one, cancel jumps to the third. */
void func_005B7750(u8 *screen, s8 *state) {
    switch (state[2]) {
    case 0:
        cursor_nav_byte(state + 6, 2, 3);
        if (input_pressed(0x20) != 0) {
            state[2]++;
            state[0xB] = 1;
            *(s32 *)(state + 0x18) = 8;
            request_bank12_sound_by_event(1);
        } else if (input_pressed(0x10) != 0) {
            if (state[6] != 2) {
                request_bank12_sound_by_event(2);
                state[6] = 2;
            }
        }
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) < 0) {
            switch (state[6]) {
            case 1:
                state[1] = 2;
                state[2] = 0;
                state[3] = 0;
                break;
            case 0:
                state[1] = 3;
                state[2] = 0;
                state[3] = 0;
                break;
            case 2:
                state[1] = 4;
                state[2] = 0;
                state[3] = 0;
                break;
            }
        }
        break;
    }
}

/* The step named by D_0023C1F8: 1 once the sixth has finished. */
s32 func_005BBB90(void) {
    switch (*(s16 *)&D_0023C1F8) {
    case 0:
        func_005BBC90();
        break;
    case 1:
        func_005BBCD0();
        break;
    case 2:
        func_005BBD90();
        break;
    case 3:
        func_005BBE70();
        break;
    case 4:
        func_005BBEC0();
        break;
    case 5:
        func_005BC0B0();
        break;
    case 6:
        func_005BC0C0();
        return 1;
    case 99:
        func_005BC0D0();
        return 0;
    }
    return 0;
}

/* After a kana-to-katakana conversion, steps through the candidates until one reads differently. */
void kata_kouho_set(void) {
    char typed[0x100];
    char converted[0x100];
    s32 i;

    if ((s8)D_0023C050[0x3A] != 0) {
        return;
    }
    strcpy(typed, (char *)D_0023C050 + BY_GAME(0x45C, 0x460));
    apiask_37_FirstHenkanToKata(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
    *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
    strcpy(converted, (char *)D_0023C050 + BY_GAME(0x45C, 0x460));
    if (strcmp((char *)D_0023C050 + BY_GAME(0x45C, 0x460), typed) != 0 && *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) != 0) {
        for (i = 0; i < 256; i++) {
            *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(D_0023C050 + BY_GAME(0x45C, 0x460), D_0023C050 + BY_GAME(0x55C, 0x560));
            if (strcmp((char *)D_0023C050 + BY_GAME(0x45C, 0x460), typed) == 0) {
                break;
            }
            if (*(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) == 0) {
                break;
            }
            if (strcmp((char *)D_0023C050 + BY_GAME(0x45C, 0x460), converted) == 0) {
                *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = 0;
                break;
            }
        }
    }
}

/* Makes screen kind's widgets from its list, which ends with a negative entry. */
void func_005BFC60(s32 unused, s32 kind) {
    u8 *entry;
    u8 *w;
    s32 place;

    clear_overlay_callback_pool();
    for (entry = D_005E9F60[kind]; *(s16 *)entry >= 0; entry += 0xC) {
        w = alloc_menu_widget_obj(entry);
        if (w == 0) {
            return;
        }
        w[2] = kind;
        place = *(s16 *)(entry + 2);
        if ((place & 0x80) == 0) {
            *(s16 *)(w + 0x26) = D_005E9F78[place][0];
            *(s16 *)(w + 0x28) = D_005E9F78[*(s16 *)(entry + 2)][1];
        } else {
            w[0x38] = place & 0x7F;
        }
    }
    if (kind == 0) {
        spawn_room_header_widget(0x16);
    } else {
        spawn_room_header_widget(kind + 0x16);
    }
    enable_special_black_overlay_pass();
}

extern s32 D_0062EB80[];
int sprintf(char *, const char *, ...);
extern char D_005FA5D0[];
extern void **D_005DE2D4[];
extern void **D_005DE2D0[];
extern s16 D_0023B7E8[2][2];
extern s16 D_0023B7F0;
/* Draws the time left, up to 99:59, with its label while more than ten seconds remain and another after. */
void draw_room_time_or_short_time_warning(s8 *w) {
    char text[0x40];
    s32 time;
    s32 minutes;

    switch (w[4]) {
    case 0:
        w[1] = 0;
        w[4]++;
    case 1:
        time = D_0062EB80[0];
        minutes = time / 60;
        if (minutes > 99) {
            minutes = 99;
        }
        sprintf(text, D_005FA5D0, minutes, time % 60);
        ui_draw_set_color(0);
        ui_draw_set_size(0x10);
        if (D_0062EB80[0] > 10) {
            func_00542BF0(0x1E8, 0x20, 1, text);
            func_00542BF0(0x1B8, 0x20, 1, *D_005DE2D4[0]);
        } else if (D_0062EB80[0] <= 10 && D_0062EB80[0] != 0) {
            func_00542BF0(0x1B8, 0x20, 1, *D_005DE2D0[0]);
        }
        break;
    }
}

/* Places a mark beside slot w[2], and for slot 1 sizes its scroll bar, nine entries to a page. */
void func_005B6540(u8 *w) {
    s32 count;
    s32 over;
    f32 length;
    f32 step;

    *(s16 *)(w + 0x26) = D_0023B7E8[w[2]][0];
    *(s16 *)(w + 0x28) = D_0023B7E8[w[2]][1];
    if (w[2] != 0) {
        *(u16 *)(w + 0x24) |= 0x200;
        *(s16 *)(w + 0x3C) = D_0023B7F0;
        count = D_0062EBAA[0];
        length = (s32)(160.0f * (count < 10 ? 1.0f : 9.0f / count));
        over = count - 9;
        if (over <= 0) {
            step = 0.0f;
        } else {
            step = (160.0f - length) / over;
        }
        *(s16 *)(w + 0x28) = (s16)(step * D_0062EBAE[0]) + 0x90;
        *(s16 *)(w + 0x3E) = length;
        if (*(s16 *)(w + 0x3E) < 2) {
            *(s16 *)(w + 0x3E) = 2;
        }
    }
}

/* After a short wait, takes the picked friend's ID and name, or goes on to the next step. */
void apply_saved_member_selection(u8 *screen, s8 *state) {
    (*(s32 *)(state + 0x18))--;
    if (*(s32 *)(state + 0x18) < 0) {
        switch (state[8]) {
        case 0:
            memset(screen + 0xF09, 0, 0x9D);
            strncpy((char *)screen + 0xF0A, (char *)tmp_friend_data + (state[7] + state[6]) * 0x30, 8);
            strncpy((char *)screen + 0xF12, (char *)tmp_friend_data + (state[7] + state[6]) * 0x30 + 8, 0x10);
            state[0] = 1;
            state[1] = 0;
            state[2] = 0;
            state[6] = 0;
            clear_overlay_callback_pool();
            func_005B8CE0(screen, 0);
            spawn_menu_widgets_from_table(0x10, 0, state + 6, 4);
            break;
        case 1:
            state[1] = 3;
            state[2] = 0;
            state[3] = 0;
            break;
        }
    }
}

s32 dispatch_member_lookup_phases(s8 *, s8 *);
s32 CpInetTcpGetStatus(s32, void *);
extern s16 D_0031E834[];
/* Counts the conversion candidates until they come round to the first; for a kana row the count is fixed. */
s32 get_kouho_suu(void) {
    char typed[0x100];
    char second[0x100];
    char converted[0x100];
    char reading[0x100];
    s32 i;
    s32 count;

    if ((s8)D_0023C050[0x3A] != 0) {
        if (D_0023C050[0x21] == 8) {
            count = 0x23;
        } else {
            count = 0x1F;
        }
    } else {
        strcpy(typed, (char *)D_0023C050 + BY_GAME(0x45C, 0x460));
        count = 0;
        *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(converted, reading);
        strcpy(second, converted);
        count++;
        if (strcmp(converted, typed) != 0 && *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) != 0) {
            for (i = 0; i < 256; i++) {
                *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = apiask_21_NextKouho(converted, reading);
                count++;
                if (strcmp(converted, typed) == 0) {
                    break;
                }
                if (*(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) == 0) {
                    break;
                }
                if (strcmp(converted, second) == 0) {
                    count = 1;
                    *(s32 *)(D_0023C050 + BY_GAME(0x150, 0x154)) = 0;
                    break;
                }
            }
        }
    }
    if (count == 0) {
        count = 1;
    }
    return count;
}

void service_member_lookup_modal(u8 *o) {
    s8 *w = (s8 *)o;

    switch (w[0xE]) {
    case 0:
        w[0xE] = 1;
        memset(w + 0x8D0, 0, 0x20);
        dispatch_member_lookup_phases(w, w + 0x8D0);
        break;
    case 1:
    case 2:
        switch (dispatch_member_lookup_phases(w, w + 0x8D0)) {
        case -2:
            w[1] = 0;
            if (w[0] == 4) {
                w[0xE] = 0;
                w[0xF] = 6;
                w[0x10] = 0;
                w[0x11] = 0;
            } else if (w[0] == 0xE) {
                w[0xE] = 3;
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
                w[0x8D6] = 0;
                w[0x8D7] = w[0x448];
                w[0x8D8] = 0;
            } else {
                if (w[0xFA6] != 0) {
                    w[0xE] = 4;
                } else {
                    w[0xE] = 0;
                }
                w[0xF] = 0;
                w[0x10] = 0;
                w[0x11] = 0;
            }
            break;
        case -1:
            break;
        }
        break;
    }
}

/* Waits for the TCP connection to open, stepping back to retry after a pause when it fails or takes too long. */
void func_005BBD90(void) {
    if (--D_0023C1F8.b <= 0) {
        D_0023C1F8.a--;
        D_0023C1F8.b = 0xA;
        CpInetTcpAbort(D_0031E814[0]);
        CpInetTcpDelete(D_0031E814);
    } else if (CpInetTcpGetStatus(D_0031E814[0], D_0031E834) < 0) {
        D_0023C1F8.a--;
        D_0023C1F8.b += 0xA;
        CpInetTcpAbort(D_0031E814[0]);
        CpInetTcpDelete(D_0031E814);
    } else if (D_0031E834[0] == 4) {
        D_0023C1F8.b = 0;
        D_0023C1F8.c = 0;
        D_0023C1F8.a++;
    }
}

extern s8 *D_005DDFD8[];

/* Draws the lines of the kind's caption; a lit one scrolls a shine across it. */
void func_005BAF50(s8 *w) {
    s8 *line;

    switch (w[4]) {
    case 0:
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    case 1:
        line = D_005DDFD8[(u8)w[2]];
        while (1) {
            ui_draw_set_size(line[1]);
            ui_draw_set_color(line[2]);
            func_00542BF0(*(s16 *)(line + 4), *(s16 *)(line + 6), line[3], *(void **)(line + 8));
            if (line[0] != 0) {
                break;
            }
            line += 0xC;
        }
        if (w[3] != 0) {
            *(s16 *)(w + 0x42) = 0;
            *(s16 *)(w + 0x44) = 0x40;
            *(s16 *)(w + 0x46) = 0x40;
            *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
            *(s16 *)(w + 0x40) &= 0x3F;
        }
        break;
    }
}

extern s16 D_005E9760[];
extern s8 D_0062EB06[];
extern char D_005FA1B0[];
extern char D_005FA1D0[];
/* Places the row's cursor for choice D_0062EB06 and scrolls its shine. */
void update_message_browser_marker(s8 *w) {
    if (w[4] == 0) {
        w[4]++;
        if (w[3] != 0) {
            *(u16 *)(w + 0x24) |= 0x400;
            *(s32 *)(w + 0x2C) = 0xFF804000;
            *(s16 *)(w + 0x3A) = 1;
        }
    }
    if (D_0062EBB0[0] == 0) {
        w[1] = 0;
    } else {
        w[1] = 1;
        *(s16 *)(w + 0x22) = 0x69;
        *(s16 *)(w + 0x26) = 0x28;
        *(s16 *)(w + 0x28) = D_005E9760[D_0062EB06[0]];
    }
    if (w[3] != 0) {
        *(u16 *)(w + 0x22) += 1;
        *(s16 *)(w + 0x42) = 0;
        *(s16 *)(w + 0x44) = 0x40;
        *(s16 *)(w + 0x46) = 0x40;
        *(s16 *)(w + 0x40) = *(s16 *)(w + 0x40) - *(s16 *)(w + 0x3A);
        *(s16 *)(w + 0x40) &= 0x3F;
    }
}

/* The caption beside the chosen button. */
#ifdef VERSION_F2
void ui_draw_set_size(s32);
#endif
void func_005A9570(s32 other, u8 kind) {
    f32 y;

    if (other == 0) {
        switch (kind) {
        case 1:
        case 3:
            y = 0x11B;
            break;
        case 5:
            y = 352.0f;
            break;
        default:
            return;
        }
        ui_draw_set_color(4);
#ifdef VERSION_F2
        ui_draw_set_size(0x14);
#endif
        func_00542BF0(0xBE, y, 2, D_005FA1B0);
    } else {
        switch (kind) {
        case 1:
        case 3:
            y = 0x11B;
            break;
        case 5:
            y = 352.0f;
            break;
        default:
            return;
        }
        ui_draw_set_color(4);
#ifdef VERSION_F2
        ui_draw_set_size(0x14);
#endif
        func_00542BF0(0xDC, y, 2, D_005FA1D0);
    }
}

extern u8 D_0068C5F1[];
void reset_net_screens();
void Net_work_init_all();
void Net_fade_kill();
extern u8 D_0068C600[];
void set_yn_font();
s32 run_settings_screens();
extern u8 D_0068C618[];
/* Opens the netcnf library and reads the settings list; -1 on failure, 1 once done. */
s32 func_005982C0(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_fade_kill();
        break;
    case 1:
        D_0068C5F1[0]++;
        set_yn_font(D_0068C600[0]);
        break;
    case 2:
        switch (run_settings_screens()) {
        case 0:
            break;
        case 2:
            D_0068C618[0] = 1;
        case 1:
            D_0068C5F1[0] = 3;
            break;
        case -1:
            D_0068C5F1[0] = 4;
            break;
        }
        break;
    case 3:
        result = 1;
        break;
    case 4:
        result = -1;
        break;
    }
    return result;
}

extern s8 D_0062EB40[];
extern s16 D_0062EB50[];
/* Shows the row's button beside it, lower for the second kind, while the pad hint is up. */
void update_chat_row_markers(s8 *w) {
    if (D_0062EB40[w[3]] == 0) {
        w[1] = 0;
    } else if (func_005432C0() != 0) {
        w[1] = 1;
        *(s16 *)(w + 0x28) = ((u8)w[2] != 0 ? 0x60 : BY_GAME(0x6D, 0x54)) + w[3] * 20;
        *(s16 *)(w + 0x26) = D_0062EB50[w[3]] + 4;
        *(s16 *)(w + 0x22) = D_0062EB40[w[3]] + BY_GAME(0x5F, 0x63);
    } else {
        w[1] = 0;
    }
}

/* Clears a line that starts with a full-width space; keeps any other. */
void text_censor_entry(u8 *text, s32 size) {
    if (text[0] == 0x81 && text[1] == 0x40) {
        memset(text, 0, size);
    } else {
        mask_dictionary_terms((char *)text);
    }
}

void Net_setBGcolor();
extern s8 D_0068C601[];
s32 close_net_screens_when_ready();
extern s32 D_0068C61C[];
s32 net_ready_flag_get();
extern u8 D_0068C5F2[];
extern u8 D_0068C5F3[];
extern u8 D_0068C602[];
extern u8 D_0068C605[];
extern u8 D_0068C5FC[];
extern s32 D_0023C0B0;
extern char D_0068C678[];
extern char D_005F8090[];
void func_005897E0();
void start_frontend_movie();
void request_stream_or_prior_transition(s32, s32, s32);
/* Closes the netcnf screens and, once the network is ready, resets the sequence's state. */
s32 func_00597410(void) {
    s32 result = 0;

    switch (D_0068C5F1[0]) {
    case 0:
        D_0068C5F1[0]++;
        reset_net_screens(0);
        Net_work_init_all();
        Net_setBGcolor(0);
        D_0068C601[0] = 1;
        break;
    case 1:
        if (close_net_screens_when_ready() != 0) {
            D_0068C61C[0] = 0;
            D_0068C5F1[0]++;
        }
        break;
    case 2:
        if (net_ready_flag_get() != 0) {
            D_0068C5F1[0] = 0;
            D_0068C5F2[0] = 0;
            D_0068C5F3[0] = 0;
            D_0068C602[0] = 0;
            D_0068C618[0] = 0;
            D_0068C605[0] = 0;
            D_0068C5FC[0] = 0;
            D_0023C0B0 = 0;
            if (D_0068C678[0] == 0) {
                memset(D_0068C678, 0, 0x80);
                sprintf(D_0068C678, D_005F8090);
            }
            Net_work_init_all();
            Net_setBGcolor(0);
            result = 1;
            func_005897E0();
            start_frontend_movie();
            request_stream_or_prior_transition(0, 0x3B, 0);
        }
        break;
    }
    return result;
}

void ui_sound_play_b(s32, s32);
s32 func_005B6B00();

s32 dispatch_member_lookup_phases(s8 *screen, s8 *state) {
    switch (state[0]) {
    case 0:
        return init_member_lookup_modal((u8 *)screen, state);
    case 1:
        return func_005B6B00(screen, state);
    case 2:
        return dispatch_saved_member_list((u8 *)screen, state);
    case 3:
        return dispatch_member_name_keyboard(screen, state);
    case 4:
        return func_005B7680(screen, state);
    case 5:
        return func_005B7DB0((u8 *)screen, state);
    case 6:
        return func_005B8030(screen, state);
    }
    return -1;
}

/* One step of the room's two-button prompt (w->0xE is its phase, a signed byte): phase 0 sets the prompt up, phase 1
   leaves on confirm or cancel, or on a shoulder button asks for the other action (6 or 7, by `other`). */
void prepare_ctx_state_machine(u8 *w, s32 other) {
    switch (*(s8 *)(w + 0xE)) {
    case 0:
        (*(s8 *)(w + 0xE))++;
        func_005BAD00(w, other);
        break;
    case 1:
        if (input_pressed(0x20) != 0 || input_pressed(0x10) != 0) {
            request_bank12_sound_by_event(2);
            restore_frontend_after_member_modes((s8 *)w);
        } else if (input_pressed(0x400) != 0 || input_pressed(0x800) != 0) {
            request_bank12_sound_by_event(1);
            if (other == 0) {
                txn_set_action_6((u8 *)w);
            } else {
                txn_set_action_7((u8 *)w);
            }
        }
        break;
    }
}

#ifdef NON_MATCHING /* 10 words short: the original leaves the delay slots after the kind tests empty (beqz/beq on kind followed by nop), this compile moves the next instruction into them */
/* Blanks out each listed word found in text with full-width marks, when the word stands at a boundary (text start, end, or next to a listed two-byte pair). */
extern s8 D_00218290[];
extern char *D_00218300[];
char *strstr(const char *, const char *);

void mask_dictionary_terms(char *text) {
    char *word;
    char *hit;
    char *end;
    s32 w;
    s32 len;
    s32 i;
    s32 j;
    s32 kind;
    s32 textLen;

    for (w = 0, word = D_00218300[0]; *word != 0; word = D_00218300[++w]) {
        while ((hit = strstr(text, word)) != 0) {
            kind = 0;
            if (hit == text) {
                kind = 2;
            } else {
                for (i = 0; D_00218290[i] != 0; i += 2) {
                    if (hit[-2] == D_00218290[i] && hit[-1] == D_00218290[i + 1]) {
                        kind = 1;
                        break;
                    }
                }
            }
            if (kind != 0) {
            len = strlen(word);
            textLen = strlen(text);
            if (kind != 2) {
                end = hit + len;
                kind = 0;
                if (end == text + textLen) {
                    kind = 1;
                } else {
                    for (j = 0; D_00218290[j] != 0; j += 2) {
                        if (D_00218290[j] == end[0] && D_00218290[j + 1] == end[1]) {
                            kind = 1;
                            break;
                        }
                    }
                }
            }
            if (kind != 0) {
                for (i = 0; i < len / 2; i++) {
                    hit[0] = 0x81;
                    hit[1] = 0x96;
                    hit += 2;
                }
                continue;
            }
            }
            break;
        }
    }
}
#endif
