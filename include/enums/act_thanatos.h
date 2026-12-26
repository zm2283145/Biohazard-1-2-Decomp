/* BOTH GAMES | include > enums > act_thanatos.h */
/* Made by tools/enums.py from config/enums/act_thanatos.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_THANATOS_H
#define ENUMS_ACT_THANATOS_H

/* The actions of the enemy in src/game/enemies/thanatos: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum ThanatosAction {
    THANATOS_ACT_SET_UP = 0, /* File 1. step_tables_f1.c: entry 0 of the action table D_00707AB0 is Thanatos_SetUp */
    THANATOS_ACT_ROAM = 1, /* File 1. step_tables_f1.c: entry 1 of the action table D_00707AB0 is Thanatos_Roam */
    THANATOS_ACT_ATTACK = 2, /* File 1. step_tables_f1.c: entry 2 of the action table D_00707AB0 is Thanatos_Attack */
    /* step_tables_f1.c: entry 3 of the action table D_00707AB0 is Thanatos_Hurt; File 2: step_tables_f2.c: entry 3
       of the action table D_0074C830 is Thanatos_Hurt */
    THANATOS_ACT_HURT = 3,
    /* File 1. step_tables_f1.c: entry 4 of the action table D_00707AB0 is Thanatos_SlideToSavedSpot */
    THANATOS_ACT_SLIDE_TO_SAVED_SPOT = 4,
    THANATOS_ACT_WAIT = 5, /* File 1. step_tables_f1.c: entry 5 of the action table D_00707AB0 is Thanatos_Wait */
    THANATOS_ACT_CHASE = 6, /* File 1. step_tables_f1.c: entry 6 of the action table D_00707AB0 is Thanatos_Chase */
    /* File 1. step_tables_f1.c: entry 7 of the action table D_00707AB0 is Thanatos_RunTargetAction */
    THANATOS_ACT_RUN_TARGET_ACTION = 7,
    /* File 1. step_tables_f1.c: entry 8 of the action table D_00707AB0 is Thanatos_GoToNextRoom */
    THANATOS_ACT_GO_TO_NEXT_ROOM = 8,
    /* File 1. step_tables_f1.c: entry 9 of the action table D_00707AB0 is Thanatos_ComeIntoRoom */
    THANATOS_ACT_COME_INTO_ROOM = 9,
    /* step_tables_f1.c: entry 10 of the action table D_00707AB0 is Thanatos_Hidden; File 2: step_tables_f2.c: entry
       10 of the action table D_0074C830 is Thanatos_Hidden */
    THANATOS_ACT_HIDDEN = 10
};

#endif
