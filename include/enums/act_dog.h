/* BOTH GAMES | include > enums > act_dog.h */
/* Made by tools/enums.py from config/enums/act_dog.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_DOG_H
#define ENUMS_ACT_DOG_H

/* The actions of the enemy in src/game/enemies/dog: act[0], the row of its action table. Made by tools/enums.py
   --actions from the tables in its step_tables files: an action is named after the function in its row, so a better
   function name gives a better action name. Rows whose function has no proper name yet are not listed. */
enum DogAction {
    DOG_ACT_SETUP = 0, /* File 1. step_tables_f1.c: entry 0 of the action table gDogActions is Dog_Setup */
    DOG_ACT_ATTACK = 2, /* File 1. step_tables_f1.c: entry 2 of the action table gDogActions is Dog_Attack */
#ifdef VERSION_F1
    /* File 1. step_tables_f1.c: entry 1 of the action table gDogActions is Dog_RunMoveAction */
    DOG_ACT_RUN_MOVE_ACTION = 1,
    /* File 1. step_tables_f1.c: entry 3 of the action table gDogActions is Dog_RunHurtAction */
    DOG_ACT_RUN_HURT_ACTION = 3,
    /* File 1. step_tables_f1.c: entry 4 of the action table gDogActions is Dog_RunDownAction */
    DOG_ACT_RUN_DOWN_ACTION = 4,
    /* File 1. step_tables_f1.c: entry 5 of the action table gDogActions is Dog_RunHiddenAction */
    DOG_ACT_RUN_HIDDEN_ACTION = 5
#else
    /* File 2. step_tables_f2.c: entry 1 of the action table gDogActions is Dog_RunMoveActionF2 */
    DOG_ACT_RUN_MOVE_ACTION_F2 = 1,
    /* File 2. step_tables_f2.c: entry 3 of the action table gDogActions is Dog_RunHurtActionF2 */
    DOG_ACT_RUN_HURT_ACTION_F2 = 3,
    /* File 2. step_tables_f2.c: entry 4 of the action table gDogActions is Dog_RunDownActionF2 */
    DOG_ACT_RUN_DOWN_ACTION_F2 = 4,
    /* File 2. step_tables_f2.c: entry 5 of the action table gDogActions is Dog_RunHiddenActionF2 */
    DOG_ACT_RUN_HIDDEN_ACTION_F2 = 5
#endif
};

#endif
