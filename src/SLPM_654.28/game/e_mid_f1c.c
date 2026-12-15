/* GAME.BIN (File 1): enemy action updates and a model that drops along a set of keys. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 v[4];
} Rot4;

typedef struct {
    u8 pad0[0xCD8];
    u8 keys[0x10]; /* 0xCD8 */
} KeyView;

extern void (*D_006DACB0[])(Thing *t);
extern u8 D_006DAD40[];

void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void decrement_actor_c2e_timer(Thing *t);
void func_00577870(Thing *t, void *defs, void *ks);
void func_005DD730(Thing *t);
s32 func_005DD8A0(Thing *t);
void Thing_UpdateTargetRelation(Thing *t, void *target);

/* One frame of this enemy kind: keeps the previous position and angles, runs the bookkeeping, the handler of its action and the movement, and reports the action change. */
void tick_enemy_updated_by_action(Thing *t) {
    s32 result;

    *(Vec3f *)t->prevPos = *(Vec3f *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->parts[0x13F - 0xF4] != 0) {
        result = func_005DD8A0(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                func_005DD730(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DACB0[t->act[0]](t);
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    func_00577870(t, D_006DAD40, ((KeyView *)t)->keys);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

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
void request_bank2_sound_remapped(f32 *pos, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);

#define SLOT_MATRIX(slot) ((Mat16 *)(((slot) << 6) + base + 0xB20))

/* Lowers a bound model slot along the keyed heights while the task is awake; at the last key it raises its event flag and sounds 0x82, a step later it writes the matrix back and ends. */
void animate_y_translation_child_and_set_selector_scenario_flag_candidate(DropTask *t);
#ifdef NON_MATCHING   /* REG-ONLY-ish, 1 extra instruction and about 20 words differ: the original compares the new time with the next key's frame after the division (mine schedules the compare before it), and in the two matrix copies the original adds the slot offset as slot<<6 + base with the operands swapped; everything else, including the saved registers and the matrix struct copy loops, is identical */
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
        t->pose = *SLOT_MATRIX(t->slot);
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
            if (t->time >= key[1].frame) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                EvFlag_PutAsOurs(t->flagId, 1);
                request_bank2_sound_remapped(NULL, 0x82);
            }
            t->pose.m[12] = SLOT_MATRIX(t->slot)->m[12];
            t->pose.m[13] = SLOT_MATRIX(t->slot)->m[13] - drop;
            t->pose.m[14] = SLOT_MATRIX(t->slot)->m[14];
            t->pose.m[15] = SLOT_MATRIX(t->slot)->m[15];
        }
        break;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        *SLOT_MATRIX(t->slot) = t->pose;
        func_005436F0(t);
        break;
    }
}
#endif
