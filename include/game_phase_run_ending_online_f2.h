#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > game_phase_run_ending_online_f2.h */
#ifndef GAME_PHASE_RUN_ENDING_ONLINE_F2_H
#define GAME_PHASE_RUN_ENDING_ONLINE_F2_H

#include "common.h"

/* The game, as far as the step of the ending online. */
typedef struct {
    u8 unk0;
    s8 step;            /* 0x01 */
    u8 unk2[6];
    s16 timer;          /* 0x08 */
    u8 unkA[0xA6 - 0xA];
    s8 unkA6;
    s8 unkA7;
    u8 unkA8[0xCD - 0xA8];
    s8 link;            /* 0xCD */
} OnlineEndingWork;

/* The character of each player. */
typedef struct {
    u8 v;
    u8 unkU[0x10FF];
} OnlineCharacterRow;

extern OnlineEndingWork gGame;
extern s8 D_4912A1[];
extern s8 D_49136D[];
extern u8 D_308073[];
extern u8 D_308076[];
extern u16 D_3137BA[];
extern u8 D_4912DB[];
extern s32 D_3136E0[];
extern u8 D_3137DC[];
extern char D_00752450[];
extern OnlineCharacterRow D_47C8E0[];
extern u8 D_4912BD[];

void set_background_colour();
s32 count_pending_send_bytes();
void func_7D6EA0();
void ErrorPicture_Load();
void AreaFade_Start();
void ErrorPicture_Draw();
void ErrorPicture_Release();
void LevelFade_Stop();
void Backdrop_Init();
void Letterbox_Start();
void TexCache_FreeAll();
void route_session_op_810AC0_or_812B80();
s32 Score_FindResultPage();
void clear_frame_callbacks();
void stop_three_stream_channels();
s32 func_1BB080();
void flSndAllStop();
void Effect_ReleaseMovie();
void GamePhase_Enter();
void play_game_over_movie();
s32 Movie_GetState();
s32 restore_channel_level_and_unpause();
void Fade_ResetAll();
s32 Movie_IsRunning();
void Movie_Destroy();
s32 Scenario_IsSpecial();
void play_survivor_movie();
void play_continue_movie();
void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b);
s32 query_stream_channel_start_ready();
void play_ending_movie();
void conditionally_release_stream_start_wait();
void register_unique_render_callback_up();
void draw_queued_messages();
void play_movie_sound();
void func_1C2920();
void TimedText_Update();
void unregister_render_callback();
void clear_message_queue();

void GamePhase_RunEndingOnline(void);

#endif
#endif
