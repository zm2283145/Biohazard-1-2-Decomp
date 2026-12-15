/* BOTH GAMES | game > not sorted yet > not_sorted_yet_24.c */
/* GAME.BIN: the yes-or-no prompt shown before an item is used on something in the room. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"

#ifdef VERSION_F2
/* File 2's twin, unnamed there */
#define tick_item_ui_mode_three_confirmation_and_bounded_flag_publication_candidate func_0058F690
#endif

/* The prompt's job: its step, and what it was asked to do at 0x60. */
typedef struct PromptJob {
    u8 pad0[3];
    s8 unk3;                    /* 0x03 */
    s8 step;                    /* 0x04 */
    u8 pad5[0x60 - 5];
    s32 args[2];                /* 0x60: the story flag to set on yes, the question */
} PromptJob;

extern u8 D_0048C01D[];         /* nonzero: close the prompt now */
extern u8 D_0048BF7D[];         /* our player number */
extern DrawObjFull D_00476DD0[];    /* the players */

void set_callback_cancel_phase(PromptJob *j, s32 phase, s32 mode);
void initialize_confirmation_selection_and_register_draw_callback_candidate(PromptJob *j, s8 side);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(PromptJob *j, s8 yes, s8 no);
void display_two_cached_confirmation_strings(u16 color);
void create_resource_message_lines(s32 msg);
char *get_interaction_prompt_string(s32 n);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, char *text);
void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, u8 code);
void func_006AE910(s32 flag);
void set_bounded_byte_bank_flag(s32 flag);
void request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(s32 text, s32 life, s32 prio);
void Job_Clear(PromptJob *j);

/* Shows the question until the player answers: yes sets the story flag, no shows the "nothing happened" line; either
   way our player is released. */
void tick_item_ui_mode_three_confirmation_and_bounded_flag_publication_candidate(PromptJob *j) {
    s32 *args = j->args;
    DrawObjFull *player;

    set_callback_cancel_phase(j, 4, 1);
    if (D_0048C01D[0] != 0) {
        j->step = 4;
    }
    j->unk3 = 4;
    player = &D_00476DD0[D_0048BF7D[0]];
    switch (j->step) {
    case 0:
        j->step = 1;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 3);
        display_two_cached_confirmation_strings(1);
        create_resource_message_lines(args[1]);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 0x18, get_interaction_prompt_string(0x1A));
        publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF7D[0]], 5);
        D_00476DD0[D_0048BF7D[0]].unkAD4 = 2;
        break;
    case 2:
        j->step = 4;
        func_006AE910(args[0]);
        set_bounded_byte_bank_flag(args[0]);
        break;
    case 3:
        j->step = 4;
        request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay(0x18, 0x3C, 2);
        break;
    case 4:
        publish_actor_pending_interaction_code_candidate(player, 0);
        Job_Clear(j);
        break;
    }
}
