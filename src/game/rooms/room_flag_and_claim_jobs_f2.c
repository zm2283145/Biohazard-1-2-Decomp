// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > room_flag_and_claim_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's jobs that roll a code or a choice into the scenario's flags, hold a camera for a time, swap two of the
   room's models, claim a spot for a player, and end a player's part by script. */

#include "common.h"
#include "room_flag_and_claim_jobs_f2.h"

s32 D_00751070[8] = {
    0, 17, 18, 19, 20, 21, 22, 23,
};

void ScenarioTask_RunTypeHandlerA();
void ScenarioTask_RunTypeHandlerB();
void dispatch_guest_callback_category();
void dispatch_scenario_task_by_session_owner();
void func_00559620();
void func_006FD2F0();
void func_00710E20();
void func_00714760();

void (*D_006D66F0[44])(Job *j) = {
    NULL, NULL, NULL, NULL, NULL, NULL, (void (*)(Job *j))dispatch_scenario_task_by_session_owner, NULL, NULL, NULL,
    (void (*)(Job *j))func_00710E20, NULL, NULL, NULL, NULL, (void (*)(Job *j))ScenarioTask_RunTypeHandlerA, NULL,
    NULL, NULL, NULL, (void (*)(Job *j))func_00714760, (void (*)(Job *j))func_006FD2F0,
    (void (*)(Job *j))func_006FD2F0, (void (*)(Job *j))func_006FD2F0, NULL, NULL, (void (*)(Job *j))func_00559620,
    (void (*)(Job *j))ScenarioTask_RunTypeHandlerB, NULL, (void (*)(Job *j))ScenarioTask_RunTypeHandlerB,
    (void (*)(Job *j))ScenarioTask_RunTypeHandlerB, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    (void (*)(Job *j))dispatch_guest_callback_category, NULL, NULL, NULL,
};

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_Test(u32 n) {
    u32 word = gEventFlags[n >> 5];

    return word & (1 << (n & 31));
}

/* Sets flag n of a bank.
   File 2 only. */
static inline void Bank_SetFlag(u32 *bank, u32 n) {
    bank[n >> 5] |= 1 << (n & 31);
}

/* Rolls a code of three digits, all different and none 0, and sets the scenario's flags 0x50 to 0x59 for its digits.
   Runs as entry 0 of the table that dispatch_scenario_task_by_session_owner reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RollThreeDigitCode(Job *j) {
    s32 again;
    s32 c;
    s32 b;
    s32 a;
    s32 n;

    gScriptCounters[0] = random_number(0) % 1000;
    n = gScriptCounters[0];
    do {
        again = 0;
        a = n / 100;
        b = n / 10 % 10;
        c = n % 10;
        if (a == b || b == c || c == a || a * (c * b) == 0) {
            again = 1;
            n = (n + 1) % 1000;
        }
    } while (again);
    gScriptCounters[0] = n;
    a += 0x50;
    b += 0x50;
    c += 0x50;
    D_0048AC10.flagBanks[0][a >> 5] |= 1 << (a & 31);
    D_0048AC10.flagBanks[0][b >> 5] |= 1 << (b & 31);
    D_0048AC10.flagBanks[0][c >> 5] |= 1 << (c & 31);
    Bank_SetFlag(D_0048AD10, j->args[0]);
    Job_Clear(j);
}

/* Sets one of the job's flags by chance, the first one less often when difficulty byte 0x47C8E0 is not 2, then two
   more.
   Runs as entry 0 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RollFlagByDifficulty(Job *j) {
    s32 mask;

    if (D_47C8E0[gGame.playerNo].v == 2) {
        mask = 1;
    } else {
        mask = 3;
    }
    if (((u16)mask & random_number(1)) == 0) {
        Bank_SetFlag(D_0048AC10.flagBanks[0], j->args[1]);
    } else {
        Bank_SetFlag(D_0048AC10.flagBanks[0], j->args[2]);
        if ((random_number(1) & 0xF) == 9) {
            Bank_SetFlag(D_0048AC10.flagBanks[0], j->args[3]);
        }
    }
    Bank_SetFlag(D_0048AC10.flagBanks[0], j->args[0]);
    Bank_SetFlag(D_0048AC10.flagBanks[0], j->args[4]);
    Job_Clear(j);
}

/* Holds a camera of the room for so many frames, the player still; a player who is out ends it.
   Runs as entry 1 of the table that Job_RunHandler reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_HoldCameraForTime(Job *j) {
    s32 *args = j->args;

    if (D_47C8E8[gGame.playerNo].v & 0x4000000) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        if (args[2] != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        set_control_gate_4bae8d();
        *(u16 *)&args[6] = args[3];
        break;
    case 1:
        if (--*(u16 *)&args[6] == 0) {
            j->step++;
        }
        break;
    case 2:
        if (gRoomCamerasCurrent[0] == args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        reset_screen_load_flags_and_reload();
        Job_Clear(j);
        break;
    }
}

/* Hides the room's model 3 and shows model 4, which rises; 8 frames later the scenario's job starts.
   Runs as entry 8 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_SwapRoomModels(Job *j) {
    RoomModelsShown *m = &D_00470090;
    s32 *args = j->args;
    Job *t;

    if ((D_47C8E8[gGame.playerNo].v & 0x4000000) || D_4912BE[0] != 0 || (D_47C8E8[gGame.playerNo].v & 0x8000000)) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        args[7] = resolve_resource_byte_id_table32(3);
        m->shown[args[7]] |= 0x80;
        args[7] = resolve_resource_byte_id_table32(4);
        m->shown[args[7]] &= 0x7F;
        if ((t = create_callback_task(j, Task_StepModelRiseB)) != NULL) {
            t->count = resolve_resource_byte_id_table32(4);
        }
        *(u16 *)&args[6] = 8;
        break;
    case 1:
        if (--*(u16 *)&args[6] == 0) {
            install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(0, 0x12, D_006D66F0[gOptionsScenario[0]], gGame.playerNo);
            j->step++;
        }
        break;
    case 2:
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
        break;
    }
}

/* Claims a spot for our player and sets a flag when it is given; ends when the player is busy or another one has it.
   Runs as entry 1 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_ClaimSpot(Job *j) {
    DrawObjFull *me = &gPlayers[gGame.playerNo];

    if (test_selected_player_BA0_mask20000(gGame.playerNo) != 0 || (((ActorF2 *)me)->unkBB8 & 0x1B0)) {
        j->step = 2;
    } else {
        D_00491359[0] = 3;
        ((ActorF2 *)me)->noHitTimer = 0xFF;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(me, 5);
        ((ActorF2 *)me)->reactionPending = 2;
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 1, 300);
        j->unk3 = 2;
        break;
    case 1:
        switch (classify_timed_claim_slot_against_local(j->args[0])) {
        case 0:
            PlayerFlag_Put(j->args[1], 1, 0);
            Actor_QueueReaction(me, 0);
            j->step = 3;
            j->unkC = 155;
            break;
        case 1:
            Actor_QueueReaction(me, 0);
            Job_Clear(j);
            break;
        case 2:
            break;
        }
        break;
    case 2:
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[0], 0, 0);
        Actor_QueueReaction(me, 0);
        Job_Clear(j);
        break;
    case 3:
        if (--j->unkC < 0) {
            Job_Clear(j);
        }
        break;
    }
}

/* Once per number: ends a player's part as the script says, by no health left, a full virus gauge or a flag of the
   player.
   Runs as entry 3 of the table that Job_DispatchC reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_EndPlayerByScript(Job *j) {
    s32 n = j->args[0];
    DrawObjFull *o;

    if (EvFlag_Test(D_00751070[n])) {
        return;
    }
    switch (n) {
    case 1:
        o = &gPlayers[1];
        o->hp = 0;
        Char_StartDowned(o);
        o->unk10BA |= 0x200;
        break;
    case 2:
        gPlayers[1].unk10BA &= 0xFF7F;
        break;
    case 3:
        gPlayers[1].unk10BA &= 0xFFBF;
        break;
    case 4:
        gPlayers[1].unk10BA &= 0xFFEE;
        break;
    case 5:
        o = &gPlayers[2];
        o->hp = 0;
        ((ActorF2 *)o)->unkBB8 &= ~0x10000000;
        o->virus = gVirusMax[o->character];
        break;
    case 6:
        gPlayers[0].hp = 0;
        Char_StartDowned(&gPlayers[0]);
        break;
    case 7:
        gPlayers[2].unk10BA = 0x1FF;
        break;
    default:
        Job_Clear(j);
        return;
    }
    EvFlag_PutAsOurs(D_00751070[j->args[0]], 1);
    Job_Clear(j);
}
