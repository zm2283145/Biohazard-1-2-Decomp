/* BOTH GAMES | include > game_phase_show_results_decls.h */
#ifndef GAME_PHASE_SHOW_RESULTS_DECLS_H
#define GAME_PHASE_SHOW_RESULTS_DECLS_H

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "talkcond.h"
#include "item.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "savedtarget.h"
#include "job.h"
#include "camera.h"
#include "result_work.h"
#include "enemy.h"
#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "sce.h"
#include "engine_text_decls.h"
#include "game_game_flow_room_change_decls.h"
#include "menus_character_select_decls.h"
#include "shared_decls.h"
#include "game_game_flow_room_change_f1_decls.h"
#include "result_screen_draw_event_list_decls.h"

void GamePhase_ShowResultsOnline(void);
void SaveNotice_Draw(void);
void SaveNotice_ReleasePicture(void);
#ifdef VERSION_F2
void func_7D4190(void);
s32 func_7D4240(void);
void func_001CFC50(void);
void Card_SetUpScreenF2(s32 mode, s32 kind);
s32 SaveScreen_RunF2(void);
extern u16 gOptionsScenario[];
s32 func_34FD70();
#endif

#endif
