// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > room change > game_task_f1.c */
/* File 1's game task start-up and its cleanup callback. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "src/game/game_flow/room_change/game_phases.h"

void initialize_model_part_record_arena(s32 count);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));

/* Starts the game task: clears the two scene blocks, marks the game as in play, enters phase 0, sets up the model
   part arena and registers the cleanup function.
   File 1 only. */
void GameTask_Init(void) {
    func_005BA2B0();
    clear_two_scene_state_blocks();
    gOptions.inGame = 1;
    D_0023BB94 = 0;
#ifdef VERSION_F1_PAL
    gOptions.unkB = 0;
#endif
    GamePhase_Enter(GAME_PHASE_START);
    initialize_model_part_record_arena(0x12C0);
    LevelFade_Stop();
    gOptions.unk10[2] = 0;
    route_session_op_8101D0_or_811BB0(0);
    set_callback_slot_cleanup(4, GameTask_Cleanup);
#ifdef VERSION_F1_PAL
    D_00306659[6] = 0;
#endif
    D_00306659[0] = 1;
}

/* The game task's cleanup function; it does nothing in File 1.
   File 1 only. */
void GameTask_Cleanup(void) {
}
