/* BOTH GAMES | include > enums > act_tentacle_tip.h */
/* Made by tools/enums.py from config/enums/act_tentacle_tip.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_TENTACLE_TIP_H
#define ENUMS_ACT_TENTACLE_TIP_H

/* The actions of the enemy in src/game/enemies/tentacle_tip: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum TentacleTipAction {
    /* File 1. step_tables_f1.c: entry 0 of the action table D_006D80E0 is TentacleTip_Init */
    TENTACLE_TIP_ACT_INIT = 0,
    /* File 1. step_tables_f1.c: entry 1 of the action table D_006D80E0 is TentacleTip_RunMoveAction */
    TENTACLE_TIP_ACT_RUN_MOVE_ACTION = 1,
    /* step_tables_f1.c: entry 2 of the action table D_006D80E0 is dispatch_variant_f_primary_two; File 2:
       step_tables_f2.c: entry 2 of the action table D_0071A2C0 is dispatch_variant_f_primary_two */
    TENTACLE_TIP_ACT_RUN_ATTACK_ACTION = 2,
    /* step_tables_f1.c: entry 3 of the action table D_006D80E0 is Enemy_PlayLoopingMotion; File 2:
       step_tables_f2.c: entry 3 of the action table D_0071A2C0 is Enemy_PlayLoopingMotion */
    TENTACLE_TIP_ACT_PLAY_LOOPING_MOTION = 3
};

/* Not named yet: leads, to be proven before anyone uses them.
   1 TENTACLE_TIP_ACT_STEP_WITH_INTEREST4? step_tables_f2.c: entry 1 of the action table D_0071A2C0 is
     Enemy_StepWithInterest4 (a name marked guess) */

#endif
