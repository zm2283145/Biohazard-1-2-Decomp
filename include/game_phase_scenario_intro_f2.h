/* FILE 2 ONLY | include > game_phase_scenario_intro_f2.h */
#ifndef GAME_PHASE_SCENARIO_INTRO_F2_H
#define GAME_PHASE_SCENARIO_INTRO_F2_H

#include "common.h"
#include "options.h"
#include "game_game_flow_game_setup_decls.h"
#include "game_game_flow_messages_decls.h"

/* The game, as far as whether a message is up. */
typedef struct {
    u8 unk0[0xD0];
    s8 unkD0;
} GameMessageUp;

extern const char D_00752720[];
extern u32 D_0023BE14;
extern u32 gCtrl[];

s32 Movie_PlayOpening();
s32 func_34D9D0();
s32 func_34DA30();
void func_34D560();
void func_34D220();
s32 query_stream_channel_start_ready();
void Session_SendPlayerNotice();
void Players_RestoreRooms();
void stop_three_stream_channels();
s32 disabled_feature_query_zero();
void AreaFade_Start();
void ScenarioIntro_StartMusic();

void GamePhase_ScenarioIntro(void);

#endif
