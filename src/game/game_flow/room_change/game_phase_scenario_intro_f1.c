// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > game flow > room change > game_phase_scenario_intro_f1.c */
/* File 1's phase 14: how a scenario begins, and its opening music. */

#include "common.h"
#include "characters.h"
#include "scenarios.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "src/game/game_flow/room_change/game_phases.h"

extern u32 D_0023BE14;          /* players */
extern u32 gCtrl[];        /* buttons pressed this frame (unsized: not $gp-relative) */
extern u8 D_00825400[][3];      /* (online) the players: character, ... */
extern char *D_006DA350[];      /* Outbreak's music by our character: without Mark */
extern char *D_006DA370[];      /* ... with Mark */
void start_owned_e3_mix_adx_on_channel_zero(s32 a);
s32 query_stream_channel_start_ready(s32 a);
void Movie_PlayOpening(void);
s32 Movie_GetState(void);
s32 Movie_IsRunning(void);
void conditionally_release_stream_start_wait(s32 a);
void Movie_Destroy(void);
void Script_RunRoomStart(void);
void ScenarioIntro_StartMusic(s16 a);
void Msg_ShowNext();           /* (s16, unused: one call passes nothing) */
void Msg_StartCuePlayback(void);
void Movie_PlayMessageMovies(void);
void Msg_RunFrame(void);
void route_registry_member_state_type_one_notice(s32 a);
void Scenario_SetFromBootInfo(GameState *g);

char D_0070ACC0[32] = "demo/s010101a.adx";

char D_0070ACE0[32] = "demo/s010100b.adx";

char D_0070AD00[32] = "demo/s010101c.adx";

char D_0070AD20[32] = "demo/s010101d.adx";

char D_0070AD40[32] = "demo/s010101e.adx";

char D_0070AD60[32] = "demo/s010101f.adx";

char D_0070AD80[32] = "demo/s010101g.adx";

char D_0070ADA0[32] = "demo/s010101h.adx";

char *D_006DA350[8] = {
    (char *)D_0070ACC0, (char *)D_0070ACE0, (char *)D_0070AD00, (char *)D_0070AD20, (char *)D_0070AD40,
    (char *)D_0070AD60, (char *)D_0070AD80, (char *)D_0070ADA0,
};

char D_0070ADC0[32] = "demo/s010100a.adx";

char D_0070ADE0[32] = "demo/s010100c.adx";

char D_0070AE00[32] = "demo/s010100d.adx";

char D_0070AE20[32] = "demo/s010100e.adx";

char D_0070AE40[32] = "demo/s010100f.adx";

char D_0070AE60[32] = "demo/s010100g.adx";

char D_0070AE80[32] = "demo/s010100h.adx";

char *D_006DA370[12] = {
    (char *)D_0070ADC0, (char *)D_0070ACE0, (char *)D_0070ADE0, (char *)D_0070AE00, (char *)D_0070AE20,
    (char *)D_0070AE40, (char *)D_0070AE60, (char *)D_0070AE80, NULL, (char *)0x42700000, NULL, (char *)0x42480000,
};

char D_0070AEA0[32] = "demo/s280001a.adx";

char D_0070AEC0[32] = "demo/s350100a.adx";

char D_0070AEE0[32] = "demo/s410000a.adx";

/* Phase 14, how a scenario begins: sets the scenario up, plays Outbreak's opening movie unless session mode 1 is on
   (a button press skips it), runs the room's start script and the opening messages with their music, then fades and
   goes to phase 1.
   File 1 only. */
void GamePhase_ScenarioIntro(void) {
    GameState *g = &gGame;
    u32 i;
    s32 n;

    switch (g->step) {
    case 0:
        Scenario_SetFromBootInfo(g);
        gGame.unk29 = 0;
        Game_InitSession();
        Scenario_LoadData();
        g->unkA = 0;
        g->unkC = 0;
        g->step++;
        break;
    case 1:
        if (get_session_mode_byte() == 1) {
            g->step += 5;
            break;
        }
        if (gOptions.scenario != SCENARIO_OUTBREAK) {
            g->step += 5;
            break;
        }
        g->timer = 0;
        g->step++;
        start_owned_e3_mix_adx_on_channel_zero(1);
        break;
    case 2:
        if (query_stream_channel_start_ready(0) != 0) {
            gOptions.unk3C =1;
            Movie_PlayOpening();
            g->step++;
        }
        break;
    case 3:
        if (Movie_GetState() == 2) {
            conditionally_release_stream_start_wait(0);
            g->step++;
        }
        break;
    case 4:
        if (Movie_IsRunning() == 0) {
            gOptions.unk3C =0;
            Movie_Destroy();
            g->timer = 0x28;
            g->step++;
            break;
        }
        if (g->unkA == 1) {
            gOptions.unk3C =0;
            Movie_Destroy();
            stop_three_stream_channels();
            g->timer = 0x5A;
            g->step++;
        }
        switch (gCtrl[0] & 0x8000) {
        case 0:
            break;
        default:
            g->unkA = 1;
            break;
        }
        break;
    case 5:
        if (--g->timer == 0) {
            g->step++;
            stop_three_stream_channels();
        }
        break;
    case 6:
        Script_RunRoomStart();
        if (disabled_feature_query_zero(0x62) == 0 && gMsgQueueReadPos != gMsgQueueWritePos) {
            ScenarioIntro_StartMusic(gMsgQueueReadPos);
            g->step++;
            break;
        }
        for (;;) {
            if (gMsgQueueReadPos == gMsgQueueWritePos) {
                break;
            }
            Msg_ShowNext(gMsgQueueReadPos);
        }
        g->unk28 = 0;
        g->unkCA = 0;
        g->step += 3;
        g->unkC = 5;
        break;
    case 7:
        if (query_stream_channel_start_ready(1) != 0) {
            gOptions.unk3C =1;
            if (gMsgQueueReadPos != gMsgQueueWritePos) {
                Msg_ShowNext(gMsgQueueReadPos);
                Msg_StartCuePlayback();
                Movie_PlayMessageMovies();
            }
            g->step++;
        }
        break;
    case 8:
        if (Movie_IsRunning() == 0) {
            g->step++;
            g->unkC = 10;
            g->unk28 = 0;
            g->unkCA = 0;
            Movie_Destroy();
            stop_three_stream_channels();
            clear_message_queue();
            break;
        }
        if (g->step2 == 0 && Movie_GetState() == 2) {
            conditionally_release_stream_start_wait(1);
            g->step2 = 1;
        }
        Msg_RunFrame();
#ifdef VERSION_F1_PAL
        if (g->step2 == 0) {    /* SLES_515.89 waits here until the film has started */
            break;
        }
#endif
        if (get_session_mode_byte() == 1) {
            n = 0;
            for (i = 0; i < D_0023BE14; i++) {
                if (g->unkCB & (1 << i)) {
                    n++;
                }
            }
            if (n == D_0023BE14) {
                Movie_Destroy();
                stop_three_stream_channels();
                break;
            }
        } else if (g->unkC != 0) {
            Movie_Destroy();
            stop_three_stream_channels();
            break;
        }
        if (gCtrl[0] & 0x8000) {
            if (get_session_mode_byte() == 1) {
                route_registry_member_state_type_one_notice(2);
            } else {
                g->unkC = 5;
            }
        }
        break;
    case 9:
        AreaFade_Start(6);
        if (--g->unkC == 0) {
            AreaFade_ResetAndClearPause();
            Players_RestoreRooms();
            GamePhase_Enter(GAME_PHASE_ENTER_ROOM);
        }
        break;
    }
}


/* Whether Mark is one of the players (online it reads the roster of four).
   File 1 only. */
s32 IsMarkInGame(void) {
    s32 i;

#ifndef VERSION_F1_PAL
    /* SLES_515.89 has no online play and no roster to read: it only looks at the players. */
    if (get_session_mode_byte() == 1) {
        for (i = 0; i < 4; i++) {
            if (D_00825400[i][0] == CHARACTER_MARK) {
                return 1;
            }
        }
        return 0;
    }
#endif
    for (i = 0; i < D_0023BE14; i++) {
        if (gPlayers[i].character == CHARACTER_MARK) {
            return 1;
        }
    }
    return 0;
}

/* Starts an opening tune on stream channel 1: Outbreak has one set of tunes by our character when Mark is not
   playing and another when he is; The Hive, Below Freezing Point and Decisions, Decisions have one each; Hellfire
   none.
   File 1 only. */
void ScenarioIntro_StartMusic(s16 a) {
    switch (gOptions.scenario) {
    case SCENARIO_OUTBREAK:
        if (IsMarkInGame() == 0) {
            prepare_stream_channel_afs_start(1, 0, (s32)D_006DA350[gPlayers[gGame.playerNo].character], 0);
        } else {
            prepare_stream_channel_afs_start(1, 0, (s32)D_006DA370[gPlayers[gGame.playerNo].character], 0);
        }
        break;
    case SCENARIO_HELLFIRE:
        break;
    case SCENARIO_THE_HIVE:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEA0, 0);
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEC0, 0);
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        prepare_stream_channel_afs_start(1, 0, (s32)D_0070AEE0, 0);
        break;
    }
}
