/* FILE 1 ONLY | game > not sorted yet > not_sorted_yet_23_f1.c */
/* GAME.BIN: the two four-character code entry menus (a task of the job list, run by the job runner each frame).
   Phase (j->step): 0 start, 1 confirm, 2 edit the digits, 3 compare with the codes, 4 wait after success,
   5 and 6 clean up. args[1] is the event flag a correct code sets, args[3] the notification id, args[4] the first
   message. */

#include "common.h"
#include "object.h"
#include "game.h"

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0xC - 5];
    s16 time;           /* 0x0C: frames left after success */
    u8 unkE[0x12 - 0xE];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14: the four characters */
    u8 unk1C[0x60 - 0x1C];
    s32 args[5];        /* 0x60 */
} CodeJob;

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.) */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

extern u32 D_0048AD90[];        /* the event flags */
extern u32 D_0048AC10[];        /* the scene data: its first words hold the game's mode bits */
extern DrawObjFull D_00476DD0[];
extern u8 D_006D6570[][4];      /* the codes */
extern u8 *D_0070E2A4[];

s32 test_selected_player_BA0_mask20000(void);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v);
void initialize_confirmation_selection_and_register_draw_callback_candidate(CodeJob *j, s8 side);
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(CodeJob *j, s8 yes, s8 no);
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void edit_selected_halfword_digit_with_wrapping_and_four_column_cursor_candidate(CodeJob *j, s32 a, s32 b, s32 msg);
s32 compare_four_task_digit_bytes_code(CodeJob *task, u8 *code);
void func_00586E40(CodeJob *j);
void EvFlag_PutAsOurs(u32 flag, s32 on);
void request_mode0_spk_text_with_explicit_lifetime_priority_one(s32 a, s32 d);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void Job_Clear(CodeJob *j);

extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern struct {
    u8 used;
    u8 unk1[0x197];
} D_003AEF84[];

#define OUR_ACTOR (&D_00476DD0[D_0048BF60.unk1D])

/* The menu of a four digit number: confirm, edit, compare with the code of the game's mode; the right code sets the
   event flag. It ends the same way when the flag is set meanwhile. */
void tick_four_decimal_digit_code_menu(CodeJob *j) {
    s32 kind;
    s32 flags;
    s16 t;
    s32 n;

    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 6;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if (j->step < 4 && FlagTest(D_0048AD90, j->args[1])) {
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 5);
        OUR_ACTOR->unkAD4 = 2;
        j->args[3] = 3;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        j->step = 4;
        j->time = 0x78;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 5);
        OUR_ACTOR->unkAD4 = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        j->digit[3] = 0;
        j->digit[2] = 0;
        j->digit[1] = 0;
        j->digit[0] = 0;
        j->cursor = 0;
        func_00586E40(j);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        return;
    case 1:
        if (tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 6) == 2) {
            j->args[4]++;
            display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
            return;
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        return;
    case 2:
        edit_selected_halfword_digit_with_wrapping_and_four_column_cursor_candidate(j, 9, 6, j->args[4]);
        return;
    case 3:
        flags = D_0048AC10[0];
        kind = 0;
        if (flags & 0x20000000) {
            kind = 1;
        }
        if (flags & 0x40000000) {
            kind = 2;
        }
        if (compare_four_task_digit_bytes_code(j, D_006D6570[kind]) == 1) {
            EvFlag_PutAsOurs(j->args[1], 1);
            j->args[3] = 3;
            publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
            j->step = 4;
            j->time = 0x78;
            request_bank2_sound_remapped(0, 0x4F);
            return;
        }
        j->step = 5;
        j->args[4]++;
        request_mode0_spk_text_with_explicit_lifetime_priority_one((u16)j->args[4], 0x3C);
        return;
    case 4:
        t = j->time - 1;
        j->time = t;
        if (t >= 0) {
            return;
        }
    case 5:
    case 6:
        n = j->args[3];
        if (n != 0xFF) {
            if (D_003AEF55[0] == n) {
                D_003AEF56[0] = 0;
                D_003AEF84[D_003AEF55[0]].used = 0;
            }
        }
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
        Job_Clear(j);
    }
}

/* The menu of a four character code: each of three codes sets its own event flag (args[0] to args[2]), the third only
   after flag 0x13; message args[4] + n tells what happened. */
void tick_four_alphanumeric_code_menu(CodeJob *j) {
    s32 kind;
    s32 flags;
    s32 which;
    u16 n;
    u32 flag;

    if (test_selected_player_BA0_mask20000() != 0) {
        j->step = 4;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 5);
        OUR_ACTOR->unkAD4 = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        j->digit[3] = 0;
        j->digit[2] = 0;
        j->digit[1] = 0;
        j->digit[0] = 0;
        j->cursor = 0;
        func_00586E40(j);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        return;
    case 1:
        if (tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[4] + 1, 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
            return;
        }
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        return;
    case 2:
        edit_selected_halfword_digit_with_wrapping_and_four_column_cursor_candidate(j, 0x23, 4, j->args[4] + 1);
        return;
    case 3:
        kind = 3;
        flags = D_0048AC10[1];
        if (flags & 0x40000000) {
            kind = 4;
        }
        if (flags & 0x80000000) {
            kind = 5;
        }
        which = -1;
        n = 6;
        if (compare_four_task_digit_bytes_code(j, D_006D6570[kind]) == 1) {
            which = 0;
        }
        if (compare_four_task_digit_bytes_code(j, D_006D6570[kind + 3]) == 1) {
            which = 1;
        }
        if (compare_four_task_digit_bytes_code(j, D_006D6570[9]) == 1) {
            if (D_0048AD90[0] & 0x80000) {
                which = 2;
            } else {
                n = 7;
            }
        }
        if (which != -1) {
            flag = j->args[which];
            n = 5;
            if (!FlagTest(D_0048AD90, flag)) {
                EvFlag_PutAsOurs(flag, 1);
                request_bank2_sound_remapped(0, 0x4F);
                n = which + 2;
            }
        }
        if (n != 4) {
            request_mode0_spk_text_with_explicit_lifetime_priority_one((j->args[4] + n) & 0xFFFF, 0x3C);
        }
    case 4:
        if (D_003AEF55[0] == j->args[3]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].used = 0;
        }
        publish_actor_pending_interaction_code_candidate(OUR_ACTOR, 0);
        Job_Clear(j);
    }
}
