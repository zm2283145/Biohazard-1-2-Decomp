// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > room change > game_phase_run_ending_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* What File 2 does when a game is over, alone. */

#include "common.h"
#include "game_phase_run_ending_f2.h"

/* Runs the end of a game played alone: the film for being dead, for going on or for the ending with its names, then
   the result. Start skips a film.
   File 2 only. */
void GamePhase_RunEnding(void) {
    EndingWork *g;

    set_background_colour(0);
    if (get_session_mode_byte() == 1) {
        GamePhase_RunEndingOnline();
        return;
    }
    g = &gGame;
    switch (D_4912A1[0]) {
    case 0:
        route_session_op_810AC0_or_812B80();
        D_308073[0] = D_3137BA[0];
        D_308076[0] = Score_FindResultPage(D_3137BA[0]);
        if (g->unkA6 != 0 && g->unkA7 != 0) {
            clear_frame_callbacks();
            g->step = 3;
            break;
        }
        if (D_30809A[0] == 0) {
            D_313879[0] = 0;
        }
        clear_frame_callbacks();
        switch (D_3137BA[0]) {
        case 6:
            g->step = 10;
            stop_three_stream_channels();
            break;
        case 0x28:
        case 0xA:
        case 0x1A:
        case 0xF:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x1B:
        case 0x1D:
        case 0x1E:
        case 0x14:
            g->step = 6;
            stop_three_stream_channels();
            break;
        default:
            g->timer = 30;
            g->step = 9;
            break;
        }
        break;
    case 1:
        if (func_1BB080() != 0) {
            set_background_colour(0);
            g->step++;
        }
        break;
    case 2:
        flSndAllStop();
        stop_three_stream_channels();
        Effect_ReleaseMovie();
        GamePhase_Enter(0xD);
        break;
    case 3:
        D_4912DB[0] = 1;
        play_game_over_movie();
        g->timer = 150;
        g->step++;
        break;
    case 4:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(0);
            Fade_ResetAll();
            g->timer = 0;
            g->step++;
        }
        break;
    case 5:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        } else if (D_3136E0[0] & 0x8000) {
            stop_three_stream_channels();
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        }
        break;
    case 6:
        if (Scenario_IsSpecial(D_3137BA[0]) != 0) {
            play_survivor_movie();
        } else {
            play_continue_movie();
        }
        g->timer = 150;
        Fade_ResetAll();
        g->step++;
        break;
    case 7:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer <= 0) {
            restore_channel_level_and_unpause(0);
            g->timer = 0;
            g->step++;
        }
        break;
    case 8:
        if (Movie_IsRunning() == 0) {
            Movie_Destroy();
            g->timer = 30;
            g->step++;
        } else if (D_3136E0[0] & 0x8000) {
            stop_three_stream_channels();
            D_3137DC[0] = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step++;
        }
        break;
    case 9:
        if (--g->timer <= 0) {
            flSndAllStop();
            stop_three_stream_channels();
            Effect_ReleaseMovie();
            route_session_op_810AC0_or_812B80();
            GamePhase_Enter(0xD);
        }
        break;
    case 10:
        prepare_stream_channel_afs_start(0, 0, (s32)D_00752450, 0);
        g->timer = 150;
        g->step++;
    case 11:
        g->timer--;
        if (query_stream_channel_start_ready(0) != 0 || g->timer == 0) {
            play_ending_movie(0);
            g->timer = 150;
            g->step++;
        }
        break;
    case 12:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
            conditionally_release_stream_start_wait(0);
            g->step++;
        }
        break;
    case 13:
        if (Movie_IsRunning() == 0) {
            D_3137DC[0] = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        } else if (D_3136E0[0] & 0x8000) {
            stop_three_stream_channels();
            D_3137DC[0] = 0;
            Movie_Destroy();
            g->timer = 10;
            g->step++;
        }
        break;
    case 14:
        if (--g->timer == 0) {
            register_unique_render_callback_up(draw_queued_messages);
            play_movie_sound(D_47C8E0[D_4912BD[0]].v);
            g->timer = 150;
            g->step++;
        }
        break;
    case 15:
        g->timer--;
        if (query_stream_channel_start_ready(0) == 1 || g->timer == 0) {
            play_ending_movie(D_47C8E0[D_4912BD[0]].v + 1);
            g->timer = 150;
            g->step++;
        }
        break;
    case 16:
        g->timer--;
        if (Movie_GetState() == 2 || g->timer == 0) {
            func_1C2920();
            conditionally_release_stream_start_wait(0);
            g->step++;
        }
        break;
    case 17:
        if (Movie_IsRunning() == 0) {
            D_3137DC[0] = 0;
            Movie_Destroy();
            g->timer = 30;
            g->step = 9;
        } else {
            TimedText_Update();
            if (D_3136E0[0] & 0x8000) {
                unregister_render_callback(draw_queued_messages);
                clear_message_queue();
                D_3137DC[0] = 0;
                Movie_Destroy();
                g->timer = 30;
                g->step = 9;
            }
        }
        break;
    }
}
