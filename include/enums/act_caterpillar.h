/* BOTH GAMES | include > enums > act_caterpillar.h */
/* Made by tools/enums.py from config/enums/act_caterpillar.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_CATERPILLAR_H
#define ENUMS_ACT_CATERPILLAR_H

/* The actions of the enemy in src/game/enemies/caterpillar: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum CaterpillarAction {
    /* File 2. step_tables_f2.c: entry 0 of the action table D_0073C5D0 is Caterpillar_Enter */
    CATERPILLAR_ACT_ENTER = 0,
    /* File 2. step_tables_f2.c: entry 3 of the action table D_0073C5D0 is Caterpillar_RunHurtAction */
    CATERPILLAR_ACT_RUN_HURT_ACTION = 3,
    /* File 1. step_tables_f1.c: entry 5 of the action table D_006D7470 is Caterpillar_RunCrawlAction */
    CATERPILLAR_ACT_RUN_CRAWL_ACTION = 5,
    /* File 1. step_tables_f1.c: entry 6 of the action table D_006D7470 is Caterpillar_WaitAndDropIn */
    CATERPILLAR_ACT_WAIT_AND_DROP_IN = 6,
    /* step_tables_f1.c: entry 7 of the action table D_006D7470 is Caterpillar_GlideToSentPose; File 2:
       step_tables_f2.c: entry 7 of the action table D_0073C5D0 is Caterpillar_GlideToSentPose */
    CATERPILLAR_ACT_GLIDE_TO_SENT_POSE = 7,
    CATERPILLAR_ACT_HIDE = 8, /* File 2. step_tables_f2.c: entry 8 of the action table D_0073C5D0 is Caterpillar_Hide */
#ifdef VERSION_F1
    /* File 1. step_tables_f1.c: entry 1 of the action table D_006D7470 is Caterpillar_RunMoveAction */
    CATERPILLAR_ACT_RUN_MOVE_ACTION = 1,
    /* File 1. step_tables_f1.c: entry 2 of the action table D_006D7470 is Caterpillar_SpitShot */
    CATERPILLAR_ACT_SPIT_SHOT = 2,
    /* File 1. step_tables_f1.c: entry 4 of the action table D_006D7470 is Caterpillar_DieAndShrink */
    CATERPILLAR_ACT_DIE_AND_SHRINK = 4
#else
    /* File 2. step_tables_f2.c: entry 1 of the action table D_0073C5D0 is Caterpillar_RunMoveActionF2 */
    CATERPILLAR_ACT_RUN_MOVE_ACTION_F2 = 1,
    /* File 2. step_tables_f2.c: entry 2 of the action table D_0073C5D0 is Caterpillar_Attack */
    CATERPILLAR_ACT_ATTACK = 2,
    CATERPILLAR_ACT_DIE = 4 /* File 2. step_tables_f2.c: entry 4 of the action table D_0073C5D0 is Caterpillar_Die */
#endif
};

/* Not named yet: leads, to be proven before anyone uses them.
   0 CATERPILLAR_ACT_INIT? step_tables_f1.c: entry 0 of the action table D_006D7470 is Caterpillar_Init (a name marked
     guess)
   3 CATERPILLAR_ACT_FLINCH_BACK? step_tables_f1.c: entry 3 of the action table D_006D7470 is Caterpillar_FlinchBack (a
     name marked guess)
   6 CATERPILLAR_ACT_RUN_ACTION6? step_tables_f2.c: entry 6 of the action table D_0073C5D0 is Caterpillar_RunAction6 (a
     name marked guess) */

#endif
