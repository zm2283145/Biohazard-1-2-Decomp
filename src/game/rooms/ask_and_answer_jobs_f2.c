// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > ask_and_answer_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* Jobs of File 2 that ask the player something and set a flag for yes. */

#include "common.h"
#include "enums/character.h"
#include "ask_and_answer_jobs_f2.h"

FourItems D_0074EF00 = {
    { 11510, 11513, 11514, 11515 },
};

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Asks once event flag 35 and one of two more are set; before that it only says that nothing happens.
   Runs as entry 14 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskWhenTwoFlagsAreUp(Job *j) {
    TimedJobWork *w = (TimedJobWork *)j->args;
    s32 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 4;
        }
    }
    if (EvFlag_IsSet(j->args[1])) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 4;
        }
    }
    switch (j->step) {
    case 0:
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        if (gEventFlags[1] & 8) {
            if (gEventFlags[1] & 0x100000) {
                j->step++;
                initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
                display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
            } else if (D_0048AC10.flagBanks[0][1] & 0x800) {
                j->step++;
                initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
                display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
            } else {
                j->step = 4;
                w->left = 60;
                display_indexed_task_message_without_extra_parameter_candidate(32, 60);
            }
        } else {
            j->step = 4;
            w->left = 60;
            display_indexed_task_message_without_extra_parameter_candidate(30, 60);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        break;
    case 1:
        if (gEventFlags[1] & 0x100000) {
            tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        } else if (D_0048AC10.flagBanks[0][1] & 0x800) {
            tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        } else {
            j->step = 3;
        }
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        PlayerFlag_Put(48, 1, j->player);
        request_bank2_sound_remapped(NULL, 40);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 3:
        PlayerFlag_Put(j->args[0], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 4:
        if (--w->left <= 0) {
            PlayerFlag_Put(j->args[0], 0, j->player);
            cam = gRoomCamerasCurrent[0];
            if (cam == j->args[2]) {
                D_003AEF56[0] = 0;
                D_003AEF84[cam].v = 0;
            }
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* Asks once event flag 35 is set; before that it shows line 37.
   Runs as entry 20 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskWhenFlag35IsUp(Job *j) {
    TimedJobWork *w = (TimedJobWork *)j->args;
    s32 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 4;
        }
    }
    if (EvFlag_IsSet(j->args[1])) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 4;
        }
    }
    switch (j->step) {
    case 0:
        j->unk3 = 3;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        if (gEventFlags[1] & 8) {
            j->step++;
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        } else {
            j->step = 4;
            w->left = 60;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        PlayerFlag_Put(70, 1, j->player);
        request_bank2_sound_remapped(NULL, 0);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 3:
        PlayerFlag_Put(j->args[0], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 4:
        display_indexed_task_message_without_extra_parameter_candidate(37, 1);
        if (--w->left <= 0) {
            PlayerFlag_Put(j->args[0], 0, j->player);
            cam = gRoomCamerasCurrent[0];
            if (cam == j->args[2]) {
                D_003AEF56[0] = 0;
                D_003AEF84[cam].v = 0;
            }
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* Asks once event flag 35 is set; before that it shows line 27.
   Runs as entry 7 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskWhenFlag35IsUpB(Job *j) {
    TimedJobWork *w = (TimedJobWork *)j->args;
    s32 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 3;
        }
    }
    if (EvFlag_IsSet(j->args[1])) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 3;
        }
    }
    switch (j->step) {
    case 0:
        j->unk3 = 3;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        if (gEventFlags[1] & 8) {
            j->step++;
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        } else {
            j->step = 4;
            w->left = 60;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        PlayerFlag_Put(25, 1, j->player);
        EvFlag_PutAsOurs(w->unk0[1], 1);
        request_bank2_sound_remapped(NULL, 2);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 3:
        PlayerFlag_Put(j->args[0], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 4:
        display_indexed_task_message_without_extra_parameter_candidate(27, 1);
        if (--w->left <= 0) {
            PlayerFlag_Put(j->args[0], 0, j->player);
            cam = gRoomCamerasCurrent[0];
            if (cam == j->args[2]) {
                D_003AEF56[0] = 0;
                D_003AEF84[cam].v = 0;
            }
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* Asks once event flag 35 is set; before that it shows line 12. Flag 37 answers yes by itself.
   Runs as entry 4 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskWhenFlag35IsUpC(Job *j) {
    TimedJobWork *w = (TimedJobWork *)j->args;
    s32 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 4;
        }
    }
    if (EvFlag_IsSet(j->args[1])) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 4;
        }
    }
    if (gEventFlags[1] & 0x20) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->unk3 = 3;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        if (gEventFlags[1] & 8) {
            j->step++;
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        } else {
            j->step = 4;
            w->left = 60;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[1], 1);
        request_bank2_sound_remapped(NULL, 0);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 3:
        PlayerFlag_Put(j->args[0], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 4:
        display_indexed_task_message_without_extra_parameter_candidate(12, 1);
        if (--w->left <= 0) {
            PlayerFlag_Put(j->args[0], 0, j->player);
            cam = gRoomCamerasCurrent[0];
            if (cam == j->args[2]) {
                D_003AEF56[0] = 0;
                D_003AEF84[cam].v = 0;
            }
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* Asks, then waits a second and sets its flag, or only says no while flag 4 of the player is not set.
   Runs as entry 0 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskThenTryToOpen(Job *j) {
    TimedJobWork *w = (TimedJobWork *)j->args;
    s32 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        if (j->step == 0) {
            j->step = 6;
        }
        if (j->step == 1) {
            j->step = 6;
        }
        if (j->step == 2) {
            j->step = 6;
        }
        if (j->step == 3) {
            j->step = 5;
        }
        if (j->step == 4) {
            j->step = 6;
        }
        if (j->step == 5) {
            j->step = 5;
        }
        if (j->step == 6) {
            j->step = 6;
        }
    }
    if (EvFlag_IsSet(j->args[1])) {
        if (j->step == 0) {
            j->step = 6;
        }
        if (j->step == 1) {
            j->step = 6;
        }
        if (j->step == 2) {
            j->step = 6;
        }
        if (j->step == 3) {
            j->step = 5;
        }
        if (j->step == 4) {
            j->step = 6;
        }
        if (j->step == 5) {
            j->step = 5;
        }
        if (j->step == 6) {
            j->step = 6;
        }
    }
    switch (j->step) {
    case 0:
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 6);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        if (D_0048AC10.flagBanks[0][0] & 0x10) {
            PlayerFlag_Put(5, 1, j->player);
            j->step = 3;
            request_bank2_sound_remapped(NULL, 5);
        } else {
            PlayerFlag_Put(6, 1, j->player);
            j->step = 4;
        }
        w->left = 60;
        break;
    case 3:
        if (--w->left <= 0) {
            j->step = 5;
        }
        break;
    case 4:
        if (--w->left <= 0) {
            j->step = 6;
        }
        break;
    case 5:
        EvFlag_PutAsOurs(j->args[1], 1);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 6:
        PlayerFlag_Put(j->args[0], 0, j->player);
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

/* Asks, and for yes sets its flag with a sound.
   Runs as entry 7 of the table that Job_RunHandler reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskThenSetFlagWithSound(Job *j) {
    AskArgs *w = (AskArgs *)j->args;
    s32 cam;

    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 3;
        }
    }
    if (EvFlag_IsSet(w->done)) {
        if (j->step == 0) {
            j->step = 3;
        }
        if (j->step == 1) {
            j->step = 3;
        }
        if (j->step == 2) {
            j->step = 2;
        }
        if (j->step == 3) {
            j->step = 3;
        }
        if (j->step == 4) {
            j->step = 3;
        }
    }
    switch (j->step) {
    case 0:
        j->unk3 = 3;
        if (w->camera != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(w->camera, 0xFFFF);
        }
        j->step++;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(w->msg, 1);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(w->msg, 1);
        break;
    case 2:
        PlayerFlag_Put(21, 1, j->player);
        EvFlag_PutAsOurs(w->done, 1);
        request_bank2_sound_remapped(NULL, 0x6F);
        cam = gRoomCamerasCurrent[0];
        if (cam == w->camera) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    case 3:
        PlayerFlag_Put(w->busy, 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == w->camera) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        break;
    }
}

/* Asks whether to use the first of four items that the character has and that was not used yet, uses it up and sets its
   flag.
   Runs as entry 6 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_OfferOneOfFourItems(Job *j) {
    DrawObjFull *me = &gPlayers[gGame.playerNo];
    FourItems items = D_0074EF00;
    ItemOfferWork *w = (ItemOfferWork *)j;
    u16 i;
    s32 cam;

    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 5;
        j->unkC = 1;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        for (i = 0; i < 4; i++) {
            u32 id = j->args[1] + i;
            if (!(D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) && test_inventory_resource_ID_low_byte(me, (u16)items.v[i]) == 1) {
                break;
            }
        }
        if (i <= 3) {
            j->step++;
            j->unkC = 60;
            w->which = i;
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
            me->reactionPending = 2;
            if (j->args[2] != 0xFF) {
                publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
            }
            TimedText_ShowMode0((u16)j->args[3], 60);
        } else {
            j->step = 5;
            j->unkC = 1;
            if (me->character == CHARACTER_ALYSSA) {
                TimedText_ShowMode0(26, 60);
            } else {
                TimedText_ShowMode0(24, 60);
            }
        }
        break;
    case 1:
        if (--j->unkC <= 0) {
            j->step++;
            j->unkC = 1;
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3] + 1, 1);
        }
        break;
    case 2:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 3, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3] + 1, 1);
        break;
    case 3:
        j->step++;
        j->unkC = 60;
        TimedText_ShowMode0((u16)(j->args[3] + 2), 60);
        EvFlag_PutAsOurs(j->args[1] + w->which, 1);
        PlayerFlag_Put(j->args[4] + w->which, 1, j->player);
        PlayerFlag_Put(j->args[4] + 4, 1, j->player);
        destroy_first_matching_inventory_content(me, (u16)items.v[w->which]);
    case 4:
        j->step++;
        j->unkC = 1;
    case 5:
        if (--j->unkC <= 0) {
            PlayerFlag_Put(j->args[0], 0, j->player);
            if (j->args[2] != 0xFF) {
                cam = gRoomCamerasCurrent[0];
                if (cam == j->args[2]) {
                    D_003AEF56[0] = 0;
                    D_003AEF84[cam].v = 0;
                }
            }
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* Asks whether to use an item that our character left at a spot, uses it up and sets a flag.
   Runs as entry 2 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_OfferItemLeftAtSpot(Job *j) {
    WaitingJob *w = (WaitingJob *)j;
    ItemSlot *it;
    s32 cam;
    s32 i;

    if (test_selected_player_BA0_mask20000() != 0 || (gEventFlags[1] & 0x10000)) {
        j->step = 4;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 4;
        w->wait = 60;
        it = gRoomItems;
        for (i = 0; i < 256; i++, it++) {
            if (it->active != 0 && (it->flags & 1) && it->itemId == j->args[3] && it->owner - 1 == gGame.playerNo &&
                it->count == j->args[4]) {
                j->step = 1;
                publish_selected_notification_ID_duration_and_active_record_candidate(j->args[1], 0xFFFF);
                return;
            }
        }
        Job_Clear(j);
        break;
    case 1:
        if (--w->wait < 0) {
            j->step = 2;
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2], 1);
        }
        break;
    case 2:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 3, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2], 1);
        if (j->step != 3) {
            break;
        }
    case 3:
        destroy_first_matching_inventory_content(&gPlayers[gGame.playerNo], (u16)j->args[3]);
        D_0048AC10.flagBanks[0][(u32)j->args[0] >> 5] |= 1 << (j->args[0] & 31);
    case 4:
        if (!(D_0048AC10.flagBanks[0][(u32)j->args[0] >> 5] & (1 << (j->args[0] & 31)))) {
            cam = gRoomCamerasCurrent[0];
            if (cam == j->args[1]) {
                D_003AEF56[0] = 0;
                D_003AEF84[cam].v = 0;
            }
        }
        Job_Clear(j);
        break;
    }
}
