/* FILE 2 ONLY | game > rooms > rooms_12_f2.c */
/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "message.h"
#include "thing.h"
#include "motionm.h"
#include "vu0.h"
#ifdef NON_MATCHING

/* Steps of the item screen (the byte at 0x3038 of its work block). */
#define ITEMSTEP_PICK 1
#define ITEMSTEP_PLACE 2
#endif
#ifdef NON_MATCHING
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
#endif
#ifdef NON_MATCHING
#include "message.h"

typedef struct SlotCurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} SlotCurveKey;

/* A task that places a model slot's matrix along the first segment of a scripted curve. */
typedef struct SlotCurveTask {
    u8 pad00[6];
    u8 slot; /* 0x06: model slot */
    u8 pad07[2];
    u8 curve; /* 0x09: which curve */
    u8 kind; /* 0x0A: 0 turns about the vertical axis, 1 and 3 move along x or z in the model's frame, 2 moves up */
    u8 pad0B;
    s16 frame; /* 0x0C */
    u8 pad0E[0x20 - 0xE];
    f32 mat[16]; /* 0x20 */
} SlotCurveTask;

extern u8 D_00470090[];
extern SlotCurveKey *D_006ED8D0[];
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);

/* REWRITE | 129 words off (122 vs 192) | confidence high | next: the original copies the model slot's matrix at the start of every arm with its own word loop (the first arm from D_00470BB0, the others from D_00470090 plus 0xB20, the same place) and reads the vector result at sp70 and sp78 as two separate floats.
   Evaluates the first key segment of a scene slot's curve at the task's frame, without moving on to the next segment, and writes the result into the task's matrix: a turn about the vertical axis, or an offset of the slot's own position along one axis. */
void evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate(SlotCurveTask *t) {
    f32 *saved = (f32 *)(D_00470090 + (t->slot << 6) + 0xB20);
    SlotCurveKey *key = D_006ED8D0[t->curve];
    f32 value;
    f32 rot[16];
    f32 vec[3];
    f32 moved[3];
    s32 i;

    for (i = 0; i < 16; i++) {
        t->mat[i] = saved[i];
    }
    value = (key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].value;
    switch (t->kind) {
    case 0:
        func_00340310(0, flConvertRtoS(value) & 0xFFFF, 0, rot);
        flmatInit(t->mat);
        flmatMul33(t->mat, rot, saved);
        t->mat[12] = saved[12];
        t->mat[13] = saved[13];
        t->mat[14] = saved[14];
        t->mat[15] = saved[15];
        return;
    case 1:
        vec[0] = value;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        flvecApplyMat33(moved, vec, t->mat);
        t->mat[12] = saved[12] + moved[0];
        t->mat[14] = saved[14] + moved[2];
        return;
    case 2:
        t->mat[13] = saved[13] + value;
        return;
    case 3:
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = value;
        flvecApplyMat33(moved, vec, t->mat);
        t->mat[12] = saved[12] + moved[0];
        t->mat[14] = saved[14] + moved[2];
        return;
    }
}

extern u8 D_00470090[];
#endif
