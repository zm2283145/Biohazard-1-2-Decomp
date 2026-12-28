// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_step_walk_while_aiming_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's characters walk while they aim. */

#include "common.h"
#include "char_step_walk_while_aiming_f2.h"

u16 D_007194D0[4][4] = {
    {0x2008, 0x2009, 0x201E, 0x201F},
    {0x2043, 0x2044, 0x2045, 0x2046},
    {0x2048, 0x2049, 0x204E, 0x204F},
    {0, 0, 0, 0},
};

/* Walks on while the weapon stays up: the legs play the motion of the way they go, the upper body that of the weapon.
   File 2 only. */
s32 Char_StepWalkWhileAiming(AimWalker *o) {
    MotRef ref;
    s16 angle;
    u8 cond;
    s32 row;
    u32 diff;
    f32 frame;

    angle = o->walkAngle;
    cond = o->condition;
    switch (D_006E5945[o->weaponKind].kind) {
    case 2:
        row = 0;
    case 7:
        row = 0;
        break;
    case 5:
        row = 1;
    case 4:
        row = 1;
        break;
    default:
        row = 2;
        break;
    }
    if (o->index == gGame.playerNo) {
        if (o->cameraKept != 0) {
            angle += (s16)((o->cameraTurn & 0xFFF0) - (o->cameraBefore & 0xFFF0));
        }
    } else {
        angle = Geom_HeadingTo(o->pos, o->lastPos);
    }
    diff = (angle - o->rot[1]) & 0xFFFF;
    if (diff < 0x2000 || diff >= 0xE000) {
        if (o->upperMotion == D_007194D0[row][0]) {
            return 1;
        }
        if (o->upperMotion == D_007194D0[row][3] && diff <= 0x1FFF && diff >= 0x18E4) {
            return 1;
        }
        if (o->upperMotion == D_007194D0[row][2] && diff > 0xE000 && diff <= 0xE71B) {
            return 1;
        }
        o->condition = 0;
        frame = Char_GetMotionLoopFrame(o, (u16)(*(s16 *)&D_007194D0[row][0]), 0);
        ref = *Char_GetMotionRef(o, D_007194D0[row][0]);
        o->condition = cond;
        o->upperMotion = D_007194D0[row][0];
    } else if (diff >= 0x2000 && diff <= 0x5FFF) {
        if (o->upperMotion == D_007194D0[row][3]) {
            return 1;
        }
        if (o->upperMotion == D_007194D0[row][0] && diff <= 0x271B) {
            return 1;
        }
        if (o->upperMotion == D_007194D0[row][1] && diff >= 0x58E4) {
            return 1;
        }
        o->condition = 0;
        frame = Char_GetMotionLoopFrame(o, (u16)(*(s16 *)&D_007194D0[row][0]), 0);
        ref = *Char_GetMotionRef(o, D_007194D0[row][3]);
        o->condition = cond;
        o->upperMotion = D_007194D0[row][3];
    } else if (diff >= 0x6000 && diff <= 0x9FFF) {
        if (o->upperMotion == D_007194D0[row][1]) {
            return 1;
        }
        if (o->upperMotion == D_007194D0[row][3] && diff <= 0x671B) {
            return 1;
        }
        if (o->upperMotion == D_007194D0[row][2] && diff >= 0x98E4) {
            return 1;
        }
        o->condition = 0;
        frame = Char_GetMotionLoopFrame(o, (u16)(*(s16 *)&D_007194D0[row][0]), 0);
        ref = *Char_GetMotionRef(o, D_007194D0[row][1]);
        o->condition = cond;
        o->upperMotion = D_007194D0[row][1];
    } else {
        if (o->upperMotion == D_007194D0[row][2]) {
            return 1;
        }
        if (o->upperMotion == D_007194D0[row][1] && diff <= 0xA71B) {
            return 1;
        }
        if (o->upperMotion == D_007194D0[row][0] && diff >= 0xD8E4) {
            return 1;
        }
        o->condition = 0;
        frame = Char_GetMotionLoopFrame(o, (u16)(*(s16 *)&D_007194D0[row][0]), 0);
        ref = *Char_GetMotionRef(o, D_007194D0[row][2]);
        o->condition = cond;
        o->upperMotion = D_007194D0[row][2];
    }
    func_005A5000(o, &ref, frame, 20.0f, 0);
    Actor_SetTrackRestartMarks(o);
    return 0;
}
