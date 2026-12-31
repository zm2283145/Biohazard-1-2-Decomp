/* BOTH GAMES | online > lobby > talking to the server > top_information_notice.c */
/* NETWK.BIN: a login step, TopInfo_StepNotice, that asks the server for its top information (the message of the day)
   and shows it when its level says this player should see it. */
#include "common.h"
#include "netwk_ver.h"
#include "menu_ver.h"
#include "ver.h"

typedef struct {
    u8 unk_0x0[0xE];
    s8 unk_0xE;
    s8 step;
    u8 unk_0x10[6];
    s16 timer;                      /* 0x16 */
    u8 unk_0x18[VER(F1_US(0x4BF0, 0x3E2A), F2_WEST(0x4E38, 0x4092)) - 0x18];
    u8 level;                       /* 0x4BF0 / 0x4E38: the top information's level */
    u8 unk_level[3];
    char message[1];                /* 0x4BF4 / 0x4E3C */
} NetSessionTextWork;

extern char gPressCircleText[];             /* "○ボタンを押して下さい" ("Press the circle button") */
#if defined(VERSION_F1_US) || defined(VERSION_F2_US)
/* The US discs have a second copy of that line for this notice, 0x20 after the one
   show_three_line_notice draws (SLUS_207.65 0x6213E0 against 0x6213C0; SLUS_209.84 0x63BE70 against 0x63BE50). */
extern char gTopInfoPressText[];
#define gPressCircleText gTopInfoPressText
#endif
extern u8 jtbl_005F2930[];
void start_request_timeout(void);
s32 wait_request_or_leave(void);
void FrontEnd_OnAnswerSubStepOr7(void);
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
void ui_draw_set_size(s32);
void draw_lobby_text(s32 x, s32 y, s8 align, void *s);

/* Steps the top information notice: asks the server for it, shows its message when this player's level says so,
   and waits for the confirm (circle) button. File 2 also sets the text size for the button's prompt.
   Both games. */
void TopInfo_StepNotice(NetSessionTextWork *w) {
    switch (w->step) {
    case 0:
        w->step++;
        start_request_timeout();
        cnLBS_Read_TopInformation(FrontEnd_OnAnswerSubStepOr7);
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
#ifdef VERSION_F2
            ui_draw_set_size(0x14);
#endif
#ifdef VERSION_F2_PAL
            {
                s32 len = measure_text_width(PalLobby_GetText8(0xD));

                draw_lobby_text(0x140 - len * 10 / 2, 0x160, 2, PalLobby_GetText8(0xD));
            }
#else
            draw_lobby_text(F1_US(F2_US(0xD2, 0xA0), 0xA0), 0x160, 2, gPressCircleText);
#endif
        }
        break;
    case 6:
        if (is_fade_idle()) {
            clear_overlay_callback_pool();
            enable_special_black_overlay_pass();
    /* match: step 7 goes on to the next screen too, without waiting for the fade (the jump table) */
    case 7:
            w->unk_0xE = 7;
            w->step = 0;
        }
        break;
    }
}
