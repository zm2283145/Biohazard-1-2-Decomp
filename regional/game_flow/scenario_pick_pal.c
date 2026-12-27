/* PAL FILE 1 ONLY | regional > game flow > scenario_pick_pal.c */
/* Where a game starts, on SLES_515.89. The Japanese File 1 has no function of this kind: it takes the scenario from
   the boot information (Scenario_SetFromBootInfo, src/game/game_flow/game_setup/game_setup.c) and reads the start
   rooms inside Scenario_LoadPlayerAndRoomAssets. The PAL disc sits this function between Game_InitSession and
   Scenario_LoadData (src/game/game_flow/game_setup/game_start.c). */

#include "common.h"
#include "options.h"
#include "game.h"

s32 get_session_mode_byte(void);
s32 is_session_submode_1_or_2(void);

/* The start of a game played alone, by the game's mode: {scenario, room, 0, 0}. */
extern u8 gStartRooms[][4];
/* The start of a game played together, by the game's mode: for each player four bytes, {scenario, scenario again,
   room, 0}. The same table Game_InitSession reads. */
extern u8 *gStartRoomsByPlayer[];

/* Sets the scenario and the room the game starts in, from the start table of the game's mode.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: PAL. */
void Scenario_SetStartFromMode(GameState *g) {
    s32 mode = g->unk20[g->unk27];
    u8 *ids;

    if (is_session_submode_1_or_2() == 0) {
        ids = gStartRooms[mode];
    } else {
        get_session_mode_byte();
        ids = gStartRoomsByPlayer[mode];
        ids += gGame.playerNo * 4;
        gOptions.scenario = *ids;
        ids++;
    }
    gOptions.scenario = ids[0];
    gOptions.room = ids[1];
}
