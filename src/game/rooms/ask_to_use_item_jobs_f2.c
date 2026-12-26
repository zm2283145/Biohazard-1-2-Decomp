// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > ask_to_use_item_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2 jobs that ask the player before something in the room is used. */

#include "common.h"
#include "enums/character.h"
#include "ask_to_use_item_jobs_f2.h"

/* Goes to the last step, unless the answer was yes.
   File 2 only. */
#define TO_CLOSE(j)                                                            \
    if (j->step == 0) {                                                        \
        j->step = 4;                                                           \
    }                                                                          \
    if (j->step == 1) {                                                        \
        j->step = 4;                                                           \
    }                                                                          \
    if (j->step == 2) {                                                        \
        j->step = 2;                                                           \
    }                                                                          \
    if (j->step == 4) {                                                        \
        j->step = 4;                                                           \
    }

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Asks a player who has item 0x2D1E whether to use it here, and for a yes uses it up and sets its flags; one without it
   is told what is missing.
   Runs as entry 5 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskToUseItemHere(Job *j) {
    DrawObjFull *me = &gPlayers[gGame.playerNo];
    s32 cam;

    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 5;
        j->unkC = 1;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        if (test_inventory_resource_ID_low_byte(me, 0x2D1E) == 1) {
            j->step++;
            j->unkC = 60;
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
            me->reactionPending = 2;
            if (j->args[2] != 0xFF) {
                publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
            }
            TimedText_ShowMode0((u16)j->args[3], 60);
            break;
        }
        j->step = 5;
        j->unkC = 1;
        if ((D_0048AC10.flagBanks[0][(u32)(j->args[4]) >> 5] & (1 << ((j->args[4]) & 0x1F)))) {
            if (me->character == CHARACTER_ALYSSA) {
                TimedText_ShowMode0(26, 60);
            } else {
                TimedText_ShowMode0(24, 60);
            }
        } else {
            if (me->character == CHARACTER_ALYSSA) {
                TimedText_ShowMode0(20, 60);
            } else {
                TimedText_ShowMode0(15, 60);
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
        if (me->character == CHARACTER_ALYSSA) {
            TimedText_ShowMode0((u16)(j->args[3] + 4), 60);
        } else {
            TimedText_ShowMode0((u16)(j->args[3] + 2), 60);
        }
        EvFlag_PutAsOurs(j->args[1], 1);
        PlayerFlag_Put(j->args[4], 1, j->player);
        consume_or_transform_matching_primary_inventory_content_candidate(me, 0x2D1E);
    case 4:
        if (--j->unkC <= 0) {
            j->step++;
            j->unkC = 60;
            TimedText_ShowMode0(38, 60);
        }
        break;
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

/* Asks the player in front of a camera, and for a yes sets its event flag with a sound.
   match: a step that is set to itself stands as the original has it.
   Runs as entry 3 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskThenSetFlag(Job *j) {
    TimedJobWork *w = (TimedJobWork *)j->args;
    s32 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        TO_CLOSE(j)
    }
    if (EvFlag_IsSet(j->args[1])) {
        TO_CLOSE(j)
    }
    switch (j->step) {
    case 0:
        j->unk3 = 4;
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
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        j->step = 3;
        PlayerFlag_Put(13, 1, j->player);
        EvFlag_PutAsOurs(j->args[1], 1);
        request_bank2_sound_remapped(NULL, 7);
        w->left = 40;
        break;
    case 3:
        if (--w->left == 0) {
            cam = gRoomCamerasCurrent[0];
            if (cam == j->args[2]) {
                D_003AEF56[0] = 0;
                D_003AEF84[cam].v = 0;
            }
            Job_Clear(j);
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        }
        break;
    case 4:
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
