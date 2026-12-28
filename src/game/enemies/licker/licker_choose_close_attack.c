// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > licker > licker_choose_close_attack.c */
/* Ground slope pitch alignment for the Licker (type 0). */

#include "licker.h"
#include "options.h"

#ifdef VERSION_F2
#define D_006DBD50 D_0071D9C0 /* File 2 names it */
extern Vec3 D_0071D9C0;
#endif

Vec3 D_006DBD50 = { 0.0f, 50.0f, 45.0f };

/* Pitches rot[0] to match the floor slope ahead while walking on the ground.
   File 2 does it only in scenario 0xF.
   Both games. */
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

#ifdef VERSION_F2
    if (gOptions.scenario != 0xF) { /* File 2 pitches it only in scenario 0xF */
        return;
    }
#endif
    if (t->noFloor == 1) {
        return;
    }
    if (t->posture != 0) {
        t->rot[0] = 0;
        return;
    }
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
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
        hyp = kTinyX;
    }
    angle = flArcCos(horiz / hyp);
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    } else {
        t->rot[0] = (s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    }
}

/* Selects the licker's attack or reposition step from its posture (floor, wall, ceiling), bearing, and vertical gap.
   File 2 tests other bits of the target's flags and crouches with step 10, not 13.
   Both games. */
void Licker_ChooseCloseAttack(Thing *t) {
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    if ((((LickerTargetFlags *)target)->targetFlags & VER(0x02000000, 0x8DC8)) ||
        !(flAbs(target->pos[1] - t->pos[1]) <= 310.0f)) {
        t->act[0] = 1;
        t->act[1] = VER(13, 10);
        return;
    }
    switch (t->posture) {
    case 0:
        if (t->targetAngle < 0x2000 && t->targetAngle > -0x2000 && t->targetDist <= 130.0f) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else if ((random_number(1) & 1) && !(Thing_IsPlayerHidden(t, (s8)target->kind) & 0xFF) &&
                   t->targetAngle < 0x1800 && t->targetAngle > -0x1800 && t->targetDist <= 600.0f) {
            t->act[0] = 2;
            t->act[1] = 1;
        } else if (!(t->targetDist <= 130.0f)) {
            t->act[0] = 1;
            t->act[1] = (random_number(1) & 1) + 5;
        } else {
            t->act[0] = 1;
            t->act[1] = VER(13, 10);
        }
        break;
    case 1:
        if (t->targetAngle < 0x1000 && t->targetAngle > -0x1000 && t->targetDist <= 600.0f) {
            t->act[0] = 2;
            t->act[1] = 1;
        } else if (!(t->targetDist <= 130.0f)) {
            t->act[0] = 1;
            t->act[1] = (random_number(1) & 1) + 5;
        } else {
            t->act[0] = 1;
            t->act[1] = VER(13, 10);
        }
        break;
    case 2:
        if (t->targetDist < 50.0f && test_actor_and_related_flag176_bit_zero_candidate(t) != 0) {
            t->act[0] = 2;
            t->act[1] = 2;
        } else if (t->targetAngle < 0x1800 && t->targetAngle > -0x1800 && t->targetDist <= 600.0f) {
            t->act[0] = 2;
            t->act[1] = 1;
        } else {
            t->act[0] = 1;
            t->act[1] = VER(13, 10);
        }
        break;
    }
}
