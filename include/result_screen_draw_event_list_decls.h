/* BOTH GAMES | include > result_screen_draw_event_list_decls.h */
#ifndef RESULT_SCREEN_DRAW_EVENT_LIST_DECLS_H
#define RESULT_SCREEN_DRAW_EVENT_LIST_DECLS_H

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

extern ResultWork *gResultWork;
void ResultScreen_DrawFrame(void);
#ifdef VERSION_F2
extern ScreenSprite D_006D98A8[];   /* the picture behind it all */
extern ScreenSprite D_006D9580[];
extern ScreenSprite D_006D9688[];
extern ScreenSprite D_006D96A0[];
extern s16 D_0023AAA0[4];           /* where the two lines of text go */
extern s16 D_00249AAC[2];           /* where the page's name goes */
extern s32 D_00249AB0;              /* and its colour */
extern char D_007525A8[];
extern u32 gResultHeadingColor[];
void ScreenSprites_Draw();
void draw_menu_backdrop_and_border(void);
char *func_001C1EC0(s32 page);
char *func_001C1EF0(s32 page);
#endif
#ifdef VERSION_F2
extern char D_00752640[];
extern char D_00752650[];
extern u8 D_003065CD[];char **get_results_heading_group();
#endif

#endif
