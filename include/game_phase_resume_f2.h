/* FILE 2 ONLY | include > game_phase_resume_f2.h */
#ifndef GAME_PHASE_RESUME_F2_H
#define GAME_PHASE_RESUME_F2_H

#include "common.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "room_change_decls.h"
#include "world_state.h"

typedef struct {
    u8 unk0[0x21D];
    u8 speechRow;
} SavedSpeech;

extern SavedSpeech gSuspendedGame;

void func_00352E50(void);
void SuspendedGame_Restore(void);
void SuspendedGame_Clear(void);
s32 Score_FindResultPage(s32);
void clear_extra_save_block(void);

void GamePhase_ResumeSuspendedGame(void);

#endif
