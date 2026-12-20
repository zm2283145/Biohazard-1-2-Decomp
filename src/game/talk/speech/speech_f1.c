/* FILE 1 ONLY | game > talk > speech > speech_f1.c */
/* Choosing, saying and showing spoken lines. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "gamedecl.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"

extern u8 *D_00719EB8[5];
extern u8 *D_00719ECC[5];
extern u8 *D_00719EE0[5];
extern s8 D_00719EF4[];
extern DrawObjFull gPlayers[];

extern u8 D_00470090[];
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);

/* A curve task that drives a model slot's matrix from ten channels of keyframes (three angles, three offsets, and a
   sound id): one channel's keyframes and the task. */
typedef struct {
    f32 value;          /* 0x00 */
    s32 time;           /* 0x04: the frame it is reached at; -1 ends the list */
} CurveKey;

typedef struct {
    CurveKey *keys;     /* 0x00: NULL when the channel has no keys */
    s32 commit;         /* 0x04: (channel 0) copy the matrix back to the slot at the end */
} CurveChannel;

typedef struct {
    u8 pad0[0x6 - 0x0];
    u8 slot;                /* 0x6 */
    u8 pad7[0x8 - 0x7];
    u8 step;                /* 0x8 */
    u8 pad9[0xC - 0x9];
    s16 time;               /* 0xC */
    s16 unkE;               /* 0xE */
    s16 delay;              /* 0x10 */
    u8 pad12[0x24 - 0x12];
    CurveChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    Mat44 pose;             /* 0x30 */
} CurveTask;

/* The scene's block at D_00470090: each model slot's pose matrix from 0xB20. */
typedef struct {
    u8 pad0[VER(0xB20, 0xB20)];
    Mat44 pose[8];
} SlotPoses;

#define SLOT_POSE(i) (&base->pose[i])

typedef struct {
    s16 key;
    s16 count;
} HistoryPair;

extern s32 D_007195A4[];

HistoryPair *find_or_claim_first_free_spk_history(s32 id);

/* After a delay, steps ten keyframe channels one frame at a time to turn and move a model slot's matrix; when every
   channel is past its last key it ends, writing the matrix back to the slot if asked.
   File 1 only. */
void tick_delayed_ten_channel_matrix_curve_task_and_conditional_commit_candidate(CurveTask *t) {
    SlotPoses *base = (SlotPoses *)D_00470090;
    f32 rot[16];
    f32 chan[10];
    CurveChannel *ch;
    CurveKey *k;
    s32 i;
    s8 finished;
    f32 *sound;

    switch (t->step) {
    case 0:
        if (--t->delay >= 0) {
            return;
        }
        t->time = 0;
        t->unkE = 0;
        t->delay = 0;
        t->step++;
        t->pose = *SLOT_POSE(t->slot);
        /* fall through */
    case 1:
        ch = t->channels;
        finished = 0;
        ClearBytes(chan, sizeof(chan));
        for (i = 0, sound = &chan[9]; i < 10; i++, ch++) {
            if (ch->keys == NULL) {
                finished++;
                continue;
            }
            k = ch->keys;
            for (;;) {
                if (k[1].time == -1) {
                    break;
                }
                if (k[1].time > t->time) {
                    break;
                }
                k++;
            }
            if (k[1].time == -1) {
                chan[i] = k->value;
                finished++;
            } else {
                f32 y = (k[1].value - k->value) * (f32)(t->time - k->time) / (f32)(k[1].time - k->time);

                y += k->value;
                chan[i] = y;
            }
            if (i == 9 && t->time == k->time) {
                request_bank2_sound_remapped(&t->pose.m[3][0], (s32)*sound);
            }
        }
        t->time++;
        flmatInit(rot);
        flmatSetYXZ33(rot, chan[0], chan[1], chan[2]);
        flmatInit(&t->pose.m[0][0]);
        flmatMul33(&t->pose.m[0][0], rot, &SLOT_POSE(t->slot)->m[0][0]);
        t->pose.m[3][0] = SLOT_POSE(t->slot)->m[3][0] + chan[3];
        t->pose.m[3][1] = SLOT_POSE(t->slot)->m[3][1] + chan[4];
        t->pose.m[3][2] = SLOT_POSE(t->slot)->m[3][2] + chan[5];
        t->pose.m[3][3] = SLOT_POSE(t->slot)->m[3][3];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].commit != 0) {
            *SLOT_POSE(t->slot) = t->pose;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}

/* Player slot's motion file p (kind 0: its two parts by the offsets at 0x10 and 0x14).
   File 1 only. */
void bind_actor_or_common_spk_subtables(u8 *p, s32 kind, s32 slot) {
    if (kind == 0) {
        D_00719ECC[slot] = p + *(s32 *)(p + 0x10);
        D_00719EB8[slot] = p + *(s32 *)(p + 0x14);
    } else {
        D_00719EE0[slot] = p;
    }
    if (slot != 4) {
        D_00719EF4[gPlayers[slot].character] = slot;
    }
}

/* Makes the new speech the current history key when it was used less, or as often with a lower key.
   File 1 only. */
void choose_speech_history_key(s32 id) {
    HistoryPair *cur;
    HistoryPair *next;
    s16 nextCount;
    s16 curCount;

    if (D_007195A4[0] < 0) {
        find_or_claim_first_free_spk_history(id);
        D_007195A4[0] = id;
        return;
    }
    cur = find_or_claim_first_free_spk_history(D_007195A4[0]);
    next = find_or_claim_first_free_spk_history(id);
    if (cur != NULL && next != NULL) {
        nextCount = next->count;
        curCount = cur->count;
        if (nextCount < curCount) {
            D_007195A4[0] = id;
        } else if (curCount == nextCount) {
            if (cur->key > next->key) {
                D_007195A4[0] = id;
            }
        }
    }
}
