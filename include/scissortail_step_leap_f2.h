#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > scissortail_step_leap_f2.h */
#ifndef SCISSORTAIL_STEP_LEAP_F2_H
#define SCISSORTAIL_STEP_LEAP_F2_H

#include "object.h"
#include "common.h"
#include "vu0.h"

/* The scissortail, as far as its leap. */
typedef struct {
    u8 unk0[0x8 - 0x0];
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    u8 unk10[0x24 - 0x10];
    void *target;       /* 0x24 */
    u8 unk28[0x38 - 0x28];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x90 - 0x44];
    s16 rot[3];         /* 0x90 */
    u8 unk96[0xA8 - 0x96];
    Vec3 step;          /* 0xA8 */
    u8 unkB4[0x115 - 0xB4];
    u8 unk115;
    u8 unk116[0x170 - 0x116];
    f32 floorY;         /* 0x170 */
    u8 unk174[0x1E4 - 0x174];
    f32 unk1E4;
    u8 unk1E8[0xB36 - 0x1E8];
    u8 unkB36;
    u8 unkB37;
    u8 unkB38[0xBBD - 0xB38];
    u8 unkBBD;
    u8 unkBBE[0xBF4 - 0xBBE];
    s16 unkBF4;
    u8 unkBF6[0xC5C - 0xBF6];
    f32 unkC5C;
    u8 unkC60[0xCB0 - 0xC60];
    s32 unkCB0;
} ScissortailLeaper;

/* How fast the leap goes ahead and up. */
typedef struct {
    f32 v[2];
} LeapSpeeds;

extern LeapSpeeds D_00249CD8;
extern u8 D_0024B1D0;
extern f32 D_00239D30;
extern f32 D_002492CC;

void Scissortail_StartMotion();
void Actor_SetTrackRestartMarks();
void Sound_StartFromBank();
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
s16 S16_ClampAbs(s16, s16);
s32 Enemy_TakeCachedTarget();
s32 Char_IsInFrontOf();
void Scissortail_SetAction();
void Scissortail_ReactToTarget();

void Scissortail_StepLeap(ScissortailLeaper *o);

#endif
#endif
