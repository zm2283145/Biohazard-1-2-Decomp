/* FILE 2 ONLY | game > scripts > scripts_20_f2.c */
/* Scripts. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"
#include "vu0.h"

extern u8 D_0048AC10[];
extern s32 gScriptCounters[];
#ifdef NON_MATCHING
s32 Task_Free(void *task);
#endif

/* A key of a scripted curve: the value at a frame. A key whose frame is -1 ends the list. */
typedef struct CurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveKey;

extern u8 D_00470090[];
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);
#ifdef NON_MATCHING
/* A sound cue of a scripted curve: the sound to play once the task's frame passes the cue's frame. A cue whose frame is -1 ends the list. */
typedef struct CurveCue {
    s32 id; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveCue;

/* A task that moves a model along scripted curves (File 2 layout), named by offset. */
typedef struct CurveTask {
    u8 pad00[4];
    u8 track; /* 0x04 */
    u8 pad05;
    u8 slot; /* 0x06: model slot */
    u8 pad07;
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 frame; /* 0x0C */
    s16 keyIndex; /* 0x0E */
    s16 cueIndex; /* 0x10 */
    u8 pad12[0x28 - 0x12];
    ActorM *owner; /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    f32 mat[16]; /* 0x30: the model slot's matrix */
} CurveTask;

extern u8 D_00470090[];
extern u8 D_00472F10[];
extern CurveKey *D_249F50[];
extern CurveCue **D_249F60[];
void request_bank2_sound_remapped(f32 *pos, s32 id);
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);
#endif

/* Clears four bytes of a counter table.
   File 2 only. */
s32 func_006720D0(void) {
    s32 i;

#ifdef VERSION_F2_PAL
    for (i = 0; i < 4; i++) {
#else
    for (i = 3; i >= 0; i--) {
#endif
        D_0048AC10[0x29C + i] = 0;
    }
    return 0;
}

/* Script command: sums four counters into a session variable.
   File 2 only. */
s32 func_00672100(u32 *args) {
    u32 i;
    s32 n = args[0];
    s32 sum = 0;

    for (i = 0; i < 4; i++) {
        sum += D_0048AC10[0x29C + i];
    }
    gScriptCounters[n] = sum;
    return 0;
}
#ifdef NON_MATCHING

/* REWRITE | 150 words off (200 vs 210) | confidence high | next: the original copies the matrix with 8-byte moves from a pointer pair it advances; keep the key and cue pointers in saved registers.
   Task that moves an actor's model along a scripted curve along its local z axis (one or two passes per frame by option),
   plays the curve's sound cues, and on the last key hands the slot's matrix back and ends.
   File 2 only. */
void task_slide_door_slot_along_z(CurveTask *t) {
    ActorM *owner = t->owner;
    f32 *source = (f32 *)(D_00470090 + (t->slot << 6) + 0x5540);
    CurveCue **cues;
    s32 passes;
    s32 pass;
    s32 i;

    switch (t->step) {
    case 0:
        t->frame = 0;
        t->keyIndex = 0;
        t->cueIndex = 0;
        t->step++;
        for (i = 0; i < 16; i++) {
            t->mat[i] = source[i];
        }
    case 1:
        cues = D_249F60[D_00472F10[t->slot]];
        passes = (*(u8 *)&gOptionsHalfRate == 0) ? 1 : 2;
        for (pass = 0; pass < passes; pass++) {
            CurveKey *key = D_249F50[owner->unkBB1 + t->track * 2] + t->keyIndex;
            CurveCue *cue;
            f32 local[3];
            f32 moved[3];

            for (i = 0; i < 16; i++) {
                t->mat[i] = source[i];
            }
            local[0] = 0.0f;
            local[1] = 0.0f;
            local[2] = (key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].value;
            flvecApplyMat33(moved, local, t->mat);
            t->mat[12] += moved[0];
            t->mat[14] += moved[2];
            if (cues[owner->unkBB1 + t->track * 2] != NULL && t->cueIndex != -1) {
                cue = cues[owner->unkBB1 + t->track * 2] + t->cueIndex;
                if (cue->frame < t->frame) {
                    request_bank2_sound_remapped(&t->mat[12], cue->id);
                    if (cue[1].frame == -1) {
                        t->cueIndex = -1;
                    } else {
                        t->cueIndex++;
                    }
                }
            }
            t->frame++;
            if (key[1].frame < t->frame) {
                t->keyIndex++;
                if (key[2].frame == -1) {
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 2:
        if (t->track == 0) {
            f32 *saved = (f32 *)(D_00470090 + (t->slot << 6) + 0xB20);

            for (i = 0; i < 16; i++) {
                saved[i] = t->mat[i];
            }
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}
#endif
