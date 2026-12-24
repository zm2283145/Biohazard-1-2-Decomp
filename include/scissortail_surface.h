#ifndef SCISSORTAIL_SURFACE_H
#define SCISSORTAIL_SURFACE_H

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0xC];
            u8 timersClear[8];      /* 0x0C */
            u8 pad14[0xB4 - 0x14];
            f32 scaleX;             /* 0xB4 */
            f32 scaleY;             /* 0xB8 */
            f32 scaleZ;             /* 0xBC */
            u8 padC0[0xF0 - 0xC0];
            f32 drawAlpha;          /* 0xF0 */
            u8 padF4[0x194 - 0xF4];
            s32 floorFlags;         /* 0x194 */
            u8 pad198[0x551 - 0x198];
            u8 shadowKind;          /* 0x551 */
            u8 shadowAlpha;         /* 0x552 */
            u8 shadowReady;         /* 0x553 */
            u8 pad554[ENM_VER(0xBC0, 0xBD8) - 0x554];
            f32 farRange;           /* 0xBC0 */
            u8 padBC4[ENM_VER(0xC2B, 0xC48) - ENM_VER(0xBC4, 0xBDC)];
            u8 startHidden;         /* 0xC2B */
            u8 padC2C[ENM_VER(0xC38, 0xC56) - ENM_VER(0xC2C, 0xC49)];
            u8 curItem;             /* 0xC38 */
            u8 padC39[ENM_VER(0xC70, 0xC8C) - ENM_VER(0xC39, 0xC57)];
            ThingVec4 baseSphere;   /* 0xC70 */
            u8 routeDone;           /* 0xC80 */
            u8 padC81[ENM_VER(0xCE8, 0xD00) - ENM_VER(0xC81, 0xC9D)];
            u8 recoilFlag;          /* 0xCE8 */
            u8 padCE9[ENM_VER(0xCFC, 0xD14) - ENM_VER(0xCE9, 0xD01)];
            u8 extraFlag;           /* 0xCFC */
            u8 padCFD[ENM_VER(0xD00, 0xD18) - ENM_VER(0xCFD, 0xD15)];
            f32 normal[3];          /* 0xD00 / 0xD18 */
            f32 point[3];           /* 0xD0C / 0xD24 */
            f32 tilt[4];            /* 0xD18 / 0xD30 */
            f32 floorY2;            /* 0xD28 / 0xD40 */
        };
    };
} ScissortailSurfaceView;

extern Vec3 D_006DE7C0;
extern f32 kTwoPi;
extern f32 D_00239D30;
extern void *D_006DE8A8[];
extern void *D_006DE960[];
extern ThingVec4 *D_006DE9A0[];
extern u8 gEnemySetsDead[];
extern u8 D_0071A050[];

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 alignKind);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void select_terminal_motion(Thing *t);
/* match: empty parameter list agrees with scissortail_steps.h while taking ScissortailSurfaceView *. */
void Scissortail_Init();
s32 Scissortail_CanStepSideways(ScissortailSurfaceView *t, s16 yaw, s8 side, f32 *normal);

#endif
