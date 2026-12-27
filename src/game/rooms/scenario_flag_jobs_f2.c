// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > scenario_flag_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs that switch the flags of a scenario, and a task that swings a model. */

#include "common.h"
#include "scenario_flag_jobs_f2.h"

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSetU(u32 n) {
    u32 word = gEventFlags[n >> 5];

    return word & (1 << (n & 0x1F));
}

/* Finds which flag of a row has changed, or turns to the next one when it is time, and starts what belongs to it. The
   rows depend on the difficulty.
   Runs as entry 12 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_TurnToNextFlag(Job *j) {
    DrawObjFull *who;
    PlaceNumberRow **sets;
    PlaceNumberRow *rows;
    s32 base;
    s32 k;
    u16 i;
    u16 m;
    u16 n;
    s8 found;

    who = &gPlayers[((u8 *)j)[0x100]];
    if (who->isNpc != 0) {
        Job_Clear(j);
        return;
    }
    if (((s32 *)j)[0x70 / 4] == 0) {
        D_00491278[0] = 300;
        D_0024B2A8 = 0;
        Job_Clear(j);
        return;
    }
    sets = D_0074FD30[gGameDifficulty[0]];
    rows = sets[random_number(0) & 3];
    for (n = 0; rows[n].a >= 0; n++) {
    }
    base = ((s32 *)j)[0x60 / 4];
    found = 0;
    for (i = 0; i < n; i++) {
        s32 id = base + i;
        if (!(D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) &&
            (D_0048AC10.flagBanks[7][id >> 5] & (1 << (id & 31)))) {
            found = 1;
            for (m = 0; m < n; m++) {
                id = base + m;
                if (D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) {
                    break;
                }
            }
            k = m;
            if (k >= n) {
                k = -1;
            }
            break;
        } else if ((D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) &&
                   !(D_0048AC10.flagBanks[7][id >> 5] & (1 << (id & 31)))) {
            k = i;
            found = 1;
            break;
        }
    }
    if (found) {
        Job_SetLampPattern(j, k);
    } else if (D_00491278[0] <= 0) {
        s32 last = -1;
        for (i = 0; i < n; i++) {
            s32 id = base + i;
            if (D_0048AC10.flagBanks[6][id >> 5] & (1 << (id & 31))) {
                last = i;
            }
        }
        k = last + 1;
        if (k >= n) {
            k = 0;
        }
        if (last >= 0) {
            EvFlag_PutAsOurs(base + last, 0);
        }
        EvFlag_PutAsOurs(base + k, 1);
        Job_SetLampPattern(j, k);
    }
    Job_Clear(j);
}

/* Asks whether to throw a switch, with a camera of the room, and turns its event flag on or off.
   Runs as entry 6 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskThenToggleFlag(FlagSwitchJob *j) {
    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 5;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        ((u8 *)j)[3] = 5;
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        D_47C804[gGamePlayerNo[0]].v = 2;
        request_or_release_timed_claim_slot_using_local_session_owner(j->claim, 1, 300);
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->claim)) {
        case 0:
            j->step = 2;
            publish_selected_notification_ID_duration_and_active_record_candidate((u8)j->camera, 0xFFFF);
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->msg, 1);
            break;
        case 1:
            j->step = 5;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 3, 5);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->msg, 1);
        if (j->step == 3) {
            D_0048FE78[0] |= 0x1000;
        }
        break;
    case 3:
        if (!EvFlag_IsSetU(j->flag)) {
            EvFlag_PutAsOurs(j->flag, 1);
        } else {
            EvFlag_PutAsOurs(j->flag, 0);
        }
        j->step = 4;
        j->wait = 20;
        break;
    case 4:
        if (--j->wait > 0) {
            break;
        }
    case 5:
        D_0048AC10.flagBanks[0][j->busy >> 5] &= ~(1 << (j->busy & 0x1F));
        if (gRoomCamerasCurrent[0] == j->camera) {
            D_003AEF56[0][0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        request_or_release_timed_claim_slot_using_local_session_owner(j->claim, 0, 0);
        Job_Clear(j);
        break;
    }
}

/* Swings a model of the room by a table of keys, with a sound as it starts.
   Runs as entry 0 of the table that resolve_scenario_callback_pointer reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ModelTask_SwingByKeys(SwingTask *t) {
    AngleKey *key;
    Mat44 turn;
    f32 angle;
    u16 i;
    RoomModelMats *room = &D_00470090;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->timer0 = 0;
        t->timer1 = 0;
        t->timer2 = 12;
        t->slot = resolve_resource_byte_id_table32(t->unk4);
        t->mtx = room->at[t->slot];
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->mtx);
        break;
    case 1:
        if (--t->timer2 <= 0) {
            t->act[0]++;
            request_bank2_sound_remapped(NULL, 0x67);
        }
    case 2:
        for (i = 0; i < gOptionsHalfRate[0] + 1; i++) {
            key = &D_0024A56C[t->timer1];
            angle =
                (key[1].value - key[0].value) * (f32)(t->timer0 - key[0].frame) / (f32)(key[1].frame - key[0].frame);
            angle += key[0].value;
            t->timer0++;
            if (key[1].frame <= t->timer0) {
                key++;
                t->timer1++;
            }
            if (key[1].frame < 0) {
                t->act[0]++;
            }
            func_00340310(0, (u16)flConvertRtoS(angle), 0, &turn);
            flmatMul33(&t->mtx, &room->at[t->slot], &turn);
            t->mtx.m[3][0] = room->at[t->slot].m[3][0];
            t->mtx.m[3][1] = room->at[t->slot].m[3][1];
            t->mtx.m[3][2] = room->at[t->slot].m[3][2];
            t->mtx.m[3][3] = room->at[t->slot].m[3][3];
        }
        break;
    case 3:
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        room->at[t->slot] = t->mtx;
        Task_Free(t);
        break;
    }
}
