/* BOTH GAMES | game > sound > sound_8.c */
/* Sound. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"

void PlayerFlag_Put(u32 n, s32 on, u8 player);

extern Npc *gNpcList;
extern s16 D_23AAE0[4];
void request_class1_actor_sound(void *o, s32 id, s32 flag);
extern Obj250L *D_0023BDDC;
extern u16 D_23AAE8[4];

/* A key of a drop: the height it reaches and the frame it is reached at (a negative frame ends the list). */
typedef struct {
    f32 offset;
    s32 frame;
} DropKey;

typedef struct {
    f32 m[16];
} Mat16;

/* A task that lowers a bound model slot along the keys while it is awake. */
typedef struct {
    u8 pad0[4];
    u8 flagId;              /* 0x04: the event flag it raises */
    u8 pad5;
    u8 slot;                /* 0x06 */
    u8 pad7;
    u8 step;                /* 0x08 */
    u8 pad9[3];
    s16 time;               /* 0x0C */
    s16 key;                /* 0x0E */
    s16 awake;              /* 0x10: 1 while it moves */
    u8 pad12[0x30 - 0x12];
    Mat16 pose;             /* 0x30 */
} DropTask;

extern DropKey *D_0023AB08;
extern u8 D_00470090[];
extern u8 gOptionsHalfRate[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void EvFlag_PutAsOurs(s32 id, s32 on);

/* The member of an actor that object.h does not name yet: its primary clip id at 0x1F2. */
typedef struct {
    u8 pad0[0x1F2];
    u16 clip;
} ClipView;

void Enemy_PlaySoundAtFrame(s32 frame, DrawObjFull *o, s32 sound, s32 range, f32 speed);

#ifdef VERSION_F1
/* Finds the NPC whose model matches this effect's slot, then replays sound 5 on it every 120 frames until the NPC
   leaves or reaches state 7 or 4.
   File 1 only. */
void repeat_npc_sound(Obj250L *e) {
    Npc *npc;

    switch (e->act[0]) {
    case 0:
        e->timer0 = 0;
        e->timer1 = 0;
        e->unk4 = 0;
        for (npc = gNpcList; npc != NULL; npc = npc->next) {
            if (npc->active != 0 && npc->npcModel == D_23AAE0[e->unk4]) {
                e->act[0]++;
                e->target = npc;
                return;
            }
        }
        return;
    case 1:
        npc = e->target;
        if (npc->active == 0 || npc->state == 7 || npc->state == 4) {
            e->act[0] = 2;
            break;
        }
        if (--e->timer0 < 0) {
            e->timer0 = 0x78;
            request_class1_actor_sound(npc, 5, 2);
        }
        break;
    case 2:
        Task_Free(e);
        break;
    }
}
#endif

/* Lowers a bound model slot along the keyed heights while the task is awake; at the last key it raises its event flag
   and sounds 0x82, a step later it writes the matrix back and ends.
   Both games; File 2 sounds the start, ignores awake, sets flag 0x17 and lifts instead of dropping.
   Both games. */
/* match: the original reads the step limit again on every pass, so loop-invariant motion is off. */
#pragma push
#pragma opt_loop_invariants off
void animate_y_translation_child_and_set_selector_scenario_flag_candidate(DropTask *t) {
    DropKey *key;
    f32 drop;
    s8 i;
    u8 *base = D_00470090;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->pose = *(Mat16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->pose);
#ifdef VERSION_F2
        request_bank2_sound_remapped(NULL, 0x14);   /* File 2 sounds the start */
#endif
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
#ifndef VERSION_F2
            if (t->awake != 1) {
                continue;
            }
#endif
            key = &D_0023AB08[t->key];
            drop = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            drop += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
#ifdef VERSION_F2
                PlayerFlag_Put(0x17, 1, 0);
#else
                EvFlag_PutAsOurs(t->flagId, 1);
#endif
                request_bank2_sound_remapped(NULL, VER(0x82, 0x15));
            }
            t->pose.m[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
#ifdef VERSION_F2   /* File 2 lifts instead (written as taking away the negated drop) */
            t->pose.m[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4] - -drop;
#else
            t->pose.m[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4] - drop;
#endif
            t->pose.m[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose.m[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Mat16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = t->pose;
        Task_Free(t);
        break;
    }
}

#ifdef VERSION_F2
extern DropKey *D_0024A3B4; /* the keys of this copy */
/* File 2's second copy of the lift above (0x006E59F0): it sounds 0xD at the start and 0xE at the last key, and
   sets no flag.
   File 2 only. */
void animate_y_translation_child_second_copy(DropTask *t) {
    DropKey *key;
    f32 drop;
    s8 i;
    u8 *base = D_00470090;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->pose = *(Mat16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->pose);
        request_bank2_sound_remapped(NULL, 0xD);
        break;
    case 1:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A3B4[t->key];
            drop = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            drop += key[0].offset;
            t->time++;
            if (key[1].frame <= t->time) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                request_bank2_sound_remapped(NULL, 0xE);
            }
            t->pose.m[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose.m[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4] - -drop;
            t->pose.m[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose.m[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Mat16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = t->pose;
        Task_Free(t);
        break;
    }
}
#endif
#pragma pop

#ifdef VERSION_F1
/* Requests the sounds that go with the frames of the current clip of an actor of the 0x60F710 family, for the clips that have any.
   File 1 only. */
void request_60f710_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x69:
        Enemy_PlaySoundAtFrame(0x24, o, 0, 0, speed);
        break;
    case 0x6A:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, o, 2, 0, speed);
        break;
    case 0x6B:
        Enemy_PlaySoundAtFrame(0x24, o, 0, 0, speed);
        break;
    case 0x6E:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, o, 0, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, o, 0, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x34, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x4C, o, 0, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x131:
    case 0x132:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        break;
    case 0x12F:
    case 0x130:
        Enemy_PlaySoundAtFrame(0x16, o, 0, 0, speed);
        break;
    case 0x136:
    case 0x137:
    case 0x138:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        Enemy_PlaySoundAtFrame(8, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, o, 0, 0, speed);
        break;
    case 0x139:
    case 0x13A:
    case 0x13B:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0xA, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, o, 0, 0, speed);
        break;
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0xC, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 0, 0, speed);
        break;
    case 0x142:
    case 0x143:
    case 0x144:
        Enemy_PlaySoundAtFrame(4, o, 6, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        break;
    case 0x14A:
        Enemy_PlaySoundAtFrame(4, o, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x3C, o, 4, 0, speed);
        break;
    }
}

/* Requests the sounds that go with the frames of the current clip of an actor of the 0x6509A0 family, for the clips that have any.
   File 1 only. */
void request_6509a0_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x16, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x7C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x8E, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xB6, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xD0, o, 0, 0, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x2E, o, 12, 0, speed);
        break;
    case 0x6A:
        Enemy_PlaySoundAtFrame(0x24, o, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, o, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x56, o, 9, 2, speed);
        Enemy_PlaySoundAtFrame(0x72, o, 9, 2, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x76, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x96, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x46, o, 2, 2, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x1C, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x32, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x40, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x56, o, 2, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x1A, o, 1, 0, speed);
        break;
    case 0xCB:
        Enemy_PlaySoundAtFrame(0xA, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, o, 0, 0, speed);
        break;
    case 0xCC:
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x24, o, 0, 0, speed);
        break;
    case 0xCD:
    case 0xD2:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(8, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, o, 0, 0, speed);
        break;
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x28, o, 1, 0, speed);
        break;
    case 0xD5:
        Enemy_PlaySoundAtFrame(0xC, o, 0, 0, speed);
        break;
    case 0xD6:
    case 0xD7:
        Enemy_PlaySoundAtFrame(0x1E, o, 1, 0, speed);
        break;
    case 0xD9:
        Enemy_PlaySoundAtFrame(0x14, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x54, o, 0, 0, speed);
        break;
    case 0x12C:
        Enemy_PlaySoundAtFrame(0xC, o, 8, 0, speed);
        break;
    case 0x12D:
        Enemy_PlaySoundAtFrame(0xE, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x12, o, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        break;
    case 0x130:
        Enemy_PlaySoundAtFrame(0x30, o, 16, 0, speed);
        Enemy_PlaySoundAtFrame(0x48, o, 16, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, o, 16, 0, speed);
        break;
    case 0x131:
        Enemy_PlaySoundAtFrame(0x5A, o, 16, 0, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0x10, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x1A, o, 0, 0, speed);
        break;
    case 0x135:
        Enemy_PlaySoundAtFrame(0x14, o, 1, 0, speed);
        Enemy_PlaySoundAtFrame(0x20, o, 1, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(0x4E, o, 15, 0, speed);
        Enemy_PlaySoundAtFrame(0x78, o, 15, 0, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0x22, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 4, 0, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xC, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 0, speed);
        break;
    case 0x195:
        Enemy_PlaySoundAtFrame(4, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xE, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x18, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 4, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(2, o, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0x28, o, 4, 0, speed);
        break;
    case 0x19A:
        Enemy_PlaySoundAtFrame(0x48, o, 4, 0, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(0x1E, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x2C, o, 4, 0, speed);
        break;
    case 0x19E:
        Enemy_PlaySoundAtFrame(0x1E, o, 4, 0, speed);
        break;
    case 0x19F:
        Enemy_PlaySoundAtFrame(0xC, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0x54, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, o, 4, 0, speed);
        break;
    case 0x1A0:
        Enemy_PlaySoundAtFrame(0x1E, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, o, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, o, 0, 0, speed);
        Enemy_PlaySoundAtFrame(0xA8, o, 0, 0, speed);
        break;
    case 0xD0:
    case 0xD3:
        Enemy_PlaySoundAtFrame(0x32, o, 1, 0, speed);
        break;
    }
}

/* Requests the sounds that go with the frames of the current clip of an actor of the 0x651350 family, for the clips that have any, two of them only in some states of the actor.
   File 1 only. */
void request_651350_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x64:
    case 0x65:
        if (o->motion == 0 || o->motion == 1) {
            Enemy_PlaySoundAtFrame(0x5A, o, 8, 2, speed);
        }
        break;
    case 0x67:
    case 0x68:
        Enemy_PlaySoundAtFrame(0x70, o, 8, 2, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(0x24, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x30, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, o, 0, 2, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(0xC, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, o, 0, 2, speed);
        break;
    case 0x98:
        Enemy_PlaySoundAtFrame(0x10, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, o, 0, 2, speed);
        break;
    case 0x99:
        Enemy_PlaySoundAtFrame(0x14, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x22, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x36, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, o, 0, 2, speed);
        break;
    case 0x9A:
    case 0x9B:
        Enemy_PlaySoundAtFrame(0x12, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, o, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9D:
        Enemy_PlaySoundAtFrame(8, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, o, 0, 2, speed);
        break;
    case 0x9E:
    case 0x9F:
        Enemy_PlaySoundAtFrame(0x14, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2C, o, 0, 2, speed);
        break;
    case 0xA0:
    case 0xA1:
        Enemy_PlaySoundAtFrame(0x14, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x24, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, o, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, o, 0, 2, speed);
        break;
    case 0xCA:
        if (o->motion == 0x14) {
            Enemy_PlaySoundAtFrame(2, o, 2, 0, speed);
        }
        break;
    case 0xFA:
    case 0xFB:
        Enemy_PlaySoundAtFrame(6, o, 10, 0, speed);
        break;
    case 0xFC:
    case 0xFD:
        Enemy_PlaySoundAtFrame(0x20, o, 12, 0, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(6, o, 4, 0, speed);
        break;
    case 0x136:
        Enemy_PlaySoundAtFrame(4, o, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0xC6, o, 4, 0, speed);
        break;
    case 0x138:
        Enemy_PlaySoundAtFrame(0x14, o, 4, 0, speed);
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(4, o, 7, 0, speed);
        Enemy_PlaySoundAtFrame(0xAE, o, 4, 0, speed);
        break;
    case 0x15E:
        Enemy_PlaySoundAtFrame(0x36, o, 13, 0, speed);
        break;
    }
}
#endif
