/* FILE 1 ONLY | game > sound > sound_f1.c */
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
#include "actor_motion_step.h"

extern Npc *D_0023BE04;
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
extern u8 D_0030659C[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void EvFlag_PutAsOurs(s32 id, s32 on);

/* The member of an actor that object.h does not name yet: its primary clip id at 0x1F2. */
typedef struct {
    u8 pad0[0x1F2];
    u16 clip;
} ClipView;

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 sound, s32 range, f32 speed);

/* Finds the NPC whose model matches this effect's slot, then replays sound 5 on it every 120 frames until the NPC
   leaves or reaches state 7 or 4. */
void repeat_npc_sound(Obj250L *e) {
    Npc *npc;

    switch (e->unk8[0]) {
    case 0:
        e->unkC = 0;
        e->unkE = 0;
        e->unk4 = 0;
        for (npc = D_0023BE04; npc != NULL; npc = npc->next) {
            if (npc->active != 0 && npc->unkBB4 == D_23AAE0[e->unk4]) {
                e->unk8[0]++;
                e->target = npc;
                return;
            }
        }
        return;
    case 1:
        npc = e->target;
        if (npc->active == 0 || npc->unkFCF == 7 || npc->unkFCF == 4) {
            e->unk8[0] = 2;
            break;
        }
        if (--e->unkC < 0) {
            e->unkC = 0x78;
            request_class1_actor_sound(npc, 5, 2);
        }
        break;
    case 2:
        func_005436F0(e);
        break;
    }
}
/* Follows an actor of the effect's kind and, every 30 frames while the actor is below height -199, plays one of two
   sounds at its position; ends when no such actor exists. */
void emit_random_sound_below_height(Obj250L *e) {
    Obj250L *target;
    f32 at[3];

    switch (e->unk8[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->unk0 != 0 && target->unk30 == D_23AAE8[e->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            e->unk8[0] = 2;
            break;
        }
        e->target = target;
        e->unkC = 0;
        e->unk8[0]++;
    case 1:
        target = e->target;
        flmatGetTrans(at, (f32 *)target->mtx);
        at[0] += target->pos.x;
        at[1] += target->pos.y;
        at[2] += target->pos.z;
        if (e->unkC == 0) {
            if (at[1] < -199.0f) {
                if (random_number(1) & 1) {
                    request_bank2_sound_remapped(at, 0x2E);
                } else {
                    request_bank2_sound_remapped(at, 0x2F);
                }
                e->unkC = 30;
            }
        } else {
            e->unkC--;
        }
        break;
    case 2:
        func_005436F0(e);
        break;
    }
}

/* Tracks a target from D_0023BDDC and plays sound 0x2E or 0x2F when its y crosses down past D_007081F8[group]. */
void Eff_PlaySoundCrossHeight(Obj250L *fxIn) {
    HeightCrossFx *e = (HeightCrossFx *)fxIn;
    Obj250L *target;
    u16 *ids;
    f32 at[3];

    switch (e->step) {
    case 0:
        ids = D_00708208[e->group];
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->unk0 != 0 && target->unk30 == ids[e->idx]) {
                break;
            }
        }
        if (target == NULL) {
            e->step = 2;
            break;
        }
        e->target = target;
        e->prevY = target->pos.y;
        e->step++;
        e->threshY = D_007081F8[e->group];
    case 1:
        target = e->target;
        flmatGetTrans(at, (f32 *)target->mtx);
        at[0] += target->pos.x;
        at[1] += target->pos.y;
        at[2] += target->pos.z;
        if (target->pos.y <= e->threshY && !(e->prevY <= e->threshY)) {
            if (random_number(1) & 1) {
                request_bank2_sound_remapped(at, 0x2E);
            } else {
                request_bank2_sound_remapped(at, 0x2F);
            }
        }
        e->prevY = target->pos.y;
        break;
    case 2:
        func_005436F0(fxIn);
        break;
    }
}

/* Lowers a bound model slot along the keyed heights while the task is awake; at the last key it raises its event flag
   and sounds 0x82, a step later it writes the matrix back and ends. */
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
        break;
    case 1:
        for (i = 0; i < D_0030659C[0] + 1; i++) {
            if (t->awake != 1) {
                continue;
            }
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
                EvFlag_PutAsOurs(t->flagId, 1);
                request_bank2_sound_remapped(NULL, 0x82);
            }
            t->pose.m[12] = ((f32 *)(base + (t->slot << 6)))[0xB50 / 4];
            t->pose.m[13] = ((f32 *)(base + (t->slot << 6)))[0xB54 / 4] - drop;
            t->pose.m[14] = ((f32 *)(base + (t->slot << 6)))[0xB58 / 4];
            t->pose.m[15] = ((f32 *)(base + (t->slot << 6)))[0xB5C / 4];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *(Mat16 *)((u8 *)((t->slot << 6) + (s32)base) + 0xB20) = t->pose;
        func_005436F0(t);
        break;
    }
}
#pragma pop

/* Requests the sounds that go with the frames of the current clip of an actor of the 0x60F710 family, for the clips that have any. */
void request_60f710_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 0, speed);
        break;
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 2, 0, speed);
        break;
    case 0x6B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 0, speed);
        break;
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, o, 0, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, o, 0, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, o, 0, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x131:
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        break;
    case 0x12F:
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, o, 0, 0, speed);
        break;
    case 0x136:
    case 0x137:
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, o, 0, 0, speed);
        break;
    case 0x139:
    case 0x13A:
    case 0x13B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, o, 0, 0, speed);
        break;
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 0, 0, speed);
        break;
    case 0x142:
    case 0x143:
    case 0x144:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        break;
    case 0x14A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, o, 4, 0, speed);
        break;
    }
}

/* Requests the sounds that go with the frames of the current clip of an actor of the 0x6509A0 family, for the clips that have any. */
void request_6509a0_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8E, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB6, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD0, o, 0, 0, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, o, 12, 0, speed);
        break;
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, o, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x56, o, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x72, o, 9, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x76, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, o, 2, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x56, o, 2, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 1, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, o, 0, 0, speed);
        break;
    case 0xCC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 0, speed);
        break;
    case 0xCD:
    case 0xD2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 0, 0, speed);
        break;
    case 0xCF:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 1, 0, speed);
        break;
    case 0xD5:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 0, speed);
        break;
    case 0xD6:
    case 0xD7:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, o, 1, 0, speed);
        break;
    case 0xD9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, o, 0, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 8, 0, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, o, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 16, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, o, 16, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, o, 16, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 16, 0, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, o, 0, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, o, 1, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, o, 15, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, o, 15, 0, speed);
        break;
    case 0x193:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 4, 0, speed);
        break;
    case 0x194:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 0, speed);
        break;
    case 0x195:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 4, 0, speed);
        break;
    case 0x197:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, o, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, o, 4, 0, speed);
        break;
    case 0x19A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, o, 4, 0, speed);
        break;
    case 0x19D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, o, 4, 0, speed);
        break;
    case 0x19E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, o, 4, 0, speed);
        break;
    case 0x19F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x68, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, o, 4, 0, speed);
        break;
    case 0x1A0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, o, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, o, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, o, 0, 0, speed);
        break;
    case 0xD0:
    case 0xD3:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, o, 1, 0, speed);
        break;
    }
}

/* Requests the sounds that go with the frames of the current clip of an actor of the 0x651350 family, for the clips that have any, two of them only in some states of the actor. */
void request_651350_clip_sounds(DrawObjFull *o, f32 speed) {
    switch (((ClipView *)o)->clip) {
    case 0x64:
    case 0x65:
        if (o->unk520 == 0 || o->unk520 == 1) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, o, 8, 2, speed);
        }
        break;
    case 0x67:
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, o, 8, 2, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, o, 0, 2, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, o, 0, 2, speed);
        break;
    case 0x98:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, o, 0, 2, speed);
        break;
    case 0x99:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, o, 0, 2, speed);
        break;
    case 0x9A:
    case 0x9B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, o, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, o, 0, 2, speed);
        break;
    case 0x9E:
    case 0x9F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, o, 0, 2, speed);
        break;
    case 0xA0:
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, o, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, o, 0, 2, speed);
        break;
    case 0xCA:
        if (o->unk520 == 0x14) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, o, 2, 0, speed);
        }
        break;
    case 0xFA:
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, o, 10, 0, speed);
        break;
    case 0xFC:
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, o, 12, 0, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, o, 4, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC6, o, 4, 0, speed);
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, o, 4, 0, speed);
        break;
    case 0x13A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, o, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, o, 4, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, o, 13, 0, speed);
        break;
    }
}
