/* FILE 2 ONLY | game > game flow > room change > game_phase_playing_f2.c */
/* File 2's phase 2 (playing) with the map, and its scenario-ending test. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamecond.h"
#include "job.h"
#include "sce.h"
#include "task.h"
#include "tim2.h"
#include "src/game/game_flow/room_change/game_phases.h"

s32 pad0_is_dualshock2(void);
extern u32 gCtrl[];            /* buttons pressed this frame */
extern s16 D_0024ADA8;
s32 Map_IsBlocked(s32 unused);

/* Outside session mode 1, opens the map (which pauses the game) when the pad in port 0 is not a DualShock 2.
   File 2 only. */
void Map_OpenIfPadNotDualShock(void) {
    if (get_session_mode_byte() != 1 && gGame.mapOpen == 0 && pad0_is_dualshock2() == 0) {
        gGame.mapOpen ^= 1;
    }
}

/* Outside session mode 1, and while D_0024ADA8 is 0, opens or closes the map: it stays open while byte 0xC7 of the
   game state is 1 and closes while Map_IsBlocked says so; otherwise button 0x4000 toggles it, or a missing DualShock
   2 opens it.
   File 2 only. */
void Map_UpdateOpenClose(void) {
    if (get_session_mode_byte() != 1 && D_0024ADA8 == 0) {
        if (gGame.unkC7[0] == 1) {
            gGame.mapOpen = 1;
        } else if (Map_IsBlocked(1) == 0) {
            if (gCtrl[0] & 0x4000) {
                if (gGame.mapOpen != 0) {
                    close_status_menu();
                }
                gGame.mapOpen ^= 1;
            } else {
                Map_OpenIfPadNotDualShock();
            }
        } else {
            if (gGame.mapOpen != 0) {
                close_status_menu();
            }
            gGame.mapOpen = 0;
        }
    }
}

/* Returns the game state's byte 0xA6.
   File 2 only. */
s8 Game_IsScenarioEnding(void) {
    return gGame.unkA6;
}
