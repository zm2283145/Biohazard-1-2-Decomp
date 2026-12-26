/* BOTH GAMES | include > enums > act_scissortail.h */
/* Made by tools/enums.py from config/enums/act_scissortail.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_SCISSORTAIL_H
#define ENUMS_ACT_SCISSORTAIL_H

/* The actions of the enemy in src/game/enemies/scissortail: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum ScissortailAction {
    /* File 1. step_tables_f1.c: entry 1 of the action table D_006DE5C0 is Scissortail_RunMoveAction */
    SCISSORTAIL_ACT_RUN_MOVE_ACTION = 1,
    /* step_tables_f1.c: entry 2 of the action table D_006DE5C0 is dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback; File 2:
       step_tables_f2.c: entry 2 of the action table D_0071F660 is dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback */
    SCISSORTAIL_ACT_RUN_ATTACK_ACTION = 2,
    /* File 1. step_tables_f1.c: entry 3 of the action table D_006DE5C0 is Scissortail_RunHurtAction */
    SCISSORTAIL_ACT_RUN_HURT_ACTION = 3,
    /* File 1. step_tables_f1.c: entry 4 of the action table D_006DE5C0 is Scissortail_RunDownAction */
    SCISSORTAIL_ACT_RUN_DOWN_ACTION = 4,
    /* File 1. step_tables_f1.c: entry 5 of the action table D_006DE5C0 is Scissortail_RunReturnAction */
    SCISSORTAIL_ACT_RUN_RETURN_ACTION = 5
};

#endif
