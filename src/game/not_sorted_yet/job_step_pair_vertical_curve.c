/* BOTH GAMES | game > not sorted yet > job_step_pair_vertical_curve.c */
/* GAME.BIN: small tests and steps of the enemies and two jobs. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
#include "actor_step.h"
#include "savedtarget.h"
#include "vu0.h"

void Job_Clear(Job *j);

/* Spawns two vertical-curve slot tasks once flag 0x2000 in gEventFlags[5] is set, waits 30 frames, and sets flag 0x83.
   File 1 only. */
void Job_StepPairVerticalCurve(void *job) {
    Job *j = (Job *)job;
    CurveJobWork *w = (CurveJobWork *)j->args;
    u8 *task;

    switch (j->step) {
    case 0:
        if (gEventFlags[5] & 0x2000) {
            j->step++;
            if ((task = create_callback_task(j, Task_LiftRoomModelWithSound)) != NULL) {
                task[6] = resolve_resource_byte_id_table32(11);
                w->tasks[0] = task;
                w->count++;
            }
            if ((task = create_callback_task(j, Task_LiftRoomModelWithSound)) != NULL) {
                task[6] = resolve_resource_byte_id_table32(13);
                w->tasks[1] = task;
                w->count++;
            }
            /* @bug: increments w->count for each spawned task, then overwrites w->count with 30. */
            w->count = 30;
        }
        break;
    case 1:
        if (--w->count == 0) {
            j->step++;
        }
        break;
    case 2:
        EvFlag_PutAsOurs(0x83, 1);
        Job_Clear(j);
        break;
    }
}
