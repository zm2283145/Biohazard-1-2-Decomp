#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_step_walk_while_aiming_f2.h */
#ifndef CHAR_STEP_WALK_WHILE_AIMING_F2_H
#define CHAR_STEP_WALK_WHILE_AIMING_F2_H

#include "common.h"
#include "object.h"
#include "game.h"
#include "motion_ref.h"

/* A weapon, as far as its kind. */
typedef struct {
    u8 kind;
    u8 unk1[0x43];
} WalkerWeaponRow;

/* A character, as far as how it walks and aims. */
typedef struct {
    u8 unk0[3];
    u8 index;           /* 0x03 */
    u8 unk4[0x34];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x4C];
    s16 rot[4];         /* 0x90 */
    u8 unk98[0x520 - 0x98];
    s16 upperMotion;    /* 0x520 */
    u8 unk522[0xBB2 - 0x522];
    u8 condition;       /* 0xBB2 */
    u8 unkBB3[0xBE6 - 0xBB3];
    s16 walkAngle;      /* 0xBE6 */
    u8 unkBE8[0xCB8 - 0xBE8];
    u16 weaponKind;     /* 0xCB8 */
    u8 unkCBA[0xD78 - 0xCBA];
    f32 lastPos[3];     /* 0xD78 */
    u8 unkD84[0xFAA - 0xD84];
    s16 cameraTurn;     /* 0xFAA */
    u8 unkFAC[0xC];
    s16 cameraBefore;   /* 0xFB8 */
    s8 cameraKept;      /* 0xFBA */
} AimWalker;

extern WalkerWeaponRow D_006E5945[];
extern u16 D_007194D0[][4];

s16 Geom_HeadingTo(const f32 *a, const f32 *b);
f32 Char_GetMotionLoopFrame();
MotRef*Char_GetMotionRef();
void Actor_SetTrackRestartMarks();
void func_005A5000(void *o, void *m, f32 a, f32 b, s32 slot);

s32 Char_StepWalkWhileAiming(AimWalker *o);

#endif
#endif
