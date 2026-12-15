/* BOTH GAMES | online > lobby > menus > end_of_netwk_small.c */
/* NETWK.BIN: small functions of the end of netwk. */
#include "capcom/types_4.h"
#include "netwk_front.h"

/* Does nothing in the released game. */
void skip_joined_room_phase2(void) {
}

extern NetFrontWork D_0062E230;
void func_00542840(void *);

/* Starts the front end's screen 12 at its first step. */
void init_auto_frontend_mode12(void) {
    D_0062E230.unkE = 0;
    D_0062E230.unkF = 0;
    D_0062E230.unk0 = 0xC;
    D_0062E230.unk10 = 0;
    D_0062E230.unk11 = 0;
    func_00542840(&D_0062E230);
}

/* Does nothing in the released game. */
void request_lobby_cleanup_phase_ninety_nine(void) {
}

void clear_overlay_callback_pool(void);
void enable_special_black_overlay_pass(void);
void ui_sound_play_a(s32, s32);
s32 collect_contact_identities();
s32 upsert_pending_contact_rows();
s32 presence_list_delay_sfx();
s32 presence_list_net_tick();
s32 presence_list_reset(void *w, s8 *step);

/* The friend list: runs the step held in its work (D_0062E230). */
s32 dispatch_contact_reconcile(void) {
    s8 *step = (s8 *)D_0062E230.unk8D0;

    switch (*step) {
    case 0:
        return presence_list_reset(&D_0062E230, step);
    case 1:
        return collect_contact_identities(&D_0062E230, step);
    case 2:
        return upsert_pending_contact_rows(&D_0062E230, step);
    case 3:
        return presence_list_delay_sfx(&D_0062E230, step);
    case 4:
        return presence_list_net_tick(&D_0062E230, step);
    }
    return 0;
}

/* The friend list's first step: removes the old widgets, darkens the screen and starts the sound. */
s32 presence_list_reset(void *w, s8 *step) {
    clear_overlay_callback_pool();
    (*step)++;
    enable_special_black_overlay_pass();
    ui_sound_play_a(0, 0xA);
    return 0;
}

void ui_sound_play_b(s32, s32);
s32 ui_sound_is_idle(void);
void timeout_counter_reset(void);
void func_0055B020(void (*)());
void func_005D3450();
void timeout_counter_tick();
void clear_lobby_avatar_slots(void);

/* Waits for the sound, asks the server to let the player leave the room (func_0055B020), then goes back to the front
   end's step 1. */
void leave_joined_room_after_fade(NetFrontWork *w) {
    switch (w->unk10) {
    case 0:
        ui_sound_play_b(0, 0xA);
        w->unk10++;
        break;
    case 1:
        if (ui_sound_is_idle() != 0) {
            w->unk10++;
            timeout_counter_reset();
            w->unk42B = 0x18;
            func_0055B020(func_005D3450);
        }
        break;
    case 2:
        timeout_counter_tick();
        break;
    case 3:
        D_0062E230.unk10 = 0;
        D_0062E230.unkE = 1;
        D_0062E230.unkF = 1;
        D_0062E230.unk970 = 0x708;
        D_0062E230.unk11 = 0;
        func_00542840(w);
        clear_overlay_callback_pool();
        clear_lobby_avatar_slots();
        ui_sound_play_a(0, 1);
        break;
    }
}
