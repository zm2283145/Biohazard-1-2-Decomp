// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > room_model_and_choice_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs of the rooms: doors that show a blow, models that rise or turn, and cameras with a prompt or a
   question. */

#include "common.h"
#include "room_model_and_choice_jobs_f2.h"

Vec3 D_007178B0[4] = {
    {10510.0f, 0.0f, 5550.0f},
    {9500.0f, 90.0f, 6050.0f},
    {9870.0f, 400.0f, 5550.0f},
    {0.0f, 0.0f, 0.0f},
};

s32 D_007178E0[4] = {
    117,
    117,
    117,
    -1,
};

s32 D_007178F0[4] = {
    118,
    118,
    118,
    -1,
};

Vec3 D_0074DF40[10] = {
    {9615.0f, 0.0f, 10337.0f}, {8400.0f, 0.0f, 9840.0f},  {7353.0f, 0.0f, 10324.0f}, {6826.0f, 0.0f, 8927.0f},
    {10446.0f, 0.0f, 7168.0f}, {10591.0f, 0.0f, 8082.0f}, {11044.0f, 0.0f, 7373.0f}, {8150.0f, 0.0f, 7240.0f},
    {8899.0f, 0.0f, 7201.0f},  {6232.0f, 0.0f, 6868.0f},
};

s16 D_0074DFC0[24] = {
    -32768, 0, -32768, -6144, 26624, 16384, 0, -32768, -32768, 10240, 0, 0, 0, 256, 256, 1, 257, 0, 0, 0, 0, 0, 0, 0,
};

WaitTable D_0074DFF0 = {
    {9, 10, 11, 10, 12, 13, 7, 8, 9, 9, 9, 12, 5, 7, 7, 8, 8, 10, 3, 5, 5, 6, 6, 8},
};

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Shows the blows a door takes: a sound and dust at each one, others when it breaks, and then its flag.
   Runs as entry 10 of the table that Job_RunHandler reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowDoorBlows(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        j->step++;
        args[6] = D_004776E0[args[3]][args[4]];
    case 1:
        if (EvFlag_IsSet(args[0])) {
            D_004776E0[args[3]][args[4]] = 0;
        }
        if (D_004776E0[args[3]][args[4]] <= 0) {
            j->step++;
            request_bank2_sound_remapped(&D_007178B0[args[1]], D_007178E0[args[1]]);
            func_005B2C80(&D_007178B0[args[1]].x, 1.0f, 0x4000, args[1] + 4, 1);
        } else {
            if (args[6] != D_004776E0[args[3]][args[4]]) {
                request_bank2_sound_remapped(&D_007178B0[args[1]], D_007178F0[args[1]]);
                func_005B2C80(&D_007178B0[args[1]].x, 1.0f, 0x4000, args[1] + 4, 0);
            }
            args[6] = D_004776E0[args[3]][args[4]];
        }
        break;
    case 2:
        EvFlag_PutAsOurs(args[0], 1);
        Job_Clear(j);
        break;
    }
}

/* Job_ShowDoorBlows for doors with a table of their own for the dust.
   Runs as entry 13 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowDoorBlowsB(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        j->step++;
        args[6] = D_004776E0[args[3]][args[4]];
    case 1:
        if (EvFlag_IsSet(j->args[1])) {
            D_004776E0[args[3]][args[4]] = 0;
        }
        if (D_004776E0[args[3]][args[4]] <= 0) {
            j->step++;
            request_bank2_sound_remapped(&D_0074DF40[args[1]], 0x18);
            func_005B2C80(&D_0074DF40[args[1]].x, 1.0f, D_0074DFC0[args[1]], D_0074DFD8[args[1]], 1);
        } else {
            if (args[6] != D_004776E0[args[3]][args[4]]) {
                request_bank2_sound_remapped(&D_0074DF40[args[1]], 0x1A);
                func_005B2C80(&D_0074DF40[args[1]].x, 1.0f, D_0074DFC0[args[1]], D_0074DFD8[args[1]], 0);
            }
            args[6] = D_004776E0[args[3]][args[4]];
        }
        break;
    case 2:
        EvFlag_PutAsOurs(args[0], 1);
        Job_Clear(j);
        break;
    }
}

/* Shows a camera and a prompt, raises a model of the room and waits a second. A player who is out ends it.
   Runs as entry 12 of the table that Job_RunHandler reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RaiseModelWithPrompt(Job *j) {
    s32 cam;
    TaskTimerWork *w = (TaskTimerWork *)j->args;
    TurnTask *t;

    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        if (D_48FE70[1] & 0x20000000) {
            if (j->args[4] != 0xFF) {
                display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 60);
            }
        }
        w->count = 20;
        break;
    case 1:
        if (--w->count == 0) {
            j->step++;
            w->count = 60;
            if ((t = create_callback_task(j, ModelSlot_RaiseAlongCurve)) != NULL) {
                t->model = resolve_resource_byte_id_table32(2);
                w->task = t;
            }
        }
        break;
    case 2:
        if (--w->count == 0) {
            j->step++;
        }
        break;
    case 3:
        PlayerFlag_Put(j->args[0], 1, j->player);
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

/* Shows a camera for a second while a model of the room rises, then sets a flag of the player.
   Runs as entry 5 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RaiseModelWithCamera(Job *j) {
    s32 cam;
    TaskTimerWork *w = (TaskTimerWork *)j->args;
    TurnTask *t;

    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
    }
    switch (j->step) {
    case 0:
        j->unk3 = 2;
        j->step++;
        if ((t = create_callback_task(j, Task_StepModelRiseA)) != NULL) {
            t->model = resolve_resource_byte_id_table32(7);
            w->task = t;
            w->count++;
        }
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        w->count = 60;
        break;
    case 1:
        if (--w->count == 0) {
            j->step++;
        }
        break;
    case 2:
        PlayerFlag_Put(j->args[0], 1, j->player);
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

/* Turns two models of the room a step each time a flag of the scenario comes, until the number it rolled is reached;
   then sets its event flag.
   Runs as entry 15 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_TurnTwoModelsUntilRoll(Job *j) {
    BytePair ways = D_0024A390;
    WaitTable waits = D_0074DFF0;
    s16 i;
    TurnTask *t;
    PairWork *w = (PairWork *)j->args;
    s16 k;

    switch (j->step) {
    case 0:
        j->step++;
        w->last = waits.v[gGameDifficulty[0] * 6 + random_number(0) % 6];
        w->tasks = 0;
        w->unk25 = 0;
        w->step = 10;
        w->unk10 = 0;
        for (i = 0; i < 2; i++) {
            if ((t = create_callback_task(j, ModelSlot_TurnYByCurve)) != NULL) {
                t->model = resolve_resource_byte_id_table32((u8)(w->msg + i * 3));
                t->curve = ways.v[i];
                w->task[i] = t;
                w->tasks++;
            }
        }
        break;
    case 1:
        if (D_48FE70[1] & 0x1000) {
            w->count++;
            PlayerFlag_Put(0x2C, 0, 0);
            if (w->last == w->count) {
                j->step++;
            } else {
                for (k = 0; k < 2; k++) {
                    w->task[k]->go = 1;
                    if (k == 1) {
                        request_bank2_sound_remapped(NULL, 0x25);
                    }
                }
            }
        }
        break;
    case 2:
        if (j->count == 0) {
            EvFlag_PutAsOurs(w->flag, 1);
            Job_Clear(j);
        }
        break;
    }
}

/* Shows a camera with two sounds, 20 frames apart, and three seconds later a prompt. A player who is out ends it.
   Runs as entry 1 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowCameraWithTwoSounds(Job *j) {
    CameraWaitWork *w = (CameraWaitWork *)j->args;
    s32 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        j->step = 4;
    }
    switch (j->step) {
    case 0:
        j->step++;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        PlayerFlag_Put(9, 0, j->player);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        break;
    case 1:
        j->step++;
        w->left = 20;
        request_bank2_sound_remapped(NULL, 9);
        break;
    case 2:
        if (--w->left <= 0) {
            j->step++;
            w->left = 180;
            request_bank2_sound_remapped(NULL, 0xA);
        }
        break;
    case 3:
        if (--w->left <= 0) {
            j->step++;
            display_indexed_task_message_without_extra_parameter_candidate(8, 60);
        }
        break;
    case 4:
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    }
}

/* Shows a camera for a second, with a prompt until its flag is set. A player who is out ends it.
   Runs as entry 6 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowCameraForASecond(Job *j) {
    s32 cam;
    TaskTimerWork *w = (TaskTimerWork *)j->args;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        j->step = 2;
    }
    if (EvFlag_IsSet(j->args[1])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->unk3 = 2;
        j->step++;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        w->count = 60;
        break;
    case 1:
        if (!EvFlag_IsSet(j->args[1])) {
            display_indexed_task_message_without_extra_parameter_candidate(0xE, 1);
        }
        if (--w->count == 0) {
            j->step++;
        }
        break;
    case 2:
        PlayerFlag_Put(j->args[0], 0, j->player);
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

/* Asks the player with a camera of the room on, and for a yes sets a flag that was not set, with a sound. A player who
   is hit ends it.
   Runs as entry 1 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskWithCameraOnce(Job *j) {
    s32 cam;

    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 3;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[1])) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 1:
        if ((s8)tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3) == 2) {
            if (!EvFlag_IsSet(j->args[0])) {
                EvFlag_PutAsOurs(j->args[0], 1);
                PlayerFlag_Put(j->args[2], 1, j->player);
                request_bank2_sound_remapped(NULL, 0x5B);
            }
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        j->step++;
        TimedText_ShowMode0((u16)(j->args[4] + 1), 60);
    case 3:
        PlayerFlag_Put(j->args[1], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[3]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}

/* Asks the player with a camera of the room on, and for a yes sets two flags of the player, with a line or a sound. A
   player who is hit ends it.
   Runs as entry 7 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskWithCameraAndLine(Job *j) {
    s32 cam;

    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 3;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[1])) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        break;
    case 2:
        j->step++;
        PlayerFlag_Put(j->args[0] + 1, 1, j->player);
        PlayerFlag_Put(0x85, 1, j->player);
        if (j->args[4] == 0) {
            TimedText_ShowMode0((u16)(j->args[3] + 1), 60);
            request_bank2_sound_remapped(NULL, 0x6C);
        } else {
            request_bank2_sound_remapped(NULL, 0x6B);
        }
    case 3:
        PlayerFlag_Put(j->args[0], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[3]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}
