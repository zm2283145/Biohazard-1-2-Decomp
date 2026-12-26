/* FILE 2 ONLY | include > play_phase_f2.h */
#ifndef PLAY_PHASE_F2_H
#define PLAY_PHASE_F2_H

#include "common.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern u8 gGamePlayerNo[];
extern u8 D_4912CA[];
extern u8 D_491364[];
extern u8 D_491371[];
extern s8 D_491347[];
extern s8 D_491346[];
extern s16 D_0024ADA8;
extern s32 D_4912B8[];
extern s32 D_491368[];
extern u8 D_3137B8[];
extern u8 D_4912CB[];
extern u8 D_313867[];
extern s8 D_4912C9[];
extern u8 D_0048C01D[];

s32 get_session_mode_byte(void);

void GamePhase_RunPlay(void);

#endif
