/* FILE 2 ONLY | game > talk > speech > speech_2_f2.c */
/* Choosing, saying and showing spoken lines. */

#include "common.h"
#include "actorm.h"
#include "game.h"
#include "gamem.h"
#include "ver.h"
#include "gamedecl.h"
#include "item.h"
#include "effect.h"
#include "sce.h"
#include "itemm.h"
#include "options.h"
#include "object.h"
#include "actor_f2.h"
#include "job.h"
#include "thing.h"
#include "vu0.h"
extern u8 D_003065F4[];

void remove_text_bank_messages(s32 kind, s32 entry);
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(
    s32 kind, s32 entry, s32 c, s32 d, s32 frames, s32 f);

/* A key of a scripted curve: the value at a frame. A key whose frame is -1 ends the list. */
typedef struct CurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveKey;

/* The task's list of ten channel entries: the offset of the channel's keys (0 when the channel is unused). */
typedef struct CurveChannel {
    s32 keyOffset; /* 0x00 */
    s32 unk4; /* 0x04 */
} CurveChannel;

/* A task that drives a model's matrix from ten scripted curves (File 2 layout), named by offset. */
typedef struct ChannelTask {
    u8 pad00[6];
    u8 slot; /* 0x06: model slot */
    u8 pad07;
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 frame; /* 0x0C */
    s16 unkE; /* 0x0E */
    s16 delay; /* 0x10 */
    u8 pad12[0x24 - 0x12];
    CurveChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 mat[16]; /* 0x30: the model slot's matrix */
} ChannelTask;

extern u8 D_00470090[];
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);

typedef struct PoseCopy {
    f32 m[16];
} PoseCopy;

/* File 2 only. */
static inline void ClearBytes(void *dst, s32 n) {
    u8 *p = dst;
    s32 left = n;

    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--left != 0);
    }
}

/* match: the sum as a call keeps the matrix height as the first operand.
   File 2 only. */
static inline f32 Raised(f32 height, f32 rise) {
    return height + rise;
}

#ifdef NON_MATCHING

extern u8 D_00470090[];
void request_bank2_sound_remapped(f32 *pos, s32 id);
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);
#endif

extern u8 *D_007604B8[5];
extern u8 *D_007604CC[5];
extern u8 *D_007604E0[5];
extern s8 D_007604F4[];
extern DrawObjFull gPlayers[];

typedef struct {
    s16 key;
    s16 count;
} HistoryPair;

extern s32 D_007195A4[];

HistoryPair *find_or_claim_first_free_spk_history(s32 id);

/* Task of a delayed text display: waits the delay, applies the bank's layout, keeps the text up for its timer, and
   ends the task early when the global flag byte clears or the other flag byte is set.
   File 2 only. */
void tick_spk_text_task(TextShowTask *t) {
    if ((u8)gGame.unk3A == 0 || gGame.unk1E[0] != 0) {
        remove_text_bank_messages(t->unkE, t->unk12);
        gGame.unk3A = 0;
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(
            t->unkE, t->unk12, (s32)t->unk70, (s32)t->unk74, t->timer, t->unk5);
        t->step++;
        /* fall through */
    case 1:
        if (--t->timer <= 0) {
            t->step++;
            gGame.unk3A = 0;
        }
        break;
    case 2:
        Task_Free(t);
        break;
    }
}

/* Drives a model slot's matrix from ten scripted curves (three rotations, a position offset and a sound on the last
   channel), and ends once every curve has reached its last key.
   File 2 only. */
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(ChannelTask *t) {
    u8 *base = D_00470090;
    f32 rot[16];
    f32 value[10];
    CurveChannel *chan;
    CurveKey *key;
    s32 ch;
    s8 finished;
    f32 *sound;

    switch (t->step) {
    case 0:
        if (--t->delay >= 0) {
            return;
        }
        t->frame = 0;
        t->unkE = 0;
        t->delay = 0;
        t->step++;
        *(PoseCopy *)t->mat = *(PoseCopy *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
    case 1:
        chan = t->channels;
        finished = 0;
        ClearBytes(value, sizeof(value));
        for (ch = 0, sound = &value[9]; ch < 10; ch++, chan++) {
            if (chan->keyOffset == 0) {
                finished++;
                continue;
            }
            key = (CurveKey *)(chan->keyOffset + (u32)(*(u8 **)D_003065F4 + 0x8000));
            for (;;) {
                if (key[1].frame == -1) {
                    break;
                }
                if (key[1].frame > t->frame) {
                    break;
                }
                key++;
            }
            if (key[1].frame == -1) {
                value[ch] = key->value;
                finished++;
            } else {
                f32 y = (key[1].value - key->value) * (f32)(t->frame - key->frame) / (f32)(key[1].frame - key->frame);

                y += key->value;
                value[ch] = y;
            }
            if (ch == 9 && t->frame == key->frame) {
                request_bank2_sound_remapped(&t->mat[12], (s32)*sound);
            }
        }
        t->frame++;
        flmatInit(rot);
        flmatSetYXZ33(rot, value[0], value[1], value[2]);
        flmatInit(t->mat);
        flmatMul33(t->mat, rot, (f32 *)(base + (t->slot << 6) + 0xB20));
        t->mat[12] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB50 / 4], value[3]);
        t->mat[13] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB54 / 4], value[4]);
        t->mat[14] = Raised(((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB58 / 4], value[5]);
        t->mat[15] = ((f32 *)((u8 *)((t->slot << 6) + (s32)base)))[0xB5C / 4];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].unk4 != 0) {
            *(PoseCopy *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = *(PoseCopy *)t->mat;
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        Task_Free(t);
        break;
    }
}

/* Keeps where a loaded motion file p is for slot: its two tables (at the offsets in 0x10 and 0x14) for kind 0, the file
   itself otherwise; then notes which slot the player's kind uses (slot 4 is nobody's).
   File 2 only. */
void func_006927D0(u8 *p, s32 kind, s32 slot) {
    if (kind == 0) {
        D_007604CC[slot] = p + *(s32 *)(p + 0x10);
        D_007604B8[slot] = p + *(s32 *)(p + 0x14);
    } else {
        D_007604E0[slot] = p;
    }
    if (slot != 4) {
        D_007604F4[gPlayers[slot].kind] = slot;
    }
}

/* Empty function.
   File 2 only. */
void func_00693D30(void) {
}

/* Makes the new speech the current history key when it was used less, or as often with a lower key.
   File 2 only. */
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
