// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > not sorted yet > job_ask_to_use_item_f2.c */
#define UPSTREAM_F2_PORT 1
/* A File 2 job that asks the player before an item is used up. */

#include "common.h"
#include "job_ask_to_use_item_f2.h"

/* Takes the job to its last step, unless it is at the one that says yes.
   File 2 only. */
static inline void Job_SkipToEnd(Job *j) {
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

/* Whether event flag n is set.
   File 2 only. */
static inline u32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];

    return word & (1 << (n & 0x1F));
}

/* Asks the player; for a yes it sets its flag and uses up the item, for a no, or when its event flag is set
   already or the player is held, it takes its flags back.
   Runs as entry 9 of the table that Job_RunHandler reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_AskThenUseUpItem(Job *j) {
    DrawObjFull *me = &gPlayers[gGamePlayerNo[0]];
    s32 *args = j->args;

    if (D_47C8E8[gGamePlayerNo[0]].v & 0x04000000) {
        Job_SkipToEnd(j);
    }
    if (EvFlag_IsSet(args[1])) {
        Job_SkipToEnd(j);
    }
    switch (j->step) {
    case 0:
        j->step++;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(args[4], 1);
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        D_47C804[gGamePlayerNo[0]].v = 2;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(args[4], 1);
        break;
    case 2:
        PlayerFlag_Put(args[0], 1, j->player);
        PlayerFlag_Put(0x1F, 1, j->player);
        destroy_first_matching_inventory_content(me, 0x313D);
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        break;
    case 3:
        PlayerFlag_Put(args[0], 0, j->player);
        PlayerFlag_Put(args[2], 0, j->player);
        PlayerFlag_Put(args[3], 0, j->player);
        Job_Clear(j);
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 0);
        break;
    }
}
