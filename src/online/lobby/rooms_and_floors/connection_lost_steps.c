/* BOTH GAMES | online > lobby > rooms and floors > connection_lost_steps.c */
/* NETWK.BIN: the steps shown when the connection ends: the message, the leave sequence and the way back to the front
   end. */
#include "common.h"
#include "menu_ver.h"
#include "capcom/types_4.h"
#include "capcom/sk_g.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "netwk_ext_decls.h"
#ifdef VERSION_F1_US
void AccountScreens_Restart(void);
#endif

void create_predefined_modal_text_callback();

char D_005FA1B0[32] = {"\211\361\220\374\220\330\222\146\202\314\217\200\224\365\202\360\202\265\202\304"
                       "\202\242\202\334\202\267"};

char D_005FA1D0[32] = "\211\361\220\374\202\360\220\330\222\146\202\265\202\304\202\242\202\334\202\267";

/* Shows the message for why the connection ended: kinds 1, 3, 4 and 6 show their own text, 5 and 7 the server's
   message, 0 and 2 none.
   Both games. */
void show_connection_ended_message(s8 kind) {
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
#ifdef VERSION_F1_US    /* US File 1 has one more kind that shows the server's text */
    case 8:
#endif
        create_modal_for_tagged_text(0, (s32)gNetFrontServerMessage);
        break;
    }
}

void ConnEnded_RunSteps(NetFrontWork *);
void func_005A9280(NetFrontWork *);

/* Runs the connection ended steps the front end's fourth step byte names: 0 to 2 ConnEnded_RunSteps, 3 to 7
   func_005A9280.
   Both games. */
void route_connection_ended_steps(u8 *o) {
    switch (*(s8 *)(o + 0x10)) {
    case 0:
    case 1:
    case 2:
        ConnEnded_RunSteps((NetFrontWork *)o);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
#ifdef VERSION_F1_US
    case 8: /* SLUS_207.65 has one more way to end (its table at 0x624BC0) */
#endif
        func_005A9280((NetFrontWork *)o);
        break;
    }
}

void configure_stream_channel_level_ramp(s32, s32, s32);
void clear_lobby_avatar_slots(void);
void reset_wait_overlay_state(u8 *);
void show_connection_ended_message(s8);
s32 ConnectionEnded_RunLeaveSteps(NetFrontWork *, u8);
void clr_move_work(void);
/* The fade-out sound; File 2 leaves it out while read_boot_state_byte holds. */
#ifdef VERSION_F2
s32 read_boot_state_byte(void);
#define FADE_OUT_SOUND()             \
    if (!read_boot_state_byte()) {          \
        fade_screen_out(0, 0xA);     \
    }
#else
#define FADE_OUT_SOUND() fade_screen_out(0, 0xA)
#endif

/* The connection ended steps for reasons 0 to 2: fades out, plays the reason's sound, leaves the lobby and closes
   the socket, then shows the account page (reasons 0 and 2) or goes out of online mode (reason 1).
   Both games. */
void ConnEnded_RunSteps(NetFrontWork *w) {
    switch (w->step4) {
    case 0:
        if (w->unk94B != 0) {
            w->step4++;
            configure_stream_channel_level_ramp(0, 0, 0x10);
            FADE_OUT_SOUND();
            NET_ROOMS_STEP(w);
        } else {
            w->step4 = 2;
            configure_stream_channel_level_ramp(0, 0, 0x10);
            Movie_EndAndLoadFont();
        }
        break;
    case 1:
        if (is_fade_idle() != 0) {
            Movie_EndAndLoadFont();
            stop_music();
            w->step4 = 2;
        }
        break;
    case 2:
        w->step4 = 3;
        clear_overlay_callback_pool();
#ifndef VERSION_F2
        clear_lobby_avatar_slots();
#endif
        reset_wait_overlay_state((u8 *)w);
        if (w->unk94B == 1) {
            w->countdown = 0x10;
            show_connection_ended_message(w->unk94B);
            fade_screen_in(0, 1);
        } else {
            w->countdown = 1;
        }
        break;
    case 3:
        if (--w->countdown > 0) {
            break;
        }
        w->step4 = 4;
        /* fallthrough */
    case 4:
        if (ConnectionEnded_RunLeaveSteps(w, w->unk94B) != 0) {
            w->step4++;
#ifndef VERSION_F1_US
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
#endif
        }
        break;
    case 5:
        w->step4++;
        FADE_OUT_SOUND();
#ifdef VERSION_F1_US
        clear_frame_callbacks();
#endif
        break;
    case 6:
        if (is_fade_idle() != 0) {
            clear_overlay_callback_pool();
#ifndef VERSION_F2
            clear_lobby_avatar_slots();
#endif
            request_modal_close_by_id_or_all_marker(0x4C);
            Movie_EndAndLoadFont();
            stop_music();
            w->step4++;
        }
        break;
    case 7:
        if (w->unk94B == 0 || w->unk94B == 2) {
#ifdef VERSION_F1_US
            AccountScreens_Restart();
#else
            AccountPage_Start();
#endif
        } else if (w->unk94B == 1) {
            gBrowserKeepAccount = 0;
            clr_move_work();
        }
        break;
    }
}

#ifdef VERSION_F2
extern char **D_005DCD94[];

void ui_draw_set_size(s32);

void LobbyPage_RequestReload(void);

void draw_overlay_pool_and_avatars(void);

void register_unique_render_callback_up(void (*)(void));

/* The connection error steps for reasons 3 to 7: shows the message, leaves the lobby, closes the socket and waits
   for the confirm button (reason 7 waits 90 frames instead). Then reason 7 shows the account page, reason 3 goes
   out of online mode and the others reload the lobby page.
   File 2 only. */
void func_005A9280(NetFrontWork *w) {
    s32 kind;

    switch (w->step4) {
    case 0:
        w->step4++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        FrontEnd_ClearFade();
        fade_screen_in(0, 1);
        w->step4 = 4;
        break;
    case 1:
        w->step4++;
        clear_overlay_callback_pool();
        Movie_EndAndLoadFont();
        stop_music();
        break;
    case 2:
        w->step4++;
        w->unk456 = 0;
        break;
    case 3:
        w->unk456 = 1;
        w->step4++;
        fade_screen_in(0, 1);
        break;
    case 4:
        w->step4++;
        reset_wait_overlay_state((u8 *)w);
        break;
    case 5:
        w->step4++;
        clear_overlay_callback_pool();
        w->countdown = 0x10;
        show_connection_ended_message(w->unk94B);
        break;
    case 6:
        if (--w->countdown > 0) {
            break;
        }
        w->step4 = 7;
        /* fallthrough */
    case 7:
        if (ConnectionEnded_RunLeaveSteps(w, w->unk94B) != 0) {
            if (w->unk94B == 7) {
                w->step4 = 9;
                w->countdown = 0x5A;
            } else {
                w->step4++;
            }
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
        }
        break;
    case 8:
        if (input_pressed(PAD_OK) != 0) {
            w->step4 = 0xA;
            request_bank12_sound_by_event(1);
            fade_screen_out(0, 0xA);
            clear_frame_callbacks();
            break;
        }
        if ((u32)(w->unk94B - 3) <= 1 || w->unk94B == 6) {
            ui_draw_set_color(4);
            ui_draw_set_size(0x14);
            draw_lobby_text(0xD2, 0x11B, 2, D_005DCD94[0][0]);
        }
        break;
    case 9:
        if (--w->countdown <= 0) {
            w->step4++;
            fade_screen_out(0, 0xA);
            clear_frame_callbacks();
        }
        break;
    case 10:
        if (is_fade_idle() != 0) {
            clear_overlay_callback_pool();
            request_modal_close_by_id_or_all_marker(0x4C);
            w->step4++;
            w->countdown = 4;
        }
        break;
    case 11:
        if (--w->countdown != 0) {
            break;
        }
        Movie_EndAndLoadFont();
        w->countdown = 0xA;
        w->step4++;
        /* fallthrough */
    case 12:
        if (--w->countdown <= 0) {
            kind = w->unk94B;
            if (kind == 7) {
                AccountPage_Start();
                clear_frame_callbacks();
                register_unique_render_callback_up(draw_overlay_pool_and_avatars);
            } else if (kind == 3) {
                gBrowserKeepAccount = 0;
                clr_move_work();
            } else {
                gBrowserKeepAccount = 0;
                LobbyPage_RequestReload();
            }
        }
        break;
    }
}
#else
/* The connection error steps for reasons 3 to 7: shows the message, leaves the lobby, closes the socket and waits
   for the confirm button (reason 7 waits 90 frames instead). Then reason 7 shows the account page, reason 3 goes
   out of online mode and the others reload the lobby page.
   File 1 only. */
void func_005A9280(NetFrontWork *w) {
#ifdef VERSION_F1_US
    s32 kind;
#endif
    switch (w->step4) {
    case 0:
        w->step4++;
        configure_stream_channel_level_ramp(0, 0, 0x10);
        FrontEnd_ClearFade();
        fade_screen_in(0, 1);
        NET_ROOMS_STEP(w);
        w->step4 = 4;
        break;
    case 1:
        w->step4++;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        Movie_EndAndLoadFont();
        stop_music();
        break;
    case 2:
        w->step4++;
        w->unk456 = 0;
        break;
    case 3:
        w->unk456 = 1;
        w->step4++;
        fade_screen_in(0, 1);
        break;
    case 4:
        w->step4++;
        reset_wait_overlay_state((u8 *)w);
        break;
    case 5:
        w->step4++;
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        w->countdown = 0x10;
        show_connection_ended_message(w->unk94B);
        break;
    case 6:
        if (--w->countdown > 0) {
            break;
        }
        w->step4 = 7;
        /* fallthrough */
    case 7:
        if (ConnectionEnded_RunLeaveSteps(w, w->unk94B) != 0) {
            if (w->unk94B == 7) {
                w->step4 = 9;
                w->countdown = 0x5A;
            } else {
                w->step4++;
            }
#ifndef VERSION_F1_US
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
#endif
        }
        break;
    case 8:
        if (input_pressed(PAD_OK) != 0) {
            w->step4 = 0xA;
            request_bank12_sound_by_event(1);
            fade_screen_out(0, 0xA);
#ifdef VERSION_F1_US
            clear_frame_callbacks();
            break;
#endif
        }
        if ((u32)(w->unk94B - 3) <= 1 || w->unk94B == 6) {
            ui_draw_set_color(4);
            draw_lobby_text(JP_US(0xD2, 0xA0), 0x11B, 2, D_005DE1F4[0][0]);
        }
        break;
    case 9:
        if (--w->countdown <= 0) {
            w->step4++;
            fade_screen_out(0, 0xA);
#ifdef VERSION_F1_US
            clear_frame_callbacks();
#endif
        }
        break;
    case 10:
        if (is_fade_idle() != 0) {
            clear_overlay_callback_pool();
            clear_lobby_avatar_slots();
            request_modal_close_by_id_or_all_marker(0x4C);
#ifndef VERSION_F1_US
            Movie_EndAndLoadFont();
#endif
            w->step4++;
            w->countdown = 4;
        }
        break;
#ifdef VERSION_F1_US
    case 11:
        if (--w->countdown != 0) {
            break;
        }
        Movie_EndAndLoadFont();
        w->countdown = 0xA;
        w->step4++;
        /* fallthrough */
    case 12:
        if (--w->countdown <= 0) {
            kind = w->unk94B;
            if (kind == 7) {
                AccountScreens_Restart();
            } else if (kind == 8) {
                us_func_609C80();
            } else {
                gBrowserKeepAccount = 0;
                clr_move_work();
            }
        }
        break;
#else
    case 11:
        if (--w->countdown <= 0) {
            if (w->unk94B == 7) {
                AccountPage_Start();
            } else {
                gBrowserKeepAccount = 0;
                clr_move_work();
            }
        }
        break;
#endif
    }
}
#endif

/* Restarts the leave steps of ConnectionEnded_RunLeaveSteps.
   Both games. */
void reset_wait_overlay_state(u8 *o) {
    o[0x429] = 0;
    o[0x42A] = 0;
}

s32 CpInetGetStatus(void);
void cnLBS_LogoutLobbyServer();
void LobbyReq_LobbyLeave();
void handle_logout_answer();
s32 poll_lobby_network_down(void);
void func_005A9570(s32, u8);

/* Leaves the lobby from the screen's "leave" question (in steps): logs out (kind 0, 2 and 7) or leaves the
   lobby (1 to 5), waits up to 900 frames, then shows the caption (func_005A9570) until it is confirmed. Returns 1
   when done.
   Both games. */
s32 ConnectionEnded_RunLeaveSteps(NetFrontWork *w, u8 kind) {
    s32 r = 0;

    switch (w->unk429) {
    case 0:
        w->unk429 = 1;
        break;
    case 1:
        w->countdown = 0x384;
        switch (kind) {
        case 0:
        case 2:
        case 7:
            w->unk429 = 2;
            w->awaitedRequest = BY_GAME(0x1F, 0x20);
            cnLBS_LogoutLobbyServer(handle_logout_answer);
            break;
        case 1:
        case 3:
        case 4:
        case 5:
#ifdef VERSION_F1_US
        case 8:
#endif
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
        case 6:     /* the US and PAL discs leave the lobby for this kind too */
#endif
            w->unk429 = 2;
            w->awaitedRequest = BY_GAME(0x1F, 0x20);
            LobbyReq_LobbyLeave(handle_logout_answer);
            break;
#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
        case 6:
            w->unk429 = 3;
#ifdef VERSION_F1_US
            w->awaitedRequest = 0x1F;
            LobbyReq_LobbyLeave(handle_logout_answer);
#endif
            break;
#endif
        }
        break;
    case 2:
        w->countdown--;
        if (CpInetGetStatus() != 0 || w->countdown < 0) {
            w->unk429 = 3;
        }
        func_005A9570(0, kind);
        break;
    case 3:
        w->unk429 = 4;
        w->countdown = 0x1E;
        func_005A9570(0, kind);
        break;
    case 4:
        if (--w->countdown < 0) {
            w->unk429 = 5;
            w->unk42A = 0;
        }
        func_005A9570(0, kind);
        break;
    case 5:
        switch (kind) {
        case 0:
        case 2:
#ifdef VERSION_F2   /* only File 2 skips the wait for these */
        case 4:
        case 5:
        case 6:
#endif
        case 7:
#ifdef VERSION_F1_US
        case 8:
#endif
            r = 1;
            break;
        case 1:
        case 3:
#ifndef VERSION_F2
        case 4:
        case 5:
        case 6:
#endif
            if (poll_lobby_network_down() != 0) {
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

s32 InetDisconnectAll(void *, void *);

/* Returns 1 once the network connection has been taken down (InetDisconnectAll), 0 while it is still closing.
   Both games. */
s32 poll_lobby_network_down(void) {
    if (InetDisconnectAll(D_0062E65A, D_0062E246) == 1) {
        D_0062E65A[0] = 0;
        return 1;
    }
    return 0;
}

/* Closes the socket and returns 2.
   Both games. */
s32 close_lobby_socket(void) {
    CpInetTcpAbort(gConnSocket[0]);
    CpInetTcpDelete(gConnSocket);
    return 2;
}

/* Clears the two values that InetDisconnect_Poll uses.
   Both games. */
void InetDisconnect_ClearState(void) {
    D_0023C1F0 = 0;
    D_0023C1EC = 0;
}

/* Returns 1 once the lobby's network connection has been taken down (InetDisconnectAll), 0 while it is still
   closing.
   Both games. */
s32 InetDisconnect_Poll(void) {
    if (InetDisconnectAll(&D_0023C1F0, &D_0023C1EC) == 1) {
        D_0023C1F0 = 0;
        return 1;
    }
    return 0;
}

void InetDisconnect_ClearState(void);

/* Starts the lobby's disconnect task: clears the front end's steps, sets its screen state to 8 and clears the
   disconnect values.
   Both games. */
void InetDisconnect_Start(void) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gLobbyScreen[0] = 8;
    gNetFrontStep3[0] = 0;
    gNetFrontStep4[0] = 0;
    InetDisconnect_ClearState();
}

void go_to_screen_9(void);
s32 InetDisconnect_Poll(void);

/* The lobby's disconnect task (a step of the front end): drops the connection, waits until it is down
   (InetDisconnect_Poll), shows the message and resets when the confirm button is pressed.
   Both games. */
void InetDisconnect_Run(void) {
    NetFrontWork *w = (NetFrontWork *)gNetFront;

    switch (gNetFrontStep[0]) {
    case 0:
        w->step++;
        clear_overlay_callback_pool();
#ifdef VERSION_F2
        create_predefined_modal_text_callback(-0x63);
#endif
        break;
    case 1:
        w->step++;
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 2:
        w->step++;
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 3:
        if (*(u8 *)&gBrowserKeepAccount != 0) {
            CpInetTcpAbort(gConnSocket[0]);
            CpInetTcpDelete(gConnSocket);
            go_to_screen_9();
        } else if (D_0023C1E8 == -0x14D) {
            w->step++;
        } else if (InetDisconnect_Poll() != 0) {
            if (D_0023C1E8 == -0x11) {
                w->step++;
            } else {
                go_to_screen_9();
            }
        }
#ifdef VERSION_F2
        invoke_overlay_callbacks();
#endif
        break;
    case 4:
        clear_overlay_callback_pool();
        FrontEnd_ClearFade();
        create_predefined_modal_text_callback(0x50);
        w->step++;
        break;
    case 5:
        if (input_pressed(PAD_OK) != 0) {
            go_to_screen_9();
        }
        invoke_overlay_callbacks();
        break;
    }
}

/* Switches the front end to screen 6 with the given mode: clears its steps, the keyboard and the busy flag, then sets
   up the server id for mode 7 or clears it for the other modes.
   Both games. */
void enter_screen_mode(int mode) {
    gNetFrontStep[0] = 0;
    gNetFrontStep2[0] = 0;
    gNetFrontStep3[0] = mode;
    gNetFront[0] = 6;
    D_0062EB7B[0] = mode;
    D_0062E774[0] = -1;
    gNetFrontStep4[0] = 0;
    gNetFrontSubStep[0] = 0;
    SoftKeyboard_exit();
    clear_task_busy_flag((u8 *)gNetFront);
    if ((u8)mode == 7) {
        D_008B90A6[0] = 1;
        cnLbc_Set_NgServerId();
    } else {
        cnLbc_Init_NgServerId();
    }
}

/* Draws one of two captions (which one by the flag) beside the buttons of the connection ended screens, lower for kind
   5; kinds other than 1, 3 and 5 draw nothing.
   Both games. */
void func_005A9570(s32 other, u8 kind) {
    f32 y;

    if (other == 0) {
        switch (kind) {
        case 1:
        case 3:
            y = F2_WEST(0x11B, 352.0f);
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
        draw_lobby_text(JP_US(0xBE, 0xFF), y, 2, D_005FA1B0);
    } else {
        switch (kind) {
        case 1:
        case 3:
            y = F2_WEST(0x11B, 352.0f);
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
        draw_lobby_text(JP_US(0xDC, 0xFF), y, 2, D_005FA1D0);
    }
}
