/* BOTH GAMES | game > not sorted yet > job_step_room18visit_gate.c */
/* Not sorted yet. */

#include "common.h"
#include "contact_basis.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "vu0.h"
#include "game.h"
#include "job.h"


extern DrawObjFull gPlayers[];
extern u32 gEventFlags[];
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *j);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 classify_timed_claim_slot_against_local(s32 slot);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);

/* Tracks room 0x18 entries in gScriptCounters and claims slot 0 once the visit threshold is met to set flags.
   File 1 only. */
void Job_StepRoom18VisitGate(Job *j) {
    DrawObjFull *c = &gPlayers[j->player];

    if ((gEventFlags[2] & 0x8000) || is_session_offline() == 1 || Char_IsOutOfGame(c, 0) != 0 || (c->unkBA0 & 8)) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        if (gScriptCounters[1] != gOptions.room) {
            gScriptCounters[1] = gOptions.room;
            if (gScriptCounters[1] == 0x18 && gScriptCounters[0] != 0xFF) {
                gScriptCounters[0]++;
            }
        }
        if (gOptions.room == 0x18 && gScriptCounters[0] >= gScriptCounters[2]) {
            j->step = 1;
        } else {
            Job_Clear(j);
        }
        break;
    case 1:
        request_or_release_timed_claim_slot_using_local_session_owner(0, 1, 30);
        j->step = 2;
        break;
    case 2:
        switch (classify_timed_claim_slot_against_local(0)) {
        case 0:
            EvFlag_PutAsOurs(j->args[1], 1);
            PlayerFlag_Put(j->args[0], 1, j->player);
        case 1:
            j->step = 3;
            break;
        case 2:
            break;
        }
        break;
    case 3:
        Job_Clear(j);
        break;
    }
}
