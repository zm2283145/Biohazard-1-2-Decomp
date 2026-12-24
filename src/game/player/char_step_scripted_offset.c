// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > char_step_scripted_offset.c */
/* GAME.BIN: the characters' per-frame work: head and eye turning, looking for things in view, movement, pushing and
   floors, the hit shapes, bleeding, poison and breathing, picking up and using items, and their action handlers
   (D_006DEC90). */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "door_walk_on.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "actor_step.h"

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* Preserves float expression evaluation order before accumulating into pos.
   Both games. */
static inline f32 OffsetValF32(f32 v) {
    return v;
}

/* Preserves short expression evaluation order before accumulating into rot.
   Both games. */
static inline s16 OffsetValS16(s16 v) {
    return v;
}

/* Steps a scripted motion's pending 0x23 request, chest bone interpolation, and local displacement vector.
   Both games. */
void Char_StepScriptedOffset(Character *o) {
    ScriptedOffsetView *v = (ScriptedOffsetView *)o;
    f32 rotStep[3];
    f32 step[3];
    Mat44 m;

    if (v->reqFlags & 2) {
        o->act[1] = 0x23;
        v->reqFlags &= ~2;
        v->subClear = 0;
        o->act[3] = 0;
        o->act[2] = 0;
    }
    if (v->scaleMove == 0) {
        o->moveFlags |= 8;
    }
    if (v->inFrames != 0) {
        Char_LerpBreathNodes(o, v->inFrames, 0);
        if (--v->inFrames == 0) {
            o->breathTimer = v->holdFrames;
        }
    } else if (v->holdFrames != 0) {
        Char_LerpBreathNodes(o, v->holdFrames, 1);
        if (--v->holdFrames == 0) {
            o->breathTimer = v->outFrames;
        }
    } else if (v->outFrames != 0) {
        Char_LerpBreathNodes(o, v->outFrames, 2);
        if (--v->outFrames == 0) {
            o->breathTimer = 0;
        }
    }
    if (v->moveSteps != 0) {
        flmatInit(&m);
        func_00340310(v->pitch, v->yaw, 0, &m);
        step[0] = 0.0f;
        step[1] = 0.0f;
        step[2] = v->stepZ;
        flvecApplyMat33(rotStep, step, &m);
        o->pos[0] += rotStep[0];
        o->pos[1] += OffsetValF32(rotStep[1]);
        o->pos[2] += OffsetValF32(rotStep[2]);
        o->rot[1] += OffsetValS16(v->turnStep);
        v->moveSteps--;
        if (v->moveSteps == 0) {
            v->turnWord = 0;
            v->stepZ = v->pitch = v->yaw = 0;
        }
    }
}

/* A face motion key: weight v from frame t (t below 0 ends the track). */
typedef struct {
    s32 t;
    f32 v;
} FaceKey;

extern FaceMotionSlot D_0070F7B0[];
extern u8 *D_00306604[]; /* the face matrix banks Char_LoadFaceMotion loads (0xC00 bytes each) */
/* Blends face node n across six 8-matrix banks (0x200 bytes apart) by weights w[0..5]: blends row 0 as the look
   direction and row 1 as the up vector, initializes a fresh matrix with row 3 blended for translation, rebuilds its
   basis with plmatMakeLookDir and copies the result into node.
   Both games. */
void Face_BlendSixMatrices(void *node, f32 *w, u8 *mats, s32 n) {
    f32 up[4];
    f32 dir[4];
    f32 m[4][4];
    f32 (*b)[8][4][4] = (f32 (*)[8][4][4])mats;

    dir[0] = w[0] * b[0][n][0][0] + w[1] * b[1][n][0][0] + w[2] * b[2][n][0][0] +
             w[3] * b[3][n][0][0] + w[4] * b[4][n][0][0] + w[5] * b[5][n][0][0];
    dir[1] = w[0] * b[0][n][0][1] + w[1] * b[1][n][0][1] + w[2] * b[2][n][0][1] +
             w[3] * b[3][n][0][1] + w[4] * b[4][n][0][1] + w[5] * b[5][n][0][1];
    dir[2] = w[0] * b[0][n][0][2] + w[1] * b[1][n][0][2] + w[2] * b[2][n][0][2] +
             w[3] * b[3][n][0][2] + w[4] * b[4][n][0][2] + w[5] * b[5][n][0][2];
    up[0] = w[0] * b[0][n][1][0] + w[1] * b[1][n][1][0] + w[2] * b[2][n][1][0] +
            w[3] * b[3][n][1][0] + w[4] * b[4][n][1][0] + w[5] * b[5][n][1][0];
    up[1] = w[0] * b[0][n][1][1] + w[1] * b[1][n][1][1] + w[2] * b[2][n][1][1] +
            w[3] * b[3][n][1][1] + w[4] * b[4][n][1][1] + w[5] * b[5][n][1][1];
    up[2] = w[0] * b[0][n][1][2] + w[1] * b[1][n][1][2] + w[2] * b[2][n][1][2] +
            w[3] * b[3][n][1][2] + w[4] * b[4][n][1][2] + w[5] * b[5][n][1][2];
    flmatInit(m);
    m[3][0] = w[0] * b[0][n][3][0] + w[1] * b[1][n][3][0] + w[2] * b[2][n][3][0] +
              w[3] * b[3][n][3][0] + w[4] * b[4][n][3][0] + w[5] * b[5][n][3][0];
    m[3][1] = w[0] * b[0][n][3][1] + w[1] * b[1][n][3][1] + w[2] * b[2][n][3][1] +
              w[3] * b[3][n][3][1] + w[4] * b[4][n][3][1] + w[5] * b[5][n][3][1];
    m[3][2] = w[0] * b[0][n][3][2] + w[1] * b[1][n][3][2] + w[2] * b[2][n][3][2] +
              w[3] * b[3][n][3][2] + w[4] * b[4][n][3][2] + w[5] * b[5][n][3][2];
    plmatMakeLookDir((f32 *)m, dir, up);
    flmatCopy(node, m);
}

/* Steps the eight face-motion slots of message scenes: each of the five tracks gives a weight (0 to 100) between its
   two current keys, the sixth is what is left of 100; the frame moves on 2, each track moves past keys now behind it
   (a slot ends, and the whole pass stops, at a key below 0), and the weights, now 0 to 1, blend the face matrices of
   the slot's target into each face node (kind 4) of the owner's model.
   Both games. */
void Char_StepFaceMotions(void) {
    u8 *mats;
    f32 *w1;
    f32 *w2;
    u8 **nodes;
    FaceMotionSlot *s;
    s32 i;
    s32 n;
    f32 *w5;
    s32 j;
    s32 t;
    FaceKey **pk;
    FaceKey *k;
    f32 w[6];

    w2 = &w[2];
    w1 = &w[1];
    s = D_0070F7B0;
    w5 = &w[5];
    for (i = 0; i < 8; i++, s++) {
        if (s->active == 0) {
            continue;
        }
        for (t = 0; t < 5; t++) {
            k = s->tracks[t];
            w[t] = k[0].v + (k[1].v - k[0].v) * (f32)(s->frame - (k[0].t - 1)) / (f32)(k[1].t - k[0].t);
            if (w[t] < 0.0f) {
                w[t] = 0.0f;
            }
        }
        *w5 = 100.0f - w[0] - *w1 - *w2 - w[3] - w[4];
        if (*w5 < 0.0f) {
            *w5 = 0.0f;
        }
        s->frame += 2;
        for (t = 0; t < 5; t++) {
            while (s->frame > (*(FaceKey **)&s->tracks[t])->t) {
                (*(FaceKey **)&s->tracks[t])++;
                if ((*(FaceKey **)&s->tracks[t])->t < 0) {
                    s->active = 0;
                    s->owner = NULL;
                    return;
                }
            }
        }
        w[0] /= 100.0f;
        *w1 /= 100.0f;
        *w2 /= 100.0f;
        w[3] /= 100.0f;
        w[4] /= 100.0f;
        *w5 /= 100.0f;
        n = 0;
        nodes = *(u8 ***)FIELD(s->owner, void *, 0x34);
        mats = D_00306604[0] + s->targetIdx * 0xC00;
        for (j = 0; j < FIELD(FIELD(s->owner, void *, 0x34), u16, 0x816); j++, nodes++) {
            if (FIELD(*nodes, u16, 0xC6) == 4) {
                Face_BlendSixMatrices(*nodes + 0x40, w, mats, n);
                n++;
            }
        }
    }
}
