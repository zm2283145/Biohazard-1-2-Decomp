#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_run_hurt_step_f2.h */
#ifndef CHAR_RUN_HURT_STEP_F2_H
#define CHAR_RUN_HURT_STEP_F2_H

#include "object.h"
#include "common.h"

/* A character, as far as what a hit changes. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[0xC4 - 0xC];
    f32 lean;           /* 0xC4 */
    u8 unkC8[0x115 - 0xC8];
    u8 looks;           /* 0x115 */
    u8 unk116[0x544 - 0x116];
    s16 unk544;
    u16 unk546;
    u8 unk548[3];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0xBA8 - 0x54C];
    s32 unkBA8;
    u8 unkBAC[0xBB8 - 0xBAC];
    s32 flags;          /* 0xBB8 */
    s32 state;          /* 0xBBC */
    u8 unkBC0[0xBE8 - 0xBC0];
    u8 unkBE8;
    u8 unkBE9[0xFB8 - 0xBE9];
    s16 cameraBefore;   /* 0xFB8 */
    s8 cameraKept;      /* 0xFBA */
} HurtCharacter;



s32 is_locally_controlled_actor();
void Char_SaveStart();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void Actor_SetTrackRestartMarks();
void Actor_StepFall();
void Actor_StepHitThenDie();
void Char_DieFromAttackA();
void Char_DieFromAttackB();
void Char_DieFromAttackC();
void Char_DieFromAttackD();
void Char_DieFromAttackE();
void Char_DieFromBlowAhead();
void Char_ForwardSetModel();
void Char_KillAndDropItems();
void Char_StartStanding();
void Char_StepBlownAway();
void Char_StepCryAndPlayMotion();
void Char_StepFallAndKnockDown();
void Char_StepGetUp();
void Char_StepHitTurned();
void Char_StepKnockedDownByHitter();
void Char_StepMotionKind144();
void Char_StepShoved();
void Char_StepShoved2();
void Char_StepShoved3();
void Char_StepShoved4();
void Char_StepShovedRandomSide();
void Char_StepSideDrop();
void Char_StepStruckF2();
void Char_StepSweptOff();
void f2_func_0059F8D0();

void Char_RunHurtStep(HurtCharacter *o);

#endif
#endif
