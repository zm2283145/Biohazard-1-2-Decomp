#ifndef CHARACTERS_H
#define CHARACTERS_H

/* The eight characters the players and the computer partners play: the value of a person's `character` member
   (0xB98 / 0xBB0) and the number in their model file names (PL\P<character>_<costume>.NBD).
   The order is the game's own: File 1 looks up a character's name in its table of default character names
   (D_00217830, through get_default_character_name_unchecked) by this number, and that table lists them in this
   order; File 2's results screen prints "KEVIN", "MARK" and "JIM" in this order too. */
enum PlayableCharacter {
    CHARACTER_KEVIN = 0,
    CHARACTER_MARK = 1,
    CHARACTER_JIM = 2,
    CHARACTER_GEORGE = 3,
    CHARACTER_DAVID = 4,
    CHARACTER_ALYSSA = 5,
    CHARACTER_YOKO = 6,
    CHARACTER_CINDY = 7,
    CHARACTER_COUNT = 8
};

#endif
