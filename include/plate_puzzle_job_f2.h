/* FILE 2 ONLY | include > plate_puzzle_job_f2.h */
#ifndef PLATE_PUZZLE_JOB_F2_H
#define PLATE_PUZZLE_JOB_F2_H

#include "room_lock_and_prompt_jobs_f2.h"

/* A plate, as it is drawn. */
typedef struct {
    u8 unk0[0x38];
    Vec3 pos;           /* 0x38 */
    Vec3 base;          /* 0x44 */
    u8 unk50[0x214 - 0x50];
    f32 alpha;          /* 0x214 */
} PuzzlePlate;

/* The work of the plate puzzle: which plate is in which of the five places, and the plates (8 is the mark that
   moves). */
typedef struct {
    u8 unk0[4];
    s8 step; /* 0x04 */
    s8 sub; /* 0x05 */
    u8 unk6[6];
    s16 at; /* 0x0C */
    s16 slot; /* 0x0E */
    u8 unk10[2];
    s16 held[5]; /* 0x12 */
    u8 unk1C[4];
    PuzzlePlate *plates[9]; /* 0x20 */
} PlatePuzzleWork;

extern s32 gScriptGlobalMask[];
extern u8 gGameDifficulty[];
extern u8 D_00750D90[][5];
extern Vec3 D_00750DC0[5];
extern Vec3 D_00750E00[5];
extern u8 D_00750E40[][5];

void display_indexed_task_message_and_two_confirmation_strings_candidate();
s8 tick_confirmation_input_and_route_parent_task_phase_candidate();
void initialize_confirmation_selection_and_register_draw_callback_candidate();
void set_or_clear_auxiliary_spk_bit();
Obj250L *Effect_FindByKind();

void Job_RunPlatePuzzle(Job *j);

#include "ctrl.h"
extern Ctrl gMenuPad;

#endif
