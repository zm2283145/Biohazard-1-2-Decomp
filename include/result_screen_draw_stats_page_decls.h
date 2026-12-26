/* BOTH GAMES | include > result_screen_draw_stats_page_decls.h */
#ifndef RESULT_SCREEN_DRAW_STATS_PAGE_DECLS_H
#define RESULT_SCREEN_DRAW_STATS_PAGE_DECLS_H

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
#include "game_phase_show_results_decls.h"

extern ScreenSprite D_006D9CE0[];
extern char *D_006DA020[];
u8 *SpecialItem_CopyName();
#ifdef VERSION_F2
void func_3504D0(u8 *out);
char *get_message_table_entry_text(s32 arg0);
#include "sprite2d.h"
char **get_result_page_words(s32 n);
extern u8 D_003065CD[];s32 Sprite2D_DrawRectGame(Rect2D *r);char *get_message_table_entry_text(s32 n);
#endif

#endif
