/* FILE 2 ONLY | game > game flow > room change > game_task_f2.c */
/* File 2's game task start-up (in File 1 it is game_task_f1.c) and its cleanup callback. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamecond.h"
#include "job.h"
#include "sce.h"
#include "task.h"
#include "tim2.h"
#include "src/game/game_flow/room_change/game_phases.h"

void initialize_model_part_record_arena(s32 n);
void set_callback_slot_cleanup(s32 slot, void *fn);
void func_1AC0D0(void);

/* Starts the game task: clears the two scene blocks, marks the game as in play, enters phase 0, sets up the model
   part arena and registers the cleanup function.
   File 2 only. */
void GameTask_Init(void) {
    func_005BA2B0();
    clear_two_scene_state_blocks();
    gOptions.inGame = 1;
    D_0023BB94 = 0;
    gOptions.unkB = 0;
    GamePhase_Enter(GAME_PHASE_START);
    initialize_model_part_record_arena(0x12C0);
    LevelFade_Stop();
    gOptions.unk10[2] = 0;
    route_session_op_8101D0_or_811BB0(0);
    set_callback_slot_cleanup(4, GameTask_Cleanup);
    D_00306659[0] = 1;
    func_1AC0D0();
}

/* The game task's cleanup function; it does nothing in File 2.
   File 2 only. */
void GameTask_Cleanup(void) {
}
