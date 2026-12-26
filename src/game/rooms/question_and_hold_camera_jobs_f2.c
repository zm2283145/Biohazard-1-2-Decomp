// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > question_and_hold_camera_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs of the rooms that ask with two cameras after it, or hold a camera for a second. */

#include "common.h"
#include "question_and_hold_camera_jobs_f2.h"

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Asks the player; for a yes sets a flag, shows a camera for a second and another for two. A player who is hit ends it.
   Runs as entry 10 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskThenShowTwoCameras(Job *j) {
    if (test_selected_player_BA0_mask20000()) {
        j->step = 5;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[0]) && j->markerSet == 0) {
        j->step = 5;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        j->markerSet = 0;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2], 1);
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2], 1);
        break;
    case 2:
        j->step = 3;
        j->markerSet = 1;
        j->unkC = 60;
        EvFlag_PutAsOurs(j->args[0], 1);
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        set_or_clear_auxiliary_spk_bit(0x91, 1);
        break;
    case 3:
        if (--j->unkC < 0) {
            j->step = 4;
            j->unkC = 120;
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[4], 0xFFFF);
        }
        break;
    case 4:
        if (--j->unkC >= 0) {
            break;
        }
    case 5:
        if (gRoomCameras.current == j->args[3] || gRoomCameras.current == j->args[4]) {
            gRoomCameras.forcedTime = 0;
            D_003AEF84[gRoomCameras.current].v = 0;
        }
        ((FlagBank *)&D_0048AC10)[0].flags[(u32)j->args[1] >> 5] &= ~(1 << (j->args[1] & 0x1F));
        D_0048ACD0[(u32)j->args[1] >> 5] &= ~(1 << (j->args[1] & 0x1F));
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}

/* Keeps the player where it is for a second with a camera of the room on, and a prompt until its flag is set.
   Runs as entry 9 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_HoldPlayerWithCamera(Job *j) {
    s32 *a = j->args;
    s32 cam;

    if ((D_47C8E8[gGamePlayerNo[0]].v & 0x4000000) || gGamePlayerNo[1] != 0 ||
        (D_47C8E8[gGamePlayerNo[0]].v & 0x8000000)) {
        j->step = 2;
    }
    if (EvFlag_IsSet(j->args[1])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        j->unk3 = 2;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0x28);
        D_47C804[gGamePlayerNo[0]].v = 2;
        *(u16 *)&a[6] = 60;
        break;
    case 1:
        if (j->args[4] != 0xFF && !EvFlag_IsSet(j->args[1])) {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 1);
        }
        if (--*(u16 *)&a[6] == 0) {
            j->step++;
        }
        break;
    case 2:
        if (j->args[1] != 0xFF) {
            EvFlag_PutAsOurs(j->args[1], 1);
        }
        if (j->args[0] != 0xFF) {
            PlayerFlag_Put(j->args[0], 0, j->player);
        }
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        Job_Clear(j);
        break;
    }
}
