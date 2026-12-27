/* FILE 2 ONLY | game > rooms > script_job_hooks_f2.c */
/* Hooks of File 2 that scripts and jobs reach: the cursor of a yes-or-no choice, the script command that releases a
   group of enemy sets, and the job that holds a character's state while it is flagged.

   No common subject is proven for them: they sit together until their callers are described (the choice cursor is
   called from several screens, the release from the scripts, the job from a job table).
   - draw_choice_cursor draws the cursor of a yes-or-no choice;
   - func_0057D6F0 is a script command that releases a group of enemy sets;
   - hold_flag_job_while_character_flagged is a job that goes back to its saved step while a character is flagged. */

#include "common.h"
#include "actor_steps_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "game.h"

/* Where the choice cursor is drawn (a grid-sized rectangle, in screen units): the x of the left and the right choice,
   the y, the height and the colour word the draw function takes. */
#define CHOICE_CURSOR_LEFT_X 0x188
#define CHOICE_CURSOR_RIGHT_X 0x1D0
#define CHOICE_CURSOR_Y 0x198
#define CHOICE_CURSOR_HEIGHT 1
#define CHOICE_CURSOR_COLOR 0xC0C00000

s8 D_00717E38[6][2] = {
    {2, 3}, {3, 2}, {3, 3}, {2, 4}, {2, 2}, {2, 2},
};

/* Draws the cursor rectangle of a two-way choice (yes or no) once, on the left or the right choice; its width comes
   from a table indexed by the byte D_003065CD[0] (what that byte is is not known).
   File 2 only. */
void draw_choice_cursor(void) {
    Thing *e = (Thing *)gJobHooks[1];
    s16 width;

    if (e != NULL && gJobHooks[0] != 0) {
        if (e->timer0 == 0) {
            width = D_00717E38[D_003065CD[0]][0];
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(CHOICE_CURSOR_LEFT_X, CHOICE_CURSOR_Y, width,
                                                                        CHOICE_CURSOR_HEIGHT, CHOICE_CURSOR_COLOR);
        } else {
            width = D_00717E38[D_003065CD[0]][1];
            emit_grid_sized_rectangle_from_signed_coordinates_candidate(CHOICE_CURSOR_RIGHT_X, CHOICE_CURSOR_Y, width,
                                                                        CHOICE_CURSOR_HEIGHT, CHOICE_CURSOR_COLOR);
        }
        gJobHooks[0] = 0;
    }
}

/* Sets `released` (a waiting enemy may start) of the first enemy set whose scene flag is `id` and whose group number is
   `variant` to `value`.
   File 2 only. */
void func_0057D6F0(u8 id, u8 variant, s8 value) {
    s16 i;
    EnemySet *e = gEnemySets;

    for (i = 0; i < gGame.enemySetCount; i++, e++) {
        if (e->flag == id && e->groupNumber == variant) {
            e->released = value;
            return;
        }
    }
}

/* Job: while the character has flag 0x40 set in `flags`, the global byte D_0048BF50 is 0 and (for a partner) the
   character is in the room the game goes to next, it keeps its state as its step and moves to state 3. Otherwise it
   clears its two player flags and ends. D_0048BF50 is not understood (unknowns.tsv).
   File 2 only. */
void hold_flag_job_while_character_flagged(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->room == gOptions.nextRoom) && (u8)D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}
