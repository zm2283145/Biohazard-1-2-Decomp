/* FILE 2 ONLY | include > crow_start_f2.h */
#ifndef CROW_START_F2_H
#define CROW_START_F2_H

#include "common.h"
#include "enemy_starts_and_first_steps_f2.h"

/* A crow, as far as the floor under it and where it began. */
typedef struct {
    u8 unk0[0xD28];
    f32 floorAt;        /* 0xD28 */
    u8 unkD2C[4];
    Vec3 home;          /* 0xD30 */
    u8 unkD3C[3];
    u8 waits;           /* 0xD3F */
} CrowStart;

extern FourFloats **D_00735054[];
extern s32 D_00249C6C[];
extern FourFloats **D_00735104[];
extern s32 D_0024A3F8[];

void Char_FindFloor();
void Crow_SetMotion(Thing *, s32, f32);
void Crow_StartStepTimersF2();
void activate_actor_animation_track_banks();
void Enemy_SetMotion(Thing *, s32, f32);
void Enemy_InitStepTimer();

void Crow_StartF2(ActorF2 *o);
void Crow_StartCopyF2(ActorF2 *o);

#endif
