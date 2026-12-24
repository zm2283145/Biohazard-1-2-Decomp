/* FILE 2 ONLY | include > enums > difficulty.h */
/* Made by tools/enums.py from config/enums/difficulty.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_DIFFICULTY_H
#define ENUMS_DIFFICULTY_H

/* The difficulty the game is played at: Game.difficulty (gGame) and the row of the per-difficulty tables (enemy hit
   points, damage, respawn times). The order is proven for File 2 only: get_difficulty_names returns the table
   D_0021E190 (main ELF), whose rows point at "EASY", "NORMAL", "HARD", "VERY HARD" in that order, and the save
   summary prints names[save->difficulty] (save_screens.c). File 1's main ELF has the same four strings and a table
   of them at 0x217898, but no code of ours reads it by the difficulty yet, so File 1's files keep the bare numbers.
   caprado's File 2 format notes give the same order. */
enum Difficulty {
    /* File 2. row 0 of the difficulty names table D_0021E190 is "EASY"; the lowest row of each enemy's hit point
       table D_00736390 */
    DIFFICULTY_EASY = 0,
    DIFFICULTY_NORMAL = 1, /* File 2. row 1 of the difficulty names table D_0021E190 is "NORMAL" */
    DIFFICULTY_HARD = 2, /* File 2. row 2 of the difficulty names table D_0021E190 is "HARD" */
    /* File 2. row 3 of the difficulty names table D_0021E190 is "VERY HARD"; the highest row of each enemy's hit
       point table D_00736390 */
    DIFFICULTY_VERY_HARD = 3
};

#endif
