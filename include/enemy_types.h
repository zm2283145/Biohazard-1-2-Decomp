#ifndef ENEMY_TYPES_H
#define ENEMY_TYPES_H

/* The enemy types: the value of Enemy.kind, the row of the type table D_00357500 and of the per-type handler tables.
   Each number is the one the enemy's own code is reached through (config/<game>/game.parts.tsv lists the code of
   each). Numbers not listed are not identified yet.

   Checked against the type table in both games: D_00357500 has a row for types 0 to 61 in File 1 and 0 to 65 in
   File 2, and every type listed here has variants with a model of its own there. File 1's rows 15, 44 and 57 are
   empty, and rows 51, 52 and 60 (File 2 also 57) have variants with no model (255); none of those is listed here.

   Capcom's own ID for a type is this number in two decimal digits after an "e": load_enemy_motion_variant names an
   enemy's motion file from its type and the motion file's number with "%se%02d_%03d.bin" (eNN_MMM.bin, in
   ..\data\rom\motion\enemy\). So ENEMY_LICKER is e00 and ENEMY_THANATOS is e43. */
enum EnemyType {
    ENEMY_LICKER = 0,
    ENEMY_ZOMBIE = 1,
    ENEMY_DOG = 2,              /* Cerberus */
    ENEMY_RAT = 4,
    ENEMY_CROW = 5,
    ENEMY_GIANT_BEE = 6,
    ENEMY_GIANT_SPIDER = 7,
    ENEMY_GIANT_MOTH = 9,
    ENEMY_CATERPILLAR = 10,
    ENEMY_CROWD = 17,           /* flat zombies that fill out crowds */
    ENEMY_QUEEN_LEECH = 19,
    ENEMY_REGIS_LICKER = 20,
    ENEMY_ALPHA_HUNTER = 22,
    ENEMY_GAMMA_HUNTER = 23,
    ENEMY_NEPTUNE = 26,         /* the mutant shark */
    ENEMY_LEECHMAN = 27,
    ENEMY_G_MUTANT = 29,
    ENEMY_SCISSORTAIL = 36,
    ENEMY_LOW_DETAIL_ZOMBIE = 37,
    ENEMY_COCOON = 38,          /* a moth cocoon holding a victim */
    ENEMY_THANATOS = 43,
    ENEMY_TENTACLE_TIP = 55,
    ENEMY_RUSTED_RODS = 56,
    ENEMY_SEVERED_ARMS = 59,
    ENEMY_TYPEWRITER = 61       /* the save typewriter */
};

#endif
