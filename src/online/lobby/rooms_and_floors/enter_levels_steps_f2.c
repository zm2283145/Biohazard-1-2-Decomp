/* FILE 2 ONLY | online > lobby > rooms and floors > enter_levels_steps_f2.c */
/* NETWK.BIN, File 2: the steps that put up the "entering" message, ask the server to enter the levels and leave the
   screen on its answer (File 1 runs its plaza list at this point instead: func_00540820 in the shared
   online_front_end_small.c). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_f2.h"

void create_modal_for_tagged_text(s32, char *);
void timeout_counter_reset(void);
void timeout_counter_tick(void);
void LobbyReq_EnterLevels(u16, u16, u16, void (*)());
void enter_screen_mode(s32);
void Levels_TakeEnterAnswer();

/* Shows the "entering" message for 46 frames, asks the server to enter the levels and waits; on the answer it
   either starts the front end's phase again or enters screen mode 4. */
void Lobby_StepEnterLevels(NetF2Work *w) {
    switch (w->unk10) {
    case 0:
        w->unk10++;
        create_modal_for_tagged_text(0x14, w->message);
        w->unk16 = 0x2E;
        break;
    case 1:
        if (--w->unk16 < 0) {
            w->unk10++;
        }
        break;
    case 2:
        w->unk10++;
        timeout_counter_reset();
        w->unk42B = 8;
        w->unk98F = 0;
        LobbyReq_EnterLevels(0, 0, 0, Levels_TakeEnterAnswer);
        break;
    case 3:
        timeout_counter_tick();
        break;
    case 4:
        if (w->unk98F == 1) {
            w->unk0 = 1;
            w->unk1 = 0;
            w->unkE = 0;
            w->unkF = 0;
            w->unk10 = 0;
            w->unk11 = 0;
            w->unk12[0] = 0;
        } else if (w->unk98F == 2) {
            enter_screen_mode(4);
        }
        break;
    }
}
