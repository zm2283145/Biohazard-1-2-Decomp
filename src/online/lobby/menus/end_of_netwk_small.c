/* BOTH GAMES | online > lobby > menus > end_of_netwk_small.c */
/* NETWK.BIN: small functions of the end of netwk. */
#include "capcom/types_4.h"
#include "netwk_front.h"

/* Does nothing in the released game.
   File 1 only. */
void do_nothing_a(void) {
}

extern NetFrontWork gNetFront;
void NetFront_ResetBackground();

/* Starts the front end's screen 12 at its first step.
   File 1 only. */
void init_auto_frontend_mode12(void) {
    gNetFront.step = 0;
    gNetFront.step2 = 0;
    gNetFront.unk0 = 0xC;
    gNetFront.step3 = 0;
    gNetFront.step4 = 0;
    NetFront_ResetBackground(&gNetFront);
}

/* Does nothing in the released game.
   Both games. */
void do_nothing_b(void) {
}

void clear_overlay_callback_pool(void);
void enable_special_black_overlay_pass(void);
void fade_screen_in(s32, s32);
s32 collect_contact_identities();
s32 upsert_pending_contact_rows();
s32 show_notice_one_second();
s32 presence_list_net_tick();
s32 presence_list_reset(void *w, s8 *step);

/* The friend list: runs the step held in its work (gNetFront).
   Both games. */
s32 dispatch_contact_reconcile(void) {
    s8 *step = (s8 *)gNetFront.unk8D0;

    switch (*step) {
    case 0:
        return presence_list_reset(&gNetFront, step);
    case 1:
        return collect_contact_identities(&gNetFront, step);
    case 2:
        return upsert_pending_contact_rows(&gNetFront, step);
    case 3:
        return show_notice_one_second(&gNetFront, step);
    case 4:
        return presence_list_net_tick(&gNetFront, step);
    }
    return 0;
}

/* The friend list's first step: removes the old widgets, darkens the screen and starts the sound.
   Both games. */
s32 presence_list_reset(void *w, s8 *step) {
    clear_overlay_callback_pool();
    (*step)++;
    enable_special_black_overlay_pass();
    fade_screen_in(0, 0xA);
    return 0;
}

void fade_screen_out(s32, s32);
s32 is_fade_idle(void);
void start_request_timeout(void);
void Room_RequestLeave(void (*)());
void func_005D3450();
s32 wait_request_or_leave(void);
void clear_lobby_avatar_slots(void);

/* Waits for the sound, asks the server to let the player leave the room (Room_RequestLeave), then goes back to the front
   end's step 1.
   File 1 only. */
void leave_joined_room_after_fade(NetFrontWork *w) {
    switch (w->step3) {
    case 0:
        fade_screen_out(0, 0xA);
        w->step3++;
        break;
    case 1:
        if (is_fade_idle() != 0) {
            w->step3++;
            start_request_timeout();
            w->awaitedRequest = 0x18;
            NET_ROOMS_STEP(w);
            Room_RequestLeave(func_005D3450);
        }
        break;
    case 2:
        wait_request_or_leave();
        break;
    case 3:
#ifdef VERSION_F1_US
        gNetFront.step2 = 0;
        gNetFront.step = 1;
        gNetFront.unk970 = 0x708;
        gNetFront.step3 = 0;
#else
        gNetFront.step3 = 0;
        gNetFront.step = 1;
        gNetFront.step2 = 1;
        gNetFront.unk970 = 0x708;
#endif
        gNetFront.step4 = 0;
        NetFront_ResetBackground(w);
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        fade_screen_in(0, 1);
        break;
    }
}
