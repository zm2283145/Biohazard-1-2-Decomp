// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > job_step_prompt_wait.c */
/* The room script's instructions (the table at D_006E3870, by opcode). Each gets the words after
   the opcode and returns 0 to go on to the next instruction, 1 when it set the pc itself, or 2
   when it jumped (the interpreter re-reads the instruction at the new pc). An if-instruction
   counts a level in unk78 and, when false, skips to the matching else/endif (Script_SkipFalseIf). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "prompt_wait_step.h"

void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(Job *j);

/* Shows message args[3] for up to 60 frames before a yes/no prompt (args[4]) that updates player flags. */
/* @bug: calls display_indexed_task_message_without_extra_parameter_candidate without its second color argument.
   Both games. */
void Job_StepPromptWait(Job *j) {
    PromptWaitTimer *wj = (PromptWaitTimer *)j;
    s32 id;

    set_callback_cancel_phase((u8 *)j, 4, 1);
    switch (j->step) {
    case 0:
        id = j->args[2];
        if (id != 0xFF) {
            publish_selected_notification_ID_duration_and_active_record_candidate(id, 0xFFFF);
        }
        wj->timer = 60;
        j->step++;
        break;
    case 1:
        if (VER_LABEL(gCtrl, D_0048C020)[0] & 0x20) {
            initialize_confirmation_selection_and_register_draw_callback_candidate((SideJob *)j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
            j->step++;
        } else if (--wj->timer == 0) {
            initialize_confirmation_selection_and_register_draw_callback_candidate((SideJob *)j, 1);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
            j->step++;
        } else {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[3]);
        }
        break;
    case 2:
        tick_confirmation_input_and_route_parent_task_phase_candidate((SideJob *)j, 3, 4);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        break;
    case 3:
        PlayerFlag_Put(j->args[1], 1, j->player);
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 0, j->player);
        Job_Clear(j);
        break;
    case 4:
        if (gRoomCamerasCurrent[0] == j->args[2]) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]].used = 0;
        }
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
        break;
    }
}
