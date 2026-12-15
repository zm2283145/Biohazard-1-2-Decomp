/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_38_f1.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "vu0.h"

/* One keyframe of a horizontal slide: the offset reached at the frame. */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

typedef struct {
    f32 m[16];
} Mat4;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
/* The job block of the task that spawned a slot task, at 0x60 of it. */
typedef struct {
    u8 pad0[0x14];
    SlotTask *children[2]; /* 0x74 */
    u8 pad1C;
    u8 done;               /* 0x7D: how many of its children have finished */
} SlotJob;

typedef struct {
    u8 pad0[0x60];
    SlotJob job; /* 0x60 */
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
    SlotOwner *owner;       /* 0x28 */
    u8 pad2C[4];
    Mat4 pose;              /* 0x30: the slot's matrix when it started; moved along x */
};

extern MoveKey *D_0023B320[1];
extern u8 D_00470090[];
extern u8 D_0030659C[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void func_005436F0(SlotTask *t);

#define SLOT_MATRIX(slot) ((f32 *)(mats + ((slot) << 6) + 0xB20))
typedef struct {
    u8 unk0[5];
    u8 cur;
    s16 unk6;
    u8 unk8[0x34 - 8];
    u8 unk34;
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;
extern Unk3AEF50 D_003AEF50[];
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, u8 code);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
typedef struct {
    Vec3 v[2];
} PosPair;
typedef struct {
    u8 pad[0x60];
    s32 idx;
} IdxView;
extern PosPair D_007083E0;
extern PosPair D_00708400;
void create_pose_shot(s32 a, f32 *m, Vec3 *pos, s32 b);
void *create_child_render_work_with_default_callback_tail_adapter_candidate(void *m, Vec3 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(Vec3 *pos);

/* Moves a bound model slot along a keyframed horizontal path, tells the task that spawned it when each part is done, and releases the slot at the end. */
void tick_bound_model_slot_horizontal_keyframe_task_and_parent_completion_candidate(SlotTask *t) {
    MoveKey *key;
    f32 x;
    Vec3 local;
    Vec3 step;
    s8 i;
    u8 *mats;
    f32 *localZ;
    f32 *localY;
    f32 *stepZ;

    mats = D_00470090;
    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->pose = ((Mat4 *)(mats + 0xB20))[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->pose);
        request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x19);
        break;
    case 1:
    case 3:
        i = 0;
        /* match: the original keeps these three addresses in saved registers, so they are pointers of their own. */
        localZ = &local.z;
        localY = &local.y;
        stepZ = &step.z;
        for (; i < D_0030659C[0] + 1; i++) {
            key = &D_0023B320[t->moveIndex][t->key];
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
                    t->owner->job.done++;
                }
            }
            local.x = x;
            *localY = *localZ = 0.0f;
            flvecApplyMat33(&step.x, &local.x, t->pose.m);
            {
                f32 *m = SLOT_MATRIX(t->slot);

                t->pose.m[12] = m[12] + step.x;
            }
            {
                f32 *m = SLOT_MATRIX(t->slot);

                t->pose.m[14] = m[14] + *stepZ;
            }
        }
        break;
    case 2:
        if (--t->delay <= 0) {
            if (t->owner != NULL) {
                t->owner->job.done++;
            }
            request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x1A);
            t->step++;
            t->time = 0;
            t->key = 0;
            t->moveIndex++;
        }
        break;
    default: {
        SlotJob *job = &t->owner->job;

        for (i = 0; i < 2; i++) {
            if (job->children[i] == t) {
                job->children[i] = NULL;
            }
        }
    }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}

/* Clears the task's claim on the selected session slot, publishes code 0 for the local player's actor, drops the
   task's player flag and frees the job. */
void close_selected_task_resource_and_clear_actor_session_state_candidate_006C9AE0(u8 *j) {
    s32 slot = FIELD(j, s32, 0x6C);

    if (slot != 0xFF) {
        u8 cur = D_003AEF50[0].cur;

        if (cur == slot) {
            D_003AEF50[0].unk6 = 0;
            D_003AEF50[cur].unk34 = 0;
        }
    }
    publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 0);
    PlayerFlag_Put(FIELD(j, s32, 0x60), 0, FIELD(j, u8, 0x100));
    Job_Clear(j);
}

/* Spawns the category-fourteen pose work and child render work at the job's selected one of two preset positions,
   plays sound 0xC6, adds the blue light and frees the job. */
void emit_actor_category_fourteen_two_position_actor_and_effect_bundle_candidate(IdxView *j) {
    f32 m[16];
    PosPair b;
    PosPair a;

    b = D_007083E0;
    a = D_00708400;
    flmatInit(m);
    create_pose_shot(0, m, &b.v[j->idx], 2);
    create_child_render_work_with_default_callback_tail_adapter_candidate(0, &a.v[j->idx], 0, 0x8E, -1, 0x1A193);
    request_bank2_sound_remapped(0, 0xC6);
    construct_dual_pool_blue_tinted_transient_light_from_surface_query_candidate(&a.v[j->idx]);
    Job_Clear(j);
}
