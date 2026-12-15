/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_40_f1.c */
/* GAME.BIN (File 1 only): the per-frame tasks that follow a room thing or a model slot. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"

s32 func_005436F0(void *p);
extern DrawObjFull *D_0023BDDC;

/* A task that watches a room thing: its state, the thing it follows and the table entry that picked it. */
typedef struct {
    u8 pad0[4];
    u8 kind;           /* 0x04: index in D_0023B358 */
    u8 pad5[3];
    u8 state;          /* 0x08 */
    u8 pad9[3];
    s16 timer;         /* 0x0C */
    u8 padE[0x24 - 0xE];
    DrawObjFull *owner; /* 0x24 */
} ThingTask;

/* The parts of the followed thing that the sound tasks read. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x1F0 - 0x44];
    f32 *mat;   /* 0x1F0 */
    u8 pad1F4[0x214 - 0x1F4];
    f32 param;  /* 0x214 */
} FollowedThing;

extern u16 D_0023B358[4];
extern f32 D_00239DC4;

/* Task that finds the room thing of its kind and, while that thing's value stays at or above a threshold, plays one of
   two sounds at its position; state 2 deletes the task. */
void tick_thing_sound_task(ThingTask *task) {
    DrawObjFull *o;
    FollowedThing *thing;
    f32 pos[4];

    switch (task->state) {
    case 0:
        for (o = D_0023BDDC; o != NULL; o = o->next) {
            if (o->active != 0 && o->unk30 == D_0023B358[task->kind]) {
                break;
            }
        }
        if (o == NULL) {
            task->state = 2;
            return;
        }
        task->owner = o;
        task->state++;
    case 1:
        thing = (FollowedThing *)task->owner;
        flmatGetTrans(pos, thing->mat);
        if (thing->param < D_00239DC4) {
            return;
        }
        if (random_number(1) & 1) {
            request_bank2_sound_remapped(pos, 0x39);
            return;
        }
        request_bank2_sound_remapped(pos, 0x3A);
        return;
    case 2:
        func_005436F0(task);
        break;
    }
}

/* A task that turns a model slot's pose: its kind, the slot, the pose copy and the thing whose state steers the
   turn. */
typedef struct {
    u8 pad0[4];
    u8 kind;     /* 0x04 */
    u8 pad5;
    u8 slot;     /* 0x06 */
    u8 pad7;
    u8 state;    /* 0x08 */
    u8 pad9[3];
    s16 angle;   /* 0x0C */
    u8 padE[0x28 - 0x0E];
    Thing *owner; /* 0x28 */
    u8 pad2C[4];
    f32 pose[12]; /* 0x30 */
    f32 pos[3];   /* 0x60 */
} SlotTurnTask;

/* One row of the slot table: the first float of the 0x40 byte row is the offset the pose is set to. */
typedef struct {
    f32 v;
    u8 pad[0x3C];
} SlotOffsetRow;

extern SlotOffsetRow D_00470BE0[];
extern SlotOffsetRow D_00470BE4[];
extern SlotOffsetRow D_00470BE8[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);

/* Task that turns a model slot's pose a quarter step a frame in the direction its owner's state asks, places the pose
   at the slot's table offsets and lets go of the slot when the owner's state reaches 0xFF; state 2 releases it. */
void tick_slot_turn_task(SlotTurnTask *task) {
    Thing *owner = task->owner;

    switch (task->state) {
    case 0:
        task->state++;
        bind_model_slot_to_external_pose_and_copy_current_pose(task->slot, task->pose);
        task->angle = 0;
    case 1:
        if (task->kind == 0) {
            if (owner->unkE != 0) {
                if ((s16)owner->unkE == 1) {
                    task->angle += 0x100;
                } else if ((s16)owner->unkE == 2) {
                    task->angle -= 0x100;
                }
            }
        }
        func_00340310(0, task->angle, 0, task->pose);
        task->pos[0] = D_00470BE0[task->slot].v;
        task->pos[1] = owner->mtx[1] + D_00470BE4[task->slot].v;
        task->pos[2] = D_00470BE8[task->slot].v;
        if (owner->unkE != 0xFF) {
            return;
        }
        task->state++;
        return;
    case 2:
        unbind_model_slot_and_clear_external_pose_pointer(task->slot);
        func_005436F0(task);
        break;
    }
}
