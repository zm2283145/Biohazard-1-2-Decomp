// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > game flow > room change > game_phase_resume_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's phase that goes on with the suspended game. */

#include "common.h"
#include "boot_info.h"
#include "game_phase_resume_f2.h"

/* Loads the room of the suspended game, puts back what was saved of it, fades in and goes on to phase 2. The start
   screen's choices are filled in from it, and the suspended game itself is cleared.
   Runs when GameTask_RunPhase calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void GamePhase_ResumeSuspendedGame(void) {
    DrawObjFull *o;
    s32 i;

    gOptions.unk10[2] = 1;
    gGame.unk64 = 1;
    D_0048AC10.speechRow = gSuspendedGame.speechRow;
    Room_ReloadResources();
    func_003529A0();
    gBootInfo.resume = 0;
    Room_FinishLoading();
    gGame.unk64 = 0;
    Camera_SetDefaults();
    func_00352E50();
    LevelFade_FromColour(0x10, 0xFF000000);
    GamePhase_Enter(GAME_PHASE_PLAYING);
    AdxDelete__Fv();
    select_font6_reset_text_workspace();
    gOptions.unk10[2] = 0;
    gBootInfo.playerCount = 1;
    gBootInfo.difficulty = gGame.difficulty;
    gBootInfo.scenario = gOptions.scenario;
    gBootInfo.playerCharacter[0] = gPlayers[0].character;
    gBootInfo.playerCostume[0] = gPlayers[0].costume;
    gBootInfo.playerModel[0] = gPlayers[0].npcModel;
    o = gPlayers;
    o++;
    for (i = 1; i < 4; i++, o++) {
        gBootInfo.partnerCharacter[i] = o->character;
        gBootInfo.partnerCostume[i] = o->costume;
        gBootInfo.partnerModel[i] = o->npcModel;
    }
    gBootInfo.partnerCount = gGame.unkBF - 1;
    gBootInfo.file = func_0034E4B0(gOptions.scenario);
    gOptions.unkB = 1;
    SuspendedGame_Clear();
    clear_extra_save_block();
}
