/* FILE 1 ONLY | online > lobby > talking to the server > net_login_f1.c */
/* NETWK.BIN, File 1: two login steps of File 1's own. TopInfo_StepNotice asks the server for its top information
   (the message of the day) and shows it when its level says this player should see it.
   _cnet_RecvFromLbs_AnswerBillEstimate is a login answer File 1 ignores (the same code is in Monster Hunter 2's decomp,
   mh2-decomp, CC0, src/lobby/net_login.c; the name is Capcom's, from Monster Hunter's symbol table). */
#include "common.h"
#include "menu_ver.h"

/* _cnet_RecvFromLbs_AnswerBillEstimate: message from the lobby server, answer bill estimate.
   The answer to the server's bill estimate (command 0x6189): File 1 does nothing with it.
   File 1 only. */
// src: MH2 0x00707C80
// src: MH1-SYM lobby 0x005AAB20
void _cnet_RecvFromLbs_AnswerBillEstimate(void) {
}

typedef struct {
    u8 unk_0x0[0xE];
    s8 unk_0xE;
    s8 step;
    u8 unk_0x10[6];
    s16 timer;                      /* 0x16 */
    u8 unk_0x18[0x4BF0 - 0x18];
    u8 level;                       /* 0x4BF0: the top information's level */
    u8 unk_0x4BF1[3];
    char message[1];                /* 0x4BF4 */
} NetSessionTextWork;

extern char D_005F28A0[];             /* "○ボタンを押して下さい" ("Press the circle button") */
extern u8 jtbl_005F2930[];
void start_request_timeout(void);
s32 wait_request_or_leave(void);
void func_0054E750(void);
void cnLBS_Read_TopInformation(void *);
int cnLBS_Get_TopInformation();
s32 check_top_information_level(s32 level);
void clear_overlay_callback_pool(void);
void enable_special_black_overlay_pass(void);
void fade_screen_in(s32, s32);
void fade_screen_out(s32, s32);
s32 is_fade_idle(void);
void create_modal_for_tagged_text(s32, char *);
s32 input_pressed(s32);
void request_bank12_sound_by_event(s32);
void ui_draw_set_color(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);

/* Steps the top information notice: asks the server for it, shows its message when this player's level says so,
   and waits for the confirm (circle) button.
   File 1 only. */
void TopInfo_StepNotice(NetSessionTextWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        start_request_timeout();
        cnLBS_Read_TopInformation(func_0054E750);
        break;
    case 1:
        wait_request_or_leave();
        break;
    case 2:
        w->step++;
        cnLBS_Get_TopInformation(&w->level);
        break;
    case 3:
        if (check_top_information_level(w->level)) {
            w->step++;
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
            fade_screen_in(0, 0xA);
        } else {
            w->step = 7;
        }
        break;
    case 4:
        if (is_fade_idle()) {
            w->step++;
            w->timer = 0x4C;
            create_modal_for_tagged_text(0x14, w->message);
        }
        break;
    case 5:
        if (w->timer != 0) {
            w->timer--;
            if ((s8)w->timer < 0) {
                w->timer = 0;
            }
        } else {
            if (input_pressed(PAD_OK)) {
                w->step++;
                request_bank12_sound_by_event(1);
                fade_screen_out(0, 0xA);
            }
            ui_draw_set_color(4);
            draw_lobby_text(0xD2, 0x160, 2, D_005F28A0);
        }
        break;
    case 6:
        if (is_fade_idle()) {
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
            w->unk_0xE = 7;
            w->step = 0;
        }
        break;
    case 7:
        break;
    }
}
