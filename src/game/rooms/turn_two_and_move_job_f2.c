// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > turn_two_and_move_job_f2.c */
#define UPSTREAM_F2_PORT 1
/* A File 2 job that shows models of the room turn and move. */

#include "common.h"
#include "turn_two_and_move_job_f2.h"

/* Shows two models turn, and then a third one move, through two cameras; the player is held for as long. It sets its
   flag at the end, also when it is broken off.
   Runs as entry 10 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowModelsTurnAndMove(Job *j) {
    TimedJobWork *w = (TimedJobWork *)j->args;
    SwayTask *task;
    s32 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
            j->step = 6;
        }
    }
    j->unk3 = 6;
    ((u8 *)D_00491359)[0] |= 4;
    switch (j->step) {
    case 0:
        j->step++;
        if (j->args[2] != 0xFF) {
            j->args[2] = 7;
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0x28);
        D_47C804[gGame.playerNo].v = 2;
        w->left = 20;
        break;
    case 1:
        if (--w->left == 0) {
            j->step++;
            if ((task = create_callback_task(j, ModelTask_TurnByKeys)) != NULL) {
                task->slot = resolve_resource_byte_id_table32(3);
            }
            if ((task = create_callback_task(j, ModelTask_TurnByKeys)) != NULL) {
                task->slot = resolve_resource_byte_id_table32(5);
            }
            w->left = 90;
        }
        break;
    case 2:
        if (--w->left == 0) {
            j->step++;
            if (j->args[2] != 0xFF) {
                j->args[2] = 8;
                publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
            }
            w->left = 20;
        }
        break;
    case 3:
        if (--w->left == 0) {
            j->step++;
            if (!(gEventFlags[3] & 0x400000)) {
                if ((task = create_callback_task(j, animate_y_translation_child_second_copy)) != NULL) {
                    task->slot = resolve_resource_byte_id_table32(0);
                }
            }
            w->left = 100;
        }
        break;
    case 4:
        if (--w->left == 0) {
            j->step++;
        }
        break;
    case 5:
        EvFlag_PutAsOurs(j->args[1], 1);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    case 6:
        EvFlag_PutAsOurs(j->args[1], 1);
        EvFlag_PutAsOurs(0x7D, 1);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}
