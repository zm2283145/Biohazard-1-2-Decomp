// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > play_phase_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's phase of play. */

#include "common.h"
#include "play_phase_f2.h"

/* Runs a frame of play: the game, or only the menus over it; goes to the status phase, or leaves play when the scenario
   ends, a message is up or the game is left.
   match: a goto here, as the original jumps the same way.
   Runs when GameTask_RunPhase calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void GamePhase_RunPlay(void) {
    s32 i;
    DrawObjFull *p;

    D_4912CA[0] = 0;
    D_491371[0] = D_491364[0];
    if (D_491347[0] == 1 && D_491346[0] == 1) {
        set_background_colour(0);
        D_4912CA[0] = 1;
    } else if (D_0048C01D[7] != 0) {
        for (p = gPlayers, i = 0; i < 8; i++, p++) {
            copy_mapped_input_to_actor(p);
        }
        func_006AE420(4, gGamePlayerNo[0]);
        gameplay_ui_update_dispatch();
        if (get_session_mode_byte() != 1 && D_0024ADA8 == 0 && D_491371[0] != D_491364[0]) {
            return;
        }
        goto map;
    } else {
        Game_UpdateFrame();
        if (Msg_IsUp() == 0) {
            if (Game_IsScenarioEnding() == 0) {
                PlayTime_Count();
                D_4912B8[0]++;
                D_491368[0]++;
                if (D_3137B8[0] != 0) {
                    close_status_menu();
                    hide_virus_meter();
                    D_4912CB[0] = 1;
                    GamePhase_Enter(3);
                    if (get_session_mode_byte() == 1) {
                        if (D_313867[0] != 0) {
                            D_4912B8[0] += 150;
                            D_491368[0] += 150;
                        } else {
                            D_4912B8[0] += 360;
                            D_491368[0] += 360;
                        }
                    }
                }
                if (D_4912C9[0] == 0) {
                map:
                    Map_UpdateOpenClose();
                    return;
                }
                set_background_colour(0);
                D_4912CB[0] = 1;
                D_491346[0] = 1;
                GamePhase_LeavePlay();
                stop_three_stream_channels();
                flSndAllStop();
                clear_frame_callbacks();
                GamePhase_Enter(12);
                return;
            }
        } else {
            set_background_colour(0);
            invalidate_local_registry_ownership();
            GamePhase_LeavePlay();
            GamePhase_Enter(4);
            return;
        }
    }
    set_background_colour(0);
    GamePhase_LeavePlay();
    stop_three_stream_channels();
    flSndAllStop();
    clear_frame_callbacks();
    GamePhase_Enter(12);
}
