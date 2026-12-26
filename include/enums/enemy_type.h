#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enums > enemy_type.h */
/* Made by tools/enums.py from config/enums/enemy_type.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ENEMY_TYPE_H
#define ENUMS_ENEMY_TYPE_H

/* The enemy types: an enemy's kind member, the row of the type table D_00357500 and of the per-type handler tables,
   and the type byte of an enemy file's record (.emd, byte 2). Capcom's own ID for a type is this number in two
   decimal digits after an e: load_enemy_motion_variant names motion files e%02d_%03d.bin. Numbers not listed are
   not identified yet. What proves the first 25: each type's own code is reached through its number
   (config/<game>/game.parts.tsv lists the code of each) and the type table has a row with a model for it in both
   games. The File 2 types after them are leads from caprado's File 2 format notes (his list agrees with ours on
   every type both name); the disc and our code confirm each is a File 2 type, not which enemy it is. */
enum EnemyType {
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_LICKER = 0,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_ZOMBIE = 1,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; Cerberus */
    ENEMY_DOG = 2,
    ENEMY_RAT = 4, /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_CROW = 5, /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_GIANT_BEE = 6,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_GIANT_SPIDER = 7,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_GIANT_MOTH = 9,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_CATERPILLAR = 10,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; flat zombies
       that fill out crowds */
    ENEMY_CROWD = 17,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_QUEEN_LEECH = 19,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_REGIS_LICKER = 20,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_ALPHA_HUNTER = 22,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_GAMMA_HUNTER = 23,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; the mutant
       shark */
    ENEMY_NEPTUNE = 26,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_LEECHMAN = 27,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_G_MUTANT = 29,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_SCISSORTAIL = 36,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_LOW_DETAIL_ZOMBIE = 37,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; a moth cocoon
       holding a victim */
    ENEMY_COCOON = 38,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_THANATOS = 43,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_TENTACLE_TIP = 55,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_RUSTED_RODS = 56,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_SEVERED_ARMS = 59,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; the save
       typewriter */
    ENEMY_TYPEWRITER = 61
};

/* Not named yet: leads, to be proven before anyone uses them.
   16 ENEMY_GNEW? caprado's File 2 format notes call type 0x10 "Gnew"; which enemy that is has not been checked
   32 ENEMY_ELEPHANT? caprado's File 2 format notes call type 0x20 elephant. Checked: File 2 has a model and textures
     for it (DATA\ROM\MODEL\EM\E32_00 in the main ELF's file list) and row 32 of the motion-event table D_00718320 is
     Enemy32_PlayMotionEvents; neither says which enemy it is, so the word stays a lead
   33 ENEMY_LION? caprado's File 2 format notes call type 0x21 lion. Checked: File 2 has a model and textures for it
     (DATA\ROM\MODEL\EM\E33_00 in the main ELF's file list) and row 33 of the motion-event table D_00718320 is
     MotionEvents_00697BA0; neither says which enemy it is, so the word stays a lead
   35 ENEMY_IVY? caprado's File 2 format notes call type 0x23 ivy. Checked: File 2 has a model and textures for it
     (DATA\ROM\MODEL\EM\E35_00 in the main ELF's file list) and row 35 of the motion-event table D_00718320 is
     func_0057A850; neither says which enemy it is, so the word stays a lead
   41 ENEMY_TYRANT? caprado's File 2 format notes call type 0x29 tyrant. Checked: File 2 has a model and textures for
     it (DATA\ROM\MODEL\EM\E41_00 in the main ELF's file list) and row 41 of the motion-event table D_00718320 is
     Enemy41_PlayMotionEvents; neither says which enemy it is, so the word stays a lead
   45 ENEMY_AXEMAN? caprado's File 2 format notes call type 0x2D axeman. Checked: File 2 has a model and textures for
     it (DATA\ROM\MODEL\EM\E45_00 in the main ELF's file list) and row 45 of the motion-event table D_00718320 is
     Enemy45_PlayMotionEvents; neither says which enemy it is, so the word stays a lead
   48 ENEMY_FLYING_BUG? caprado's File 2 format notes call type 0x30 flying bug. Checked: File 2 has a model and
     textures for it (DATA\ROM\MODEL\EM\E48_00 in the main ELF's file list) and row 48 of the motion-event table
     D_00718320 is func_006F08A0; neither says which enemy it is, so the word stays a lead
   49 ENEMY_HORNBILL? caprado's File 2 format notes call type 0x31 hornbill. Checked: File 2 has a model and textures
     for it (DATA\ROM\MODEL\EM\E49_00 in the main ELF's file list) and row 49 of the motion-event table D_00718320 is
     func_006F2810; neither says which enemy it is, so the word stays a lead
   65 ENEMY_HYENA? caprado's File 2 format notes call type 0x41 hyena. Checked: File 2 has a model and textures for it
     (DATA\ROM\MODEL\EM\E65_00 in the main ELF's file list) and row 65 of the motion-event table D_00718320 is
     func_00625620 (the dog's own); neither says which enemy it is, so the word stays a lead */

#endif

#else
/* BOTH GAMES | include > enums > enemy_type.h */
/* Made by tools/enums.py from config/enums/enemy_type.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ENEMY_TYPE_H
#define ENUMS_ENEMY_TYPE_H

/* The enemy types: an enemy's kind member, the row of the type table D_00357500 and of the per-type handler tables,
   and the type byte of an enemy file's record (.emd, byte 2). Capcom's own ID for a type is this number in two
   decimal digits after an e: load_enemy_motion_variant names motion files e%02d_%03d.bin. Numbers not listed are
   not identified yet. What proves the first 25: each type's own code is reached through its number
   (config/<game>/game.parts.tsv lists the code of each) and the type table has a row with a model for it in both
   games. The File 2 types after them are leads from caprado's File 2 format notes (his list agrees with ours on
   every type both name); the disc and our code confirm each is a File 2 type, not which enemy it is. */
enum EnemyType {
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_LICKER = 0,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_ZOMBIE = 1,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; Cerberus */
    ENEMY_DOG = 2,
    ENEMY_RAT = 4, /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_CROW = 5, /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_GIANT_BEE = 6,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_GIANT_SPIDER = 7,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_GIANT_MOTH = 9,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_CATERPILLAR = 10,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; flat zombies
       that fill out crowds */
    ENEMY_CROWD = 17,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_QUEEN_LEECH = 19,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_REGIS_LICKER = 20,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_ALPHA_HUNTER = 22,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_GAMMA_HUNTER = 23,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; the mutant
       shark */
    ENEMY_NEPTUNE = 26,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_LEECHMAN = 27,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_G_MUTANT = 29,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_SCISSORTAIL = 36,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_LOW_DETAIL_ZOMBIE = 37,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; a moth cocoon
       holding a victim */
    ENEMY_COCOON = 38,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_THANATOS = 43,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_TENTACLE_TIP = 55,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_RUSTED_RODS = 56,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model */
    ENEMY_SEVERED_ARMS = 59,
    /* its own code is reached through this number (game.parts.tsv) and the type table has its model; the save
       typewriter */
    ENEMY_TYPEWRITER = 61
};

/* Not named yet: leads, to be proven before anyone uses them.
   16 ENEMY_GNEW? caprado's File 2 format notes call type 0x10 "Gnew"; which enemy that is has not been checked
   32 ENEMY_ELEPHANT? caprado's File 2 format notes call type 0x20 elephant. Checked: File 2 has a model and textures
     for it (DATA\ROM\MODEL\EM\E32_00 in the main ELF's file list) and row 32 of the motion-event table D_00718320 is
     Enemy32_PlayMotionEvents; neither says which enemy it is, so the word stays a lead
   33 ENEMY_LION? caprado's File 2 format notes call type 0x21 lion. Checked: File 2 has a model and textures for it
     (DATA\ROM\MODEL\EM\E33_00 in the main ELF's file list) and row 33 of the motion-event table D_00718320 is
     MotionEvents_00697BA0; neither says which enemy it is, so the word stays a lead
   35 ENEMY_IVY? caprado's File 2 format notes call type 0x23 ivy. Checked: File 2 has a model and textures for it
     (DATA\ROM\MODEL\EM\E35_00 in the main ELF's file list) and row 35 of the motion-event table D_00718320 is
     Enemy35_PlayMotionEvents; neither says which enemy it is, so the word stays a lead
   41 ENEMY_TYRANT? caprado's File 2 format notes call type 0x29 tyrant. Checked: File 2 has a model and textures for
     it (DATA\ROM\MODEL\EM\E41_00 in the main ELF's file list) and row 41 of the motion-event table D_00718320 is
     Enemy41_PlayMotionEvents; neither says which enemy it is, so the word stays a lead
   45 ENEMY_AXEMAN? caprado's File 2 format notes call type 0x2D axeman. Checked: File 2 has a model and textures for
     it (DATA\ROM\MODEL\EM\E45_00 in the main ELF's file list) and row 45 of the motion-event table D_00718320 is
     func_005DFD50; neither says which enemy it is, so the word stays a lead
   48 ENEMY_FLYING_BUG? caprado's File 2 format notes call type 0x30 flying bug. Checked: File 2 has a model and
     textures for it (DATA\ROM\MODEL\EM\E48_00 in the main ELF's file list) and row 48 of the motion-event table
     D_00718320 is Enemy48_PlayMotionEvents; neither says which enemy it is, so the word stays a lead
   49 ENEMY_HORNBILL? caprado's File 2 format notes call type 0x31 hornbill. Checked: File 2 has a model and textures
     for it (DATA\ROM\MODEL\EM\E49_00 in the main ELF's file list) and row 49 of the motion-event table D_00718320 is
     Enemy49_PlayMotionEvents; neither says which enemy it is, so the word stays a lead
   65 ENEMY_HYENA? caprado's File 2 format notes call type 0x41 hyena. Checked: File 2 has a model and textures for it
     (DATA\ROM\MODEL\EM\E65_00 in the main ELF's file list) and row 65 of the motion-event table D_00718320 is
     Dog_PlayMotionEvents (the dog's own); neither says which enemy it is, so the word stays a lead */

#endif

#endif
