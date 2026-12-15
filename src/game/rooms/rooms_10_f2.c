/* FILE 2 ONLY | game > rooms > rooms_10_f2.c */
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
#include "gamem.h"
#include "options.h"
#include "vu0.h"
#ifdef NON_MATCHING
s32 func_005436F0(void *task);
#endif

/* A key of a scripted curve: the value at a frame. A key whose frame is -1 ends the list. */
typedef struct CurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveKey;

extern u8 D_00470090[];
s32 func_005436F0(void *task);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);

void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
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
void request_bank2_sound_remapped(f32 *pos, s32 id);
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);

extern CurveKey *D_006EED60[];
extern CurveCue **D_006EEE98[];
extern s32 D_00472D10[];
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);

/* REWRITE | 134 words off (245 vs 257) | confidence high | next: the original reads the owner pointer and the pass count once before the loop and keeps the matrix pointers in saved registers.
   Task that turns a model slot's matrix about the vertical axis along a scripted curve (one or two passes per frame by option),
   plays the curve's sound cues, and ends when the curve reaches its last key, or at once when the owner's flag word has bit 0x04000000. */
void tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate(CurveTask *t) {
    ActorM *owner = t->owner;
    f32 *source = (f32 *)(D_00470090 + (t->slot << 6) + 0x5540);
    CurveCue **cues;
    s32 passes;
    s32 pass;
    s32 i;

    if (t->track == 1 && (owner->unkBB8 & 0x04000000)) {
        t->step = 2;
    }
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
        cues = D_006EEE98[D_00472F10[t->slot]];
        passes = (*(u8 *)0x3137AC == 0) ? 1 : 2;
        for (pass = 0; pass < passes; pass++) {
            CurveKey *key = D_006EED60[owner->unkBB1 + t->track * 2] + t->keyIndex;
            CurveCue *cue;
            f32 rot[16];

            func_00340310(0, flConvertRtoS((key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].value) & 0xFFFF, 0, rot);
            flmatInit(t->mat);
            flmatMul33(t->mat, rot, source);
            t->mat[12] = source[12];
            t->mat[13] = source[13];
            t->mat[14] = source[14];
            t->mat[15] = source[15];
            t->frame++;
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
            if (key[1].frame < t->frame) {
                t->keyIndex++;
                if (key[2].frame == -1) {
                    if (t->track == 1) {
                        t->step = 3;
                    } else {
                        t->step++;
                    }
                    return;
                }
            }
        }
        break;
    case 3:
        if (D_00472D10[t->slot] != (s32)t->mat) {
            func_005436F0(t);
        }
        break;
    case 2:
        if (t->track == 0 || t->track == 6) {
            f32 *saved = (f32 *)(D_00470090 + (t->slot << 6) + 0xB20);

            for (i = 0; i < 16; i++) {
                saved[i] = t->mat[i];
            }
        }
        if (D_00472D10[t->slot] == (s32)t->mat) {
            unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        }
        func_005436F0(t);
        break;
    }
}

/* The door record the scene slot is chosen from; its kind decides which bytes carry the model and the variant. */
typedef struct DoorRecView {
    u8 pad00[0x30];
    u8 type; /* 0x30 */
    u8 pad31[0x44 - 0x31];
    u8 unk44; /* 0x44 */
    u8 pad45[0x4C - 0x45];
    u8 unk4C; /* 0x4C */
    u8 pad4D[0x58 - 0x4D];
    u8 unk58; /* 0x58 */
    u8 pad59[0x60 - 0x59];
    u8 unk60; /* 0x60 */
} DoorRecView;

/* One 0x60-byte scene slot record of the table at D_00470090 + 0x4F40. */
typedef struct SceneProgramSlot {
    u8 pad0;
    u8 unk1; /* 0x01 */
    u8 pad2;
    s8 unk3; /* 0x03 */
    s8 unk4; /* 0x04 */
    u8 pad5;
    u8 model; /* 0x06 */
    u8 anim; /* 0x07: which program list */
    u8 step; /* 0x08 */
    s8 unk9; /* 0x09 */
    u8 unkA; /* 0x0A */
    u8 padB[0x20 - 0xB];
    u8 pose[0x40]; /* 0x20 */
} SceneProgramSlot;

extern u8 *D_006ED840[];
extern u8 D_006ED780[];
extern u16 D_0048AFB6[][6];
DoorRecView *Zone_FindDoor(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 model, void *pose);

/* REWRITE | 44 words off (107 vs 109) | confidence high | next: the original keeps the program list pointer in v1 across the stores and reloads the step byte each time.
   Chooses a scene slot's program from the door it belongs to: takes the model and variant from the door (kinds 0 and 2), picks the program list
   from the variant, binds the model's pose and sets the first two steps of the list. Other door kinds do nothing here (the original reads
   whatever the model and variant registers held). */
void choose_scene_slot_program_from_resource_type_and_room_variant_candidate(u8 id) {
    SceneProgramSlot *slot = (SceneProgramSlot *)(D_00470090 + id * 0x60 + 0x4F40);
    DoorRecView *door = Zone_FindDoor(id);
    u8 *list;
    u8 variant;
    u8 model;

    if (door == NULL) {
        return;
    }
    switch (door->type) {
    case 0:
        variant = door->unk60;
        model = door->unk4C;
        break;
    case 2:
        model = door->unk44;
        variant = door->unk58;
        break;
    default:
        return;
    }
    if (variant == 3 || variant == 1) {
        slot->anim = 0x1C;
    } else if (variant == 0) {
        slot->anim = 0x10;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, slot->pose);
    slot->model = model;
    slot->unk3 = 1;
    slot->unk4 = 1;
    list = D_006ED840[slot->anim];
    slot->step = 0;
    slot->unkA = list[slot->step];
    slot->step++;
    slot->unk1 = D_006ED780[list[slot->step] * 2];
    if (D_0048AFB6[*(u16 *)0x3137BC][0] & (1 << id)) {
        slot->unk9 = list[slot->step] * 4 + 2;
    } else {
        slot->unk9 = list[slot->step] * 4;
    }
}

void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
#endif
