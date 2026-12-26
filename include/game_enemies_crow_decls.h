/* BOTH GAMES | include > game_enemies_crow_decls.h */
#ifndef GAME_ENEMIES_CROW_DECLS_H
#define GAME_ENEMIES_CROW_DECLS_H

#include "common.h"
#include "npc.h"
#include "thing.h"

void Actor_BuildRotationFromTurns(s32 rx, s32 ry, s32 rz, f32 *m);

extern void (*D_006D7FB0[])(Thing *t);
extern void (*jtbl_006D8000[])(Thing *t);
extern void (*jtbl_006D7FE8[])(Thing *t);
extern void (*jtbl_006D8020[])(Thing *t);
extern void (*D_0071A1E0[])(Thing *t); /* File 2's hurt step table */
extern void (*D_0071A200[])(Thing *t); /* File 2's away step table */
void Crow_StartActionF2(Thing *t, s32 act, s32 step);
extern void (*jtbl_23A930)(Thing *t);
extern Npc gNpcPool[];
extern s8 D_006D8030[][3];      /* four rounds of three resting steps */
void Enemy_EnterActionStep(Thing *t, s32 act, s32 step);

#endif
