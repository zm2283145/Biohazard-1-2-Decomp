// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > room change > game_phase_scenario_intro_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's phase before the first room: the intro of the scenario. */

#include "common.h"
#include "enums/scenario.h"
#include "game_phase_scenario_intro_f2.h"

const char D_00752720[32] = "demo\\s400000a.adx";

/* Loads the scenario, plays its intro and the messages of its start until they end or everyone skips them, then goes to
   phase 1.
   match: a goto here, as the original jumps the same way.
   Runs when GameTask_RunPhase calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void GamePhase_ScenarioIntro(void) {
    GameState *g = &gGame;
    char name[256];
    u32 i;
    u32 n;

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
        g->unkCC[2] = 0;
        g->unkCC[3] = 0;
        if (gOptions.scenario != SCENARIO_WILD_THINGS) {
            g->step += 5;
            break;
        }
        func_00341B20();
        g->timer = 0;
        g->step++;
        strcpy(name, D_00752720);
        prepare_stream_channel_afs_start(0, 0, (s32)name, 0);
        break;
    case 2:
        if (query_stream_channel_start_ready(0) != 0) {
            gOptions.unk3C = 1;
            Movie_PlayOpening(0);
            g->step++;
        }
        break;
    case 3:
        if (func_34D9D0() == 2) {
            conditionally_release_stream_start_wait(0);
            g->step++;
        }
        break;
    case 4:
        if (func_34DA30() == 0) {
            gOptions.unk3C = 0;
            func_34D560();
            g->timer = 10;
            g->step++;
            break;
        }
        if (get_session_mode_byte() == 1) {
            n = 0;
            for (i = 0; i < D_0023BE14; i++) {
                if (g->unkCC[2] & (1 << i)) {
                    n++;
                }
            }
            if (n == D_0023BE14) {
            stop:
                gOptions.unk3C = 0;
                func_34D560();
                stop_three_stream_channels();
                g->timer = 10;
                g->step++;
            }
        } else if (g->unkC != 0) {
            goto stop;
        }
        if (gCtrl[0] & 0x8000) {
            if (get_session_mode_byte() == 1) {
                Session_SendPlayerNotice(1);
            } else {
                g->unkC = 1;
            }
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
        g->msgPlaying = 0;
        ((GameMessageUp *)g)->unkD0 = 0;
        g->step += 3;
        g->unkC = 5;
        break;
    case 7:
        if (query_stream_channel_start_ready(0) != 0) {
            gOptions.unk3C = 1;
            if (gMsgQueueReadPos != gMsgQueueWritePos) {
                Msg_ShowNext(gMsgQueueReadPos);
                Msg_StartCuePlayback();
                func_34D220();
            }
            g->step++;
            g->step2 = 0;
        }
        break;
    case 8:
        if (func_34DA30() == 0) {
            g->step++;
            g->unkC = 10;
            g->msgPlaying = 0;
            ((GameMessageUp *)g)->unkD0 = 0;
            func_34D560();
            stop_three_stream_channels();
            clear_message_queue();
            break;
        }
        if (g->step2 == 0) {
            if (func_34D9D0() == 2) {
                conditionally_release_stream_start_wait(0);
                g->step2 = 1;
            }
            g->unkC = 0;
        }
        Msg_RunFrame();
        if (get_session_mode_byte() == 1) {
            n = 0;
            for (i = 0; i < D_0023BE14; i++) {
                if (g->unkCC[3] & (1 << i)) {
                    n++;
                }
            }
            if (n == D_0023BE14) {
            end:
                func_34D560();
                stop_three_stream_channels();
                g->step++;
                g->unkC = 10;
                g->msgPlaying = 0;
                ((GameMessageUp *)g)->unkD0 = 0;
                func_34D560();
                stop_three_stream_channels();
                clear_message_queue();
                break;
            }
        } else if (g->unkC != 0 && g->step2 != 0) {
            goto end;
        }
        if ((gCtrl[0] & 0x8000) && g->step2 != 0) {
            if (get_session_mode_byte() == 1) {
                Session_SendPlayerNotice(2);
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
            GamePhase_Enter(1);
        }
        return;
    }
}
