/* BOTH GAMES | online > lobby > accounts and records > mail_account_screens.c */
/* NETWK.BIN: the lobby's account and mail folder screens: the account menu and its pages, the built-in web browser and
   the leave question. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"

extern u8 D_008B90AC[];

/* Forgets which accounts have been tried already: clears the list and its count.
   Both games. */
void cnLbc_Init_NgServerId(void) {
    memset(D_008B8F00, 0, 0xC8);
    D_0023C1E0 = 0;
    D_008B90A0[6] = 0;
}

s32 atoi(const char *);

/* Builds the list of up to ten accounts. Kind 0 reads them from the account records with their total, used and
   remaining amounts and sorts them by what is left, most first; kind 1 moves the current account to the front.
   Both games. */
void AccountList_Build(s32 which) {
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

/* Makes the account chosen in the list the current one and returns 1. Returns 0 when its total is zero or, with the
   already-tried check on, when the account has been tried before.
   Both games. */
s32 AccountList_ChooseCurrent(void) {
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

/* Starts the account screens again from their first state.
   Both games. */
void func_005BC9E0(void) {
    memset(D_006A7D60, 0, 0xC);
    D_0062E64A[0] = 7;
}

/* Starts the account screens again at their second state.
   Both games. */
void arm_screen_state1_mode7(void) {
    memset(D_006A7D60, 0, 0xC);
    D_006A7D60[0] = 1;
    D_0062E64A[0] = 7;
}

/* Starts the account web page in its second mode.
   Both games. */
void func_005BCA60(void) {
    AccountPage_Start();
    D_0023BD3C = 2;
}

/* Sets the screen's state to 5 and stores a value for it.
   Both games. */
void set_substate5_with_val(u8 *o, s32 v) {
    o[0] = 5;
    o[1] = 0;
    *(s32 *)(o + 8) = v;
}

void func_005BC990(void);
void AccountList_Build(s32);
s32 AccountList_ChooseCurrent(void);
void arm_screen_state1_mode7(void);
s32 run_account_menu_step(s8 *);

/* First state of the account screens. By why the screen was opened (and what the last account page returned) it builds
   the account list, picks the account, opens the account menu or starts the account web page.
   Both games. */
void func_005BCAB0(u8 *state) {
    u8 why = D_008B90A5[0];

    if (why == 0) {
        func_005BC990();
#ifdef VERSION_F2
        fade_screen_out(0, 1);
#endif
        AccountList_Build(0);
        if (AccountList_ChooseCurrent() == 0) {
            arm_screen_state1_mode7();
        }
    } else if (why == 1 || why == 2) {
        state[0] = 2;
        state[1] = 0;
        clear_overlay_callback_pool();
        memset(gLobbySelection, 0, 0x20);
        run_account_menu_step((s8 *)gLobbySelection);
        func_0034AA60();
        fade_screen_in(0, 0xA);
    } else if (why == 3) {
        if (D_0023C290 == 0) {
            if (D_008B90A6[0] == 0) {
                func_005BC990();
                AccountList_Build(1);
            } else {
                func_005BC990();
                AccountList_Build(0);
                if (AccountList_ChooseCurrent() == 0) {
                    arm_screen_state1_mode7();
                    return;
                }
            }
            fade_screen_out(0, 1);
        } else if (D_0023C290 == 1) {
            AccountPage_Start();
            D_0023BD3C = 1;
            D_0023C290 = 2;
        } else if (D_0023C290 == 2) {
            if (D_008B90A6[0] == 0) {
                func_005BC990();
                AccountList_Build(0);
            } else {
                func_005BC990();
                AccountList_Build(0);
                if (AccountList_ChooseCurrent() == 0) {
                    arm_screen_state1_mode7();
                    return;
                }
            }
            fade_screen_out(0, 1);
        }
    }
}

#ifdef VERSION_F2
extern s32 D_0062E34C[];
#endif

/* Moves the account screens to their next state and starts a wait: 5 minutes of frames in File 1, a stored length in
   File 2.
   Both games. */
void func_005BCE10(s8 *arg0) {
    *arg0 += 1;
#ifdef VERSION_F2
    D_0023C1E4 = D_0062E34C[0];
#else
    D_0023C1E4 = 0x4650;
#endif
}

void func_005BCA60(void);

/* Account screens, state 4: waits until the sound has stopped, then clears the widgets and starts the account web page
   in its second mode.
   Both games. */
void func_005BCF80(s8 *w) {
    switch (w[1]) {
    case 0:
        if (is_fade_idle() != 0) {
            w[1]++;
            func_0034AAE0();
            stop_music();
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

#ifdef VERSION_F2
/* File 2 lists the accounts in order, by their count, rather than through the folder table. */
extern u8 D_0023C0C0;
/* The account folder menu: moves the cursor through the accounts; confirm opens the chosen one when its total is
   not zero, cancel switches to the leave question. Returns 0 once an account is opened, -2 when leaving and -1
   meanwhile. */
/* File 2's folder cursor is the byte after File 1's.
   File 2 only. */
s32 func_005BD590(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    (*(s16 *)(state + 0x14))++;
    switch (m->step) {
    case 0:
        cursor_nav_byte((s8 *)&m->unk7[0], (u8)(D_0023C0C0 - 1), 1);
        if (input_pressed(PAD_OK) != 0) {
            if (atoi(gAccountTexts + (s8)m->unk7[0] * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = 0;
                request_bank12_sound_by_event(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(2);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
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
/* The account folder menu: moves the cursor through the accounts; confirm opens the chosen one when its total is
   not zero, cancel switches to the leave question. Returns 0 once an account is opened, -2 when leaving and -1
   meanwhile.
   File 1 only. */
s32 func_005BD590(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    (*(s16 *)(state + 0x14))++;
    switch (m->step) {
    case 0:
        cursor_nav_byte(&m->cursor, (u8)(*(s32 *)&D_0023C1DC - 1), 1);
        if (input_pressed(PAD_OK) != 0) {
            if (atoi(gAccountTexts + D_006A7CD0[m->cursor][1] * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = D_006A7CD0[m->cursor][0];
                request_bank12_sound_by_event(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(2);
            }
        } else if (input_pressed(PAD_BACK) != 0) {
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

/* Asks yes or no before leaving the account menu: yes leaves (the folder menu then returns -2), no goes back to the
   folder list. Always returns -1.
   Both games. */
s32 confirm_leave_account_menu(s8 *screen, s8 *state) {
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
        if (input_pressed(PAD_OK) != 0) {
            request_bank12_sound_by_event(1);
            m->step++;
            w->unk43F = 1;
            m->wait = 0x10;
        } else if (input_pressed(PAD_BACK) != 0) {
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

/* Makes the account menu's widgets from their table, then the screen header and the black backdrop.
   Both games. */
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

void func_005BDAC0(u8 *);

/* Makes the widget that draws the account page (func_005BDAC0).
   Both games. */
void register_render_callback(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        *(void (**)(u8 *))(t + 0xC) = func_005BDAC0;
    }
}

/* NOT USED BY FILE 2: its own is in online/lobby/accounts_and_records/account_page_f2.c. */
/* Draws the account page of the account chosen in the menu: its text, the account's name centred at the top and its two
   amounts with their labels.
   File 1 only. */
void func_005BDAC0(u8 *w) {
    char buf[0x20];
    char *rec;
    s32 n;
    s8 *sel = (s8 *)gLobbySelection;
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
    draw_lobby_text(0x140 - (s32)(strlen(name) >> 1) * 0x14 / 2, 0x48, 0, name);
    ui_draw_set_color(0);
    ui_draw_set_size(0x10);
    draw_lobby_text(0xE8, 0x88, 0, D_0023B808[D_006A7CD0[sel[6]][0]]);
    draw_lobby_text(0x158, 0xE8, 0, D_005DE2E0[0][0]);
    rec = gAccountTexts + n * 0x21;
    sprintf(buf, D_005FA928, rec + 0x2522, D_005DE1DC[0][0]);
    draw_lobby_text(0x198, 0xF8, 0, buf);
    draw_lobby_text(0x168, 0xC0, 0, D_005DE2E4[0][0]);
    sprintf(buf, D_005FA928, rec + 0x266C, D_005DE1DC[0][0]);
    draw_lobby_text(0x198, 0xD0, 0, buf);
}

/* Starts the account web page: sets the account screens to the page state and clears the page's steps.
   Both games. */
void AccountPage_Start(void) {
    D_0062E64A[0] = 6;
    memset(D_006A7D50, 0, 0xC);
}

void FlushCache(s32);
void Browser_SetWorkArea();
void Browser_Start(u8 mode);
s32 Browser_RunFrame(void);
void close_browser_and_restore_font(void);
void set_active_font_render_flag(s32);
/* Ends the transfer: File 2 has one routine of its own (screen_gfx_reset) where File 1 makes two calls. */
#ifdef VERSION_F2
void screen_gfx_reset(void);
void LobbyPage_RequestReload(void);
extern u8 D_0062E237[];
#define NET_END_TRANSFER() screen_gfx_reset()
#else
#define NET_END_TRANSFER() do { close_browser_and_restore_font(); set_active_font_render_flag(1); } while (0)
#endif

/* Runs the account web page: starts the built-in web browser on the address of the account (the page for mode 1 or
   mode 2), runs it each frame and, when it ends, moves on or hands over to func_005BC1B0. A page that fails is retried
   with a default address.
   Both games. */
void AccountPage_Run(void) {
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
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            strcpy(D_0068C4A0, D_008B5BCC);
            gBrowserTopMode = 0;
            Browser_Start(0);
            break;
        case 2:
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            gBrowserTopMode = 1;
            strcpy(D_0068C4A0, D_008B5CCD);
            Browser_Start(0);
            break;
        default:
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            D_0023BD3C = 0;
            gBrowserTopMode = 0;
            strcpy(D_0068C4A0, D_005FA930);
            Browser_Start(0);
            break;
        }
        break;
    case 2:
        switch (Browser_RunFrame()) {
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
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(D_0068C4A0, 0, 0x100);
        strcpy(D_0068C4A0, D_005FA930);
        gBrowserTopMode = 0;
        Browser_Start(0);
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

void func_005BCAB0(u8 *state);
void MailScreen_NextAccount(u8 *state);
void func_005BCE10(s8 *state);
void func_005BCE30(u8 *state);
void func_005BCF80(s8 *state);
void func_005BD010(u8 *state);

/* Runs one frame of the account screens by their state, then runs the widgets.
   Both games. */
void run_account_screens_frame(void) {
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

s32 func_005BD3A0(s8 *screen, s8 *state);
s32 func_005BD4D0(s8 *screen, s8 *state);
s32 func_005BD590(s8 *screen, s8 *state);
s32 wait_for_account_notice(s8 *screen, s8 *state);
s32 confirm_leave_account_menu(s8 *screen, s8 *state);

/* Runs the account menu's current step: 0 lists the accounts, 1 builds the menu, 2 the folder menu, 3 the wait and 4
   the leave question; -1 when there is no step.
   Both games. */
s32 run_account_menu_step(s8 *state) {
    s8 *screen = gNetFront;

    switch (state[0]) {
    case 0:
        return func_005BD3A0(screen, state);
    case 1:
        return func_005BD4D0(screen, state);
    case 2:
        return func_005BD590(screen, state);
    case 3:
        return wait_for_account_notice(screen, state);
    case 4:
        return confirm_leave_account_menu(screen, state);
    }
    return -1;
}

void create_predefined_modal_text_callback();

/* Waits about five seconds, cut short by the confirm button after half a second.
   Both games. */
s32 wait_for_account_notice(s8 *screen, s8 *state) {
    switch (state[1]) {
    case 0:
        state[1]++;
        *(s32 *)(state + 0x18) = 0x13C;
        create_predefined_modal_text_callback(-0x65);
        break;
    case 1:
        (*(s32 *)(state + 0x18))--;
        if (*(s32 *)(state + 0x18) < 0x11E && input_pressed(PAD_OK) != 0) {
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

/* Account menu, step 1: builds the menu's widgets and, after 21 frames, moves on (to the wait step when asked).
   Both games. */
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

void build_menu_node_list(void);
void register_render_callback(void);

#ifdef VERSION_F2
void build_menu_node_list();
void register_render_callback();
/* Starts the account menu: lists the accounts of the first kind (1 or 3) and then those of the second kind (2 or 3) for
   the two-column menu, then builds the menu's widgets. File 2 skips the listing.
   File 2 only. */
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
/* Starts the account menu: lists the accounts of the first kind (1 or 3) and then those of the second kind (2 or 3) for
   the two-column menu, then builds the menu's widgets. File 2 skips the listing.
   File 1 only. */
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
