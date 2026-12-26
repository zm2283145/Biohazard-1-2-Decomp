// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > raise_model_job_f2.c */
#define UPSTREAM_F2_PORT 1
/* A File 2 job that raises a model of the room. */

#include "common.h"
#include "raise_model_job_f2.h"

/* Raises a model of the room in front of a camera while the player is held; at once when its event was over before.
   Runs as entry 12 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RaiseModelAsEventRuns(Job *j) {
    TaskTimerWork *w = (TaskTimerWork *)j->args;
    s32 cam;
    SwayTask *task;

    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
    }
    if (D_0048AC10.flagBanks[0][3] & 0x400) {
        j->step = 5;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        PlayerFlag_Put(j->args[0], 1, j->player);
        w->count = 10;
        break;
    case 1:
        if (--w->count == 0) {
            j->step++;
            w->count = 10;
            request_bank2_sound_remapped(NULL, 0x24);
        }
        break;
    case 2:
        if (--w->count == 0) {
            j->step++;
            if ((task = create_callback_task(j, Task_StepModelRiseC)) != NULL) {
                task->slot = resolve_resource_byte_id_table32((u8)j->args[3]);
                w->task = (TurnTask *)task;
                w->count++;
            }
            if (j->args[2] != 0xFF) {
                publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
            }
            w->count = 40;
        }
        break;
    case 3:
        if (--w->count == 0) {
            j->step++;
        }
        break;
    case 4:
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    case 5:
        if ((task = create_callback_task(j, Task_StepModelRiseC)) != NULL) {
            task->slot = resolve_resource_byte_id_table32((u8)j->args[3]);
            w->task = (TurnTask *)task;
            w->count++;
        }
        Job_Clear(j);
        break;
    }
}
