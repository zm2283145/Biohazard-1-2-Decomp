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
#include "netwk_message_boxes.h"
#include "netwk_ext_decls.h"
#include "lobby_talking_to_the_server_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "mail_account_screens_decls.h"
#include "capcom/browser.h"

#ifdef VERSION_F2
void set_area_marker_colour();
#else
extern u8 D_005FA968[];
void switch_account_marker();
#endif

#ifdef VERSION_F2
NetNodeDef D_005E9C90[4] = {
    { 5, { 0, 0, 0, 0, 0, 0 }, NULL },
    { 30, { 0, 0, 0, 0, 0, 0 }, NULL },
    { 51, { 0, 0, 0, 0, 0, 0 }, (void (*)(void))set_area_marker_colour },
    { -1, { 0, 0, 0, 0, 0, 0 }, NULL },
};

char f2_D_005F9240[32] = "\201\233\203{\203^\203\223\202\360\211\237\202\265\202\304\211\272\202\263"
    "\202\242";
#else
char **D_005DE2E0[4] = {
    (char **)0x23b540, (char **)0x23b544, (char **)0x23b548, (char **)0x23b54c,
};

NetNodeDef D_005E9C90[5] = {
    { 5, { 0, 0, 0, 0, 0, 0 }, NULL },
    { 30, { 0, 0, 0, 0, 0, 0 }, (void (*)(void))switch_account_marker },
    { -1, { 0, 0, 0, 0, 0, 0 }, NULL },
    { 0, { 0, 0, 0x60, 0xA9, 0x5F, 0 }, (void (*)(void))D_005FA968 },
    { -22160, { 0x5F, 0, 0, 0, 0, 0 }, NULL },
};

char D_005FA8A0[32] = "\201\233\203{\203^\203\223\202\360\211\237\202\265\202\304\211\272\202\263\202\242";

char D_005FA930[48] = "https://www01.kddi-mmbb.jp/00000002/CRS-top.jsp";

u32 D_005FA960[4] = {
    0x0000F182U, 0x00000000U, 0x00009383U, 0x00000000U,
};

u8 D_005FA970[4] = {
    221, 0, 0, 0,
};
#endif

#ifndef VERSION_F2
u32 D_005FA8F0[16] = {
    0x69835683U, 0x49838A83U, 0x5B818283U, 0x54836883U, 0x6F835B81U, 0x00005B81U, 0x00000000U, 0x00000000U,
    0x8A837483U, 0x82835B81U, 0x68835B81U, 0x5B815483U, 0x5B816F83U, 0x00000000U, 0x73257325U, 0x00000000U,
};
#endif

/* Forgets which accounts have been tried already: clears the list and its count.
   File 1 JP/US + File 2 only.
   Both games. */
void cnLbc_Init_NgServerId(void) {
    memset(D_008B8F00, 0, 0xC8);
    D_0023C1E0 = 0;
    gLobbyRecord[6] = 0;
}

/* Builds the list of up to ten accounts. Kind 0 reads them from the account records with their total, used and
   remaining amounts and sorts them by what is left, most first; kind 1 moves the current account to the front.
   File 1 JP/US + File 2 only.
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
        for (row = 0; row < gAccountCount; row++) {
            total[row] = atoi(gAccountTexts + row * 0x21 + 0x266C);
            used[row] = atoi(gAccountTexts + row * 0x21 + 0x2522);
            left[row] = total[row] - used[row];
            if (left[row] < 0) {
                left[row] = 0;
            }
        }
        if (gAccountCount == 1) {
            memcpy(D_008B8FD0, gAccountList, 0xC);
            D_008B8FD0[0].unk10 = total[0];
            D_008B8FD0[0].unkE = used[0];
            D_008B8FD0[0].unk12 = left[0];
        } else {
            for (i = 0; i < gAccountCount; i++) {
                dst = &D_008B8FD0[i];
                memcpy(dst, gAccountList + i * 0x104, 0xC);
                dst->unk10 = total[i];
                dst->unkE = used[i];
                dst->unk12 = left[i];
            }
            for (i = 0; i < gAccountCount - 1; i++) {
                u16 *k;
                NetAccount *a;

                for (j = i + 1, a = &D_008B8FD0[i], k = &a->unk12; j < gAccountCount; j++) {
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
        for (i = 0; i < gAccountCount; i++) {
            cur = &D_008B8FD0[i];
            if (strncmp((char *)D_008B8EE0, cur->name, 0xC) == 0) {
                memcpy(buf, cur, sizeof(NetAccount));
                n = 1;
                break;
            }
        }
        for (i = 0; i < gAccountCount; i++) {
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
   File 1 JP/US + File 2 only.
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
        memcpy(D_008B90AC, gAccountList + D_008B90A4[0] * 0x104 + 0xD, 0x40);
        return 1;
    }
    return 0;
}

#ifdef VERSION_F1_US
extern char *D_us_00610A90[];
void clear_frame_callbacks(void);
void register_unique_render_callback_up(void *);
void draw_overlay_pool_and_avatars(void);
#endif
/* Starts the account screens again from their first state.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountScreens_Restart(void) {
    memset(gAccountScreensState, 0, 0xC);
    gLobbyScreen[0] = 7;
#ifdef VERSION_F1_US
    gAccountCount = 2;
    *(s32 *)(gAccountList + 0x100) = 1;
    sprintf(gAccountTexts + 0x2522, "0");
    sprintf(gAccountTexts + 0x266C, "999");
    sprintf((char *)gAccountList + 0xD, "DOWN TOWN");
    sprintf(gAccountTexts + 0x100D, "%s", D_us_00610A90[0]);
    sprintf(gAccountTexts + 0x1A17, "%s", D_us_00610A90[1]);
    *(s32 *)(gAccountList + 0x204) = 2;
    sprintf(gAccountTexts + 0x21 + 0x2522, "0");
    sprintf(gAccountTexts + 0x21 + 0x266C, "999");
    sprintf((char *)gAccountList + 0x104 + 0xD, "UP TOWN");
    sprintf(gAccountTexts + 0x101 + 0x100D, "%s", D_us_00610A90[1]);
    sprintf(gAccountTexts + 0x101 + 0x1A17, "%s", D_us_00610A90[1]);
    clear_frame_callbacks();
    register_unique_render_callback_up(draw_overlay_pool_and_avatars);
#endif
}

/* Starts the account screens again at their second state.
   File 1 JP/US + File 2 only.
   Both games. */
void arm_screen_state1_mode7(void) {
    memset(gAccountScreensState, 0, 0xC);
    gAccountScreensState[0] = 1;
    gLobbyScreen[0] = 7;
}

/* Starts the account web page in its second mode.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountPage_StartSecondMode(void) {
    AccountPage_Start();
    gBrowserKeepAccount = 2;
}

/* Sets the screen's state to 5 and stores a value for it.
   match: static. The compiler knows which registers a static function of the same file changes, and its callers
   (MailScreen_NextAccount, AccountScreens_RunMenu) keep v0 free around the call only then.
   File 1 JP/US + File 2 only.
   Both games. */
static void set_substate5_with_val(u8 *o, s32 v) {
    o[0] = 5;
    o[1] = 0;
    *(s32 *)(o + 8) = v;
}

void AccountList_Build(s32);
s32 AccountList_ChooseCurrent(void);
void arm_screen_state1_mode7(void);
s32 run_account_menu_step(s8 *);

/* First state of the account screens. By why the screen was opened (and what the last account page returned) it builds
   the account list, picks the account, opens the account menu or starts the account web page.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountScreens_FirstState(u8 *state) {
    u8 why = gLobbyEntryKind[0];

    if (why == 0) {
        Lobby_StartOver();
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
        Movie_PlaySmallLoop();
        fade_screen_in(0, 0xA);
    } else if (why == 3) {
        if (D_0023C290 == 0) {
            if (D_008B90A6[0] == 0) {
                Lobby_StartOver();
                AccountList_Build(1);
            } else {
                Lobby_StartOver();
                AccountList_Build(0);
                if (AccountList_ChooseCurrent() == 0) {
                    arm_screen_state1_mode7();
                    return;
                }
            }
            fade_screen_out(0, 1);
        } else if (D_0023C290 == 1) {
            AccountPage_Start();
            gBrowserKeepAccount = 1;
            D_0023C290 = 2;
        } else if (D_0023C290 == 2) {
            if (D_008B90A6[0] == 0) {
                Lobby_StartOver();
                AccountList_Build(0);
            } else {
                Lobby_StartOver();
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

/* Moves the mail screen on to the next stored account, by why the screen opened: tries the next account, opens the
   account menu when there is a choice, or ends the screen when none is left.
   File 1 JP/US + File 2 only.
   Both games. */
void MailScreen_NextAccount(s8 *state) {
    u8 why = gLobbyEntryKind[0];

    if (why == 0) {
        D_008B90A4[0]++;
        if (D_008B90A4[0] < gAccountCount) {
            if (AccountList_ChooseCurrent() == 0) {
                arm_screen_state1_mode7();
                return;
            }
            Lobby_StartOver();
        } else {
            set_substate5_with_val((u8 *)state, 2);
        }
    } else if (why == 1 || why == 2) {
        if (gAccountCount == 1) {
            set_substate5_with_val((u8 *)state, 2);
        } else {
            state[0]++;
            clear_overlay_callback_pool();
            memset(gLobbySelection, 0, 0x20);
            D_0062EB04[0] = 1;
            run_account_menu_step((s8 *)gLobbySelection);
            Movie_PlaySmallLoop();
            fade_screen_in(0, 0xA);
        }
    } else if (why == 3) {
        if (D_0023C290 == 1 || D_0023C290 == 2) {
            D_0023C290 = 0;
        } else {
            D_008B90A4[0]++;
        }
        if (D_008B90A4[0] < gAccountCount) {
            if (AccountList_ChooseCurrent() == 0) {
                arm_screen_state1_mode7();
                return;
            }
            Lobby_StartOver();
        } else {
            set_substate5_with_val((u8 *)state, 2);
        }
    }
}

/* Moves the account screens to their next state and starts a wait: 5 minutes of frames in File 1, a stored length in
   File 2.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountScreens_NextAndWait(s8 *arg0) {
    *arg0 += 1;
#ifdef VERSION_F2
    D_0023C1E4 = D_0062E34C[0];
#else
    D_0023C1E4 = 0x4650;
#endif
}

#define ACCOUNT_IDLE_FRAMES 18000   /* File 1: 10 minutes at 30 a second; any pad input starts the count again */
#define ACCOUNT_IDLE_COUNTED BY_GAME(1, D_0062E348[0] != 0)  /* File 2 counts only while this is set */
#define ACCOUNT_ENTRY_SIZE 0x104    /* one entry of the list at gAccountList */
#define ACCOUNT_NAME_SIZE 20        /* the entry's name, copied to D_008B8EE0 */
#define ACCOUNT_TEXT_SIZE 64        /* the entry's text, which starts 13 bytes in, copied to D_008B90AC */

/* Account screens, state 3: runs the account menu. Sends the screen to state 5 with reason 0 when the network reports
   a problem, and with reason 1 when the idle count runs out (any pad input starts it again; File 2 takes its length
   from D_0062E34C and counts only while D_0062E348 is set). A pick copies that account's name and text out, starts
   the lobby over (Lobby_StartOver) and fades out; result -2 goes on to state 4.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountScreens_RunMenu(s8 *state) {
    s32 r;
    char *e;

    if (CpInetGetStatus() != 0) {
        set_substate5_with_val((u8 *)state, 0);
        return;
    }
    if (gNetPad.unk0 != 0 || D_0062DCE8[0] != 0) {
        D_0023C1E4 = BY_GAME(ACCOUNT_IDLE_FRAMES, D_0062E34C[0]);
    }
    if (ACCOUNT_IDLE_COUNTED && --D_0023C1E4 < 0) {
        set_substate5_with_val((u8 *)state, 1);
        return;
    }
    r = run_account_menu_step((s8 *)gLobbySelection);
    switch (r) {
    case 0:
#ifdef VERSION_F2
        e = (char *)gAccountList + D_0062EB06[0] * ACCOUNT_ENTRY_SIZE;
#else
        e = (char *)gAccountList + D_006A7CD0[gLobbySelection[0].unk6][1] * ACCOUNT_ENTRY_SIZE;
#endif
        memcpy(D_008B8EE0, e, ACCOUNT_NAME_SIZE);
        memcpy(D_008B90AC, e + 13, ACCOUNT_TEXT_SIZE);
        Lobby_StartOver();
        fade_screen_out(0, 1);
        break;
    case -1:
        break;
    case -2:
        state[0]++;
        state[1] = 0;
        fade_screen_out(0, 10);
        break;
    }
}

void AccountPage_StartSecondMode(void);

#ifdef VERSION_F1_US
void UsLobby_Disconnect(void);
s32 UsLobby_DisconnectStep(void);
#endif
/* Account screens, state 4: waits until the sound has stopped, then clears the widgets and starts the account web page
   in its second mode.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountScreens_OpenPage(s8 *w) {
    switch (w[1]) {
    case 0:
        if (is_fade_idle() != 0) {
            w[1]++;
            Movie_EndAndLoadFont();
            stop_music();
        }
        break;
    case 1:
#ifndef VERSION_F2
        FrontEnd_ClearFade();
#endif
        clear_overlay_callback_pool();
#ifdef VERSION_F1_US
        UsLobby_Disconnect();
        w[1]++;
        break;
    case 2:
        if (UsLobby_DisconnectStep() == 1) {
            w[1]++;
        }
        break;
    case 3:
        gBrowserKeepAccount = 0;
        InetDisconnect_Start();
        break;
#else
        AccountPage_StartSecondMode();
        break;
#endif
    }
}

/* Account screens, state 5: leaves them for a reason (set_substate5_with_val: 0 the connection failed, 1 the idle
   count ran out). Fades out; for any reason but 0 it first shows the support page in the browser; then disconnects,
   shows the reason's message until the confirm button, and goes back to the front end.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountScreens_Leave(AccountScreensWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        fade_screen_out(0, 0xA);
        break;
    case 1:
        if (is_fade_idle() != 0) {
            if (w->reason != 0) {
                w->step++;
            } else {
                w->step = 7;
            }
            Movie_EndAndLoadFont();
            stop_music();
        }
        break;
    case 2:
        w->step++;
        break;
    case 3:
        w->step++;
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(gBrowserStartUrl, 0, 0x100);
        gBrowserKeepAccount = 2;
        gBrowserTopMode = 1;
        strcpy(gBrowserStartUrl, D_008B5CCD);
        Browser_Start(0);
        break;
    case 4:
        if (Browser_RunFrame() != 0) {
#ifdef VERSION_F2
            Screen_GfxReset();
#else
            close_browser_and_restore_font();
            set_active_font_render_flag(1);
#endif
            w->step++;
        }
        break;
    case 5:
        FrontEnd_ClearFade();
        w->step++;
        clear_overlay_callback_pool();
        break;
    case 6:
        w->step++;
#ifndef VERSION_F2
        InetDisconnect_ClearState();
#endif
        break;
    case 7:
#ifdef VERSION_F2
        w->step++;
#else
        if (InetDisconnect_Poll() != 0) {
            w->step++;
        }
#endif
        break;
    case 8:
        w->step++;
        w->wait = 0x10;
        Movie_PlaySmallLoop();
        fade_screen_in(0, 0xA);
        if (w->reason == 0) {
            create_predefined_modal_text_callback(0x11);
        } else if (w->reason == 1) {
            create_predefined_modal_text_callback(0x2A);
        } else {
            create_predefined_modal_text_callback(0x50);
        }
        break;
    case 9:
        if (is_fade_idle() != 0 && --w->wait < 0) {
            w->step++;
        }
        break;
    case 10:
        if (input_pressed(PAD_OK) != 0) {
            fade_screen_out(0, 0xA);
            w->step++;
        } else {
            ui_draw_set_color(4);
            draw_lobby_text(0xD2, 0x11B, 2, BY_GAME(D_005FA8A0, f2_D_005F9240));
        }
        break;
    case 11:
        if (is_fade_idle() != 0) {
            D_0023C1E8 = 0;
            clear_overlay_callback_pool();
            Movie_EndAndLoadFont();
            stop_music();
#ifdef VERSION_F2
            LobbyPage_RequestReload();
#else
            gBrowserKeepAccount = 0;
            clr_move_work();
#endif
        }
        return; /* match: ending the last case with return, not break, is what makes the compiler keep the dead copy
                   of each else branch's first instruction (four places) */
    }
}

#ifdef VERSION_F2
/* File 2 lists the accounts in order, by their count, rather than through the folder table. */
/* The account folder menu: moves the cursor through the accounts; confirm opens the chosen one when its total is
   not zero, cancel switches to the leave question. Returns 0 once an account is opened, -2 when leaving and -1
   meanwhile. */
/* The account folder menu: moves the cursor through the accounts; confirm opens the chosen one when its total is
   not zero, cancel switches to the leave question. Returns 0 once an account is opened, -2 when leaving and -1
   meanwhile. File 2's cursor is the byte after File 1's, and it keeps no account order table.
   File 2 only. */
s32 AccountFolder_RunMenu(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    (*(s16 *)(state + 0x14))++;
    switch (m->step) {
    case 0:
        cursor_nav_byte((s8 *)&m->unk7[0], (u8)(gAccountCount - 1), 1);
        if (input_pressed(PAD_OK) != 0) {
#if defined(NETFRONT_REGIONAL)
            /* the US and PAL discs take any row */
            m->step++;
            D_008B90A3[0] = 0;
            request_bank12_sound_by_event(1);
            w->unk450 = 0;
            m->wait = 8;
#else
            if (atoi(gAccountTexts + (s8)m->unk7[0] * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = 0;
                request_bank12_sound_by_event(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(2);
            }
#endif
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
   File 1 JP/US only.
   File 1 only. */
s32 AccountFolder_RunMenu(s8 *screen, s8 *state) {
    NetFrontWork *w = (NetFrontWork *)screen;
    NetFriendMenu *m = (NetFriendMenu *)state;

    (*(s16 *)(state + 0x14))++;
    switch (m->step) {
    case 0:
        cursor_nav_byte(&m->cursor, (u8)(*(s32 *)&D_0023C1DC - 1), 1);
        if (input_pressed(PAD_OK) != 0) {
#ifdef VERSION_F1_US
            m->step++;
            D_008B90A3[0] = D_006A7CD0[m->cursor][0];
            request_bank12_sound_by_event(1);
            w->unk450 = 0;
            m->wait = 8;
#else
            if (atoi(gAccountTexts + D_006A7CD0[m->cursor][1] * 0x21 + 0x266C) != 0) {
                m->step++;
                D_008B90A3[0] = D_006A7CD0[m->cursor][0];
                request_bank12_sound_by_event(1);
                w->unk450 = 0;
                m->wait = 8;
            } else {
                request_bank12_sound_by_event(2);
            }
#endif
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
        ((NetWidget *)t)->pic = d->id;
        *(void (**)(void))(t + 0xC) = d->fn;
    }
    spawn_room_header_widget(0x1F);
    enable_special_black_overlay_pass();
}

void AccountPage_Draw(u8 *);

/* Makes the widget that draws the account page (AccountPage_Draw).
   File 1 JP/US + File 2 only.
   Both games. */
void register_render_callback(void) {
    u8 *t = allocate_first_free_overlay_callback();

    if (t != NULL) {
        t[0] = 1;
        t[1] = 0;
        *(void (**)(u8 *))(t + 0xC) = AccountPage_Draw;
    }
}

/* NOT USED BY FILE 2: its own is in online/lobby/accounts_and_records/account_page_f2.c. */
/* Draws the account page of the account chosen in the menu: its text, the account's name centred at the top and its two
   amounts with their labels.
   File 1 JP/US only.
   File 1 only. */
void AccountPage_Draw(u8 *w) {
    char buf[32];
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
    name = (char *)gAccountList + n * 0x104 + 0xD;
#ifdef VERSION_F1_US
    draw_lobby_text(0x140 - (s32)(strlen(name) * 0xA) / 2, 0x48, 0, name);
    ui_draw_set_color(0);
    ui_draw_set_size(0x14);
    {
        s32 x = 0x140 - (s32)(strlen(D_0023B808[D_006A7CD0[sel[6]][0]]) * 0xA) / 2;
        draw_lobby_text(x, 0x88, 0, D_0023B808[D_006A7CD0[sel[6]][0]]);
    }
#else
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
#endif
}

/* Starts the account web page: sets the account screens to the page state and clears the page's steps.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountPage_Start(void) {
    gLobbyScreen[0] = 6;
    memset(D_006A7D50, 0, 0xC);
}

/* Ends the transfer: File 2 has one routine of its own (Screen_GfxReset) where File 1 makes two calls. */
#if defined(VERSION_F2) || defined(VERSION_F1_US)
#define NET_END_TRANSFER() Screen_GfxReset()
#else
#define NET_END_TRANSFER() do { close_browser_and_restore_font(); set_active_font_render_flag(1); } while (0)
#endif

/* Runs the account web page: starts the built-in web browser on the address of the account (the page for mode 1 or
   mode 2), runs it each frame and, when it ends, moves on or hands over to InetDisconnect_Start. A page that fails
   is retried with a default address.
   File 1 JP/US + File 2 only.
   Both games. */
void AccountPage_Run(void) {
    s8 *step = (s8 *)D_006A7D50;

    switch (((s8 *)D_006A7D50)[0]) {
    case 0:
        (*step)++;
        clear_overlay_callback_pool();
        Movie_EndAndLoadFont();
        FrontEnd_ClearFade();
#ifdef VERSION_F2
        D_0062E237[0] = 0;
#endif
        break;
    case 1:
        (*step)++;
        FlushCache(0);
        memset(gBrowserStartUrl, 0, 0x100);
        switch (*(u8 *)&gBrowserKeepAccount) {
        case 1:
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            strcpy(gBrowserStartUrl, D_008B5BCC);
            gBrowserTopMode = 0;
            Browser_Start(0);
            break;
        case 2:
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            gBrowserTopMode = 1;
            strcpy(gBrowserStartUrl, D_008B5CCD);
            Browser_Start(0);
            break;
        default:
            Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
            gBrowserKeepAccount = 0;
            gBrowserTopMode = 0;
            strcpy(gBrowserStartUrl, D_005FA930);
            Browser_Start(0);
            break;
        }
        break;
    case 2:
        switch (Browser_RunFrame()) {
        case 0:
            break;
        case 1:
            if (*(u8 *)&gBrowserKeepAccount == 2 || (*(u8 *)&gBrowserKeepAccount != 2 && gBrowserState->page == 0)) {
                NET_END_TRANSFER();
                gBrowserKeepAccount = 0;
                InetDisconnect_Start();
            } else {
                (*step)++;
                gBrowserKeepAccount = 1;
            }
            break;
        case 2:
            NET_END_TRANSFER();
            gBrowserKeepAccount = 0;
            *step = 0x63;
            break;
        case -1:
            NET_END_TRANSFER();
            gBrowserKeepAccount = 0;
            D_0023C1E8 = -0x7B;
            InetDisconnect_Start();
            break;
#ifdef VERSION_F2
        case -0x64:
            Screen_GfxReset();
            LobbyPage_RequestReload();
            break;
#endif
        }
        break;
    case 0x63:
        *step = 2;
        Browser_SetWorkArea(gOptionsWorkMemory[0] + 0x2FF000);
        memset(gBrowserStartUrl, 0, 0x100);
        strcpy(gBrowserStartUrl, D_005FA930);
        gBrowserTopMode = 0;
        Browser_Start(0);
        break;
    case 3:
        (*step)++;
        NET_END_TRANSFER();
        break;
    case 4:
        FrontEnd_ClearFade();
        *step = 5;
        break;
    case 5:
        *step = 6;
        break;
    case 6:
        AccountScreens_Restart();
        Movie_PlaySmallLoop();
#ifdef VERSION_F2
        D_0062E237[0] = 1;
#endif
        break;
    }
}

void AccountScreens_FirstState(u8 *state);
void MailScreen_NextAccount(s8 *state);
void AccountScreens_NextAndWait(s8 *state);
void AccountScreens_RunMenu(s8 *state);
void AccountScreens_OpenPage(s8 *state);

/* Runs one frame of the account screens by their state, then runs the widgets.
   File 1 JP/US + File 2 only.
   Both games. */
void run_account_screens_frame(void) {
    u8 *s;

    s = gAccountScreensState;
    switch ((s8)s[0]) {
    case 0:
        AccountScreens_FirstState(s);
        break;
    case 1:
        MailScreen_NextAccount((s8 *)s);
        break;
    case 2:
        AccountScreens_NextAndWait((s8 *)s);
        break;
    case 3:
        AccountScreens_RunMenu((s8 *)s);
        break;
    case 4:
        AccountScreens_OpenPage((s8 *)s);
        break;
    case 5:
        AccountScreens_Leave((AccountScreensWork *)s);
        break;
    }
    invoke_overlay_callbacks();
}

s32 AccountMenu_Start(s8 *screen, s8 *state);
s32 AccountMenu_BuildStep(s8 *screen, s8 *state);
s32 AccountFolder_RunMenu(s8 *screen, s8 *state);
s32 wait_for_account_notice(s8 *screen, s8 *state);
s32 confirm_leave_account_menu(s8 *screen, s8 *state);

/* Runs the account menu's current step: 0 lists the accounts, 1 builds the menu, 2 the folder menu, 3 the wait and 4
   the leave question; -1 when there is no step.
   File 1 JP/US + File 2 only.
   Both games. */
s32 run_account_menu_step(s8 *state) {
    s8 *screen = gNetFront;

    switch (state[0]) {
    case 0:
        return AccountMenu_Start(screen, state);
    case 1:
        return AccountMenu_BuildStep(screen, state);
    case 2:
        return AccountFolder_RunMenu(screen, state);
    case 3:
        return wait_for_account_notice(screen, state);
    case 4:
        return confirm_leave_account_menu(screen, state);
    }
    return -1;
}


/* Waits about five seconds, cut short by the confirm button after half a second.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
s32 AccountMenu_BuildStep(s8 *screen, s8 *state) {
    switch (state[1]) {
    case 0:
        state[1]++;
        *(s16 *)(state + 0x14) = 0;
        *(s16 *)(state + 0x16) = 0x15;
        spawn_menu_widgets_from_table(0x20, 0, (u8 *)state + BY_GAME(6, 7), BY_GAME(D_0023C1DC, *(s8 *)&gAccountCount));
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
s32 AccountMenu_Start(s8 *screen, s8 *state) {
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
   File 1 JP/US only.
   File 1 only. */
s32 AccountMenu_Start(s8 *screen, s8 *state) {
    s32 count = 0;
    s32 i;
    s32 kind;
    u8 total;

    state[0]++;
    state[6] = 0;
    state[7] = 0;
    screen[0x450] = 0;
    *(s32 *)&D_0023C1DC = 0;
    for (i = 0; i < gAccountCount; i++) {
        kind = *(s32 *)(gAccountList + i * 0x104 + 0x100);
        if (kind == 1 || kind == 3) {
            D_006A7CD0[count][0] = 0;
            D_006A7CD0[count][1] = i;
            count++;
        }
    }
    total = gAccountCount;
    for (i = 0; i < total; i++) {
        kind = *(s32 *)(gAccountList + i * 0x104 + 0x100);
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
