/* FILE 2 ONLY | include > dog_slope_f2.h */
#ifndef DOG_SLOPE_F2_H
#define DOG_SLOPE_F2_H

#include "common.h"
#include "vu0.h"
#include "clearbytes.h"

/* A dog, as far as how it stands on the floor. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x2C];
    f32 pos[3];         /* 0x38 */
    f32 prevPos[3];     /* 0x44 */
    u8 unk50[0x40];
    s16 rot[3];         /* 0x90 */
    u8 unk96[0xDA];
    f32 floorY;         /* 0x170 */
    u8 floorKind;       /* 0x174 */
    u8 unk175[0xA48];
    u8 noFloor;         /* 0xBBD */
    u8 unkBBE[0xDA];
    f32 length;         /* 0xC98 */
} SlopeActor;

extern u16 gOptionsScenario[];
extern f32 D_0024928C;
extern f32 D_00249140;

void func_003404F0();
f32 Coll_GetFloorHeight();

void Dog_PitchToSlope(SlopeActor *t);

#endif
