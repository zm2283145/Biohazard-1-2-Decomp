/* BOTH GAMES | include > enums > act_licker.h */
/* Made by tools/enums.py from config/enums/act_licker.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_LICKER_H
#define ENUMS_ACT_LICKER_H

/* The actions of the enemy in src/game/enemies/licker: act[0], the row of its action table. Made by tools/enums.py
   --actions from the tables in its step_tables files: an action is named after the function in its row, so a better
   function name gives a better action name. Rows whose function has no proper name yet are not listed. */
enum LickerAction {
    /* step_tables_f1.c: entry 1 of the action table gLickerActions is Licker_RunMovingAction; File 2: step_tables_f2.c:
       entry 1 of the action table gLickerActions is Licker_RunMovingAction */
    LICKER_ACT_RUN_MOVING_ACTION = 1,
    /* step_tables_f1.c: entry 2 of the action table gLickerActions is Licker_RunAttackAction; File 2: step_tables_f2.c:
       entry 2 of the action table gLickerActions is Licker_RunAttackAction */
    LICKER_ACT_RUN_ATTACK_ACTION = 2,
    /* step_tables_f1.c: entry 3 of the action table gLickerActions is Licker_RunHurtAction; File 2: step_tables_f2.c:
       entry 3 of the action table gLickerActions is Licker_RunHurtAction */
    LICKER_ACT_RUN_HURT_ACTION = 3,
    /* step_tables_f1.c: entry 4 of the action table gLickerActions is Licker_RunDownAction; File 2: step_tables_f2.c:
       entry 4 of the action table gLickerActions is Licker_RunDownAction */
    LICKER_ACT_RUN_DOWN_ACTION = 4,
    /* step_tables_f1.c: entry 5 of the action table gLickerActions is Licker_RunHiddenAction; File 2: step_tables_f2.c:
       entry 5 of the action table gLickerActions is Licker_RunHiddenAction */
    LICKER_ACT_RUN_HIDDEN_ACTION = 5
};

#endif
