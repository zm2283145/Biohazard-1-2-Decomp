// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > lock_puzzle_jobs_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's locks that open by a code. */

#include "common.h"
#include "lock_puzzle_jobs_f2.h"

u8 D_0074DF00[16][4] = {
    {3, 9, 0x0D, 0x13},    {0x15, 0x1F, 4, 0x1E},    {0x0E, 0x21, 0x19, 2}, {0x0E, 6, 7, 0x0C},
    {6, 0x1C, 0x1B, 2},    {0x1A, 8, 9, 8},          {4, 4, 0x1F, 7},       {0x14, 3, 0x10, 6},
    {0x1C, 0x20, 4, 0x0D}, {0x0F, 0x16, 5, 4},       {5, 0x1D, 0x0F, 3},    {4, 0x17, 0x23, 0x11},
    {0x0B, 3, 7, 0x0B},    {0x15, 0x22, 0x17, 0x21}, {9, 0x0A, 0x0A, 0x0A}, {0x22, 0x1D, 0x22, 7},
};

u8 D_0074EE70[16][4] = {
    {2, 2, 3, 6}, {1, 5, 8, 7}, {2, 9, 9, 4}, {3, 0, 4, 8}, {4, 4, 2, 5}, {5, 1, 7, 0}, {6, 7, 0, 3}, {7, 3, 1, 2},
    {8, 6, 6, 9}, {9, 8, 5, 1}, {0, 7, 6, 4}, {3, 5, 1, 6}, {5, 8, 3, 5}, {6, 2, 4, 9}, {7, 1, 7, 7}, {9, 4, 0, 8},
};

s8 D_00750B70[16][4] = {
    {13, 14, 28, 20}, {22, 18, 28, 28}, {15, 27, 14, 14}, {19, 30, 23, 20}, {23, 14, 32, 28}, {12, 10, 27, 13},
    {13, 18, 14, 29}, {25, 24, 14, 22}, {11, 14, 14, 27}, {21, 24, 12, 20}, {29, 14, 28, 29}, {28, 24, 15, 10},
    {32, 18, 23, 14}, {29, 10, 25, 14}, {16, 24, 21, 15}, {25, 21, 10, 23},
};

s8 D_00750BB0[16][4] = {
    {2, 9, 1, 6}, {3, 7, 1, 9}, {0, 1, 5, 4}, {6, 4, 4, 3}, {7, 6, 8, 8}, {1, 8, 1, 2}, {5, 5, 5, 1}, {6, 0, 1, 0},
    {0, 6, 5, 2}, {6, 2, 3, 4}, {0, 5, 3, 3}, {9, 4, 3, 9}, {1, 4, 2, 1}, {1, 1, 2, 7}, {7, 8, 4, 0}, {6, 9, 1, 0},
};

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u32 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* A lock with three digits: asks, lets the player set them, and sets a flag when they are those of the counter.
   Runs as entry 3 of the table that dispatch_scenario_task_by_session_owner reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunThreeDigitLock(Job *j) {
    CodeMenuWork *m = (CodeMenuWork *)j;
    s32 cam;
    s32 n;
    s32 d;

    if (test_selected_player_BA0_mask20000() != 0 || (j->step <= 3 && EvFlag_IsSet(j->args[0]))) {
        j->step = 5;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[2], 0xFFFF);
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        m->digit = m->digits[0] = m->digits[1] = m->digits[2] = 0;
        update_three_digit_menu_glyphs(j);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        break;
    case 1:
        if ((s8)tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 5) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_00755928, 1, 1, 0x50, 0x198);
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        }
        break;
    case 2:
        if ((D_003063F8[0] & 3) || (gMenuPad.pressed & 0xC)) {
            request_bank2_sound_remapped(0, 0x49);
        }
        d = m->digit;
        if (D_003063F8[0] & 1) {
            m->digits[d] = 9 <= m->digits[d] ? 0 : m->digits[d] + 1;
        } else if (D_003063F8[0] & 2) {
            m->digits[d] = 0 >= m->digits[d] ? 9 : m->digits[d] - 1;
        } else if (gMenuPad.pressed & 4) {
            m->digit = 0 >= d ? 0 : d - 1;
        } else if (gMenuPad.pressed & 8) {
            m->digit = d >= 2 ? 2 : d + 1;
        } else if (D_00491360[0] & 0x20) {
            j->step = 3;
            request_bank2_sound_remapped(0, 0x48);
        } else if (D_00491360[0] & 0x10) {
            j->step = 5;
        }
        update_three_digit_menu_glyphs(j);
        display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 1);
        display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_00755928, 1, 1, 0x50, 0x198);
        break;
    case 3:
        n = gScriptCounters[0];
        if (m->digits[0] == n / 100 && m->digits[1] == n / 10 % 10 && m->digits[2] == n % 10) {
            EvFlag_PutAsOurs(j->args[0], 1);
        } else {
            D_0048AC10.flagBanks[0][(u32)j->args[1] >> 5] |= 1 << (j->args[1] & 31);
        }
        j->step = 4;
        j->unkC = 60;
    case 4:
        if (--j->unkC > 0) {
            break;
        }
    case 5:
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

/* A lock with four digits: one of 16 codes, by chance, is right. It says so when nothing is to be seen yet.
   Runs as entry 0 of the table that ScenarioTask_RunTypeHandlerA reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunFourDigitLockB(Job *j) {
    LockWork *w = (LockWork *)j;
    s32 cam;
    s32 n;

    if (test_selected_player_BA0_mask20000() != 0) {
        w->step = 4;
        w->opened = 0;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[1])) {
        w->step = 4;
        w->opened = 0;
    }
    switch (w->step) {
    case 0:
        w->step++;
        w->opened = 0;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        if (D_0048AC10.flagBanks[0][(u32)j->args[2] >> 5] & (1 << (j->args[2] & 31))) {
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            w->digit = w->digits[0] = w->digits[1] = w->digits[2] = w->digits[3] = 0;
            CodeMenu_UpdateDisplay(j);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4] + 1, 1);
        } else {
            w->step = 5;
            w->left = 60;
            display_indexed_task_message_without_extra_parameter_candidate(4, 60);
        }
        break;
    case 1:
        if ((s8)tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[4] + 2, 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4] + 1, 1);
        }
        break;
    case 2:
        CodeMenu_TakeInput(j, 9, 4, j->args[4] + 2);
        break;
    case 3:
        n = random_number(0) % 16;
        if (compare_four_task_digit_bytes_code(j, D_0074EE70[n]) == 1) {
            if (!EvFlag_IsSet(j->args[0])) {
                w->step = 5;
                w->left = 60;
                w->opened = 1;
                EvFlag_PutAsOurs(j->args[0], 1);
                PlayerFlag_Put(128, 1, j->player);
                request_bank2_sound_remapped(0, 0x66);
                break;
            }
        } else {
            TimedText_ShowMode0((u16)(j->args[4] + 3), 60);
        }
    case 4:
        PlayerFlag_Put(j->args[1], 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[3]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    case 5:
        if (--w->left == 0) {
            PlayerFlag_Put(j->args[1], 0, j->player);
            cam = gRoomCamerasCurrent[0];
            if (cam == j->args[3]) {
                D_003AEF56[0] = 0;
                D_003AEF84[cam].v = 0;
            }
            if (w->opened != 0) {
                TimedText_ShowMode0(0x27, 0x3C);
            }
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* A lock with four signs, digits or letters: one of 16 codes, by chance, is right.
   Runs as entry 2 of the table that dispatch_guest_callback_category reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunLetterLock(Job *j) {
    LockWork *w = (LockWork *)j;
    s32 cam;
    s32 right;
    s32 n;

    if (test_selected_player_BA0_mask20000() != 0) {
        w->step = 4;
    } else {
        D_00491359[0] = 3;
    }
    if (EvFlag_IsSet(j->args[1])) {
        w->step = 4;
    }
    switch (w->step) {
    case 0:
        w->step++;
        j->unk3 = 4;
        PlayerFlag_Put(106, 1, j->player);
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        publish_selected_notification_ID_duration_and_active_record_candidate(j->args[3], 0xFFFF);
        if (D_0048AC10.flagBanks[0][2] & 0x4000000) {
            initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
            w->digit = w->digits[0] = w->digits[1] = w->digits[2] = w->digits[3] = 0;
            CodeMenu_BuildEntries(j);
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        } else {
            w->step = 5;
            w->left = 60;
            display_indexed_task_message_without_extra_parameter_candidate(44, 60);
        }
        break;
    case 1:
        if ((s8)tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[4] + 1, 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[4], 1);
        }
        break;
    case 2:
        CodeInput_EditDigits(j, 35, 4, j->args[4] + 1);
        break;
    case 3:
        n = random_number(0) % 16;
        right = -1;
        if (compare_four_task_digit_bytes_against_code(j, D_0074DF00[n]) == 1) {
            right = 0;
        }
        if (right != -1 && !EvFlag_IsSet(j->args[0])) {
            EvFlag_PutAsOurs(j->args[0], 1);
            PlayerFlag_Put(11, 1, j->player);
            request_bank2_sound_remapped(0, 0x11E);
        }
    case 4:
        PlayerFlag_Put(j->args[1], 0, j->player);
        PlayerFlag_Put(106, 0, j->player);
        cam = gRoomCamerasCurrent[0];
        if (cam == j->args[3]) {
            D_003AEF56[0] = 0;
            D_003AEF84[cam].v = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    case 5:
        if (--w->left == 0) {
            PlayerFlag_Put(j->args[1], 0, j->player);
            PlayerFlag_Put(106, 0, j->player);
            cam = gRoomCamerasCurrent[0];
            if (cam == j->args[3]) {
                D_003AEF56[0] = 0;
                D_003AEF84[cam].v = 0;
            }
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
            Job_Clear(j);
        }
        break;
    }
}

/* A lock with four letters, or four digits: one of 16 codes, by chance, is right.
   Runs as entry 3 of the table that Job_DispatchB reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Job_RunSignLock(Job *j) {
    CodeMenuWork *m = (CodeMenuWork *)j;
    s32 high;
    s32 low;
    s32 d;
    s8 *code;
    s32 n;

    if (test_selected_player_BA0_mask20000() != 0 || (j->step <= 3 && EvFlag_IsSet(j->args[0]))) {
        j->step = 4;
    } else {
        D_00491359[0] = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 5);
        D_47C804[gGame.playerNo].v = 2;
        initialize_confirmation_selection_and_register_draw_callback_candidate(j, 1);
        m->digit = 0;
        if (j->args[2] == 0) {
            m->digits[0] = m->digits[1] = m->digits[2] = m->digits[3] = 10;
        } else {
            m->digits[0] = m->digits[1] = m->digits[2] = m->digits[3] = 0;
        }
        update_code_menu_glyphs(j);
        display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        break;
    case 1:
        if ((s8)tick_confirmation_input_and_route_parent_task_phase_candidate(j, 2, 4) == 2) {
            display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 1);
            display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
        } else {
            display_indexed_task_message_and_two_confirmation_strings_candidate(j->args[3], 1);
        }
        break;
    case 2:
        if (j->args[2] == 0) {
            low = 10;
            high = 35;
        } else {
            low = 0;
            high = 9;
        }
        if ((D_003063F8[0] & 3) || (gMenuPad.pressed & 0xC)) {
            request_bank2_sound_remapped(0, 0x85);
        }
        d = m->digit;
        if (D_003063F8[0] & 1) {
            m->digits[d] = high <= m->digits[d] ? low : m->digits[d] + 1;
        } else if (D_003063F8[0] & 2) {
            m->digits[d] = low >= m->digits[d] ? high : m->digits[d] - 1;
        } else if (gMenuPad.pressed & 4) {
            m->digit = 0 >= d ? 0 : d - 1;
        } else if (gMenuPad.pressed & 8) {
            m->digit = d >= 3 ? 3 : d + 1;
        } else if (D_00491360[0] & 0x20) {
            j->step = 3;
            request_bank2_sound_remapped(0, 0x84);
        } else if (D_00491360[0] & 0x10) {
            j->step = 5;
        }
        update_code_menu_glyphs(j);
        display_indexed_task_message_without_extra_parameter_candidate(j->args[4], 1);
        display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
        break;
    case 3:
        n = random_number(0) & 0xF;
        if (j->args[2] == 0) {
            code = D_00750B70[n];
        } else {
            code = D_00750BB0[n];
        }
        if (m->digits[0] == code[0] && m->digits[1] == code[1] && m->digits[2] == code[2] && m->digits[3] == code[3]) {
            EvFlag_PutAsOurs(j->args[0], 1);
            if (j->args[2] == 0) {
                set_or_clear_auxiliary_spk_bit(0x98, 1);
            }
            display_indexed_task_message_without_extra_parameter_candidate(0x27, 60);
        } else {
            D_0048AC10.flagBanks[0][(u32)j->args[1] >> 5] |= 1 << (j->args[1] & 31);
        }
    case 4:
    default:
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear(j);
        break;
    }
}
