/* FILE 1 ONLY | game > game flow > room change > game_phase_playing_f1.c */
/* File 1's phase 2 (playing) and its scenario-ending test. */

#include "common.h"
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
#include "src/game/game_flow/room_change/game_phases.h"

extern u32 gCtrl[];        /* buttons pressed this frame */
extern u32 D_00306500[];   /* buttons held */
void clear_frame_callbacks(void);
void invalidate_local_registry_ownership(void);
s32 Game_IsScenarioEnding(void);

/* Phase 2: plays the game, or the map while it is open: runs the frame, counts the play time, and leaves for the
   message (4), the room change (3), the end of the scenario (12) or the exit (15) when asked.
   File 1 only. */
void GamePhase_Playing(void) {
#ifdef VERSION_F1_US_200
    /* SLUS_207.65 v2.00 asks setting 0x54 first, and closes the map when it is set. */
    if (disabled_feature_query_zero(0x54) != 0) {
        goto no_map;
    }
#endif
    if (gGame.mapOpen != 0) {
        func_006AE420(4, gGame.playerNo);
        gameplay_ui_update_dispatch();
        if (FIELD(&gGame, u8, 0xC7) == 2) {
            GamePhase_LeavePlay();
            clear_frame_callbacks();
            Frame_RunSystemFrames(3);
            GamePhase_Enter(GAME_PHASE_LEAVE_GAME);
            return;
        }
        goto map;
    }
#ifdef VERSION_F1_US_200
    goto play;
no_map:
    gGame.mapOpen = 0;
play:
#endif
    Game_UpdateFrame();
    if (Msg_IsUp() != 0) {
        goto play_msg;
    }
    if (Game_IsScenarioEnding() != 0) {
        goto scenario_end;
    }
    PlayTime_Count();
    gGame.playFrames++;
    if (gOptions.unk18 != 0) {
        close_status_menu();
        hide_virus_meter();
        gGame.unk2B = 1;
        GamePhase_Enter(GAME_PHASE_CHANGE_ROOM);
        if (is_session_offline() == 0) {
            if (FIELD(&gOptions, u8, 0xB7) != 0) {
                gGame.playFrames += 150;
            } else {
                gGame.playFrames += 360;
            }
        }
    }
    if (disabled_feature_query_zero(0x52) != 0 && (D_00306500[0] & 0x100)) {
        gGame.unk29 = 1;
    }
    if (gGame.unk29 != 0) {
        goto unk29_end;
    }
map:
#ifdef VERSION_F1_US_200
    if (disabled_feature_query_zero(0x54) != 0) {
        return;
    }
#endif
    if (get_session_mode_byte() != 1 && D_0023BB98 == 0) {
        if (FIELD(&gGame, u8, 0xC7) == 1) {
            gGame.mapOpen = 1;
        } else if (Map_IsBlocked(1) == 0) {
            if (gCtrl[0] & 0x4000) {
                if (gGame.mapOpen != 0) {
                    close_status_menu();
                }
                gGame.mapOpen ^= 1;
            }
        } else {
            if (gGame.mapOpen != 0) {
                close_status_menu();
            }
            gGame.mapOpen = 0;
        }
    }
    return;
unk29_end:
    gGame.unk2B = 1;
    gGame.unkA6 = 1;
    GamePhase_LeavePlay();
#ifndef VERSION_F1_US
    route_session_op_810AC0_or_812B80();    /* the US discs call it in the scenario end phase */
#endif
    GamePhase_Enter(GAME_PHASE_SCENARIO_END);
    return;
play_msg:
    invalidate_local_registry_ownership();
    GamePhase_LeavePlay();
    GamePhase_Enter(GAME_PHASE_PLAY_MESSAGE);
    return;
scenario_end:
    GamePhase_LeavePlay();
    stop_three_stream_channels();
    flSndAllStop();
#ifndef VERSION_F1_US
    route_session_op_810AC0_or_812B80();    /* the US discs call it in the scenario end phase */
#endif
    GamePhase_Enter(GAME_PHASE_SCENARIO_END);
}

/* Whether the scenario is ending (gGame.unkA6).
   File 1 only. */
s32 Game_IsScenarioEnding(void) {
    return gGame.unkA6;
}
