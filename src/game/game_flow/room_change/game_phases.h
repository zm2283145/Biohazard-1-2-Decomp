#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | game > game flow > room change > game_phases.h */
#ifndef GAME_PHASES_H
#define GAME_PHASES_H

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "message.h"

/* The game's phases: what gGame.state holds. 9 to 11 are not used here; 12 is where an online game that failed or a
   scenario that ended goes (its handler is outside this folder). */
enum {
    GAME_PHASE_START = 0,
    GAME_PHASE_ENTER_ROOM = 1,
    GAME_PHASE_PLAYING = 2,
    GAME_PHASE_CHANGE_ROOM = 3,
    GAME_PHASE_PLAY_MESSAGE = 4,
    GAME_PHASE_BEFORE_ONLINE_WAIT = 5,
    GAME_PHASE_WAIT_FOR_EXIT_REQUEST = 6,
    GAME_PHASE_WAIT_FOR_ONLINE_PLAYERS = 7,
    GAME_PHASE_RETURN_TO_ROOM = 8,
    GAME_PHASE_SCENARIO_END = 12,
    GAME_PHASE_SHOW_RESULTS = 13,
    GAME_PHASE_SCENARIO_INTRO = 14,
    GAME_PHASE_LEAVE_GAME = 15
};

/* Declarations the game phases and the results screen share. */

extern DrawObjFull gPlayers[];
void set_background_colour(s32 i);
void Players_RestoreRooms(void);
void RoomSounds_EndAndClear(void);
s32 LevelFade_ToColour(s16 frames, u32 color);
s32 LevelFade_IsDone(void);
void pause_ADXT_channel(s32 n);
void Game_UpdateFrame(void);
void Room_ClearForLeaving(void);
void close_status_menu(void);
void hide_virus_meter(void);
void func_001AF000(s32 cmd, void *data, s32 a, s32 size);
void AreaFade_Start(s32 a);
s32 Msg_IsUp(void);
void PlayTime_Count(void);
s32 get_session_mode_byte(void);
void Frame_RunSystemFrames(s32 a);
void Game_InitSession(void);
void Scenario_LoadData(void);
void AreaFade_ResetAndClearPause(void);
void Room_ReloadResources(void);
void Room_FinishLoading(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void flCompact(void);
void LevelFade_Stop(void);
void Letterbox_Start(s32 a, s32 b);
void clr_shell_work(void);
void GameTask_Cleanup(void);
void go_to_front_end(void);
extern u8 D_00306659[];
void clear_two_scene_state_blocks(void);
void route_session_op_8101D0_or_811BB0(s32 a);
void func_005BA2B0(void);
void begin_render_pass_once(void);
/* An entry of a screen sprite table (12 bytes): a picture (D_006D8F80[id]), or, when kind is not 0, a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} ScreenSprite;

void ScreenSprites_Draw(ScreenSprite *s, s32 n, u32 color, s32 opaque);
void set_current_asset_registry_key(s32 base);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *buf);

#endif

#else
#ifndef GAME_PHASES_H
#define GAME_PHASES_H

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "message.h"

/* The game's phases: what gGame.state holds. 9 to 11 are not used here; 12 is where an online game that failed or a
   scenario that ended goes (its handler is outside this folder). */
enum {
    GAME_PHASE_START = 0,
    GAME_PHASE_ENTER_ROOM = 1,
    GAME_PHASE_PLAYING = 2,
    GAME_PHASE_CHANGE_ROOM = 3,
    GAME_PHASE_PLAY_MESSAGE = 4,
    GAME_PHASE_BEFORE_ONLINE_WAIT = 5,
    GAME_PHASE_WAIT_FOR_EXIT_REQUEST = 6,
    GAME_PHASE_WAIT_FOR_ONLINE_PLAYERS = 7,
    GAME_PHASE_RETURN_TO_ROOM = 8,
    GAME_PHASE_SCENARIO_END = 12,
    GAME_PHASE_SHOW_RESULTS = 13,
    GAME_PHASE_SCENARIO_INTRO = 14,
    GAME_PHASE_LEAVE_GAME = 15
};

/* Declarations the game phases and the results screen share. */

extern DrawObjFull gPlayers[];
void set_background_colour(s32 i);
void Players_RestoreRooms(void);
void end_room_sounds_and_clear(void);
s32 LevelFade_ToColour(s16 frames, u32 color);
s32 LevelFade_IsDone(void);
void pause_ADXT_channel(s32 n);
void Game_UpdateFrame(void);
void Room_ClearForLeaving(void);
void close_status_menu(void);
void hide_virus_meter(void);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);
void AreaFade_Start(s32 a);
s32 Msg_IsUp(void);
void PlayTime_Count(void);
s32 get_session_mode_byte(void);
void Frame_RunSystemFrames(s32 a);
void Game_InitSession(void);
void Scenario_LoadData(void);
void AreaFade_ResetAndClearPause(void);
void Room_ReloadResources(void);
void Room_FinishLoading(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void flCompact(void);
void LevelFade_Stop(void);
void Letterbox_Start(s32 a, s32 b);
void clr_shell_work(void);
void GameTask_Cleanup(void);
void go_to_front_end(void);
extern u8 D_00306659[];
void clear_two_scene_state_blocks(void);
void route_session_op_8101D0_or_811BB0(s32 a);
void func_005BA2B0(void);
void begin_render_pass_once(void);
/* An entry of a screen sprite table (12 bytes): a picture (D_006D8F80[id]), or, when kind is not 0, a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} ScreenSprite;

void ScreenSprites_Draw(ScreenSprite *s, s32 n, u32 color, s32 opaque);
void set_current_asset_registry_key(s32 base);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *buf);

#endif

#endif
