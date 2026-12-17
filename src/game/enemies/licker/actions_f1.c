// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > licker > actions_f1.c */
/* Ground slope pitch alignment for the File 1 Licker (type 0). */

#include "licker.h"

/* Pitches rot[0] to match the floor slope ahead while walking on the ground. */
// src: BEHAVIOUR (ground slope pitch)
void Licker_PitchToSlope(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = D_006DBD50;
    u8 kind;
    f32 diff;
    f32 horiz;
    f32 hyp;
    f32 angle;

    if (t->noFloor == 1) {
        return;
    }
    if (t->posture != 0) {
        t->rot[0] = 0;
        return;
    }
    flvecRotY(&ofs.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&ahead.x, &ofs.x, t->pos);
    ahead.y = Coll_GetFloorHeight(&ahead.x, &kind, 0xFF);
    if (kind == 0xFF) {
        return;
    }
    if (ahead.y > t->pos[1]) {
        diff = ahead.y - t->pos[1];
    } else {
        diff = t->pos[1] - ahead.y;
    }
    if (diff > 5.0f && diff < 99.0f) {
        pt = ahead;
        base.x = t->pos[0];
        base.y = ((DrawObjFull *)t)->unk170;
        base.z = t->pos[2];
    } else {
        t->rot[0] = 0;
        return;
    }
    flat.x = pt.x;
    flat.y = base.y;
    flat.z = pt.z;
    horiz = flvecCalcDistance(&base.x, &flat.x);
    hyp = flvecCalcDistance(&base.x, &pt.x);
    if (hyp == 0.0f) {
        hyp = D_00239CE4;
    }
    angle = flArcCos(horiz / hyp);
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / D_00239E18);
    } else {
        t->rot[0] = (s16)(s32)(0.5f + 65536.0f * angle / D_00239E18);
    }
}
