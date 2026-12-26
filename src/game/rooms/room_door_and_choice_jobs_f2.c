// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > room_door_and_choice_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs of the rooms: a door that breaks, questions to a player with a camera or a claim, and a model that
   turns with a switch. */

#include "common.h"
#include "room_door_and_choice_jobs_f2.h"

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Shows a door being damaged: fragments and a sound at each blow, by the room, and its flag once it is broken.
   Runs as entry 8 of the table that dispatch_scenario_task_by_session_owner reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowDoorDamage(Job *j) {
    Vec3 crack = D_0074E458;
    Vec3 chips = D_0074E468;
    Vec3 dust = D_0074E478;

    if (D_004776E0[j->args[1]][j->args[2]] <= 0) {
        EvFlag_PutAsOurs(j->args[0], 1);
        if (gOptionsRoom[0] == 45) {
            func_005B2C80(&dust.x, 1.0f, 0, 3, 1);
        }
    } else if (gOptionsRoom[0] == 16 || gOptionsRoom[0] == 45) {
        if (j->step == 0) {
            j->step = 1;
            j->unkC = D_004776E0[j->args[1]][j->args[2]];
        }
        if (j->unkC > D_004776E0[j->args[1]][j->args[2]]) {
            j->unkC = D_004776E0[j->args[1]][j->args[2]];
            switch (gOptionsScenario[1]) {
            case 16:
                Effect_SpawnWithCounter(0x62, 0, &chips, 0);
                break;
            case 45:
                request_bank2_sound_remapped(&crack, 0x76);
                func_005B2C80(&dust.x, 1.0f, 0, 3, 0);
                break;
            }
        }
    }
    if (EvFlag_IsSet(j->args[0])) {
        Job_Clear(j);
    }
}

/* Asks the player and sets a flag with a sound for a yes. A player who is hit counts as one.
   Runs as entry 2 of the table that dispatch_scenario_task_by_session_owner reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskToSetFlag(Job *j) {
    Vec3 at = D_0074E448;
    DrawObjFull *who = &gPlayers[j->player];
    s32 bank;

    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 3;
    } else if (((ActorF2 *)who)->unkBB4 != 0) {
        j->step = 2;
        D_00491359[0] = 2;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[0])) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2], 1);
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[2], 1);
        break;
    case 2:
        EvFlag_PutAsOurs(j->args[0], 1);
        request_bank2_sound_remapped(&at, 0x37);
    default:
    case 3:
        bank = is_session_offline() == 1 ? j->player : 0;
        ((FlagBank *)&D_0048AC10)[bank].flags[(u32)j->args[1] >> 5] &= ~(1 << (j->args[1] & 0x1F));
        ((FlagBank *)D_0048ACD0)[bank].flags[(u32)j->args[1] >> 5] &= ~(1 << (j->args[1] & 0x1F));
        Actor_QueueReaction(who, 0);
        Job_Clear(j);
        break;
    }
}

/* Asks the player, and for a yes claims the thing: its flag is set, or a line says that someone else has it. A player
   who is hit ends it.
   Runs as entry 12 of the table that dispatch_scenario_task_by_session_owner reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskAndClaim(Job *j) {
    DrawObjFull *me = &gPlayers[gGame.playerNo];

    if (test_selected_player_BA0_mask20000() != 0 || EvFlag_IsSet(j->args[0]) || (me->status & 0x1B0)) {
        j->step = 3;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(me, 5);
        ((ActorF2 *)me)->reactionPending = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        j->unk3 = 4;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        if (j->step == 2) {
            request_or_release_timed_claim_slot_using_local_session_owner(j->args[2], 1, 300);
        }
        break;
    case 2:
        switch (classify_timed_claim_slot_against_local(j->args[2])) {
        case 0:
            j->step = 3;
            EvFlag_PutAsOurs(j->args[0], 1);
            break;
        case 1:
            j->step = 3;
            TimedText_ShowMode0WithPriority(*(u16 *)&j->args[4], 60, 4);
            break;
        case 2:
            break;
        }
        break;
    case 3:
        if (!EvFlag_IsSet(j->args[0]) || (me->status & 0x1B0)) {
            request_or_release_timed_claim_slot_using_local_session_owner(j->args[2], 0, 0);
        }
        Actor_QueueReaction(me, 0);
        Job_Clear(j);
        break;
    }
}

/* Asks the player with a camera of the room on, and sets a flag with a sound for a yes. A player who is hit ends it.
   Runs as entry 13 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskWithCamera(Job *j) {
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
        if (j->args[3] != 0xFFFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        }
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 1:
        if ((s8)tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3) == 2) {
            EvFlag_PutAsOurs(j->args[1], 1);
            PlayerFlag_Put(0x81, 1, j->player);
            if (j->args[2] != 0xFFFF) {
                request_bank2_sound_remapped(NULL, 0x7D);
            }
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 2:
        j->step++;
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

/* Shows a camera and a prompt for a second, the player still. A player who is out, or a flag, ends it.
   Runs as entry 2 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowCameraUntilFlag(Job *j) {
    CameraWaitWork *w = (CameraWaitWork *)j->args;
    u8 cam;

    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        j->step = 2;
    }
    if (j->args[1] != 0xFF && EvFlag_IsSet(j->args[1])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        if (w->args[4] != 0xFF) {
            display_indexed_task_message_without_extra_parameter_candidate(w->args[4], 0x3C);
        }
        w->left = 60;
        break;
    case 1:
        if (--w->left == 0) {
            j->step++;
        }
        break;
    case 2:
        if (j->args[0] != 0xFF) {
            PlayerFlag_Put(j->args[0], 0, j->player);
        }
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

/* Turns a model of the room one way while a flag is set and back when it is not, over 10 frames, with a sound.
   Runs as entry 1 of the table that resolve_scenario_callback_pointer reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Room_TurnModelByFlag(TurningModel *t) {
    switch (t->act[0]) {
    case 0:
        t->act[0] = 1;
        t->model = D_003065F4[0]->models[t->unk4 & 0x7F];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->model, &t->mtx);
        t->mtx = D_00470BB0[t->model];
    case 1:
        if (!(D_0048AC10.flagBanks[0][t->flag >> 5] & (1 << (t->flag & 0x1F)))) {
            break;
        }
        t->act[0] = 2;
        t->timer0 = 0;
        if (t->unk4 & 0x80) {
            request_bank2_sound_remapped(&t->mtx.m[3][0], 0x9F);
        }
    case 2:
        if (t->timer0 < 10) {
            t->timer0++;
            RoomPart_TurnByTimer(t);
        }
        if (!(D_0048AC10.flagBanks[0][t->flag >> 5] & (1 << (t->flag & 0x1F)))) {
            t->act[0] = 3;
            if ((t->unk4 & 0x80) && t->timer0 >= 10) {
                request_bank2_sound_remapped(&t->mtx.m[3][0], 0x9F);
            }
        }
        break;
    case 3:
        if (D_0048AC10.flagBanks[0][t->flag >> 5] & (1 << (t->flag & 0x1F))) {
            t->act[0] = 2;
        } else if (t->timer0 <= 0) {
            t->act[0] = 1;
        } else {
            t->timer0--;
            RoomPart_TurnByTimer(t);
        }
        break;
    }
}
