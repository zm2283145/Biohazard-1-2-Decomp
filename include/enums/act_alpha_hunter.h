/* BOTH GAMES | include > enums > act_alpha_hunter.h */
/* Made by tools/enums.py from config/enums/act_alpha_hunter.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_ALPHA_HUNTER_H
#define ENUMS_ACT_ALPHA_HUNTER_H

/* The actions of the enemy in src/game/enemies/alpha_hunter: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum AlphaHunterAction {
    /* File 1. step_tables_f1.c: entry 0 of the action table gAlphaHunterActions is AlphaHunter_Init */
    ALPHA_HUNTER_ACT_INIT = 0,
    /* File 1. step_tables_f1.c: entry 7 of the action table gAlphaHunterActions is AlphaHunter_RunEntranceAction */
    ALPHA_HUNTER_ACT_RUN_ENTRANCE_ACTION = 7,
#ifdef VERSION_F1
    /* File 1. step_tables_f1.c: entry 1 of the action table gAlphaHunterActions is AlphaHunter_RunMoveAction */
    ALPHA_HUNTER_ACT_RUN_MOVE_ACTION = 1,
    /* File 1. step_tables_f1.c: entry 2 of the action table gAlphaHunterActions is AlphaHunter_RunAttackAction */
    ALPHA_HUNTER_ACT_RUN_ATTACK_ACTION = 2,
    /* File 1. step_tables_f1.c: entry 3 of the action table gAlphaHunterActions is AlphaHunter_RunHurtAction */
    ALPHA_HUNTER_ACT_RUN_HURT_ACTION = 3,
    /* File 1. step_tables_f1.c: entry 4 of the action table gAlphaHunterActions is AlphaHunter_RunDownAction */
    ALPHA_HUNTER_ACT_RUN_DOWN_ACTION = 4,
    /* File 1. step_tables_f1.c: entry 5 of the action table gAlphaHunterActions is AlphaHunter_RunHiddenAction */
    ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION = 5,
    /* File 1. step_tables_f1.c: entry 10 of the action table gAlphaHunterActions is AlphaHunter_RunResetAction */
    ALPHA_HUNTER_ACT_RUN_RESET_ACTION = 10
#else
    /* File 2. step_tables_f2.c: entry 1 of the action table gAlphaHunterActions is AlphaHunter_RunMoveActionF2 */
    ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2 = 1,
    /* File 2. step_tables_f2.c: entry 2 of the action table gAlphaHunterActions is AlphaHunter_RunAttackActionF2 */
    ALPHA_HUNTER_ACT_RUN_ATTACK_ACTION_F2 = 2,
    /* File 2. step_tables_f2.c: entry 3 of the action table gAlphaHunterActions is AlphaHunter_RunHurtActionF2 */
    ALPHA_HUNTER_ACT_RUN_HURT_ACTION_F2 = 3,
    /* File 2. step_tables_f2.c: entry 4 of the action table gAlphaHunterActions is AlphaHunter_RunDownActionF2 */
    ALPHA_HUNTER_ACT_RUN_DOWN_ACTION_F2 = 4,
    /* File 2. step_tables_f2.c: entry 5 of the action table gAlphaHunterActions is AlphaHunter_RunHiddenActionF2 */
    ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION_F2 = 5,
    /* File 2. step_tables_f2.c: entry 10 of the action table gAlphaHunterActions is AlphaHunter_RunResetActionF2 */
    ALPHA_HUNTER_ACT_RUN_RESET_ACTION_F2 = 10
#endif
};

#endif
