// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > g mutant > g_mutant_swell_joints.c */
/* The G-Mutant's flesh: its joints swell and shrink along three-axis scale tracks. */

#include "g_mutant_swell_joints.h"

/* Advances one G-Mutant joint's three-axis scale tracks by a frame and scales its bone.
   Both games. */
void GMutant_SwellJoint(Thing *t, u8 no) {
    GMModelBones *model;
    s8 k;
    s8 j;

    if (D_00710100[no].stopFlag == 0) {
        switch (D_00710100[no].stepIdx) {
        case 0:
            D_00710100[no].stepIdx++;
            D_00710100[no].group = D_006E06A0[no].group;
            D_00710100[no].joint = D_006E06A0[no].joint;
            D_00710100[no].goal[0] = 1.0f;
            D_00710100[no].goal[1] = 1.0f;
            D_00710100[no].goal[2] = 1.0f;
            random_number(1);
            D_00710100[no].frames[0] = D_006E06D0[no];
            return;
        case 1:
            if (--D_00710100[no].frames[0] > 0) {
                return;
            }
            D_00710100[no].stepIdx++;
            for (k = 0; k < 3; k++) {
                D_00710100[no].key[k] = D_006DF170[k + D_00710100[no].group];
                D_00710100[no].frames[k] = 1;
            }
            return;
        case 2:
            for (j = 0; j < 3; j++) {
                if (--D_00710100[no].frames[j] > 0) {
                    switch (j) {
                    case 0:
                        D_00710100[no].scale[0] += D_00710100[no].change[0];
                        break;
                    case 1:
                        D_00710100[no].scale[1] += D_00710100[no].change[1];
                        break;
                    case 2:
                        D_00710100[no].scale[2] += D_00710100[no].change[2];
                        break;
                    }
                } else {
                    D_00710100[no].frames[j] = D_00710100[no].key[j]->duration;
                    switch (j) {
                    case 0:
                        D_00710100[no].scale[0] = D_00710100[no].goal[0];
                        D_00710100[no].goal[0] = D_00710100[no].key[0]->scale;
                        D_00710100[no].change[0] = D_00710100[no].key[0]->scale - D_00710100[no].scale[0];
                        D_00710100[no].change[0] /= D_00710100[no].key[0]->duration;
                        break;
                    case 1:
                        D_00710100[no].scale[1] = D_00710100[no].goal[1];
                        D_00710100[no].goal[1] = D_00710100[no].key[1]->scale;
                        D_00710100[no].change[1] = D_00710100[no].key[1]->scale - D_00710100[no].scale[1];
                        D_00710100[no].change[1] /= D_00710100[no].key[1]->duration;
                        break;
                    case 2:
                        D_00710100[no].scale[2] = D_00710100[no].goal[2];
                        D_00710100[no].goal[2] = D_00710100[no].key[2]->scale;
                        D_00710100[no].change[2] = D_00710100[no].key[2]->scale - D_00710100[no].scale[2];
                        D_00710100[no].change[2] /= D_00710100[no].key[2]->duration;
                        break;
                    }
                    if (D_00710100[no].key[j]->last == -1) {
                        D_00710100[no].key[j] = D_006DF170[j + D_00710100[no].group];
                        break;
                    }
                    D_00710100[no].key[j]++;
                }
            }
            break;
        }
    } else {
        switch (D_00710100[no].stepIdx) {
        case 0:
            D_00710100[no].stepIdx++;
            D_00710100[no].group = 12;
            D_00710100[no].joint = D_006E06A0[no].joint;
            D_00710100[no].goal[0] = 1.0f;
            D_00710100[no].goal[1] = 1.0f;
            D_00710100[no].goal[2] = 1.0f;
            D_00710100[no].frames[0] = 1;
            return;
        case 1:
            if (--D_00710100[no].frames[0] > 0) {
                return;
            }
            D_00710100[no].stepIdx++;
            for (k = 0; k < 3; k++) {
                D_00710100[no].key[k] = D_006DF170[k + D_00710100[no].group];
                D_00710100[no].frames[k] = 1;
            }
            return;
        case 2:
            for (j = 0; j < 3; j++) {
                if (--D_00710100[no].frames[j] > 0) {
                    switch (j) {
                    case 0:
                        D_00710100[no].scale[0] += D_00710100[no].change[0];
                        break;
                    case 1:
                        D_00710100[no].scale[1] += D_00710100[no].change[1];
                        break;
                    case 2:
                        D_00710100[no].scale[2] += D_00710100[no].change[2];
                        break;
                    }
                } else {
                    D_00710100[no].frames[j] = D_00710100[no].key[j]->duration;
                    switch (j) {
                    case 0:
                        D_00710100[no].scale[0] = D_00710100[no].goal[0];
                        D_00710100[no].goal[0] = D_00710100[no].key[0]->scale;
                        D_00710100[no].change[0] = D_00710100[no].key[0]->scale - D_00710100[no].scale[0];
                        D_00710100[no].change[0] /= D_00710100[no].key[0]->duration;
                        break;
                    case 1:
                        D_00710100[no].scale[1] = D_00710100[no].goal[1];
                        D_00710100[no].goal[1] = D_00710100[no].key[1]->scale;
                        D_00710100[no].change[1] = D_00710100[no].key[1]->scale - D_00710100[no].scale[1];
                        D_00710100[no].change[1] /= D_00710100[no].key[1]->duration;
                        break;
                    case 2:
                        D_00710100[no].scale[2] = D_00710100[no].goal[2];
                        D_00710100[no].goal[2] = D_00710100[no].key[2]->scale;
                        D_00710100[no].change[2] = D_00710100[no].key[2]->scale - D_00710100[no].scale[2];
                        D_00710100[no].change[2] /= D_00710100[no].key[2]->duration;
                        break;
                    }
                    if (D_00710100[no].key[j]->last == -1) {
                        D_00710100[no].stopFlag = 0;
                        D_00710100[no].stepIdx = 0;
                        break;
                    }
                    D_00710100[no].key[j]++;
                }
            }
            break;
        }
    }
    model = (GMModelBones *)t->model;
    flmatScaleVector33(model->bones[D_00710100[no].joint]->local[0], D_00710100[no].scale);
}
