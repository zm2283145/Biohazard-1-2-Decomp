// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > room_lock_and_prompt_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs of the rooms: a lock of four digits, cameras with a prompt, a lamp that flickers, a spot for an
   item, a chance of three, a door that cannot break, and a flag for an action in a zone. */

#include "common.h"
#include "room_lock_and_prompt_jobs_f2.h"

Vec3 D_0074FD40 = {
    3374.0f,
    110.0f,
    7897.0f,
};

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Takes the input of a code of four digits: up and down change a digit from 0 to max, left and right choose one, the
   action button goes on and the back button goes to step `back`; then draws it with its message.
   Runs when Job_RunFourDigitLock and Job_RunFourDigitLockB call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void CodeMenu_TakeInput(Job *j, s16 max, s32 back, s32 msg) {
    CodeMenuWork *m = (CodeMenuWork *)j;

    if ((D_003063F8[0] & 3) || (gMenuPad.pressed & 0xC)) {
        request_bank2_sound_remapped(0, 0x65);
    }
    if (D_003063F8[0] & 1) {
        m->digits[m->digit] = max <= m->digits[m->digit] ? 0 : m->digits[m->digit] + 1;
    } else if (D_003063F8[0] & 2) {
        m->digits[m->digit] = 0 >= m->digits[m->digit] ? max : m->digits[m->digit] - 1;
    } else if (gMenuPad.pressed & 4) {
        m->digit = 0 >= m->digit ? 0 : m->digit - 1;
    } else if (gMenuPad.pressed & 8) {
        m->digit = m->digit >= 3 ? 3 : m->digit + 1;
    } else if (D_00491360[0] & 0x20) {
        j->step++;
        request_bank2_sound_remapped(0, 0x64);
        return;
    } else if (D_00491360[0] & 0x10) {
        j->step = back;
    }
    CodeMenu_UpdateDisplay(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

/* Runs a lock of four digits: the right code sets a flag of the scenario with a sound and a line. A player who is hit,
   or a lock that is open, ends it.
   Runs as entry 15 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunFourDigitLock(Job *j) {
    s16 *digits;

    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 3;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[0])) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        ((CodeLockWork *)j)->digit = ((CodeLockWork *)j)->digits[0] = ((CodeLockWork *)j)->digits[1] =
            ((CodeLockWork *)j)->digits[2] = ((CodeLockWork *)j)->digits[3] = 0;
        CodeMenu_UpdateDisplay(j);
    case 1:
        CodeMenu_TakeInput(j, 9, 3, j->args[4]);
        break;
    case 2:
        j->step++;
        if (compare_four_task_digit_bytes_code(j, D_24A568) == 1) {
            EvFlag_PutAsOurs(j->args[0], 1);
            PlayerFlag_Put(j->args[2], 1, j->player);
            request_bank2_sound_remapped(0, 0x83);
            TimedText_ShowMode0(0x27, 0x3C);
        }
    case 3:
        PlayerFlag_Put(j->args[1], 0, j->player);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}

/* Makes a model of the room flicker with a sound every 20 frames while a flag is set.
   Runs as entry 14 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_FlickerModelByFlag(Job *j) {
    RoomModels *m = &D_00470090;
    Vec3 at = D_0074FD40;
    s32 n;

    if (((ActorF2 *)&gPlayers[j->player])->unkBB4 != 0) {
        Job_Clear(j);
        return;
    }
    if (!EvFlag_IsSet(j->args[0])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        j->unkC = 0;
        j->round = 0;
        m->shown[resolve_resource_byte_id_table32((u8)j->args[1])] |= 0x80;
        break;
    case 1:
        n = resolve_resource_byte_id_table32((u8)j->args[1]);
        if (--j->unkC <= 0) {
            j->unkC = 20;
            request_bank2_sound_remapped(&at, 0x7E);
            m->shown[n] &= 0x7F;
            j->round = 8;
        }
        if (j->round > 0) {
            j->round--;
        } else {
            m->shown[n] |= 0x80;
        }
        break;
    case 2:
        m->shown[resolve_resource_byte_id_table32((u8)j->args[1])] |= 0x80;
        Job_Clear(j);
        break;
    }
}

/* Once a flag is set, shows one camera for 40 frames, then the fourth with a prompt. A player who is out ends it.
   Runs as entry 4 of the table that Job_RunHandler reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowTwoCamerasAndPrompt(Job *j) {
    s32 *args = j->args;

    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        j->step = 4;
    }
    j->unk3 = 4;
    switch (j->step) {
    case 0:
        if (D_0048AC10.flagBanks[0][0] & 0x10000000) {
            j->step++;
            if (args[2] != 0xFF) {
                publish_selected_notification_ID_duration_and_active_record_candidate((u8)j->args[2], 0xFFFF);
            }
            args[5] = 40;
        }
        break;
    case 1:
        if (--args[5] == 0) {
            j->step++;
            args[5] = 35;
            j->args[2] = 3;
            publish_selected_notification_ID_duration_and_active_record_candidate((u8)j->args[2], 0xFFFF);
        }
        break;
    case 2:
        if (--args[5] == 0) {
            j->step++;
            args[5] = 75;
            if (args[3] != 0xFF) {
                display_indexed_task_message_without_extra_parameter_candidate(args[3], 60);
            }
        }
        break;
    case 3:
        if (--args[5] == 0) {
            j->step++;
        }
        break;
    case 4:
        if (gRoomCamerasCurrent[0] == args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].v = 0;
        }
        Job_Clear(j);
        break;
    }
}

/* Shows a camera and a prompt for a second, the player still. A player who is out ends it.
   Runs as entry 6 of the table that Job_RunHandler reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowCameraAndPrompt(Job *j) {
    CameraWaitWork *w = (CameraWaitWork *)j->args;
    u8 cam;

    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->unk3 = 2;
        j->step++;
        if (j->args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(w->args[2], 0xFFFF);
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
        PlayerFlag_Put(j->args[0], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == w->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}

/* Job_ShowCameraAndPrompt that a second player's state ends as well.
   Runs as entry 19 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ShowCameraAndPromptB(Job *j) {
    CameraWaitWork *w = (CameraWaitWork *)j->args;
    u8 cam;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || ((u8 *)&gGame.playerNo)[1] != 0 ||
        (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        j->unk3 = 2;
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

/* Rolls which of up to three things happens and sets its flag. Online the player who claims it first rolls.
   Runs as entry 5 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RollOneOfThree(Job *j) {
    if (is_session_offline() == 1) {
        j->unkC = 1;
        if (j->args[2] != 0) {
            j->unkC++;
        }
        if (j->args[3] != 0) {
            j->unkC++;
        }
        j->round = (random_number(1) & 0x7FFF) % j->unkC;
        if (j->round == 1 && j->args[2] == 0) {
            j->round = 2;
        }
        j->round++;
        PlayerFlag_Put(j->args[j->round], 1, 0);
        if (j->round != 1) {
            EvFlag_PutAsOurs(j->args[4], 1);
            gEventFlagOwners[j->args[4]] = j->round;
        }
        Job_Clear(j);
        return;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        j->unkC = random_number(1) & 0xF;
    case 1:
        if (--j->unkC < 0) {
            j->step = 2;
            request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 1, 300);
        }
        break;
    case 2:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            PlayerFlag_Put(j->args[1], 1, 0);
        case 1:
            Job_Clear(j);
            break;
        case 2:
            break;
        }
        break;
    }
}

/* Keeps a door's health at 1000 and shakes its model at each blow, until the scenario's flag breaks it.
   Runs as entry 4 of the table that Job_DispatchC reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_KeepDoorWhole(Job *j) {
    HealthWatch *w = (HealthWatch *)j->args;
    TurnTask *t;

    switch (j->step) {
    case 0:
        j->step++;
        w->count = 0;
        w->unk29 = 0;
        w->last = D_004776E0[w->room][w->slot];
        D_004776E0[w->room][w->slot] = 1000;
        w->last = 1000;
        if ((t = create_callback_task(j, ModelSlot_TurnXByCurve)) != NULL) {
            t->model = resolve_resource_byte_id_table32((u8)w->model);
            t->curve = 0;
            w->task = t;
            w->count++;
        }
        break;
    case 1:
        if (D_0048AC10.flagBanks[0][0] & 0x200000) {
            D_004776E0[w->room][w->slot] = 0;
        }
        if (D_004776E0[w->room][w->slot] <= 0) {
            j->step++;
        } else {
            if (w->last != D_004776E0[w->room][w->slot]) {
                t = w->task;
                t->go = 1;
                t->unk12 = 1;
                request_bank2_sound_remapped(0, 0x13);
            }
            D_004776E0[w->room][w->slot] = 1000;
            w->last = 1000;
        }
        break;
    case 2:
        if (w->task->unk12 == 0 && j->count == 0) {
            Job_Clear(j);
        }
        break;
    }
}

/* Uses an item at a spot: the player who claims it loses the item and sets the flags. A player who is hit ends it.
   Runs as entry 6 of the table that dispatch_scenario_task_by_session_owner reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_UseItemAtSpot(Job *j) {
    DrawObjFull *me = &gPlayers[gGame.playerNo];

    if (j->step == 0) {
        consume_or_transform_matching_primary_inventory_content_candidate(me, j->args[4]);
    }
    if (test_selected_player_BA0_mask20000() != 0 || (((ActorF2 *)me)->unkBB8 & 0x1B0)) {
        j->step = 2;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        j->unk3 = 2;
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 1, 300);
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            destroy_first_matching_inventory_content(&gPlayers[j->player], j->args[1]);
            EvFlag_PutAsOurs(j->args[2], 1);
            D_0048ACD0[(u32)j->args[3] >> 5] |= 1 << (j->args[3] & 0x1F);
            j->unk5 = 1;
            if (!(gEventFlags[3] & 2)) {
                EvFlag_PutAsOurs(0x61, 1);
            }
        case 1:
        default:
            j->step = 2;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (j->markerSet == 0 || (((ActorF2 *)me)->unkBB8 & 0x1B0)) {
            request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 0, 0);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}

/* Sets a flag when a player does action 0x2C in a zone, for 90 frames each; it clears another flag as long.
   Runs as entry 15 of the table that dispatch_scenario_task_by_session_owner reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_FlagActionInZone(Job *j) {
    Zone *z;
    s32 i;
    DrawObjFull *p;

    if (j->step == 0) {
        if (gFreeZoneCount != 0x80) {
            for (z = gZoneList; z != NULL; z = z->next) {
                if (z->kind == 12 && z->u.id == 0 && z->unk44 == j->args[0]) {
                    break;
                }
            }
            j->args[3] = (s32)z;
        }
        if (gFreeZoneCount == 0x80 || z == NULL) {
            return;
        }
        j->step = 1;
    }
    z = (Zone *)j->args[3];
    for (i = 0; i < 4 && !(D_0048AC10.flagBanks[0][(u32)j->args[1] >> 5] & (1 << (j->args[1] & 0x1F))); i++) {
        if ((&j->unkC)[i] <= 0) {
            p = &gPlayers[i];
            if (p->act[0] == 1 && p->act[1] == 0x2C && Zone_Contains(z, p->pos) == 1) {
                D_0048AC10.flagBanks[0][(u32)j->args[1] >> 5] |= 1 << (j->args[1] & 0x1F);
                (&j->unkC)[i] = 90;
            }
        } else {
            (&j->unkC)[i]--;
        }
    }
    if (D_0048AC10.flagBanks[0][(u32)j->args[1] >> 5] & (1 << (j->args[1] & 0x1F))) {
        EvFlag_Clear(j->args[2]);
    }
}

/* Lets the player set a code of four digits: up and down change one, left and right go to the next. Confirming goes on
   with the next step, cancelling with step `back`.
   Runs when Job_RunLetterLock calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void CodeInput_EditDigits(Job *j, s16 max, s32 back, s32 msg) {
    CodeMenuWork *m = (CodeMenuWork *)j;

    if ((D_003063F8[0] & 3) || (gMenuPad.pressed & 0xC)) {
        play_bank_sound_default(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        m->digits[m->digit] = max <= m->digits[m->digit] ? 0 : m->digits[m->digit] + 1;
    } else if (D_003063F8[0] & 2) {
        m->digits[m->digit] = 0 >= m->digits[m->digit] ? max : m->digits[m->digit] - 1;
    } else if (gMenuPad.pressed & 4) {
        m->digit = 0 >= m->digit ? 0 : m->digit - 1;
    } else if (gMenuPad.pressed & 8) {
        m->digit = m->digit >= 3 ? 3 : m->digit + 1;
    } else if (D_00491360[0] & 0x20) {
        j->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_00491360[0] & 0x10) {
        j->step = back;
    }
    CodeMenu_BuildEntries(j);
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}
#endif
