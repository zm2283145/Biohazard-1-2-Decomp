/* BOTH GAMES | game > game flow > flags and messages > model_pose_tasks.c */
/* Small tasks that bind one of the room's model slots to a pose, so that the model follows a moving thing.
   Player_StartYawModelTask (both games) and Player_StartZModelTask (File 1 only, for the local z curve) each create a
   task for a character of type 0 and fill in the model slot, a second byte and the owner.
   Door_SetLockedAndBindPose (door_flags.c) binds the slot the same way. Actor_StartDoorModelProgram only hands the
   model slot of a door to the function that picks the program for it. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "job.h"
#include "gamedecl.h"

void *create_callback_task(void *owner, void *fn);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 slot, void *pose);
void task_swing_door_slot();
#ifdef VERSION_F2
void func_00690E30(void *o, u8 model);
#else
void start_door_slot_program_for_character(void *o, u8 model);
void task_slide_door_slot_along_z();
#endif

/* Passes the actor and a door's model slot on to the function that chooses the model's program (its own name is not
   settled; File 2's copy is still func_00690E30).
   Both games. */
void Actor_StartDoorModelProgram(void *o, u8 model) {
#ifdef VERSION_F2
    func_00690E30(o, model);
#else
    start_door_slot_program_for_character(o, model);
#endif
}

/* For a player (type 0): creates a task that binds model slot `model` to its own pose and follows the player.
   Both games. */
void Player_StartYawModelTask(u8 *o, u8 model, u8 b) {
    u8 *e;

    if (o[2] == 0 &&
        (e = create_callback_task(
             0, task_swing_door_slot)) != NULL) {
        bind_model_slot_to_external_pose_and_copy_current_pose(model, e + 0x30);
        e[6] = model;
        e[4] = b;
        FIELD(e, u8 *, 0x28) = o;
    }
}

#ifndef VERSION_F2
/* Like Player_StartYawModelTask, with the task for the local z curve. File 1 only.
   File 1 only. */
void Player_StartZModelTask(DrawObjFull *o, u8 slot, s32 b) {
    u8 *t;

    if (o->type == 0) {
        if ((t = create_callback_task(
                 NULL, task_slide_door_slot_along_z)) != NULL) {
            bind_model_slot_to_external_pose_and_copy_current_pose(slot, t + 0x30);
            t[6] = slot;
            t[4] = b;
            FIELD(t, DrawObjFull *, 0x28) = o;
        }
    }
}
#endif
