/* FILE 1 ONLY | game > rooms > rooms_10_f1.c */
/* GAME.BIN (File 1): guarded drafts, second set. Each sits under NON_MATCHING with one line on what differs; the
   original assembly still builds. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "vu0.h"
extern u8 D_00470090[];
extern u8 D_0030659C[];

/* A key of a move: the offset it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
/* The two tasks a spawning task waits on. */
typedef struct {
    u8 pad0[0x14];
    SlotTask *tasks[2];     /* 0x74 of the owner */
} SlotChildren;
typedef struct {
    u8 pad0[0x60];
    SlotChildren children;  /* 0x60 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30: the slot's matrix when it started; moved along x */
    u8 pad70[0x10];
    f32 angle;              /* 0x80: (the yaw task) its angle in degrees */
    f32 angleStep;          /* 0x84: degrees per frame */
};

extern u8 D_00470090[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void request_bank2_sound_remapped(f32 *pos, s32 a);
extern u8 D_0030659C[];

#define SLOT_MATRIX(slot) ((f32 *)(D_00470090 + ((slot) << 6) + 0xB20))

/* SLOT_MATRIX through the task's own copy of the table address, `matrices` */
#define TASK_MATRIX(slot) ((f32 *)(matrices + ((slot) << 6) + 0xB20))

/* A matrix copied as words. */
typedef struct {
    s32 w[16];
} SlotMatrixWords;

/* match: a helper, not a plain sum: it gives the original's operand order */
static inline f32 Offset(f32 base, f32 by) {
    return base + by;
}

extern MoveKey *D_0023B198[2];

/* Moves a bound model slot along a keyframed horizontal path (the second pair of the scene's key lists), tells the task
   that spawned it when each part is done, and releases the slot at the end.
   tick_bound_model_slot_horizontal_keyframe_task_and_parent_completion_candidate (not_sorted_yet_38_f1.c) is the
   same with the
   first pair. */
void task_bind_scene_matrix_run_two_horizontal_curves_and_notify_parent_candidate(SlotTask *t) {
    s8 i;
    u8 *matrices = D_00470090;
    MoveKey *key;
    f32 x;
    f32 local[3];
    f32 step[3];
    f32 *localZ;
    f32 *localY;
    f32 *stepZ;
    SlotChildren *children;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        *(SlotMatrixWords *)t->pose = ((SlotMatrixWords *)(matrices + 0xB20))[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, t->pose);
        request_bank2_sound_remapped(&TASK_MATRIX(t->slot)[12], 0x19);
        break;
    case 1:
    case 3:
        for (i = 0, localZ = &local[2], localY = &local[1], stepZ = &step[2]; i < D_0030659C[0] + 1; i++) {
            key = &D_0023B198[t->moveIndex][t->key];
            x = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                if (t->owner != NULL) {
                    t->owner->done++;
                }
            }
            local[0] = x;
            *localZ = 0.0f;
            *localY = 0.0f;
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] = Offset(TASK_MATRIX(t->slot)[12], step[0]);
            t->pose[14] = Offset(TASK_MATRIX(t->slot)[14], *stepZ);
        }
        break;
    case 2:
        if (--t->delay <= 0) {
            if (t->owner != NULL) {
                t->owner->done++;
            }
            request_bank2_sound_remapped(&TASK_MATRIX(t->slot)[12], 0x1A);
            t->step++;
            t->time = 0;
            t->key = 0;
            t->moveIndex++;
        }
        break;
    default:
        for (i = 0, children = &t->owner->children; i < 2; i++) {
            if (children->tasks[i] == t) {
                children->tasks[i] = NULL;
            }
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* A 4x4 matrix copied as one block. */
typedef struct {
    f32 m[16];
} Pose16;
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* A key of a sound schedule: the sound to request once the task is past the frame. */
typedef struct {
    s32 sound;
    s32 frame;
} SoundKey;

/* The actor a curve task works for. */
typedef struct {
    u8 pad0[0xB99];
    u8 variant;             /* 0xB99 */
    u8 padB9A[0xBA0 - 0xB9A];
    s32 flags;              /* 0xBA0: bit 17 ends its curve tasks of set 1 */
} CurveOwner;

/* A task that moves an actor's second matrix along its curve and sounds on schedule. */
typedef struct {
    u8 pad0[4];
    u8 set;                 /* 0x04: 0 or 1; selects the curve of the actor's variant */
    u8 pad5;
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08: 0 and 1 move, 2 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 soundKey;           /* 0x10: the next sound of the schedule (-1: none left) */
    u8 pad12[0x28 - 0x12];
    CurveOwner *owner;      /* 0x28 */
    u8 pad2C[4];
    f32 pose[16];           /* 0x30 */
} VariantCurveTask;

extern MoveKey *D_0023AF80[];       /* per actor variant and set: the curve */
extern SoundKey **D_006EF060[];     /* per model: the sound schedules by actor variant and set */
extern u8 D_00472F10[];             /* per slot: its model */
#define SECOND_MATRIX_IN(base, slot) ((f32 *)((base) + ((slot) << 6) + 0x4D30))
/* Moves the second matrix of an actor's model slot sideways (along its own z) by the actor variant's keyframed curve,
   requesting the sounds of the curve's schedule as the frames pass; at the end the task is released. */
#ifdef NON_MATCHING /* 207 words against 211: the original stores local[1] and local[2] and reads step[2] through address registers (the first one kept in s8 across the loop) */
void tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0(VariantCurveTask *t) {
    s32 i;
    SoundKey **schedules;
    CurveOwner *owner = t->owner;
    s32 count;
    MoveKey *key;
    SoundKey *sounds;
    u8 *base = D_00470090;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->soundKey = 0;
        t->step++;
        *(Pose16 *)t->pose = *(Pose16 *)SECOND_MATRIX_IN(base, t->slot);
        /* fall through */
    case 1:
        schedules = D_006EF060[D_00472F10[t->slot]];
        count = D_0030659C[0] ? 2 : 1;
        for (i = 0; i < count; i++) {
            f32 local[3];
            f32 step[3];
            f32 z;
            SoundKey *due;

            key = &D_0023AF80[owner->variant + t->set * 2][t->key];
            z = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            z += key[0].offset;
            *(Pose16 *)t->pose = *(Pose16 *)SECOND_MATRIX_IN(base, t->slot);
            local[1] = 0.0f;
            local[0] = 0.0f;
            local[2] = z;
            flvecApplyMat33(step, local, t->pose);
            t->pose[12] += step[0];
            t->pose[14] += step[2];
            sounds = schedules[owner->variant + t->set * 2];
            if (sounds != NULL && t->soundKey != -1 && (due = &sounds[t->soundKey])->frame < t->time) {
                request_bank2_sound_remapped(&t->pose[12], due->sound);
                if (due[1].frame == -1) {
                    t->soundKey = -1;
                } else {
                    t->soundKey++;
                }
            }
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (key[2].frame == -1) {
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 2:
        if (t->set == 0) {
            *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}
#endif

extern MoveKey *D_006EED60[];       /* per actor variant and set: the yaw curve (radians) */
extern SoundKey **D_006EEE98[];     /* per model: the sound schedules for those curves */
extern void *D_00472D10[];          /* per slot: the external pose it is bound to */

/* Turns the second matrix of an actor's model slot by the actor variant's keyframed yaw curve, sounding on schedule; the
   curve ends when the last key passes or, for set 1, when the actor's flag asks for it, and the task releases the slot. */
void tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate(VariantCurveTask *t) {
    SoundKey **schedules;
    SoundKey *sounds;
    MoveKey *key;
    SoundKey *due;
    u8 *base = D_00470090;
    CurveOwner *owner = t->owner;
    f32 rot[16];
    s32 i;
    s32 count;
    f32 yaw;

    if (t->set == 1 && (owner->flags & 0x20000)) {
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->soundKey = 0;
        t->step++;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0x4D30);
        /* fall through */
    case 1:
        count = D_0030659C[0] ? 2 : 1;
        schedules = D_006EEE98[D_00472F10[t->slot]];
        for (i = 0; i < count; i++) {
            key = &D_006EED60[owner->variant + t->set * 2][t->key];
            yaw = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            yaw += key[0].offset;
            func_00340310(0, (u16)flConvertRtoS(yaw), 0, rot);
            flmatInit(t->pose);
            flmatMul33(t->pose, rot, SECOND_MATRIX_IN(base, t->slot));
            t->pose[12] = SECOND_MATRIX_IN(base, t->slot)[12];
            t->pose[13] = SECOND_MATRIX_IN(base, t->slot)[13];
            t->pose[14] = SECOND_MATRIX_IN(base, t->slot)[14];
            t->pose[15] = SECOND_MATRIX_IN(base, t->slot)[15];
            t->time++;
            sounds = schedules[owner->variant + t->set * 2];
            if (sounds != NULL && t->soundKey != -1 && (due = &sounds[t->soundKey])->frame < t->time) {
                request_bank2_sound_remapped(&t->pose[12], due->sound);
                if (due[1].frame == -1) {
                    t->soundKey = -1;
                } else {
                    t->soundKey++;
                }
            }
            if (key[1].frame < t->time) {
                t->key++;
                if (key[2].frame == -1) {
                    if (t->set == 1) {
                        t->step = 3;
                        return;
                    }
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 3:
        if (D_00472D10[t->slot] != t->pose) {
            func_005436F0(t);
        }
        break;
    case 2:
        if (t->set == 0 || t->set == 6) {
            *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        }
        if (D_00472D10[t->slot] == t->pose) {
            unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        }
        func_005436F0(t);
        break;
    }
}
#undef MATS_SLOT

/* A scene slot's job as the first-segment evaluation sees it. */
typedef struct {
    u8 pad0[6];
    u8 slot;                /* 0x06 */
    u8 pad7[2];
    u8 curve;               /* 0x09: which curve of D_006ED8D0 */
    u8 mode;                /* 0x0A: 0 turn, 1 slide sideways, 2 lift, 3 slide forward */
    u8 padB;
    s16 time;               /* 0x0C */
    u8 padE[0x20 - 0xE];
    f32 pose[16];           /* 0x20 */
} SceneSlotJob;

extern MoveKey *D_006ED8D0[];       /* per curve: its keys */
extern u8 D_00470BB0[];

#define SAVED_MATRIX(slot) ((f32 *)(D_00470BB0 + ((slot) << 6)))
/* Sets a scene slot's pose from the first segment of its curve at the job's time, without stepping the job: the slot's
   saved matrix is turned, slid or lifted by the curve's value according to the mode. */
#ifdef NON_MATCHING /* REG-ONLY, 154 words off, confidence high: asm read in full; 194 against 192 instructions, the original unrolls the matrix copies and reloads the slot matrix address for each store; next: write the copies as eight doubleword moves */
void evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate(SceneSlotJob *t) {
    MoveKey *key;
    f32 v;
    f32 rot[16];
    f32 local[3];
    f32 out[3];
    s32 i;

    for (i = 0; i < 16; i++) {
        t->pose[i] = SAVED_MATRIX(t->slot)[i];
    }
    key = D_006ED8D0[t->curve];
    v = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].offset;
    switch (t->mode) {
    case 0:
        func_00340310(0, (u16)flConvertRtoS(v), 0, rot);
        flmatInit(t->pose);
        flmatMul33(t->pose, SLOT_MATRIX(t->slot), rot);
        t->pose[12] = SLOT_MATRIX(t->slot)[12];
        t->pose[13] = SLOT_MATRIX(t->slot)[13];
        t->pose[14] = SLOT_MATRIX(t->slot)[14];
        t->pose[15] = SLOT_MATRIX(t->slot)[15];
        break;
    case 1:
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        local[0] = v;
        local[1] = 0.0f;
        local[2] = 0.0f;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = SLOT_MATRIX(t->slot)[12] + out[0];
        t->pose[14] = SLOT_MATRIX(t->slot)[14] + out[2];
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        t->pose[13] = SLOT_MATRIX(t->slot)[13] + v;
        break;
    case 3:
        for (i = 0; i < 16; i++) {
            t->pose[i] = SLOT_MATRIX(t->slot)[i];
        }
        local[0] = 0.0f;
        local[1] = 0.0f;
        local[2] = v;
        flvecApplyMat33(out, local, t->pose);
        t->pose[12] = SLOT_MATRIX(t->slot)[12] + out[0];
        t->pose[14] = SLOT_MATRIX(t->slot)[14] + out[2];
        break;
    }
}
#endif
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
extern u8 D_00470090[];
