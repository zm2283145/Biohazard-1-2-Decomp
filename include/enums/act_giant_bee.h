/* BOTH GAMES | include > enums > act_giant_bee.h */
/* Made by tools/enums.py from config/enums/act_giant_bee.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_GIANT_BEE_H
#define ENUMS_ACT_GIANT_BEE_H

/* The actions of the enemy in src/game/enemies/giant_bee: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum GiantBeeAction {
    GIANT_BEE_ACT_INIT = 0, /* File 1. step_tables_f1.c: entry 0 of the action table gGiantBeeActions is GiantBee_Init */
    /* step_tables_f1.c: entry 1 of the action table gGiantBeeActions is GiantBee_Move; File 2: step_tables_f2.c: entry 1
       of the action table gGiantBeeActionsF2 is GiantBee_Move */
    GIANT_BEE_ACT_MOVE = 1,
    /* step_tables_f1.c: entry 2 of the action table gGiantBeeActions is GiantBee_Attack; File 2: step_tables_f2.c: entry
       2 of the action table gGiantBeeActionsF2 is GiantBee_Attack */
    GIANT_BEE_ACT_ATTACK = 2,
    /* step_tables_f1.c: entry 3 of the action table gGiantBeeActions is GiantBee_Hurt; File 2: step_tables_f2.c: entry 3
       of the action table gGiantBeeActionsF2 is GiantBee_Hurt */
    GIANT_BEE_ACT_HURT = 3,
    /* step_tables_f1.c: entry 4 of the action table gGiantBeeActions is GiantBee_Down; File 2: step_tables_f2.c: entry 4
       of the action table gGiantBeeActionsF2 is GiantBee_Down */
    GIANT_BEE_ACT_DOWN = 4,
    /* step_tables_f1.c: entry 5 of the action table gGiantBeeActions is GiantBee_Hidden; File 2: step_tables_f2.c: entry
       5 of the action table gGiantBeeActionsF2 is GiantBee_Hidden */
    GIANT_BEE_ACT_HIDDEN = 5
};

/* Not named yet: leads, to be proven before anyone uses them.
   10 GIANT_BEE_ACT_RESPAWNED? step_tables_f1.c: entry 10 of the action table gGiantBeeActions is GiantBee_Respawned (a name
     marked guess)
   10 GIANT_BEE_ACT_RESPAWNED? step_tables_f2.c: entry 10 of the action table gGiantBeeActionsF2 is GiantBee_Respawned (a name
     marked guess) */

#endif
