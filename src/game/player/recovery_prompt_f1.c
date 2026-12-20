/* FILE 1 ONLY | game > player > recovery_prompt_f1.c */
/* The room script can offer to cure the lead player's poison. */

#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "game_setup.h"
#include "prompt_wait_step.h"

/* args[1] is the question. Show args[2] after curing poison or args[3] if
   the player is already clear of it when the job runs.
   File 1 only. */
void Job_AskThenRecoverPlayer(Job *j) {
    Character *o = &gPlayers[gGame.playerNo];

    set_callback_cancel_phase((u8 *)j, 3, 0);
    if (!(o->status & 2)) {
        TimedText_ShowMode0((u16)j->args[3], 0x3C);
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        initialize_confirmation_selection_and_register_draw_callback_candidate((SideJob *)j, 1);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1], 1);
        Actor_QueueReaction(o, 5);
        o->reactionPending = 2;
        j->step++;
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate((SideJob *)j, 2, 3);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[1], 1);
        break;
    case 2:
        Char_Recover(o, 3);
        TimedText_ShowMode0((u16)j->args[2], 0x3C);
        /* fall through */
    case 3:
        Job_Clear(j);
        Actor_QueueReaction(o, 0);
        break;
    }
}
