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
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_motion_step.h"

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
