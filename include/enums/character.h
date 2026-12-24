/* BOTH GAMES | include > enums > character.h */
/* Made by tools/enums.py from config/enums/character.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_CHARACTER_H
#define ENUMS_CHARACTER_H

/* The eight characters the players and the computer partners play: a person's character member (0xB98 / 0xBB0) and
   the number in their model file names (PL/P<character>_<costume>.NBD). The order is the game's own: File 1's table
   of default character names (D_00217830) lists them in this order, and File 2's results screen prints KEVIN, MARK
   and JIM in this order too. */
enum PlayableCharacter {
    CHARACTER_KEVIN = 0, /* its place in the default character names D_00217830 */
    CHARACTER_MARK = 1, /* its place in the default character names D_00217830 */
    CHARACTER_JIM = 2, /* its place in the default character names D_00217830 */
    CHARACTER_GEORGE = 3, /* its place in the default character names D_00217830 */
    CHARACTER_DAVID = 4, /* its place in the default character names D_00217830 */
    CHARACTER_ALYSSA = 5, /* its place in the default character names D_00217830 */
    CHARACTER_YOKO = 6, /* its place in the default character names D_00217830 */
    CHARACTER_CINDY = 7 /* its place in the default character names D_00217830 */
};

#endif
