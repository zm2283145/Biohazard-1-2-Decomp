/* FILE 1 ONLY | game > talk > speech > speech_5_f1.c */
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
extern u8 gOptionsHalfRate[];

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
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void request_bank2_sound_remapped(f32 *pos, s32 a);
extern u8 gOptionsHalfRate[];
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* The scene work memory D_003065F4 points to: its resident data and the table of model slots by scene model. */
typedef struct {
    u8 pad0[0x8000];
    u8 resident[4];         /* 0x8000: the scene's resident data starts here (curve key offsets count from it) */
    u8 *slotByModel;        /* 0x8004 */
} SceneWork;

extern SceneWork *D_003065F4[];

/* A 4x4 matrix copied as one block. */
typedef struct {
    f32 m[16];
} Pose16;
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* match: the sum as a call keeps the matrix height as the first operand.
   File 1 only. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

/* One channel of the scene curve task: where its keys are (a byte offset from the scene's resident data, 0 when it has
   none) and, for channel 0, whether the matrix is written back at the end. */
typedef struct {
    s32 keysOffset;
    s32 commit;
} SceneChannel;

/* The scene curve task: ten channels of keys (three angles, three offsets, a sound) drive a model slot's matrix. */
typedef struct {
    u8 pad0[6];
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08: 0 wait, 1 run, 2 clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    SceneChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 pose[16];           /* 0x30 */
} SceneCurveTask;

/* After a delay, steps ten keyframe channels one frame at a time to turn and move a model slot's matrix; when every
   channel is past its last key it ends, writing the matrix back to the slot if asked.
   File 1 only. */
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(SceneCurveTask *t) {
    u8 *base = D_00470090;
    f32 rot[16];
    f32 chan[10];
    SceneChannel *ch;
    MoveKey *k;
    s32 i;
    s8 finished;
    f32 *sound;

    switch (t->step) {
    case 0:
        if (--t->delay >= 0) {
            return;
        }
        t->time = 0;
        t->key = 0;
        t->delay = 0;
        t->step++;
        *(Pose16 *)t->pose = *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        /* fall through */
    case 1:
        ch = t->channels;
        finished = 0;
        ClearBytes(chan, sizeof(chan));
        for (i = 0, sound = &chan[9]; i < 10; i++, ch++) {
            if (ch->keysOffset == 0) {
                finished++;
                continue;
            }
            k = (MoveKey *)(ch->keysOffset + (u32)D_003065F4[0]->resident);
            for (;;) {
                if (k[1].frame == -1) {
                    break;
                }
                if (k[1].frame > t->time) {
                    break;
                }
                k++;
            }
            if (k[1].frame == -1) {
                chan[i] = k->offset;
                finished++;
            } else {
                f32 y = (k[1].offset - k->offset) * (f32)(t->time - k->frame) / (f32)(k[1].frame - k->frame);

                y += k->offset;
                chan[i] = y;
            }
            if (i == 9 && t->time == k->frame) {
                request_bank2_sound_remapped(&t->pose[12], (s32)*sound);
            }
        }
        t->time++;
        flmatInit(rot);
        flmatSetYXZ33(rot, chan[0], chan[1], chan[2]);
        flmatInit(t->pose);
        flmatMul33(t->pose, rot, (f32 *)(base + (t->slot << 6) + 0xB20));
        t->pose[12] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB50 / 4], chan[3]);
        t->pose[13] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB54 / 4], chan[4]);
        t->pose[14] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB58 / 4], chan[5]);
        t->pose[15] = ((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB5C / 4];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].commit != 0) {
            *(Pose16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(Pose16 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}

typedef struct {
    f32 m[16];
} Mat4;

extern MoveKey *D_006EF070[];      /* per mode: the keys of the turn (a key's frame may carry a sound in bits 16 to 30) */
extern u8 D_0023AFA0[4];           /* per mode: write the matrix back to the slot at the end */

/* The sound packed into a key's frame, 0 for none. */
#define PACKED_BITS(frame) ((frame) & 0x7FFF0000)
#define PACKED_SOUND(frame) ((u16)(PACKED_BITS(frame) >> 16))

/* Turns a bound model slot's matrix about the vertical axis (modes 0 and 3) or the sideways axis (the others) by the
   mode's keyframed angle, requesting the sound packed into a key when it is reached; at the end the matrix is written
   back to the slot if the mode asks for it and the task is released. */
#define MATS_SLOT(slot) ((f32 *)(mats + ((slot) << 6) + 0xB20))
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(SlotTask *t);
#ifdef NON_MATCHING   /* 11 words differ, all registers: the key pointer and the loop count have each other's saved register (s0 and s1) */
/* File 1 only. */
void tick_four_mode_axis_rotation_curve_task_with_packed_sound_and_commit_candidate(SlotTask *t) {
    f32 rot[16];
    s32 count;
    u16 angle;
    f32 x;
    u8 *mats = D_00470090;
    s32 i;
    MoveKey *key;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->key = 0;
        t->step++;
        *(Mat4 *)t->pose = ((Mat4 *)(mats + 0xB20))[t->slot];
        if (PACKED_BITS(D_006EF070[t->moveIndex][0].frame) != 0) {
            request_bank2_sound_remapped(&t->pose[12], PACKED_SOUND(D_006EF070[t->moveIndex][0].frame));
        }
        /* fall through */
    case 1:
        count = gOptionsHalfRate[0] != 0 ? 2 : 1;
        for (i = 0; i < count; i++) {
            key = &D_006EF070[t->moveIndex][t->key];
            x = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            x += key[0].offset;
            angle = flConvertRtoS(x);
            if (t->moveIndex == 0 || t->moveIndex == 3) {
                func_00340310(0, angle, 0, rot);
            } else {
                func_00340310(angle, 0, 0, rot);
            }
            flmatInit(t->pose);
            flmatMul33(t->pose, rot, MATS_SLOT(t->slot));
            t->pose[12] = MATS_SLOT(t->slot)[12];
            t->pose[13] = MATS_SLOT(t->slot)[13];
            t->pose[14] = MATS_SLOT(t->slot)[14];
            t->pose[15] = MATS_SLOT(t->slot)[15];
            t->time++;
            if (key[1].frame < t->time) {
                t->key++;
                if (PACKED_BITS(key[1].frame) != 0) {
                    request_bank2_sound_remapped(&t->pose[12], PACKED_SOUND(key[1].frame));
                }
                if (key[2].frame == -1) {
                    t->step = 2;
                    return;
                }
            }
        }
        break;
    case 2:
        if (D_0023AFA0[t->moveIndex] != 0) {
            ((Mat4 *)(mats + 0xB20))[t->slot] = *(Mat4 *)t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}
#endif
#undef MATS_SLOT
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
extern u8 D_00470090[];
