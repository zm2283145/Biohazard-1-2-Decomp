#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > enemy_shoot_at_player_f2.h */
#ifndef ENEMY_SHOOT_AT_PLAYER_F2_H
#define ENEMY_SHOOT_AT_PLAYER_F2_H

#include "common.h"
#include "object.h"
#include "actor_f2.h"
#include "vu0.h"

/* How far beside the player a shot goes, and to which side. */
typedef struct {
    f32 far;
    s16 turn;
} ShooterAim;

/* The turn of a shot. */
typedef struct {
    s16 v[4];
} ShotTurn;

/* The model of the shooter, as far as its chest. */
typedef struct {
    u8 unk0[0x84C];
    Mat44 *chest;
} ShooterModel;

/* An enemy that shoots: where its shots go. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    u8 unkE[4];
    s16 wait;           /* 0x12 */
    u8 unk14[0x24];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0xC];
    Mat44 mtx;          /* 0x50 */
    s16 rot[4];         /* 0x90 */
    u8 unk98[0xC43 - 0x98];
    u8 targetIndex;     /* 0xC43 */
    u8 unkC44[0xCF0 - 0xC44];
    f32 aimFar[4];      /* 0xCF0 */
    s16 aimTurn[4];     /* 0xD00 */
} Shooter;

extern ShooterAim D_0073E790[][4];
extern s16 D_0024B220;
extern u8 D_0024B1D0;
extern DrawObjFull gPlayers[];

u8 Char_IsAvailableToEnemy();
void Mtx_SetAngles(s32 x, s32 y, s32 z, Mat44 *m);
u16 random_number(s32 n);
s32 Actor_IsPlayerInClearLine();
s32 func_005AF2E0(void *o, Mat44 *m, Vec3 *at, u32 kind);
void request_spatial_actor_sound_bank12();
void Geom_PitchAndHeadingTo(s16 *out, f32 *from, f32 *to);
void Vec_RotateByAngles();
void Effect_StartThreeGroundEffects();
void Shot_Create();

void Enemy_StepShootAtPlayer(Shooter *o);

#endif
#endif
