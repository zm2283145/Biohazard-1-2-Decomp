/* FILE 2 ONLY | include > enemy_starts_and_deaths_f2.h */
#ifndef ENEMY_STARTS_AND_DEATHS_F2_H
#define ENEMY_STARTS_AND_DEATHS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

/* Some bytes of enemy type 45. */
typedef struct {
    u8 unk0[0xD29];
    u8 unkD29;
    u8 unkD2A[0x11];
    u8 unkD3B;
    u8 unkD3C;
    u8 unkD3D;
    u8 unkD3E[0x1C];
    u8 unkD5A;
} Enemy45Bytes;

/* Enemy type 60, as far as its marks. */
typedef struct {
    u8 unk0[0xD60];
    s16 unkD60;
    s16 unkD62;
    u8 unkD64[0xA];
    s16 unkD6E;
} Enemy60Marks;

/* Enemy type 44, as far as the marks of its two parts. */
typedef struct {
    u8 unk0[0xD28];
    f32 unkD28;
    u8 unkD2C[4];
    f32 unkD30;
    s32 unkD34;
    u8 unkD38[8];
    s16 unkD40;
    s16 unkD42;
    s16 unkD44;
} Enemy44Marks;

extern DrawObjFull gPlayers[];
extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern EnemyRowByte D_0071A069[];
extern EnemyRowByte gEnemySetsDead[];
extern u32 gEventFlags[];
extern EnemyRowByte D_0071A052[];
extern ActorF2 *D_0024B298;
extern EnemyRowByte gEnemySetsStartDelay[];
extern u8 D_24B100[8];
extern s32 D_249AF8[4];
extern s32 D_249AFC[4];
extern FourFloats **D_007350F4[4];
extern u8 D_24B108[8];
extern s32 D_24A600[4];
extern s32 D_24A604[4];
extern FourFloats *D_24A608[4];
extern s16 D_0024B2A4;
extern s32 D_00707D74[4];
extern s32 D_24A324[4];
extern FourFloats **D_007350EC[4];
extern s32 D_249C10[4];
extern s32 D_249C14[4];
extern FourFloats *D_249C18[4];

void Enemy45_SetStepTimers();
void request_spatial_actor_sound_bank12();
u16 random_number(s32 n);
void EvFlag_PutAsOurs(s32 id, s32 on);
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Enemy45_GoOnWithMotion();
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
f32 Enemy44_HurtFirstPart();
void func_0057A6E0();
void RegisLicker_SetStepTimers(Thing *t);
void RegisLicker_StartFirstMotion();

void RegisLicker_Init();
void Enemy45_Start(ActorF2 *o);
void Enemy60_Start(ActorF2 *o);
void Enemy44_Start(ActorF2 *o);
void Enemy13_StepDie(ActorF2 *o);
void Enemy35_StepDie(ActorF2 *o);

#endif
