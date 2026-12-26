/* FILE 2 ONLY | include > lock_puzzle_jobs_f2.h */
#ifndef LOCK_PUZZLE_JOBS_F2_H
#define LOCK_PUZZLE_JOBS_F2_H

#include "room_lock_and_prompt_jobs_f2.h"

/* The work of a lock with four digits. */
typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    s8 opened;          /* 0x05 */
    u8 unk6[4];
    s8 left;            /* 0x0A */
    u8 unkB[7];
    s16 digit;          /* 0x12 */
    s16 digits[4];      /* 0x14 */
} LockWork;

extern u8 *D_00755928[];
extern s32 gScriptCounters[];
extern s8 D_00750B70[][4];
extern s8 D_00750BB0[][4];
extern u8 D_0074EE70[][4];
extern u8 D_0074DF00[][4];

void display_indexed_task_message_and_two_confirmation_strings_candidate();
s8 tick_confirmation_input_and_route_parent_task_phase_candidate();
void initialize_confirmation_selection_and_register_draw_callback_candidate();
void update_three_digit_menu_glyphs();
void update_code_menu_glyphs();
void set_or_clear_auxiliary_spk_bit();
s32 compare_four_task_digit_bytes_against_code();
void CodeMenu_BuildEntries();

void Job_RunThreeDigitLock(Job *j);
void Job_RunFourDigitLockB(Job *j);
void Job_RunLetterLock(Job *j);
void Job_RunSignLock(Job *j);

#include "ctrl.h"
extern Ctrl gMenuPad;

#endif
