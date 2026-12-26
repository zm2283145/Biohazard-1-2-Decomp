/* BOTH GAMES | include > enums > act_gamma_hunter.h */
/* Made by tools/enums.py from config/enums/act_gamma_hunter.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_GAMMA_HUNTER_H
#define ENUMS_ACT_GAMMA_HUNTER_H

/* The actions of the enemy in src/game/enemies/gamma_hunter: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum GammaHunterAction {
    /* File 1. step_tables_f1.c: entry 0 of the action table D_006D6230 is GammaHunter_Init */
    GAMMA_HUNTER_ACT_INIT = 0,
    /* step_tables_f1.c: entry 1 of the action table D_006D6230 is GammaHunter_Move; File 2: step_tables_f2.c: entry
       1 of the action table D_00718440 is GammaHunter_Move */
    GAMMA_HUNTER_ACT_MOVE = 1,
    /* step_tables_f1.c: entry 2 of the action table D_006D6230 is GammaHunter_Attack; File 2: step_tables_f2.c:
       entry 2 of the action table D_00718440 is GammaHunter_Attack */
    GAMMA_HUNTER_ACT_ATTACK = 2,
    /* step_tables_f1.c: entry 3 of the action table D_006D6230 is GammaHunter_Hurt; File 2: step_tables_f2.c: entry
       3 of the action table D_00718440 is GammaHunter_Hurt */
    GAMMA_HUNTER_ACT_HURT = 3,
    /* step_tables_f1.c: entry 4 of the action table D_006D6230 is GammaHunter_Down; File 2: step_tables_f2.c: entry
       4 of the action table D_00718440 is GammaHunter_Down */
    GAMMA_HUNTER_ACT_DOWN = 4
};

#endif
