// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > g mutant > g_mutant_swell_joints.c */
/* The G-Mutant's flesh: its joints swell and shrink along three-axis scale tracks. */

#include "g_mutant_swell_joints.h"

typedef struct {
    f32 scale;
    s16 duration;
    s8 last;
    u8 pad7;
} ScaleKey;

/* Set 1, X, Y and Z. */
ScaleKey D_006DF1B0[] = {
    {0.968648f, 5}, {1.076841f, 4}, {0.886859f, 5}, {0.986927f, 3},
    {0.957881f, 5}, {1.02095f, 4},  {1.0f, 4},      {1.0f, 4, -1},
};

ScaleKey D_006DF1F0[] = {
    {1.048358f, 5}, {0.965826f, 4}, {1.06213f, 5}, {1.000738f, 3},
    {1.030886f, 5}, {0.985935f, 4}, {1.0f, 4},     {1.0f, 4, -1},
};

ScaleKey D_006DF230[] = {
    {0.961212f, 5}, {1.047032f, 4}, {0.938496f, 5}, {1.019717f, 3},
    {0.972121f, 5}, {1.012033f, 4}, {1.0f, 4},      {1.0f, 4, -1},
};

/* Set 2, X, Y and Z. */
ScaleKey D_006DF270[] = {
    {0.924977f, 5}, {1.078006f, 4}, {0.888192f, 5}, {1.116255f, 9}, {1.0f, 11}, {1.0f, 11, -1},
};

ScaleKey D_006DF2A0[] = {
    {1.007176f, 5}, {1.123563f, 4}, {1.009966f, 5}, {1.171616f, 9}, {1.0f, 11}, {1.0f, 11, -1},
};

ScaleKey D_006DF2D0[] = {
    {0.878651f, 5}, {1.168949f, 4}, {0.822679f, 5}, {1.224393f, 9}, {1.0f, 11}, {1.0f, 11, -1},
};

/* Set 3, X, Y and Z. */
ScaleKey D_006DF300[] = {
    {1.028251f, 11}, {0.943512f, 15}, {0.988721f, 13}, {0.951516f, 15}, {1.0f, 16}, {1.0f, 16, -1},
};

ScaleKey D_006DF330[] = {
    {0.870051f, 11}, {1.059764f, 15}, {1.02443f, 13}, {1.308789f, 15}, {1.0f, 16}, {1.0f, 16, -1},
};

ScaleKey D_006DF360[] = {
    {1.303822f, 11}, {1.117432f, 15}, {1.04082f, 13}, {0.725171f, 15}, {1.0f, 16}, {1.0f, 16, -1},
};

/* Set 4, X, Y and Z. */
ScaleKey D_006DF390[] = {
    {0.96565f, 8},  {1.23065f, 14},  {1.08341f, 13}, {0.902948f, 10},
    {1.053917f, 9}, {1.146064f, 15}, {1.0f, 11},     {1.0f, 11, -1},
};

ScaleKey D_006DF3D0[] = {
    {1.060123f, 8}, {0.94273f, 14},  {0.972314f, 13}, {0.943355f, 10},
    {1.094057f, 9}, {0.970657f, 15}, {1.0f, 11},      {1.0f, 11, -1},
};

ScaleKey D_006DF410[] = {
    {0.996493f, 8}, {0.886233f, 14}, {1.16509f, 13}, {1.246748f, 10},
    {1.040082f, 9}, {1.059505f, 15}, {1.0f, 11},     {1.0f, 11, -1},
};

/* Set 5, one track on all three axes. */
ScaleKey D_006DF450[] = {
    {0.992456f, 1},  {1.042255f, 2}, {0.955573f, 2}, {1.042928f, 4}, {1.01413f, 2},  {1.068781f, 6}, {1.002082f, 2},
    {1.067717f, 2},  {0.751106f, 2}, {0.66416f, 4},  {0.990846f, 2}, {0.702922f, 2}, {0.1f, 2},      {0.1f, 60},
    {0.772907f, 10}, {1.124873f, 2}, {1.211583f, 4}, {1.101316f, 2}, {1.052652f, 2}, {1.0f, 2},      {1.0f, 60, -1},
};

GMScaleKey *D_006DF170[15] = {
    (GMScaleKey *)D_006DF1B0, (GMScaleKey *)D_006DF1F0, (GMScaleKey *)D_006DF230, (GMScaleKey *)D_006DF270,
    (GMScaleKey *)D_006DF2A0, (GMScaleKey *)D_006DF2D0, (GMScaleKey *)D_006DF300, (GMScaleKey *)D_006DF330,
    (GMScaleKey *)D_006DF360, (GMScaleKey *)D_006DF390, (GMScaleKey *)D_006DF3D0, (GMScaleKey *)D_006DF410,
    (GMScaleKey *)D_006DF450, (GMScaleKey *)D_006DF450, (GMScaleKey *)D_006DF450,
};

GMJointPair D_006E06A0[22] = {
    {0, 0x38}, {0, 0x39}, {0, 0x3A}, {0, 0x3B}, {0, 0x3C}, {0, 0x3D}, {0, 0x3E}, {0, 0x3F},
    {0, 0x40}, {0, 0x41}, {0, 0x42}, {0, 0x43}, {0, 0x44}, {0, 0x45}, {3, 0x4F}, {3, 0x50},
    {3, 0x51}, {3, 0x52}, {6, 0x0F}, {6, 0x10}, {6, 0x11}, {6, 0x12},
};

/* Initial timer for each joint. */
s8 D_006E06D0[50] = {
    1, 13, 9, 2, 10, 8, 6, 12, 3, 7, 4, 11, 9, 5, 19, 15, 14, 18, 1, 8, 1, 13,
    /* no reader found for the rest: the same timers again, without the first two and the middle ones */
    9, 2, 10, 8, 6, 12, 3, 7, 4, 11, 9, 5, 19, 15, 14, 18, 1, 8, 1, 13, 9, 2, 10, 15, 14, 18, 1, 8,
};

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
