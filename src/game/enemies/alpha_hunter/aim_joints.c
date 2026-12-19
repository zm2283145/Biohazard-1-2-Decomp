/* BOTH GAMES | game > enemies > alpha hunter > aim_joints.c */
/* Joint-22 upper-body aim interpolation and inverse-parent transform for the Alpha Hunter (type 22). */

#include "alpha_hunter_actions.h"

/* Clamps target aim angles to +-0x2FFF, steps D_0023BEC0's joint angles over framesLeft ticks, adds joint 22's animated
   Euler angles, and multiplies by the inverse of joint 13's matrix.
   Both games. */
void AlphaHunter_StepAimJoints(Thing *t, s16 *v) {
    Mat44 inv;
    HunterJointModel *mdl;
    HunterJointNode **joints;

    if (v[0] >= 0x3000) {
        v[0] = 0x2FFF;
    }
    if (v[0] < -0x2FFF) {
        v[0] = -0x2FFF;
    }
    if (v[1] >= 0x3000) {
        v[1] = 0x2FFF;
    }
    if (v[1] < -0x2FFF) {
        v[1] = -0x2FFF;
    }
    if (v[2] >= 0x3000) {
        v[2] = 0x2FFF;
    }
    if (v[2] < -0x2FFF) {
        v[2] = -0x2FFF;
    }
    if (D_0023BEC0->framesLeft <= 0) {
        D_0023BEC0->framesLeft = 4;
    }
    D_0023BEC0->stepAngles[0] = (v[0] - D_0023BEC0->aimAngles[0]) / D_0023BEC0->framesLeft;
    D_0023BEC0->stepAngles[1] = (v[1] - D_0023BEC0->aimAngles[1]) / D_0023BEC0->framesLeft;
    D_0023BEC0->stepAngles[2] = (v[2] - D_0023BEC0->aimAngles[2]) / D_0023BEC0->framesLeft;
    D_0023BEC0->framesLeft--;
    D_0023BEC0->aimAngles[0] += D_0023BEC0->stepAngles[0];
    D_0023BEC0->aimAngles[1] += D_0023BEC0->stepAngles[1];
    D_0023BEC0->aimAngles[2] += D_0023BEC0->stepAngles[2];
    v[0] = D_0023BEC0->aimAngles[0];
    v[1] = D_0023BEC0->aimAngles[1];
    v[2] = D_0023BEC0->aimAngles[2];
    mdl = (HunterJointModel *)t->model;
    joints = mdl->joints;
    v[0] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * mdl->joints[22]->euler[0] / kTwoPi);
    v[1] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * mdl->joints[22]->euler[1] / kTwoPi);
    v[2] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * mdl->joints[22]->euler[2] / kTwoPi);
    func_00340310(v[0], v[1], v[2], &mdl->joints[22]->mtx);
    flmatInvert(&inv, &joints[13]->mtx);
    flmatMul33_2(&joints[22]->mtx, &inv);
}
